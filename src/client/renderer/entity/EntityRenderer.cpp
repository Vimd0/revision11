#include "client/renderer/entity/EntityRenderer.h"

#include "platform/GL.h"

#include "client/Minecraft.h"
#include "client/player/input/touchscreen/TouchControls.h"
#include "client/renderer/culling/ActiveRenderInfo.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "client/renderer/culling/ClippingHelperImpl.h"
#include "client/particle/EffectRenderer.h"
#include "world/entity/Entity.h"
#include "client/particle/EntityFX.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "client/particle/EntityRainFX.h"
#include "client/particle/EntitySmokeFX.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/culling/Frustrum.h"
#include "client/renderer/GLAllocation.h"
#include "client/gui/screens/GuiIngame.h"
#include "client/gui/screens/GuiParticle.h"
#include "client/gui/GuiScreen.h"
#include "util/ImageData.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "client/renderer/ItemRenderer.h"
#include "world/level/material/Material.h"
#include "client/MouseHelper.h"
#include "client/renderer/OpenGlHelper.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/gamemode/PlayerController.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderGlobal.h"
#include "client/renderer/RenderHelper.h"
#include "client/gui/ScaledResolution.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "world/level/EnumWorldType.h"
#include "world/level/chunk/ChunkProviderLoadOrGenerate.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/dimension/WorldProvider.h"

#include "world/phys/AxisAlignedBB.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Profiler.h"
#include "world/phys/Vec3D.h"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <thread>
#include <vector>

namespace RevisionEngine
{

using RevisionEngine::platform::gluPerspective;

namespace
{

// Java System.currentTimeMillis() / System.nanoTime(), file-local like the
// ItemRenderer.cpp copy (Java's statics are calls on the platform, not
// Minecraft members). nanoTime uses a monotonic clock to match System.nanoTime
// semantics; the frame-duration math in updateCameraAndRender never compares
// across the two helpers.
std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

std::int64_t nanoTime()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// Mirrors java.lang.Math.random(): a single global PRNG feeding the static
// calls. The Java decompile calls Math.random() (not the EntityRenderer.random
// field) in updateTorchFlicker.
RevisionEngine::util::Random mathRandom;

} // namespace

bool EntityRenderer::anaglyphEnable = false;
int EntityRenderer::anaglyphField = 0;

EntityRenderer::EntityRenderer(client::Minecraft* minecraft)
{
    farPlaneDistance = 0.0f;
    pointedEntity = nullptr;
    thirdPersonDistance = 4.0f;
    thirdPersonDistanceTemp = 4.0f;
    debugCamYaw = 0.0f;
    prevDebugCamYaw = 0.0f;
    debugCamPitch = 0.0f;
    prevDebugCamPitch = 0.0f;
    debugCamFOV = 0.0f;
    prevDebugCamFOV = 0.0f;
    panoramaCapture = false;
    panoramaFovOverride = 0.0f;
    smoothCamYaw = 0.0f;
    smoothCamPitch = 0.0f;
    smoothCamFilterX = 0.0f;
    smoothCamFilterY = 0.0f;
    smoothCamPartialTicks = 0.0f;
    camRoll = 0.0f;
    prevCamRoll = 0.0f;
    cloudFog = false;
    cameraZoom = 1.0;
    cameraYaw = 0.0;
    cameraPitch = 0.0;
    prevFrameTime = currentTimeMillis();
    renderEndNanoTime = 0LL;
    lightmapUpdateNeeded = false;
    torchFlickerX = 0.0f;
    torchFlickerDX = 0.0f;
    torchFlickerY = 0.0f;
    torchFlickerDY = 0.0f;
    rainSoundCounter = 0;
    unusedVolatile0 = 0;
    unusedVolatile1 = 0;
    fogColorBuffer = RevisionEngine::GLAllocation::createDirectFloatBuffer(16);
    mc = minecraft;
    itemRenderer = new ItemRenderer(minecraft);
    emptyTexture = minecraft->renderEngine->allocateAndSetupTexture(RevisionEngine::ImageData::create(16, 16));
    // Java `lightmapColors = new int[256]` zero-fills the array.
    std::memset(lightmapColors, 0, sizeof(lightmapColors));
    // Remaining Java-zero-default members not assigned in the Java ctor.
    rendererUpdateCount = 0;
    debugViewDirection = 0;
    fovModifierHand = 0.0f;
    fovModifierHandPrev = 0.0f;
    fovMultiplierTemp = 0.0f;
    fogColor2 = 0.0f;
    fogColor1 = 0.0f;
    fogColorRed = 0.0f;
    fogColorGreen = 0.0f;
    fogColorBlue = 0.0f;
    rainCoordsInitialized = false;
    renderWidth = 0;
    renderHeight = 0;
    viewportTexture = -1;
    viewportTextureWidth = 0;
    viewportTextureHeight = 0;
    pickIdentity = RevisionEngine::GLAllocation::createDirectFloatBuffer(16);
    for (int row = 0; row < 4; row++)
    {
        for (int column = 0; column < 4; column++)
        {
            pickIdentity.put(row == column ? 1.0f : 0.0f);
        }
    }
    pickIdentity.clear();
    pickProjection = RevisionEngine::GLAllocation::createDirectFloatBuffer(16);
    pickViewport = RevisionEngine::GLAllocation::createDirectIntBuffer(16);
    pickObjectCoords = RevisionEngine::GLAllocation::createDirectFloatBuffer(3);
}

void EntityRenderer::updateRenderer()
{
    updateFovModifierHand();
    updateTorchFlicker();
    fogColor2 = fogColor1;
    thirdPersonDistanceTemp = thirdPersonDistance;
    prevDebugCamYaw = debugCamYaw;
    prevDebugCamPitch = debugCamPitch;
    prevDebugCamFOV = debugCamFOV;
    prevCamRoll = camRoll;
    if (mc->gameSettings->smoothCamera)
    {
        float f = mc->gameSettings->mouseSensitivity * 0.6f + 0.2f;
        float f2 = f * f * f * 8.0f;
        smoothCamFilterX = mouseFilterXAxis.smooth(smoothCamYaw, 0.05f * f2);
        smoothCamFilterY = mouseFilterYAxis.smooth(smoothCamPitch, 0.05f * f2);
        smoothCamPartialTicks = 0.0f;
        smoothCamYaw = 0.0f;
        smoothCamPitch = 0.0f;
    }
    if (mc->renderViewEntity == nullptr)
    {
        mc->renderViewEntity = mc->thePlayer;
    }
    if (mc->renderViewEntity == nullptr || mc->theWorld == nullptr)
    {
        return;
    }
    float f1 = mc->theWorld->getLightBrightness(RevisionEngine::util::MathHelper::floor_double(mc->renderViewEntity->posX), RevisionEngine::util::MathHelper::floor_double(mc->renderViewEntity->posY), RevisionEngine::util::MathHelper::floor_double(mc->renderViewEntity->posZ));
    float f3 = static_cast<float>(3 - mc->gameSettings->renderDistance) / 3.0f;
    float f4 = f1 * (1.0f - f3) + f3;
    fogColor1 += (f4 - fogColor1) * 0.1f;
    rendererUpdateCount++;
    itemRenderer->updateEquippedItem();
    addRainParticles();
}

namespace
{
void cameraSpaceToWorld(double (&v)[3], float cameraYaw, float pitch)
{
    auto rotateY = [](double& x, double& y, double& z, float degrees)
    {
        (void)y;
        const double r = static_cast<double>(degrees) * 0.017453292519943295;
        const double c = std::cos(r);
        const double s = std::sin(r);
        const double nx = x * c + z * s;
        const double nz = -x * s + z * c;
        x = nx;
        z = nz;
    };
    auto rotateX = [](double& x, double& y, double& z, float degrees)
    {
        (void)x;
        const double r = static_cast<double>(degrees) * 0.017453292519943295;
        const double c = std::cos(r);
        const double s = std::sin(r);
        const double ny = y * c - z * s;
        const double nz = y * s + z * c;
        y = ny;
        z = nz;
    };
    rotateX(v[0], v[1], v[2], -pitch);
    rotateY(v[0], v[1], v[2], -cameraYaw);
}

bool freeformSelectionVisible(const client::Minecraft& mc)
{
    if (!mc.turnBuild.usesTouchscreen(mc) || mc.useSplitControls())
    {
        return true;
    }
    return mc.touchControls.hasPointer() && mc.touchControls.isLookPointer();
}

bool liquidBlockSelected(const client::Minecraft& mc)
{
    if (mc.objectMouseOver == nullptr ||
        mc.objectMouseOver->typeOfHit != util::MovingObjectType::Tile ||
        mc.theWorld == nullptr)
    {
        return false;
    }
    Material* material = mc.theWorld->getBlockMaterial(
        mc.objectMouseOver->blockX, mc.objectMouseOver->blockY,
        mc.objectMouseOver->blockZ);
    return material != nullptr && material->getIsLiquid();
}
} // namespace

void EntityRenderer::getMouseOver(float f)
{
    if (mc->renderViewEntity == nullptr)
    {
        return;
    }
    if (mc->theWorld == nullptr)
    {
        return;
    }
    if (mc->turnBuild.usesTouchscreen(*mc) && !mc->useSplitControls() &&
        (!mc->touchControls.hasPointer() || !mc->touchControls.isLookPointer()) &&
        !mc->touchControls.tapPending())
    {
        return;
    }
    double d = mc->playerController->getBlockReachDistance();
    RevisionEngine::util::Vec3D* vec3d = mc->renderViewEntity->getPosition(f);
    RevisionEngine::util::Vec3D* vec3d1 = mc->renderViewEntity->getLook(f);
    bool freeformPick = false;

    if (mc->turnBuild.usesTouchscreen(*mc) && !mc->useSplitControls() &&
        mc->touchControls.hasLookPosition() && pickViewport.remaining() >= 4)
    {
        RevisionEngine::ScaledResolution scaled(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
        const int scaledWidth = std::max(1, scaled.getScaledWidth());
        const int scaledHeight = std::max(1, scaled.getScaledHeight());
        const int viewportX = pickViewport.get(0);
        const int viewportY = pickViewport.get(1);
        const int viewportWidth = pickViewport.get(2);
        const int viewportHeight = pickViewport.get(3);
        const GLBfloat mouseX = static_cast<GLBfloat>(viewportX) + static_cast<GLBfloat>(mc->touchControls.lookPointerX()) / static_cast<GLBfloat>(scaledWidth) * static_cast<GLBfloat>(viewportWidth);
        const GLBfloat mouseY = static_cast<GLBfloat>(viewportY) + (1.0f - static_cast<GLBfloat>(mc->touchControls.lookPointerY()) / static_cast<GLBfloat>(scaledHeight)) * static_cast<GLBfloat>(viewportHeight);

        platform::GLFloatBuffer coords = pickObjectCoords;
        double farPoint[3] = {0.0, 0.0, 0.0};
        const bool haveFar = viewportWidth > 0 && viewportHeight > 0 && RevisionEngine::platform::gluUnProject(mouseX, mouseY, 1.0f, pickIdentity, pickProjection, pickViewport, coords);
        if (haveFar)
        {
            farPoint[0] = static_cast<double>(coords.get(0));
            farPoint[1] = static_cast<double>(coords.get(1));
            farPoint[2] = static_cast<double>(coords.get(2));
        }
        coords.clear();
        double nearPoint[3] = {0.0, 0.0, 0.0};
        if (haveFar && RevisionEngine::platform::gluUnProject(mouseX, mouseY, 0.0f, pickIdentity, pickProjection, pickViewport, coords))
        {
            nearPoint[0] = static_cast<double>(coords.get(0));
            nearPoint[1] = static_cast<double>(coords.get(1));
            nearPoint[2] = static_cast<double>(coords.get(2));

            // Eye-space near/far points; their difference is the finger
            // direction, which cameraSpaceToWorld rotates into the world.
            const double dx = farPoint[0] - nearPoint[0];
            const double dy = farPoint[1] - nearPoint[1];
            const double dz = farPoint[2] - nearPoint[2];
            const double length = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (length > 1.0e-6)
            {
                double direction[3] = {dx / length, dy / length, dz / length};
                const float currentYaw = mc->renderViewEntity->prevRotationYaw + (mc->renderViewEntity->rotationYaw - mc->renderViewEntity->prevRotationYaw) * f;
                const float currentPitch = mc->renderViewEntity->prevRotationPitch + (mc->renderViewEntity->rotationPitch - mc->renderViewEntity->prevRotationPitch) * f;
                // The camera adds 180 degrees to the head yaw, except in the
                // front third-person view, which uses the bare yaw.
                const bool frontCameraView = mc->gameSettings->thirdPersonCamera != 0 && mc->gameSettings->thirdPersonView == 2;
                const float pickYaw = currentYaw + (frontCameraView ? 0.0f : 180.0f);
                cameraSpaceToWorld(direction, pickYaw, currentPitch);

                vec3d1 = RevisionEngine::util::Vec3D::createVector(direction[0], direction[1], direction[2]);
                freeformPick = true;
            }
        }
    }

    if (mc->thePlayer != nullptr)
    {
        mc->thePlayer->aimX = static_cast<float>(vec3d1->xCoord);
        mc->thePlayer->aimY = static_cast<float>(vec3d1->yCoord);
        mc->thePlayer->aimZ = static_cast<float>(vec3d1->zCoord);
    }

    RevisionEngine::util::Vec3D* vec3d2 = vec3d->addVector(vec3d1->xCoord * d, vec3d1->yCoord * d, vec3d1->zCoord * d);
    ItemStack* heldPickItem = mc->thePlayer != nullptr && mc->thePlayer->inventory != nullptr ? mc->thePlayer->inventory->getCurrentItem() : nullptr;
    Item* heldPickType = heldPickItem != nullptr ? heldPickItem->getItem() : nullptr;
    const bool liquidTarget = heldPickType != nullptr && (heldPickType == Item::glassBottle || heldPickType->isLiquidClipItem());
    delete mc->objectMouseOver;
    mc->objectMouseOver = freeformPick ? mc->theWorld->rayTraceBlocksForPlayer(RevisionEngine::util::Vec3D::createVector(vec3d->xCoord, vec3d->yCoord, vec3d->zCoord), RevisionEngine::util::Vec3D::createVector(vec3d2->xCoord, vec3d2->yCoord, vec3d2->zCoord), liquidTarget) : mc->renderViewEntity->rayTrace(d, f, liquidTarget);
    double d1 = d;
    if (mc->objectMouseOver != nullptr)
    {
        d1 = mc->objectMouseOver->hitVec->distanceTo(*vec3d);
    }
    if (mc->playerController->extendedReach())
    {
        d1 = d = 6.0;
    }
    else
    {
        if (d1 > 3.0)
        {
            d1 = 3.0;
        }
        d = d1;
    }
    vec3d2 = vec3d->addVector(vec3d1->xCoord * d, vec3d1->yCoord * d, vec3d1->zCoord * d);
    pointedEntity = nullptr;
    float f1 = 1.0f;
    std::vector<Entity*>& list = mc->theWorld->getEntitiesWithinAABBExcludingEntity(mc->renderViewEntity, mc->renderViewEntity->boundingBox->addCoord(vec3d1->xCoord * d, vec3d1->yCoord * d, vec3d1->zCoord * d)->expand(f1, f1, f1));
    double d2 = 0.0;
    for (int i = 0; i < static_cast<int>(list.size()); i++)
    {
        Entity* entity = list[static_cast<std::size_t>(i)];
        if (!entity->canBeCollidedWith())
        {
            continue;
        }
        float f2 = entity->getCollisionBorderSize();
        RevisionEngine::util::AxisAlignedBB* axisalignedbb = entity->boundingBox->expand(f2, f2, f2);
        RevisionEngine::util::MovingObjectPosition* movingobjectposition = axisalignedbb->calculateIntercept(*vec3d, *vec3d2);
        if (axisalignedbb->isVecInside(*vec3d))
        {
            if (0.0 < d2 || d2 == 0.0)
            {
                pointedEntity = entity;
                d2 = 0.0;
            }
            delete movingobjectposition;
            continue;
        }
        if (movingobjectposition == nullptr)
        {
            continue;
        }
        double d3 = vec3d->distanceTo(*movingobjectposition->hitVec);
        if (d3 < d2 || d2 == 0.0)
        {
            pointedEntity = entity;
            d2 = d3;
        }
        delete movingobjectposition;
    }

    if (pointedEntity != nullptr && (mc->gameSettings->interactionStyle == 0 || mc->objectMouseOver == nullptr || d2 < d1))
    {
        delete mc->objectMouseOver;
        mc->objectMouseOver = new RevisionEngine::util::MovingObjectPosition(pointedEntity);
    }
}

void EntityRenderer::updateFovModifierHand()
{
    if (mc->renderViewEntity == nullptr)
    {
        return;
    }
    EntityPlayerSP* entityplayersp = dynamic_cast<EntityPlayerSP*>(mc->renderViewEntity);
    if (entityplayersp == nullptr)
    {
        return;
    }
    fovMultiplierTemp = entityplayersp->getFOVMultiplier();
    fovModifierHandPrev = fovModifierHand;
    fovModifierHand += (fovMultiplierTemp - fovModifierHand) * 0.5f;
}

float EntityRenderer::getFOVModifier(float f, bool flag)
{
    if (debugViewDirection > 0)
    {
        return 90.0f;
    }
    if (panoramaFovOverride > 0.0f)
    {
        // A panorama face is an exact 90 degree cube face; the game's FOV
        // setting (plus sprint/water/death modifiers) must not change it.
        return panoramaFovOverride;
    }
    if (mc->renderViewEntity == nullptr)
    {
        return 70.0f;
    }
    EntityPlayer* entityplayer = static_cast<EntityPlayer*>(mc->renderViewEntity);
    float f1 = 70.0f;
    if (flag)
    {
        f1 += mc->gameSettings->fovSetting * 40.0f;
        f1 *= fovModifierHandPrev + (fovModifierHand - fovModifierHandPrev) * f;
    }
    if (entityplayer->getEntityHealth() <= 0)
    {
        float f2 = static_cast<float>(entityplayer->deathTime) + f;
        f1 /= (1.0f - 500.0f / (f2 + 500.0f)) * 2.0f + 1.0f;
    }
    int i = RevisionEngine::ActiveRenderInfo::getBlockIdAtEntityViewpoint(mc->theWorld, entityplayer, f);
    if (i != 0 && Block::blocksList[static_cast<std::size_t>(i)]->blockMaterial == RevisionEngine::Material::water)
    {
        f1 = (f1 * 60.0f) / 70.0f;
    }
    return f1 + prevDebugCamFOV + (debugCamFOV - prevDebugCamFOV) * f;
}

void EntityRenderer::hurtCameraEffect(float f)
{
    EntityLiving* entityliving = mc->renderViewEntity;
    if (entityliving == nullptr)
    {
        return;
    }
    float f1 = static_cast<float>(entityliving->hurtTime) - f;
    if (entityliving->getEntityHealth() <= 0)
    {
        float f2 = static_cast<float>(entityliving->deathTime) + f;
        glRotatef(40.0f - 8000.0f / (f2 + 200.0f), 0.0f, 0.0f, 1.0f);
    }
    if (f1 < 0.0f)
    {
        return;
    }
    f1 /= static_cast<float>(entityliving->maxHurtTime);
    f1 = RevisionEngine::util::MathHelper::sin(f1 * f1 * f1 * f1 * 3.141593f);
    float f3 = entityliving->attackedAtYaw;
    glRotatef(-f3, 0.0f, 1.0f, 0.0f);
    glRotatef(-f1 * 14.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(f3, 0.0f, 1.0f, 0.0f);
}

void EntityRenderer::setupViewBobbing(float f)
{
    if (dynamic_cast<EntityPlayer*>(mc->renderViewEntity) == nullptr)
    {
        return;
    }
    EntityPlayer* entityplayer = static_cast<EntityPlayer*>(mc->renderViewEntity);
    if (entityplayer->usesConsoleFlight() && entityplayer->capabilities->isFlying)
    {
        return;
    }
    float f1 = entityplayer->distanceWalkedModified - entityplayer->prevDistanceWalkedModified;
    float f2 = -(entityplayer->distanceWalkedModified + f1 * f);
    float f3 = entityplayer->prevCameraYaw + (entityplayer->cameraYaw - entityplayer->prevCameraYaw) * f;
    float f4 = entityplayer->prevCameraPitch + (entityplayer->cameraPitch - entityplayer->prevCameraPitch) * f;
    glTranslatef(RevisionEngine::util::MathHelper::sin(f2 * 3.141593f) * f3 * 0.5f, -std::abs(RevisionEngine::util::MathHelper::cos(f2 * 3.141593f) * f3), 0.0f);
    glRotatef(RevisionEngine::util::MathHelper::sin(f2 * 3.141593f) * f3 * 3.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(std::abs(RevisionEngine::util::MathHelper::cos(f2 * 3.141593f - 0.2f) * f3) * 5.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(f4, 1.0f, 0.0f, 0.0f);
}

void EntityRenderer::orientCamera(float f)
{
    EntityLiving* entityliving = mc->renderViewEntity;
    if (entityliving == nullptr)
    {
        return;
    }
    float f1 = entityliving->yOffset - 1.62f;
    double d = entityliving->prevPosX + (entityliving->posX - entityliving->prevPosX) * static_cast<double>(f);
    double d1 = (entityliving->prevPosY + (entityliving->posY - entityliving->prevPosY) * static_cast<double>(f)) - static_cast<double>(f1);
    double d2 = entityliving->prevPosZ + (entityliving->posZ - entityliving->prevPosZ) * static_cast<double>(f);
    glRotatef(prevCamRoll + (camRoll - prevCamRoll) * f, 0.0f, 0.0f, 1.0f);
    if (entityliving->isPlayerSleeping())
    {
        f1 = static_cast<float>(static_cast<double>(f1) + 1.0);
        glTranslatef(0.0f, 0.3f, 0.0f);
        if (!mc->gameSettings->debugCamEnable)
        {
            int i = mc->theWorld->getBlockId(RevisionEngine::util::MathHelper::floor_double(entityliving->posX), RevisionEngine::util::MathHelper::floor_double(entityliving->posY), RevisionEngine::util::MathHelper::floor_double(entityliving->posZ));
            if (i == Block::bed->blockID)
            {
                int j = mc->theWorld->getBlockMetadata(RevisionEngine::util::MathHelper::floor_double(entityliving->posX), RevisionEngine::util::MathHelper::floor_double(entityliving->posY), RevisionEngine::util::MathHelper::floor_double(entityliving->posZ));
                int k = j & 3;
                glRotatef(static_cast<float>(k) * 90.0f, 0.0f, 1.0f, 0.0f);
            }
            glRotatef(entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f + 180.0f, 0.0f, -1.0f, 0.0f);
            glRotatef(entityliving->prevRotationPitch + (entityliving->rotationPitch - entityliving->prevRotationPitch) * f, -1.0f, 0.0f, 0.0f);
        }
    }
    else if (mc->gameSettings->debugCamEnable)
    {
        float f2 = prevDebugCamYaw + (debugCamYaw - prevDebugCamYaw) * f;
        float f4 = prevDebugCamPitch + (debugCamPitch - prevDebugCamPitch) * f;
        if (mc->gameSettings->thirdPersonView > 0)
        {
            double d3 = static_cast<double>(thirdPersonDistanceTemp + (thirdPersonDistance - thirdPersonDistanceTemp) * f);
            d3 = clipCameraDistance(f2, f4, d, d1, d2, d3);
            glTranslatef(0.0f, 0.0f, static_cast<float>(-d3));
        }
        else
        {
            glTranslatef(0.0f, 0.0f, -0.1f);
        }
        glRotatef(f4, 1.0f, 0.0f, 0.0f);
        glRotatef(f2 + 180.0f, 0.0f, 1.0f, 0.0f);
    }
    else if (mc->gameSettings->thirdPersonView > 0)
    {
        double d3 = static_cast<double>(thirdPersonDistanceTemp + (thirdPersonDistance - thirdPersonDistanceTemp) * f);
        if (mc->gameSettings->thirdPersonCamera == 0)
        {
            float f3 = entityliving->rotationYaw;
            float f5 = entityliving->rotationPitch;
            if (mc->gameSettings->thirdPersonView == 2)
            {
                f5 += 180.0f;
            }
            double d4 = static_cast<double>(-RevisionEngine::util::MathHelper::sin((f3 / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((f5 / 180.0f) * 3.141593f)) * d3;
            double d5 = static_cast<double>(RevisionEngine::util::MathHelper::cos((f3 / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((f5 / 180.0f) * 3.141593f)) * d3;
            double d6 = static_cast<double>(-RevisionEngine::util::MathHelper::sin((f5 / 180.0f) * 3.141593f)) * d3;
            for (int l = 0; l < 8; l++)
            {
                float f6 = static_cast<float>((l & 1) * 2 - 1);
                float f7 = static_cast<float>((l >> 1 & 1) * 2 - 1);
                float f8 = static_cast<float>((l >> 2 & 1) * 2 - 1);
                f6 *= 0.1f;
                f7 *= 0.1f;
                f8 *= 0.1f;
                RevisionEngine::util::MovingObjectPosition* movingobjectposition = mc->theWorld->rayTraceBlocks(RevisionEngine::util::Vec3D::createVector(d + static_cast<double>(f6), d1 + static_cast<double>(f7), d2 + static_cast<double>(f8)), RevisionEngine::util::Vec3D::createVector((d - d4) + static_cast<double>(f6) + static_cast<double>(f8), (d1 - d6) + static_cast<double>(f7), (d2 - d5) + static_cast<double>(f8)));
                if (movingobjectposition == nullptr)
                {
                    continue;
                }
                double d7 = movingobjectposition->hitVec->distanceTo(*RevisionEngine::util::Vec3D::createVector(d, d1, d2));
                if (d7 < d3)
                {
                    d3 = d7;
                }
            }

            if (mc->gameSettings->thirdPersonView == 2)
            {
                glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            }
            glRotatef(entityliving->rotationPitch - f5, 1.0f, 0.0f, 0.0f);
            glRotatef(entityliving->rotationYaw - f3, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, 0.0f, static_cast<float>(-d3));
            glRotatef(f3 - entityliving->rotationYaw, 0.0f, 1.0f, 0.0f);
            glRotatef(f5 - entityliving->rotationPitch, 1.0f, 0.0f, 0.0f);
        }
        else
        {
            float f3 = entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f;
            float f5 = entityliving->prevRotationPitch + (entityliving->rotationPitch - entityliving->prevRotationPitch) * f;
            if (mc->gameSettings->thirdPersonView == 2)
            {
                f3 += 180.0f;
            }
            double d4 = static_cast<double>(-RevisionEngine::util::MathHelper::sin((f3 / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((f5 / 180.0f) * 3.141593f)) * d3;
            double d5 = static_cast<double>(RevisionEngine::util::MathHelper::cos((f3 / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((f5 / 180.0f) * 3.141593f)) * d3;
            double d6 = static_cast<double>(-RevisionEngine::util::MathHelper::sin((f5 / 180.0f) * 3.141593f)) * d3;
            for (int l = 0; l < 8; l++)
            {
                float f6 = static_cast<float>((l & 1) * 2 - 1);
                float f7 = static_cast<float>((l >> 1 & 1) * 2 - 1);
                float f8 = static_cast<float>((l >> 2 & 1) * 2 - 1);
                f6 *= 0.1f;
                f7 *= 0.1f;
                f8 *= 0.1f;
                RevisionEngine::util::MovingObjectPosition* movingobjectposition = mc->theWorld->rayTraceBlocks(RevisionEngine::util::Vec3D::createVector(d + static_cast<double>(f6), d1 + static_cast<double>(f7), d2 + static_cast<double>(f8)), RevisionEngine::util::Vec3D::createVector((d - d4) + static_cast<double>(f6) + static_cast<double>(f8), (d1 - d6) + static_cast<double>(f7), (d2 - d5) + static_cast<double>(f8)));
                if (movingobjectposition == nullptr)
                {
                    continue;
                }
                double d7 = movingobjectposition->hitVec->distanceTo(*RevisionEngine::util::Vec3D::createVector(d, d1, d2));
                if (d7 < d3)
                {
                    d3 = d7;
                }
            }

            glTranslatef(0.0f, 0.0f, static_cast<float>(-d3));
        }
    }
    else
    {
        glTranslatef(0.0f, 0.0f, -0.1f);
    }
    if (!mc->gameSettings->debugCamEnable)
    {
        glRotatef(entityliving->prevRotationPitch + (entityliving->rotationPitch - entityliving->prevRotationPitch) * f, 1.0f, 0.0f, 0.0f);
        if (mc->gameSettings->thirdPersonCamera == 0)
        {
            glRotatef(entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f + 180.0f, 0.0f, 1.0f, 0.0f);
        }
        else if (mc->gameSettings->thirdPersonView == 2)
        {
            glRotatef(entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f, 0.0f, 1.0f, 0.0f);
        }
        else
        {
            glRotatef(entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f + 180.0f, 0.0f, 1.0f, 0.0f);
        }
    }
    glTranslatef(0.0f, f1, 0.0f);
    d = entityliving->prevPosX + (entityliving->posX - entityliving->prevPosX) * static_cast<double>(f);
    d1 = (entityliving->prevPosY + (entityliving->posY - entityliving->prevPosY) * static_cast<double>(f)) - static_cast<double>(f1);
    d2 = entityliving->prevPosZ + (entityliving->posZ - entityliving->prevPosZ) * static_cast<double>(f);
    cloudFog = mc->renderGlobal != nullptr && mc->renderGlobal->func_27307_a(d, d1, d2, f);
}

double EntityRenderer::clipCameraDistance(float yaw, float pitch, double eyeX, double eyeY, double eyeZ, double distance)
{
    double d4 = static_cast<double>(-RevisionEngine::util::MathHelper::sin((yaw / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((pitch / 180.0f) * 3.141593f)) * distance;
    double d5 = static_cast<double>(RevisionEngine::util::MathHelper::cos((yaw / 180.0f) * 3.141593f) * RevisionEngine::util::MathHelper::cos((pitch / 180.0f) * 3.141593f)) * distance;
    double d6 = static_cast<double>(-RevisionEngine::util::MathHelper::sin((pitch / 180.0f) * 3.141593f)) * distance;
    for (int l = 0; l < 8; l++)
    {
        float f6 = static_cast<float>((l & 1) * 2 - 1);
        float f7 = static_cast<float>((l >> 1 & 1) * 2 - 1);
        float f8 = static_cast<float>((l >> 2 & 1) * 2 - 1);
        f6 *= 0.1f;
        f7 *= 0.1f;
        f8 *= 0.1f;
        RevisionEngine::util::MovingObjectPosition* movingobjectposition = mc->theWorld->rayTraceBlocks(RevisionEngine::util::Vec3D::createVector(eyeX + static_cast<double>(f6), eyeY + static_cast<double>(f7), eyeZ + static_cast<double>(f8)), RevisionEngine::util::Vec3D::createVector((eyeX - d4) + static_cast<double>(f6) + static_cast<double>(f8), (eyeY - d6) + static_cast<double>(f7), (eyeZ - d5) + static_cast<double>(f8)));
        if (movingobjectposition == nullptr)
        {
            continue;
        }
        double d7 = movingobjectposition->hitVec->distanceTo(*RevisionEngine::util::Vec3D::createVector(eyeX, eyeY, eyeZ));
        if (d7 < distance)
        {
            distance = d7;
        }
    }
    return distance;
}

void EntityRenderer::getDebugCamAngles(float& yaw, float& pitch) const
{
    yaw = debugCamYaw;
    pitch = debugCamPitch;
}

void EntityRenderer::setPanoramaFovOverride(float fov)
{
    panoramaFovOverride = fov > 0.0f ? fov : 0.0f;
}

void EntityRenderer::rotateDebugCam(float yawDelta, float pitchDelta)
{
    debugCamYaw = std::fmod(debugCamYaw + yawDelta, 360.0f);
    if (debugCamYaw < 0.0f)
    {
        debugCamYaw += 360.0f;
    }
    debugCamPitch += pitchDelta;
    if (debugCamPitch > 90.0f)
    {
        debugCamPitch = 90.0f;
    }
    if (debugCamPitch < -90.0f)
    {
        debugCamPitch = -90.0f;
    }
    prevDebugCamYaw = debugCamYaw;
    prevDebugCamPitch = debugCamPitch;
}

void EntityRenderer::syncDebugCam(float yaw, float pitch)
{
    debugCamYaw = std::fmod(yaw, 360.0f);
    if (debugCamYaw < 0.0f)
    {
        debugCamYaw += 360.0f;
    }
    debugCamPitch = pitch;
    if (debugCamPitch > 90.0f)
    {
        debugCamPitch = 90.0f;
    }
    if (debugCamPitch < -90.0f)
    {
        debugCamPitch = -90.0f;
    }
    prevDebugCamYaw = debugCamYaw;
    prevDebugCamPitch = debugCamPitch;
}

void EntityRenderer::resetSmoothCamera()
{
    smoothCamYaw = 0.0f;
    smoothCamPitch = 0.0f;
    smoothCamFilterX = 0.0f;
    smoothCamFilterY = 0.0f;
    smoothCamPartialTicks = 0.0f;
    mouseFilterXAxis.reset();
    mouseFilterYAxis.reset();
}

void EntityRenderer::queueTouchLook(float yawDelta, float pitchDelta)
{
    if (mc == nullptr || mc->gameSettings == nullptr || !mc->gameSettings->smoothCamera)
    {
        return;
    }
    smoothCamYaw += yawDelta;
    smoothCamPitch += pitchDelta;
}

void EntityRenderer::setupCameraTransform(float f, int i)
{
    farPlaneDistance = static_cast<float>(256 >> mc->gameSettings->renderDistance);
    // Pocket camera stopped at the view distance itself, where Java kept a
    // second view distance of depth behind the fully fogged terrain.
    const float cameraFar = util::EnvironmentMode::isPocket() ? farPlaneDistance : farPlaneDistance * 2.0f;
    glMatrixMode(5889);
    glLoadIdentity();
    float f1 = 0.07f;
    if (mc->gameSettings->anaglyph)
    {
        glTranslatef(static_cast<float>(-(i * 2 - 1)) * f1, 0.0f, 0.0f);
    }
    if (cameraZoom != 1.0)
    {
        glTranslatef(static_cast<float>(cameraYaw), static_cast<float>(-cameraPitch), 0.0f);
        glScaled(cameraZoom, cameraZoom, 1.0);
        gluPerspective(getFOVModifier(f, true), static_cast<float>(mc->displayWidth) / static_cast<float>(mc->displayHeight), 0.05f, cameraFar);
    }
    else
    {
        gluPerspective(getFOVModifier(f, true), static_cast<float>(mc->displayWidth) / static_cast<float>(mc->displayHeight), 0.05f, cameraFar);
    }
    if (mc->playerController->func_35643_e())
    {
        float f2 = 0.6666667f;
        glScalef(1.0f, f2, 1.0f);
    }
    glMatrixMode(5888);
    glLoadIdentity();
    if (mc->gameSettings->anaglyph)
    {
        glTranslatef(static_cast<float>(i * 2 - 1) * 0.1f, 0.0f, 0.0f);
    }
    if (!panoramaCapture)
    {
        hurtCameraEffect(f);
    }
    if (mc->gameSettings->viewBobbing && !panoramaCapture)
    {
        setupViewBobbing(f);
    }
    if (mc->thePlayer != nullptr && !panoramaCapture)
    {
        float f3 = mc->thePlayer->prevTimeInPortal + (mc->thePlayer->timeInPortal - mc->thePlayer->prevTimeInPortal) * f;
        if (f3 > 0.0f)
        {
            int j = 20;
            if (mc->thePlayer->isPotionActive(RevisionEngine::Potion::confusion))
            {
                j = 7;
            }
            float f4 = 5.0f / (f3 * f3 + 5.0f) - f3 * 0.04f;
            f4 *= f4;
            glRotatef((static_cast<float>(rendererUpdateCount) + f) * static_cast<float>(j), 0.0f, 1.0f, 1.0f);
            glScalef(1.0f / f4, 1.0f, 1.0f);
            glRotatef(-((static_cast<float>(rendererUpdateCount) + f) * static_cast<float>(j)), 0.0f, 1.0f, 1.0f);
        }
    }
    orientCamera(f);
    if (debugViewDirection > 0)
    {
        int k = debugViewDirection - 1;
        if (k == 1)
        {
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        }
        if (k == 2)
        {
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        }
        if (k == 3)
        {
            glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
        }
        if (k == 4)
        {
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        }
        if (k == 5)
        {
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        }
    }

    // Keep the world projection and viewport for the next frame's freeform
    // touch pick. The view rotation is rebuilt from the live camera angles in
    // getMouseOver, so the one-frame-old modelview is never needed.
    RevisionEngine::platform::glGetFloat(2983, pickProjection);
    RevisionEngine::platform::glGetInteger(2978, pickViewport);
}

void EntityRenderer::renderHand(float f, int i)
{
    if (debugViewDirection > 0 || panoramaCapture)
    {
        return;
    }
    const float handFar = util::EnvironmentMode::isPocket() ? farPlaneDistance : farPlaneDistance * 2.0f;
    glMatrixMode(5889);
    glLoadIdentity();
    float f1 = 0.07f;
    if (mc->gameSettings->anaglyph)
    {
        glTranslatef(static_cast<float>(-(i * 2 - 1)) * f1, 0.0f, 0.0f);
    }
    if (cameraZoom != 1.0)
    {
        glTranslatef(static_cast<float>(cameraYaw), static_cast<float>(-cameraPitch), 0.0f);
        glScaled(cameraZoom, cameraZoom, 1.0);
        gluPerspective(getFOVModifier(f, false), static_cast<float>(mc->displayWidth) / static_cast<float>(mc->displayHeight), 0.05f, handFar);
    }
    else
    {
        gluPerspective(getFOVModifier(f, false), static_cast<float>(mc->displayWidth) / static_cast<float>(mc->displayHeight), 0.05f, handFar);
    }
    if (mc->playerController->func_35643_e())
    {
        float f2 = 0.6666667f;
        glScalef(1.0f, f2, 1.0f);
    }
    glMatrixMode(5888);
    glLoadIdentity();
    if (mc->gameSettings->anaglyph)
    {
        glTranslatef(static_cast<float>(i * 2 - 1) * 0.1f, 0.0f, 0.0f);
    }
    glPushMatrix();
    hurtCameraEffect(f);
    if (mc->gameSettings->viewBobbing)
    {
        setupViewBobbing(f);
    }
    // The debug camera aims independently of the body, so the first-person
    // hand would point wherever the player's yaw points instead of into the
    // view. Hide it while the debug camera is driving the view.
    if (mc->renderViewEntity != nullptr && mc->gameSettings->thirdPersonView == 0 && !mc->gameSettings->debugCamEnable && !mc->renderViewEntity->isPlayerSleeping() && !mc->gameSettings->hideGUI && !mc->playerController->func_35643_e())
    {
        enableLightmap(f);
        itemRenderer->renderItemInFirstPerson(f);
        disableLightmap(f);
    }
    glPopMatrix();
    if (mc->renderViewEntity != nullptr && mc->gameSettings->thirdPersonView == 0 && !mc->renderViewEntity->isPlayerSleeping())
    {
        itemRenderer->renderOverlays(f);
        hurtCameraEffect(f);
    }
    if (mc->gameSettings->viewBobbing)
    {
        setupViewBobbing(f);
    }
}

void EntityRenderer::disableLightmap(double)
{
    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapEnabled);
    glDisable(3553);
    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapDisabled);
}

void EntityRenderer::enableLightmap(double)
{
    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapEnabled);
    glMatrixMode(5890);
    glLoadIdentity();
    float f = 0.00390625f;
    glScalef(f, f, f);
    glTranslatef(8.0f, 8.0f, 8.0f);
    glMatrixMode(5888);
    glBindTexture(3553, emptyTexture);
    mc->renderEngine->resetBoundTexture();
    glTexParameteri(3553, 10241, 9729);
    glTexParameteri(3553, 10240, 9729);
    glTexParameteri(3553, 10241, 9729);
    glTexParameteri(3553, 10240, 9729);
    // GLES 1.1 accepts GL_CLAMP_TO_EDGE (33071), not desktop GL_CLAMP (10496).
    glTexParameteri(3553, 10242, 33071);
    glTexParameteri(3553, 10243, 33071);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(3553);
    OpenGlHelper::setActiveTexture(OpenGlHelper::lightmapDisabled);
}

void EntityRenderer::updateTorchFlicker()
{
    // Java uses Math.random() here (not the EntityRenderer.random field);
    // mathRandom mirrors that global PRNG.
    torchFlickerDX += static_cast<float>((mathRandom.nextDouble() - mathRandom.nextDouble()) * mathRandom.nextDouble() * mathRandom.nextDouble());
    torchFlickerDY += static_cast<float>((mathRandom.nextDouble() - mathRandom.nextDouble()) * mathRandom.nextDouble() * mathRandom.nextDouble());
    torchFlickerDX *= 0.9f;
    torchFlickerDY *= 0.9f;
    torchFlickerX += (torchFlickerDX - torchFlickerX) * 1.0f;
    torchFlickerY += (torchFlickerDY - torchFlickerY) * 1.0f;
    lightmapUpdateNeeded = true;
}

void EntityRenderer::refreshLightmap()
{
    lightmapUpdateNeeded = true;
    if (mc->theWorld != nullptr)
    {
        updateLightmap();
    }
}

void EntityRenderer::updateLightmap()
{
    World* world = mc->theWorld;
    if (world == nullptr)
    {
        return;
    }
    if (util::EnvironmentMode::usesLegacyLighting())
    {
        const int skyDarken = world->skylightSubtracted;
        for (int i = 0; i < 256; i++)
        {
            const int sky = i / 16;
            const int block = i % 16;
            int level = std::max(sky - skyDarken, block);
            if (level < 0)
            {
                level = 0;
            }
            if (level > 15)
            {
                level = 15;
            }
            const float brightness = world->worldProvider->lightBrightnessTable[static_cast<std::size_t>(level)];
            int c = static_cast<int>(brightness * 255.0f);
            if (c < 0)
            {
                c = 0;
            }
            if (c > 255)
            {
                c = 255;
            }
            lightmapColors[i] = (0xFF << 24) | (c << 16) | (c << 8) | c;
        }
        mc->renderEngine->createTextureFromBytes(lightmapColors, 16, 16, emptyTexture);
        return;
    }
    for (int i = 0; i < 256; i++)
    {
        float f = world->func_35464_b(1.0f) * 0.95f + 0.05f;
        float f1 = world->worldProvider->lightBrightnessTable[static_cast<std::size_t>(i / 16)] * f;
        float f2 = world->worldProvider->lightBrightnessTable[static_cast<std::size_t>(i % 16)] * (torchFlickerX * 0.1f + 1.5f);
        if (world->lightningFlash > 0)
        {
            f1 = world->worldProvider->lightBrightnessTable[static_cast<std::size_t>(i / 16)];
        }
        float f3 = f1 * (world->func_35464_b(1.0f) * 0.65f + 0.35f);
        float f4 = f1 * (world->func_35464_b(1.0f) * 0.65f + 0.35f);
        float f5 = f1;
        float f6 = f2;
        float f7 = f2 * ((f2 * 0.6f + 0.4f) * 0.6f + 0.4f);
        float f8 = f2 * (f2 * f2 * 0.6f + 0.4f);
        float f9 = f3 + f6;
        float f10 = f4 + f7;
        float f11 = f5 + f8;
        f9 = f9 * 0.96f + 0.03f;
        f10 = f10 * 0.96f + 0.03f;
        f11 = f11 * 0.96f + 0.03f;
        if (world->worldProvider->worldType == 1 && world->worldProvider->hasNoSky)
        {
            f9 = 0.22f + f6 * 0.75f;
            f10 = 0.28f + f7 * 0.75f;
            f11 = 0.25f + f8 * 0.75f;
        }
        float f12 = mc->gameSettings->gammaSetting;
        if (f9 > 1.0f)
        {
            f9 = 1.0f;
        }
        if (f10 > 1.0f)
        {
            f10 = 1.0f;
        }
        if (f11 > 1.0f)
        {
            f11 = 1.0f;
        }
        float f13 = 1.0f - f9;
        float f14 = 1.0f - f10;
        float f15 = 1.0f - f11;
        f13 = 1.0f - f13 * f13 * f13 * f13;
        f14 = 1.0f - f14 * f14 * f14 * f14;
        f15 = 1.0f - f15 * f15 * f15 * f15;
        f9 = f9 * (1.0f - f12) + f13 * f12;
        f10 = f10 * (1.0f - f12) + f14 * f12;
        f11 = f11 * (1.0f - f12) + f15 * f12;
        f9 = f9 * 0.96f + 0.03f;
        f10 = f10 * 0.96f + 0.03f;
        f11 = f11 * 0.96f + 0.03f;
        if (f9 > 1.0f)
        {
            f9 = 1.0f;
        }
        if (f10 > 1.0f)
        {
            f10 = 1.0f;
        }
        if (f11 > 1.0f)
        {
            f11 = 1.0f;
        }
        if (f9 < 0.0f)
        {
            f9 = 0.0f;
        }
        if (f10 < 0.0f)
        {
            f10 = 0.0f;
        }
        if (f11 < 0.0f)
        {
            f11 = 0.0f;
        }
        int j = static_cast<int>(f9 * 255.0f);
        int k = static_cast<int>(f10 * 255.0f);
        int l = static_cast<int>(f11 * 255.0f);
        lightmapColors[i] = (0xFF << 24) | (j << 16) | (k << 8) | l;
    }

    mc->renderEngine->createTextureFromBytes(lightmapColors, 16, 16, emptyTexture);
}

void EntityRenderer::renderFrame(float f)
{
    // Pixel Density is applied inside updateCameraAndRender
    // so the HUD and screens stay at native resolution.
    updateCameraAndRender(f);
}

void EntityRenderer::upscaleLowResFrame(int rw, int rh)
{
    int tw = 1;
    while (tw < rw)
    {
        tw <<= 1;
    }
    int th = 1;
    while (th < rh)
    {
        th <<= 1;
    }
    if (viewportTexture < 0 || viewportTextureWidth != tw || viewportTextureHeight != th)
    {
        if (viewportTexture >= 0)
        {
            mc->renderEngine->deleteTexture(viewportTexture);
        }
        viewportTexture = mc->renderEngine->allocateAndSetupTexture(RevisionEngine::ImageData::create(tw, th));
        viewportTextureWidth = tw;
        viewportTextureHeight = th;
    }

    // The world pass may have left a secondary texture unit active.
    glActiveTexture(33984); // GL_TEXTURE0
    glBindTexture(3553, static_cast<GLBuint>(viewportTexture));
    mc->renderEngine->resetBoundTexture();
    glCopyTexSubImage2D(3553, 0, 0, 0, 0, 0, rw, rh);
    glTexParameteri(3553, 10241, 9728);
    glTexParameteri(3553, 10240, 9728);

    // Blit the capture across the whole window. With depth/culling/blend off the
    // quad overwrites everything; NEAREST gives the enlarged pixels hard edges.
    glMatrixMode(5889);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(mc->displayWidth), static_cast<double>(mc->displayHeight), 0.0, 1000.0, 3000.0);
    glMatrixMode(5888);
    glPushMatrix();
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -2000.0f);
    glDisable(2929);
    glDisable(2896);
    glDisable(2884);
    glDisable(3008);
    glDisable(3042);
    glEnable(3553);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    const double uMax = static_cast<double>(rw) / static_cast<double>(tw);
    const double vMax = static_cast<double>(rh) / static_cast<double>(th);
    RevisionEngine::Tessellator& tessellator = RevisionEngine::Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, 1.0f);
    tessellator.addVertexWithUV(0.0, 0.0, 0.0, 0.0, vMax);
    tessellator.addVertexWithUV(static_cast<double>(mc->displayWidth), 0.0, 0.0, uMax, vMax);
    tessellator.addVertexWithUV(static_cast<double>(mc->displayWidth), static_cast<double>(mc->displayHeight), 0.0, uMax, 0.0);
    tessellator.addVertexWithUV(0.0, static_cast<double>(mc->displayHeight), 0.0, 0.0, 0.0);
    tessellator.draw();
    glMatrixMode(5889);
    glPopMatrix();
    glMatrixMode(5888);
    glPopMatrix();

    glEnable(2884);
    glEnable(2929);
    glEnable(3008);
    glDisable(3042);
}

void EntityRenderer::updateCameraAndRender(float f)
{
    if (renderWidth <= 0 || renderHeight <= 0)
    {
        renderWidth = mc->displayWidth;
        renderHeight = mc->displayHeight;
    }
    // Per-frame scratch vectors are pooled; resetting the pool here keeps it
    // bounded instead of growing for the whole session.
    delete mc->objectMouseOver;
    mc->objectMouseOver = nullptr;
    RevisionEngine::util::Vec3D::initialize();
    RevisionEngine::util::Profiler::startSection("lightTex");
    if (lightmapUpdateNeeded)
    {
        updateLightmap();
    }
    RevisionEngine::util::Profiler::endSection();
    if (!mc->isWindowFocused())
    {
        if (currentTimeMillis() - prevFrameTime > 500LL)
        {
            mc->displayInGameMenu();
        }
    }
    else
    {
        prevFrameTime = currentTimeMillis();
    }
    RevisionEngine::util::Profiler::startSection("mouse");
    // Controller look feeds synthetic mouse deltas through the same sensitivity,
    // inversion and smooth-camera path as the mouse.
    if (mc->inGameHasFocus && (mc->turnBuild.usesDesktopInput(*mc) || mc->isControllerActive()))
    {
        mc->mouseHelper->mouseXYChange();
        float f1 = mc->gameSettings->mouseSensitivity * 0.6f + 0.2f;
        float f2 = f1 * f1 * f1 * 8.0f;
        float f3 = static_cast<float>(mc->mouseHelper->deltaX) * f2;
        float f4 = static_cast<float>(mc->mouseHelper->deltaY) * f2;
        int l = 1;
        if (mc->gameSettings->invertMouse)
        {
            l = -1;
        }
        if (mc->gameSettings->smoothCamera)
        {
            smoothCamYaw += f3;
            smoothCamPitch += f4;
            float f5 = f - smoothCamPartialTicks;
            smoothCamPartialTicks = f;
            f3 = smoothCamFilterX * f5;
            f4 = smoothCamFilterY * f5;
        }
        if (mc->thePlayer != nullptr)
        {
            mc->thePlayer->setAngles(f3, f4 * static_cast<float>(l));
        }
    }
    else if (mc->inGameHasFocus && mc->turnBuild.usesTouchscreen(*mc) && mc->thePlayer != nullptr)
    {
        if (mc->gameSettings->smoothCamera)
        {
            const float f5 = f - smoothCamPartialTicks;
            smoothCamPartialTicks = f;
            mc->thePlayer->rotationYaw += smoothCamFilterX * f5;
            mc->thePlayer->rotationPitch += smoothCamFilterY * f5;
            mc->thePlayer->rotationPitch = std::max(-90.0f, std::min(90.0f, mc->thePlayer->rotationPitch));
            mc->thePlayer->prevRotationYaw = mc->thePlayer->rotationYaw;
            mc->thePlayer->prevRotationPitch = mc->thePlayer->rotationPitch;
        }
        else
        {
            mc->touchControls.applyTurnRate(*mc);
        }
    }
    RevisionEngine::util::Profiler::endSection();
    if (mc->skipRenderWorld)
    {
        return;
    }
    anaglyphEnable = mc->gameSettings->anaglyph;
    // Java creates a ScaledResolution and computes the scaled mouse
    // coordinates (locals i/j/k/i1) here for the HUD, then calls
    // `mc.ingameGUI.renderGameOverlay(f, mc.currentScreen != null, k, i1)`.
    RevisionEngine::ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    int scaledW = scaledresolution.getScaledWidth();
    int scaledH = scaledresolution.getScaledHeight();
    int c = 200;
    if (mc->gameSettings->limitFramerate == 1)
    {
        c = 120;
    }
    if (mc->gameSettings->limitFramerate == 2)
    {
        c = 40;
    }
    if (mc->theWorld != nullptr)
    {
        RevisionEngine::util::Profiler::startSection("level");
        // Pixel Density: only the 3D world renders at the reduced internal resolution.
        // It is captured and upscaled before the HUD and any open
        // screen, which then draw at native resolution on top.
        const float pixelDensityScale = 0.25f + mc->gameSettings->pixelDensity * 0.75f;
        int lowW = static_cast<int>(static_cast<float>(mc->displayWidth) * pixelDensityScale + 0.5f);
        int lowH = static_cast<int>(static_cast<float>(mc->displayHeight) * pixelDensityScale + 0.5f);
        const bool lowRes = lowW >= 1 && lowH >= 1 && lowW < mc->displayWidth && lowH < mc->displayHeight;
        const long long renderLimit = (mc->gameSettings->limitFramerate == 0) ? 0LL : (renderEndNanoTime + (0x3b9aca00LL / c));
        if (lowRes)
        {
            renderWidth = lowW;
            renderHeight = lowH;
            glViewport(0, 0, lowW, lowH);
            renderWorld(f, renderLimit);
            glViewport(0, 0, mc->displayWidth, mc->displayHeight);
            renderWidth = mc->displayWidth;
            renderHeight = mc->displayHeight;
            upscaleLowResFrame(lowW, lowH);
        }
        else
        {
            renderWidth = mc->displayWidth;
            renderHeight = mc->displayHeight;
            renderWorld(f, renderLimit);
        }
        RevisionEngine::util::Profiler::endStartSection("sleep");
        if (mc->gameSettings->limitFramerate == 2)
        {
            long long l1 = ((renderEndNanoTime + (0x3b9aca00LL / c)) - nanoTime()) / 0xf4240LL;
            if (l1 > 0LL && l1 < 500LL)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(l1)));
            }
        }
        renderEndNanoTime = nanoTime();
        if (!mc->gameSettings->hideGUI || mc->currentScreen != nullptr)
        {
            if (mc->ingameGUI != nullptr)
            {
                mc->ingameGUI->renderGameOverlay(f, mc->currentScreen != nullptr, scaledW, scaledH);
            }
        }
        RevisionEngine::util::Profiler::endSection();
    }
    else
    {
        renderWidth = mc->displayWidth;
        renderHeight = mc->displayHeight;
        glViewport(0, 0, renderWidth, renderHeight);
        glMatrixMode(5889);
        glLoadIdentity();
        glMatrixMode(5888);
        glLoadIdentity();
        setupOverlayRendering();
        if (mc->gameSettings->limitFramerate == 2)
        {
            long long l2 = ((renderEndNanoTime + (0x3b9aca00LL / c)) - nanoTime()) / 0xf4240LL;
            if (l2 < 0LL)
            {
                l2 += 10LL;
            }
            if (l2 > 0LL && l2 < 500LL)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(l2)));
            }
        }
        renderEndNanoTime = nanoTime();
    }
    // Java clears the depth buffer (256 = GL_DEPTH_BUFFER_BIT) before
    // drawing the screen, rather than disabling depth testing. This preserves
    // depth-test state while resetting the buffer so the GUI draws on top of the world.
    glClear(256);
    if (mc->currentScreen != nullptr)
    {
        // A screen normally paints its own background over the whole frame, so
        // the brightness pass must treat the buffer as fresh again.
        mc->markFrameRepainted();
        int rawMx, rawMy;
        mc->getMousePosition(rawMx, rawMy);
        mc->currentScreen->drawScreen(
            rawMx * scaledW / mc->displayWidth,
            rawMy * scaledH / mc->displayHeight,
            f);
    }
    if (mc->guiParticles != nullptr)
    {
        mc->guiParticles->updateParticles();
        mc->guiParticles->renderParticles(f);
    }
    if (mc->currentScreen != nullptr)
    {
        // Drawn last so the pointer stays above the screen's
        // own popups and button-click particles.
        int rawMx, rawMy;
        mc->getMousePosition(rawMx, rawMy);
        mc->drawControllerPointer(
            rawMx * scaledW / mc->displayWidth,
            rawMy * scaledH / mc->displayHeight);
    }
    glEnable(2929);
}

void EntityRenderer::renderWorld(float f, long long l)
{
    RevisionEngine::util::Profiler::startSection("lightTex");
    if (util::EnvironmentMode::usesLegacyLighting())
    {
        lightmapUpdateNeeded = true;
    }
    if (lightmapUpdateNeeded)
    {
        updateLightmap();
    }
    glEnable(2884);
    glEnable(2929);
    RevisionEngine::RenderHelper::disableStandardItemLighting();
    if (mc->renderViewEntity == nullptr)
    {
        mc->renderViewEntity = mc->thePlayer;
    }
    if (mc->renderViewEntity == nullptr)
    {
        return;
    }
    RevisionEngine::util::Profiler::endStartSection("pick");
    getMouseOver(f);
    EntityLiving* entityliving = mc->renderViewEntity;
    RenderGlobal* renderglobal = mc->renderGlobal;
    double d = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * static_cast<double>(f);
    double d1 = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f);
    double d2 = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * static_cast<double>(f);
    // Center the chunk provider on the render view entity's chunk.
    {
        RevisionEngine::ChunkProviderLoadOrGenerate* cp = dynamic_cast<RevisionEngine::ChunkProviderLoadOrGenerate*>(mc->theWorld->chunkProvider);
        if (cp != nullptr)
        {
            cp->setCurrentChunkOver(RevisionEngine::util::MathHelper::floor_double(entityliving->posX) >> 4, RevisionEngine::util::MathHelper::floor_double(entityliving->posZ) >> 4);
        }
    }
    RevisionEngine::util::Profiler::endStartSection("center");
    for (int i = 0; i < 2; i++)
    {
        if (mc->gameSettings->anaglyph)
        {
            anaglyphField = i;
            if (anaglyphField == 0)
            {
                // The first eye clears every channel, including alpha.
                glColorMask(true, true, true, true);
            }
            else
            {
                glColorMask(true, false, false, true);
            }
        }
        RevisionEngine::util::Profiler::endStartSection("clear");
        glViewport(0, 0, renderWidth, renderHeight);
        updateFogColor(f);
        glClear(16640);
        if (mc->gameSettings->anaglyph && anaglyphField == 0)
        {
            // Both eyes have cleared; now keep this eye out of the red channel.
            glColorMask(false, true, true, true);
        }
        mc->markFrameRepainted();
        glEnable(2884);
        RevisionEngine::util::Profiler::endStartSection("camera");
        setupCameraTransform(f, i);
        RevisionEngine::ActiveRenderInfo::updateRenderInfo(mc->thePlayer, mc->gameSettings->thirdPersonView == 2);
        RevisionEngine::util::Profiler::endStartSection("frustrum");
        RevisionEngine::ClippingHelperImpl::getInstance();
        if (util::EnvironmentMode::isPocket())
        {
            glMatrixMode(5889);
            glPushMatrix();
            glLoadIdentity();
            gluPerspective(getFOVModifier(f, true), static_cast<float>(mc->displayWidth) / static_cast<float>(mc->displayHeight), 2.0f, farPlaneDistance * 512.0f);
            glMatrixMode(5888);
            glPushMatrix();
            setupFog(0, f);
            glDepthMask(false);
            glEnable(2912);
            glFogf(2915, farPlaneDistance * 0.2f);
            glFogf(2916, farPlaneDistance * 0.75f);
            RevisionEngine::util::Profiler::endStartSection("sky");
            renderglobal->renderSky(f);
            glFogf(2915, farPlaneDistance * 4.2f * 0.6f);
            glFogf(2916, farPlaneDistance * 4.2f);
            if (mc->gameSettings->shouldRenderClouds())
            {
                glDepthMask(false);
                renderglobal->renderClouds(f);
            }
            glFogf(2915, farPlaneDistance * 0.7f);
            glFogf(2916, farPlaneDistance);
            glDisable(2912);
            glDepthMask(true);
            glPopMatrix();
            glMatrixMode(5889);
            glPopMatrix();
            glMatrixMode(5888);
        }
        else if (mc->gameSettings->renderDistance < 2)
        {
            setupFog(-1, f);
            RevisionEngine::util::Profiler::endStartSection("sky");
            renderglobal->renderSky(f);
        }
        glEnable(2912);
        setupFog(1, f);
        if (mc->gameSettings->ambientOcclusion != 0)
        {
            glShadeModel(7425);
        }
        RevisionEngine::util::Profiler::endStartSection("culling");
        RevisionEngine::Frustrum frustrum;
        frustrum.setPosition(d, d1, d2);
        mc->renderGlobal->clipRenderersByFrustrum(&frustrum, f);
        if (i == 0)
        {
            RevisionEngine::util::Profiler::endStartSection("updatechunks");
            long long l1;
            do
            {
                if (mc->renderGlobal->updateRenderers(entityliving, false) || l == 0LL)
                {
                    break;
                }
                l1 = l - nanoTime();
            }
            while (l1 >= 0LL && l1 <= 0x3b9aca00LL);
        }
        setupFog(0, f);
        glEnable(2912);
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/terrain.png"));
        RevisionEngine::RenderHelper::disableStandardItemLighting();
        RevisionEngine::util::Profiler::endStartSection("terrain");
        renderglobal->sortAndRender(entityliving, 0, f);
        glShadeModel(7424);
        if (debugViewDirection == 0)
        {
            RevisionEngine::RenderHelper::enableStandardItemLighting(mc->gameSettings->entityShading);
            // Java: `renderglobal.renderEntities(entityliving.getPosition(f),
            // Vec3D::createVector, which returns a Vec3D owned by the Vec3D pool
            // (vectorList); it must NOT be deleted here.
            RevisionEngine::util::Vec3D* vec3d = entityliving->getPosition(f);
            renderglobal->renderEntities(vec3d, &frustrum, f);
            enableLightmap(f);
            if (mc->effectRenderer != nullptr)
            {
                // The tile-entity pass (RenderGlobal::renderEntities) resets the
                // lighting to the default directional setup, so re-apply the
                // entity shading option for lit layer-3 effects like the item pickup particle.
                RevisionEngine::RenderHelper::enableStandardItemLighting(mc->gameSettings->entityShading);
                mc->effectRenderer->func_1187_b(entityliving, f);
            }
            RevisionEngine::RenderHelper::disableStandardItemLighting();
            setupFog(0, f);
            if (mc->effectRenderer != nullptr)
            {
                mc->effectRenderer->renderParticles(entityliving, f);
            }
            disableLightmap(f);
            if (mc->objectMouseOver != nullptr && !panoramaCapture && freeformSelectionVisible(*mc) && !liquidBlockSelected(*mc) && entityliving->isInsideOfMaterial(RevisionEngine::Material::water) && dynamic_cast<EntityPlayer*>(entityliving) != nullptr)
            {
                EntityPlayer* entityplayer = static_cast<EntityPlayer*>(entityliving);
                glDisable(3008);
                RevisionEngine::util::Profiler::endStartSection("outline");
                renderglobal->drawBlockBreaking(entityplayer, mc->objectMouseOver, 0, entityplayer->inventory->getCurrentItem(), f);
                renderglobal->drawSelectionBox(entityplayer, mc->objectMouseOver, 0, entityplayer->inventory->getCurrentItem(), f);
                glEnable(3008);
            }
        }
        glDisable(3042);
        glEnable(2884);
        glBlendFunc(770, 771);
        glDepthMask(true);
        setupFog(0, f);
        glEnable(3042);
        glDisable(2884);
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/terrain.png"));
        if (mc->gameSettings->fancyGraphics)
        {
            RevisionEngine::util::Profiler::endStartSection("water");
            if (mc->gameSettings->ambientOcclusion != 0)
            {
                glShadeModel(7425);
            }
            glColorMask(false, false, false, false);
            int i1 = renderglobal->sortAndRender(entityliving, 1, f);
            if (mc->gameSettings->anaglyph)
            {
                if (anaglyphField == 0)
                {
                    glColorMask(false, true, true, true);
                }
                else
                {
                    glColorMask(true, false, false, true);
                }
            }
            else
            {
                glColorMask(true, true, true, true);
            }
            if (i1 > 0)
            {
                renderglobal->renderAllRenderLists(1, f);
            }
            glShadeModel(7424);
        }
        else
        {
            RevisionEngine::util::Profiler::endStartSection("water");
            renderglobal->sortAndRender(entityliving, 1, f);
        }
        glDepthMask(true);
        glEnable(2884);
        glDisable(3042);
        if (cameraZoom == 1.0 && !panoramaCapture && dynamic_cast<EntityPlayer*>(entityliving) != nullptr && mc->objectMouseOver != nullptr && freeformSelectionVisible(*mc) && !liquidBlockSelected(*mc) && !entityliving->isInsideOfMaterial(RevisionEngine::Material::water))
        {
            EntityPlayer* entityplayer1 = static_cast<EntityPlayer*>(entityliving);
            glDisable(3008);
            RevisionEngine::util::Profiler::endStartSection("outline");
            renderglobal->drawBlockBreaking(entityplayer1, mc->objectMouseOver, 0, entityplayer1->inventory->getCurrentItem(), f);
            renderglobal->drawSelectionBox(entityplayer1, mc->objectMouseOver, 0, entityplayer1->inventory->getCurrentItem(), f);
            glEnable(3008);
        }
        RevisionEngine::util::Profiler::endStartSection("weather");
        renderRainSnow(f);
        glDisable(2912);
        // Deferred: Java's empty `if (pointedEntity == null);` statement has no effect and is omitted.
        // Pocket's clouds already went out with the sky pass above.
        if (!util::EnvironmentMode::isPocket() && mc->gameSettings->shouldRenderClouds())
        {
            RevisionEngine::util::Profiler::endStartSection("clouds");
            glPushMatrix();
            setupFog(0, f);
            glEnable(2912);
            renderglobal->renderClouds(f);
            glDisable(2912);
            setupFog(1, f);
            glPopMatrix();
        }
        RevisionEngine::util::Profiler::endStartSection("hand");
        if (cameraZoom == 1.0)
        {
            glClear(256);
            renderHand(f, i);
        }
        if (!mc->gameSettings->anaglyph)
        {
            RevisionEngine::util::Profiler::endSection();
            return;
        }
    }

    // Both eyes write alpha, so an EGL surface that carries an alpha channel
    // still presents an opaque frame instead of a transparent (black) one.
    glColorMask(true, true, true, true);
    RevisionEngine::util::Profiler::endSection();
}

// radius of the player at the precipitation height, gated by
// mc.gameSettings.particles: All keeps (int)(100F * f * f) drops, Decreased
// halves them, Minimal emits none.
void EntityRenderer::addRainParticles()
{
    if (mc->theWorld == nullptr || mc->renderViewEntity == nullptr || mc->effectRenderer == nullptr)
    {
        return;
    }
    // Pocket Edition has no weather particles.
    if (util::EnvironmentMode::isPocket())
    {
        return;
    }
    float f = mc->theWorld->getRainStrength(1.0f);
    if (!mc->gameSettings->fancyGraphics)
    {
        f /= 2.0f;
    }
    if (f == 0.0f)
    {
        return;
    }
    random.setSeed(static_cast<std::int64_t>(rendererUpdateCount) * 0x12a7ce5fLL);
    EntityLiving* entityliving = mc->renderViewEntity;
    World* world = mc->theWorld;
    int i = RevisionEngine::util::MathHelper::floor_double(entityliving->posX);
    int j = RevisionEngine::util::MathHelper::floor_double(entityliving->posY);
    int k = RevisionEngine::util::MathHelper::floor_double(entityliving->posZ);
    const int byte0 = 10;
    double d = 0.0;
    double d1 = 0.0;
    double d2 = 0.0;
    int l = 0;
    int i1 = static_cast<int>(100.0f * f * f);
    if (mc->gameSettings->particles == 1)
    {
        i1 >>= 1;
    }
    else if (mc->gameSettings->particles == 2)
    {
        i1 = 0;
    }
    for (int j1 = 0; j1 < i1; j1++)
    {
        int k1 = (i + random.nextInt(byte0)) - random.nextInt(byte0);
        int l1 = (k + random.nextInt(byte0)) - random.nextInt(byte0);
        int i2 = world->getPrecipitationHeight(k1, l1);
        int j2 = world->getBlockId(k1, i2 - 1, l1);
        if (i2 > j + byte0 || i2 < j - byte0 || !world->getWorldChunkManager()->getBiomeGenAt(k1, l1)->canSpawnLightningBolt() || world->isPrecipitationColdAt(k1, i2, l1))
        {
            continue;
        }
        float f1 = random.nextFloat();
        float f2 = random.nextFloat();
        if (j2 <= 0)
        {
            continue;
        }
        if (Block::blocksList[static_cast<std::size_t>(j2)]->blockMaterial == RevisionEngine::Material::lava)
        {
            mc->effectRenderer->addEffect(new EntitySmokeFX(world, static_cast<double>(static_cast<float>(k1) + f1), static_cast<double>(static_cast<float>(i2) + 0.1f) - Block::blocksList[static_cast<std::size_t>(j2)]->minY, static_cast<double>(static_cast<float>(l1) + f2), 0.0, 0.0, 0.0));
            continue;
        }
        if (random.nextInt(++l) == 0)
        {
            d = static_cast<double>(static_cast<float>(k1) + f1);
            d1 = static_cast<double>(static_cast<float>(i2) + 0.1f) - Block::blocksList[static_cast<std::size_t>(j2)]->minY;
            d2 = static_cast<double>(static_cast<float>(l1) + f2);
        }
        mc->effectRenderer->addEffect(new EntityRainFX(world, static_cast<double>(static_cast<float>(k1) + f1), static_cast<double>(static_cast<float>(i2) + 0.1f) - Block::blocksList[static_cast<std::size_t>(j2)]->minY, static_cast<double>(static_cast<float>(l1) + f2)));
    }

    if (l > 0 && random.nextInt(3) < rainSoundCounter++)
    {
        rainSoundCounter = 0;
        if (d1 > entityliving->posY + 1.0 &&
            world->getPrecipitationHeight(RevisionEngine::util::MathHelper::floor_double(entityliving->posX), RevisionEngine::util::MathHelper::floor_double(entityliving->posZ)) > RevisionEngine::util::MathHelper::floor_double(entityliving->posY))
        {
            world->playSoundEffect(d, d1, d2, "ambient.weather.rain", 0.1f, 0.5f);
        }
        else
        {
            world->playSoundEffect(d, d1, d2, "ambient.weather.rain", 0.2f, 1.0f);
        }
    }
}

void EntityRenderer::renderRainSnow(float f)
{
    if (util::EnvironmentMode::isPocket())
    {
        return;
    }
    float f1 = mc->theWorld->getRainStrength(f);
    if (f1 <= 0.0f)
    {
        return;
    }
    enableLightmap(f);
    if (!rainCoordsInitialized)
    {
        for (int i = 0; i < 32; i++)
        {
            for (int j = 0; j < 32; j++)
            {
                float f2 = static_cast<float>(j - 16);
                float f3 = static_cast<float>(i - 16);
                float f4 = RevisionEngine::util::MathHelper::sqrt_float(f2 * f2 + f3 * f3);
                rainXCoords[i << 5 | j] = -f3 / f4;
                rainYCoords[i << 5 | j] = f2 / f4;
            }
        }
        rainCoordsInitialized = true;
    }
    EntityLiving* entityliving = mc->renderViewEntity;
    World* world = mc->theWorld;
    // b1.7.3 and Pocket classify precipitation from the biome itself: snowy
    // biomes always draw snow, while the remaining biomes draw rain only when
    // canSpawnLightningBolt() is true. The Java 1.1 path keeps its temperature cutoff.
    const EnumWorldType worldType = world->getWorldInfo()->func_46133_t();
    const bool legacyClimate = worldType == EnumWorldType::BETA || worldType == EnumWorldType::POCKET;
    int k = RevisionEngine::util::MathHelper::floor_double(entityliving->posX);
    int l = RevisionEngine::util::MathHelper::floor_double(entityliving->posY);
    int i1 = RevisionEngine::util::MathHelper::floor_double(entityliving->posZ);
    RevisionEngine::Tessellator& tessellator = RevisionEngine::Tessellator::instance;
    glDisable(2884);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glEnable(3042);
    glBlendFunc(770, 771);
    glAlphaFunc(516, 0.01f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/environment/snow.png"));
    double d = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * static_cast<double>(f);
    double d1 = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f);
    double d2 = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * static_cast<double>(f);
    int j1 = RevisionEngine::util::MathHelper::floor_double(d1);
    int k1 = 5;
    if (mc->gameSettings->fancyGraphics)
    {
        k1 = 10;
    }
    RevisionEngine::BiomeGenBase** abiomegenbase = world->getWorldChunkManager()->loadRendererData(k - k1, i1 - k1, k1 * 2 + 1, k1 * 2 + 1);
    float* af = world->getWorldChunkManager()->initTemperatureCache(k - k1, i1 - k1, k1 * 2 + 1, k1 * 2 + 1);
    int l1 = 0;
    int byte0 = -1;
    float f5 = static_cast<float>(rendererUpdateCount) + f;
    if (mc->gameSettings->fancyGraphics)
    {
        k1 = 10;
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    l1 = 0;
    for (int i2 = i1 - k1; i2 <= i1 + k1; i2++)
    {
        for (int j2 = k - k1; j2 <= k + k1; j2++)
        {
            int k2 = ((i2 - i1) + 16) * 32 + ((j2 - k) + 16);
            float f6 = rainXCoords[k2] * 0.5f;
            float f7 = rainYCoords[k2] * 0.5f;
            RevisionEngine::BiomeGenBase* biomegenbase = abiomegenbase[l1++];
            if (!biomegenbase->canSpawnLightningBolt() && !biomegenbase->getEnableSnow())
            {
                continue;
            }
            int l2 = world->getPrecipitationHeight(j2, i2);
            int i3 = l - k1;
            int j3 = l + k1;
            if (i3 < l2)
            {
                i3 = l2;
            }
            if (j3 < l2)
            {
                j3 = l2;
            }
            float f8 = 1.0f;
            int k3 = l2;
            if (k3 < j1)
            {
                k3 = j1;
            }
            if (i3 == j3)
            {
                continue;
            }
            // Java computes this int seed with 32-bit int arithmetic; the
            // unsigned wrapper reproduces the two's-complement wrap.
            random.setSeed(static_cast<std::int64_t>(static_cast<std::uint32_t>(static_cast<std::uint32_t>(j2) * static_cast<std::uint32_t>(j2) * 3121u + static_cast<std::uint32_t>(j2) * 0x2b24abbu) ^ static_cast<std::uint32_t>(static_cast<std::uint32_t>(i2) * static_cast<std::uint32_t>(i2) * 0x66397u + static_cast<std::uint32_t>(i2) * 13761u)));
            float f9 = af[l1 - 1];
            const bool snowing = legacyClimate ? biomegenbase->getEnableSnow() : world->getWorldChunkManager()->getTemperatureAtHeight(f9, l2) < 0.15f;
            if (!snowing)
            {
                if (byte0 != 0)
                {
                    if (byte0 >= 0)
                    {
                        tessellator.draw();
                    }
                    byte0 = 0;
                    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/environment/rain.png"));
                    tessellator.startDrawingQuads();
                }
                // The `& 0x1f` in the Java source binds the whole additive
                // expression; the uint32 arithmetic keeps Java's int wrap.
                std::uint32_t flickerSeed = static_cast<std::uint32_t>(rendererUpdateCount) + static_cast<std::uint32_t>(j2) * static_cast<std::uint32_t>(j2) * 3121u + static_cast<std::uint32_t>(j2) * 0x2b24abbu + static_cast<std::uint32_t>(i2) * static_cast<std::uint32_t>(i2) * 0x66397u + static_cast<std::uint32_t>(i2) * 13761u;
                float f10 = ((static_cast<float>(flickerSeed & 0x1fu) + f) / 32.0f) * (3.0f + random.nextFloat());
                double d3 = static_cast<double>(static_cast<float>(j2) + 0.5f) - entityliving->posX;
                double d4 = static_cast<double>(static_cast<float>(i2) + 0.5f) - entityliving->posZ;
                float f14 = RevisionEngine::util::MathHelper::sqrt_double(d3 * d3 + d4 * d4) / static_cast<float>(k1);
                float f15 = 1.0f;
                tessellator.setBrightness(world->getLightBrightnessForSkyBlocks(j2, k3, i2, 0));
                tessellator.setColorRGBA_F(f15, f15, f15, ((1.0f - f14 * f14) * 0.5f + 0.5f) * f1);
                tessellator.setTranslationD(-d * 1.0, -d1 * 1.0, -d2 * 1.0);
                tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) - f6) + 0.5, i3, static_cast<double>(static_cast<float>(i2) - f7) + 0.5, 0.0f * f8, static_cast<double>(static_cast<float>(i3) * f8) / 4.0 + static_cast<double>(f10 * f8));
                tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) + f6) + 0.5, i3, static_cast<double>(static_cast<float>(i2) + f7) + 0.5, 1.0f * f8, static_cast<double>(static_cast<float>(i3) * f8) / 4.0 + static_cast<double>(f10 * f8));
                tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) + f6) + 0.5, j3, static_cast<double>(static_cast<float>(i2) + f7) + 0.5, 1.0f * f8, static_cast<double>(static_cast<float>(j3) * f8) / 4.0 + static_cast<double>(f10 * f8));
                tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) - f6) + 0.5, j3, static_cast<double>(static_cast<float>(i2) - f7) + 0.5, 0.0f * f8, static_cast<double>(static_cast<float>(j3) * f8) / 4.0 + static_cast<double>(f10 * f8));
                tessellator.setTranslationD(0.0, 0.0, 0.0);
                continue;
            }
            if (byte0 != 1)
            {
                if (byte0 >= 0)
                {
                    tessellator.draw();
                }
                byte0 = 1;
                mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/environment/snow.png"));
                tessellator.startDrawingQuads();
            }
            float f11 = (static_cast<float>(rendererUpdateCount & 0x1ff) + f) / 512.0f;
            float f12 = random.nextFloat() + f5 * 0.01f * static_cast<float>(random.nextGaussian());
            float f13 = random.nextFloat() + f5 * static_cast<float>(random.nextGaussian()) * 0.001f;
            double d5 = static_cast<double>(static_cast<float>(j2) + 0.5f) - entityliving->posX;
            double d6 = static_cast<double>(static_cast<float>(i2) + 0.5f) - entityliving->posZ;
            float f16 = RevisionEngine::util::MathHelper::sqrt_double(d5 * d5 + d6 * d6) / static_cast<float>(k1);
            float f17 = 1.0f;
            tessellator.setBrightness((world->getLightBrightnessForSkyBlocks(j2, k3, i2, 0) * 3 + 0xf000f0) / 4);
            tessellator.setColorRGBA_F(f17, f17, f17, ((1.0f - f16 * f16) * 0.3f + 0.5f) * f1);
            tessellator.setTranslationD(-d * 1.0, -d1 * 1.0, -d2 * 1.0);
            tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) - f6) + 0.5, i3, static_cast<double>(static_cast<float>(i2) - f7) + 0.5, 0.0f * f8 + f12, static_cast<double>(static_cast<float>(i3) * f8) / 4.0 + static_cast<double>(f11 * f8) + static_cast<double>(f13));
            tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) + f6) + 0.5, i3, static_cast<double>(static_cast<float>(i2) + f7) + 0.5, 1.0f * f8 + f12, static_cast<double>(static_cast<float>(i3) * f8) / 4.0 + static_cast<double>(f11 * f8) + static_cast<double>(f13));
            tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) + f6) + 0.5, j3, static_cast<double>(static_cast<float>(i2) + f7) + 0.5, 1.0f * f8 + f12, static_cast<double>(static_cast<float>(j3) * f8) / 4.0 + static_cast<double>(f11 * f8) + static_cast<double>(f13));
            tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(j2) - f6) + 0.5, j3, static_cast<double>(static_cast<float>(i2) - f7) + 0.5, 0.0f * f8 + f12, static_cast<double>(static_cast<float>(j3) * f8) / 4.0 + static_cast<double>(f11 * f8) + static_cast<double>(f13));
            tessellator.setTranslationD(0.0, 0.0, 0.0);
        }
    }

    if (byte0 >= 0)
    {
        tessellator.draw();
    }
    glEnable(2884);
    glDisable(3042);
    glAlphaFunc(516, 0.1f);
    disableLightmap(f);
}

void EntityRenderer::setupOverlayRendering()
{
    RevisionEngine::ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    glClear(256);
    glMatrixMode(5889);
    glLoadIdentity();
    glOrtho(0.0, scaledresolution.scaledWidthD, scaledresolution.scaledHeightD, 0.0, 1000.0, 3000.0);
    glMatrixMode(5888);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -2000.0f);
}

void EntityRenderer::updateFogColor(float f)
{
    World* world = mc->theWorld;
    EntityLiving* entityliving = mc->renderViewEntity;
    if (world == nullptr || entityliving == nullptr)
    {
        return;
    }
    const bool pocketFog = util::EnvironmentMode::isPocket();
    // Pocket used the same distance blend toward the sky
    // colour as Java; only the sky/fog palettes differ.
    float f1 = 1.0f / static_cast<float>(4 - mc->gameSettings->renderDistance);
    f1 = 1.0f - static_cast<float>(std::pow(static_cast<double>(f1), 0.25));
    RevisionEngine::util::Vec3D* vec3d = world->getSkyColor(mc->renderViewEntity, f);
    float f2 = static_cast<float>(vec3d->xCoord);
    float f3 = static_cast<float>(vec3d->yCoord);
    float f4 = static_cast<float>(vec3d->zCoord);
    RevisionEngine::util::Vec3D* vec3d1 = world->getFogColor(f);
    fogColorRed = static_cast<float>(vec3d1->xCoord);
    fogColorGreen = static_cast<float>(vec3d1->yCoord);
    fogColorBlue = static_cast<float>(vec3d1->zCoord);
    if (pocketFog || (util::EnvironmentMode::isJava() && mc->gameSettings->renderDistance < 2))
    {
        // Pocket keeps Java's sunrise tint but uses beta's celestial plane,
        // which is Java's orbit without the extra -90 degree Y turn.
        RevisionEngine::util::Vec3D* vec3d2;
        if (pocketFog)
        {
            vec3d2 = RevisionEngine::util::MathHelper::sin(world->getCelestialAngleRadians(f)) <= 0.0f ? RevisionEngine::util::Vec3D::createVector(0.0, 0.0, -1.0) : RevisionEngine::util::Vec3D::createVector(0.0, 0.0, 1.0);
        }
        else
        {
            vec3d2 = RevisionEngine::util::MathHelper::sin(world->getCelestialAngleRadians(f)) <= 0.0f ? RevisionEngine::util::Vec3D::createVector(1.0, 0.0, 0.0) : RevisionEngine::util::Vec3D::createVector(-1.0, 0.0, 0.0);
        }
        float f6 = static_cast<float>(entityliving->getLook(f)->dotProduct(*vec3d2));
        if (f6 < 0.0f)
        {
            f6 = 0.0f;
        }
        if (f6 > 0.0f)
        {
            // The console colour-table palette is a pane-only quirk.
            float* af = world->worldProvider->calcSunriseSunsetColors(world->getCelestialAngle(f), f, false);
            if (af != nullptr)
            {
                f6 *= af[3];
                fogColorRed = fogColorRed * (1.0f - f6) + af[0] * f6;
                fogColorGreen = fogColorGreen * (1.0f - f6) + af[1] * f6;
                fogColorBlue = fogColorBlue * (1.0f - f6) + af[2] * f6;
            }
        }
    }
    fogColorRed += (f2 - fogColorRed) * f1;
    fogColorGreen += (f3 - fogColorGreen) * f1;
    fogColorBlue += (f4 - fogColorBlue) * f1;
    // Pocket Edition had no weather, so its fog kept the dimension colour.
    float f5 = pocketFog ? 0.0f : world->getRainStrength(f);
    if (f5 > 0.0f)
    {
        float f7 = 1.0f - f5 * 0.5f;
        float f9 = 1.0f - f5 * 0.4f;
        fogColorRed *= f7;
        fogColorGreen *= f7;
        fogColorBlue *= f9;
    }
    float f8 = pocketFog ? 0.0f : world->getWeightedThunderStrength(f);
    if (f8 > 0.0f)
    {
        float f10 = 1.0f - f8 * 0.5f;
        fogColorRed *= f10;
        fogColorGreen *= f10;
        fogColorBlue *= f10;
    }
    int i = RevisionEngine::ActiveRenderInfo::getBlockIdAtEntityViewpoint(mc->theWorld, entityliving, f);
    if (cloudFog)
    {
        RevisionEngine::util::Vec3D* vec3d3 = world->drawClouds(f);
        fogColorRed = static_cast<float>(vec3d3->xCoord);
        fogColorGreen = static_cast<float>(vec3d3->yCoord);
        fogColorBlue = static_cast<float>(vec3d3->zCoord);
    }
    else if (i != 0 && Block::blocksList[static_cast<std::size_t>(i)]->blockMaterial == RevisionEngine::Material::water)
    {
        fogColorRed = 0.02f;
        fogColorGreen = 0.02f;
        fogColorBlue = 0.2f;
    }
    else if (i != 0 && Block::blocksList[static_cast<std::size_t>(i)]->blockMaterial == RevisionEngine::Material::lava)
    {
        fogColorRed = 0.6f;
        fogColorGreen = 0.1f;
        fogColorBlue = 0.0f;
    }
    float f11 = fogColor2 + (fogColor1 - fogColor2) * f;
    fogColorRed *= f11;
    fogColorGreen *= f11;
    fogColorBlue *= f11;
    double d = (entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f)) * world->worldProvider->func_46065_j();
    if (entityliving->isPotionActive(RevisionEngine::Potion::blindness))
    {
        int j = entityliving->getActivePotionEffect(RevisionEngine::Potion::blindness)->getDuration();
        if (j < 20)
        {
            d *= 1.0f - static_cast<float>(j) / 20.0f;
        }
        else
        {
            d = 0.0;
        }
    }
    const bool betaSkyIslands = world->worldProvider->worldType == 1 && !world->worldProvider->hasNoSky;
    if (util::EnvironmentMode::isJava() && !betaSkyIslands && d < 1.0)
    {
        if (d < 0.0)
        {
            d = 0.0;
        }
        d *= d;
        fogColorRed *= static_cast<float>(d);
        fogColorGreen *= static_cast<float>(d);
        fogColorBlue *= static_cast<float>(d);
    }
    if (mc->gameSettings->anaglyph)
    {
        float f12 = (fogColorRed * 30.0f + fogColorGreen * 59.0f + fogColorBlue * 11.0f) / 100.0f;
        float f13 = (fogColorRed * 30.0f + fogColorGreen * 70.0f) / 100.0f;
        float f14 = (fogColorRed * 30.0f + fogColorBlue * 70.0f) / 100.0f;
        fogColorRed = f12;
        fogColorGreen = f13;
        fogColorBlue = f14;
    }
    glClearColor(fogColorRed, fogColorGreen, fogColorBlue, 0.0f);
}

void EntityRenderer::setupFog(int i, float f)
{
    EntityLiving* entityliving = mc->renderViewEntity;
    if (entityliving == nullptr)
    {
        return;
    }
    bool flag = false;
    if (dynamic_cast<EntityPlayer*>(entityliving) != nullptr)
    {
        flag = static_cast<EntityPlayer*>(entityliving)->capabilities->depleteBuckets;
    }
    if (i == 999)
    {
        glFog(2918, setFogColorBuffer(0.0f, 0.0f, 0.0f, 1.0f));
        glFogi(2917, 9729);
        glFogf(2915, 0.0f);
        glFogf(2916, 8.0f);
        // Deferred: Java gates the NV-only glFogi(34138, 34139) fog-distance
        // mode on GLContext.getCapabilities().GL_NV_fog_distance; the GL
        // bridge has no such probe, so the calls are omitted.
        glFogf(2915, 0.0f);
        return;
    }
    glFog(2918, setFogColorBuffer(fogColorRed, fogColorGreen, fogColorBlue, 1.0f));
    glNormal3f(0.0f, -1.0f, 0.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    int j = RevisionEngine::ActiveRenderInfo::getBlockIdAtEntityViewpoint(mc->theWorld, entityliving, f);
    if (entityliving->isPotionActive(RevisionEngine::Potion::blindness))
    {
        float f1 = 5.0f;
        int k = entityliving->getActivePotionEffect(RevisionEngine::Potion::blindness)->getDuration();
        if (k < 20)
        {
            f1 = 5.0f + (farPlaneDistance - 5.0f) * (1.0f - static_cast<float>(k) / 20.0f);
        }
        glFogi(2917, 9729);
        if (i < 0)
        {
            glFogf(2915, 0.0f);
            glFogf(2916, f1 * 0.8f);
        }
        else
        {
            glFogf(2915, f1 * 0.25f);
            glFogf(2916, f1);
        }
        // Deferred: GL_NV_fog_distance branch omitted (see above).
    }
    else if (cloudFog)
    {
        glFogi(2917, 2048);
        glFogf(2914, 0.1f);
        float f2 = 1.0f;
        float f6 = 1.0f;
        float f9 = 1.0f;
        if (mc->gameSettings->anaglyph)
        {
            float f12 = (f2 * 30.0f + f6 * 59.0f + f9 * 11.0f) / 100.0f;
            float f16 = (f2 * 30.0f + f6 * 70.0f) / 100.0f;
            float f19 = (f2 * 30.0f + f9 * 70.0f) / 100.0f;
            f2 = f12;
            f6 = f16;
            f9 = f19;
        }
    }
    else if (j > 0 && Block::blocksList[static_cast<std::size_t>(j)]->blockMaterial == RevisionEngine::Material::water)
    {
        glFogi(2917, 2048);
        if (!entityliving->isPotionActive(RevisionEngine::Potion::waterBreathing))
        {
            glFogf(2914, 0.1f);
        }
        else
        {
            glFogf(2914, 0.05f);
        }
        float f3 = 0.4f;
        float f7 = 0.4f;
        float f10 = 0.9f;
        if (mc->gameSettings->anaglyph)
        {
            float f13 = (f3 * 30.0f + f7 * 59.0f + f10 * 11.0f) / 100.0f;
            float f17 = (f3 * 30.0f + f7 * 70.0f) / 100.0f;
            float f20 = (f3 * 30.0f + f10 * 70.0f) / 100.0f;
            f3 = f13;
            f7 = f17;
            f10 = f20;
        }
    }
    else if (j > 0 && Block::blocksList[static_cast<std::size_t>(j)]->blockMaterial == RevisionEngine::Material::lava)
    {
        glFogi(2917, 2048);
        glFogf(2914, 2.0f);
        float f4 = 0.4f;
        float f8 = 0.3f;
        float f11 = 0.3f;
        if (mc->gameSettings->anaglyph)
        {
            float f14 = (f4 * 30.0f + f8 * 59.0f + f11 * 11.0f) / 100.0f;
            float f18 = (f4 * 30.0f + f8 * 70.0f) / 100.0f;
            float f21 = (f4 * 30.0f + f11 * 70.0f) / 100.0f;
            f4 = f14;
            f8 = f18;
            f11 = f21;
        }
    }
    else
    {
        float f5 = farPlaneDistance;
        // Java's void fog shortened the far distance by camera height above
        // the bottom of the world. Pocket had no height term at all: its fog
        // always ran from 60% of the view distance to the view distance.
        if (util::EnvironmentMode::isJava() && mc->theWorld->worldProvider->func_46064_i() && !flag)
        {
            double d = static_cast<double>((entityliving->getEntityBrightnessForRender(f) & 0xf00000) >> 20) / 16.0 + (entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f) + 4.0) / 32.0;
            if (d < 1.0)
            {
                if (d < 0.0)
                {
                    d = 0.0;
                }
                d *= d;
                float f15 = 100.0f * static_cast<float>(d);
                if (f15 < 5.0f)
                {
                    f15 = 5.0f;
                }
                if (f5 > f15)
                {
                    f5 = f15;
                }
            }
        }
        glFogi(2917, 9729);
        if (i < 0)
        {
            glFogf(2915, 0.0f);
            // Pocket ran the sky fog all the way to the view distance; Java stopped it at 80%.
            glFogf(2916, util::EnvironmentMode::isPocket() ? f5 : f5 * 0.8f);
        }
        else
        {
            // Pocket starts terrain fog at 70% of the view distance; Java starts at 25%.
            glFogf(2915, f5 * (util::EnvironmentMode::isPocket() ? 0.7f : 0.25f));
            glFogf(2916, f5);
        }
        if (mc->theWorld->worldProvider->isAlternateDimension && mc->theWorld->worldProvider->hasNoSky)
        {
            glFogf(2915, 0.0f);
        }
    }
    glEnable(2903);
    glColorMaterial(1028, 4608);
}

const platform::GLFloatBuffer& EntityRenderer::setFogColorBuffer(float f, float f1, float f2, float f3)
{
    fogColorBuffer.clear();
    fogColorBuffer.put(f);
    fogColorBuffer.put(f1);
    fogColorBuffer.put(f2);
    fogColorBuffer.put(f3);
    fogColorBuffer.flip();
    return fogColorBuffer;
}

} // namespace RevisionEngine


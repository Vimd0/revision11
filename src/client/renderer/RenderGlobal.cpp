#include "client/renderer/RenderGlobal.h"

#include "client/Minecraft.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>

#include "platform/GL.h"
#include "client/Minecraft.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockLeaves.h"
#include "world/level/block/BlockCoral.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/renderer/entity/EntitySorter.h"
#include "client/renderer/entity/EntityRenderer.h"
#include "client/renderer/GLAllocation.h"
#include "client/renderer/culling/ICamera.h"
#include "client/renderer/OpenGlCapsChecker.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/RenderSorter.h"
#include "client/sound/SoundManager.h"
#include "client/renderer/Tessellator.h"
#include "client/renderer/tileentity/TileEntityRenderer.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "client/renderer/WorldRenderer.h"
#include "client/particle/EffectRenderer.h"
#include "client/particle/EntityFX.h"
#include "client/particle/EntityAuraFX.h"
#include "client/particle/EntityBreakingFX.h"
#include "client/particle/EntityBubbleFX.h"
#include "client/particle/EntityCloudFX.h"
#include "client/particle/EntityCritFX.h"
#include "client/gui/screens/GuiIngame.h"
#include "client/particle/EntityCrit2FX.h"
#include "client/particle/EntityDiggingFX.h"
#include "client/particle/EntityDropParticleFX.h"
#include "client/particle/EntityEnchantmentTableParticleFX.h"
#include "client/particle/EntityExplodeFX.h"
#include "client/particle/EntityFlameFX.h"
#include "client/particle/EntityFootStepFX.h"
#include "client/particle/EntityHeartFX.h"
#include "client/particle/EntityHugeExplodeFX.h"
#include "client/particle/EntityLargeExplodeFX.h"
#include "client/particle/EntityLavaFX.h"
#include "client/particle/EntityNoteFX.h"
#include "client/particle/EntityPickupFX.h"
#include "client/particle/EntityPortalFX.h"
#include "client/particle/EntityRainFX.h"
#include "client/particle/EntityReddustFX.h"
#include "client/particle/EntityDragonBreathFX.h"
#include "client/particle/EntitySmokeFX.h"
#include "client/particle/EntitySnowShovelFX.h"
#include "client/particle/EntitySpellParticleFX.h"
#include "client/particle/EntitySplashFX.h"
#include "client/particle/EntitySuspendFX.h"
#include "world/item/Item.h"
#include "world/item/ItemRecord.h"
#include "world/item/ItemPotion.h"
#include "world/level/material/Material.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Profiler.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

namespace
{

// Java System.currentTimeMillis(), file-local like the World/BiomeCache
// copies (Java's static is a call on the platform, not a Minecraft member).
std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>( std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

RenderGlobal::RenderGlobal(client::Minecraft* minecraft, RevisionEngine::RenderEngine* renderengine) : mc(minecraft), renderEngine(renderengine), worldObj(nullptr), globalRenderBlocks(nullptr), occlusionEnabled(false), cloudOffsetX(0), renderDistance(-1), renderEntitiesStartupCounter(2), renderersLoaded(0), renderersBeingClipped(0), renderersBeingOccluded(0), renderersBeingRendered(0), renderersSkippingRenderPass(0), dummyRenderInt(0), worldRenderersCheckIndex(0), prevSortX(-9999.0), prevSortY(-9999.0), prevSortZ(-9999.0), frustrumCheckOffset(0)
{
    // Java: dummyBuf50k = new int[50000];  (std::array member, zero-init
    // would be done by the compiler here but Java's fresh int[] is zeroed
    // too; the buffer is never read by the ported subset.)
    occlusionResult = GLAllocation::createDirectIntBuffer(64);
    int byte0 = 34;
    // One entry per renderer column, not per 8-block slice. renderChunksTall
    // is worldHeight / 16 (16), so loadRenderers can create up to
    // 34 * 34 * 16 renderers; the old 8 here left the last ~1600 of them at the
    // far render distances reading occlusion query ids and display list names
    // past the end of their pools. The garbage ids made exactly those chunk
    // coordinates flicker or stay invisible while Advanced OpenGL was on.
    int byte1 = 16;
    glRenderListBase = GLAllocation::generateDisplayLists(byte0 * byte0 * byte1 * 3);
    occlusionEnabled = OpenGlCapsChecker::checkARBOcclusion();
    if (occlusionEnabled)
    {
        occlusionResult.clear();
        glOcclusionQueryBase = GLAllocation::createDirectIntBuffer(byte0 * byte0 * byte1);
        glOcclusionQueryBase.clear();
        // Java then runs glOcclusionQueryBase.position(0) and
        // glOcclusionQueryBase.limit(byte0*byte0*byte1); createDirectIntBuffer
        // already returns position 0 / limit capacity, so both are no-ops.
        RevisionEngine::platform::glGenQueriesARB(glOcclusionQueryBase);
    }
    // Two star fields: Java's pinpricks and beta's chunkier 0.25-0.5 quads.
    // The second list is compiled once here so switching Rendering Pipeline at run
    // time does not need to rebuild display lists.
    starGLCallList = GLAllocation::generateDisplayLists(5);
    glPushMatrix();
    glNewList(starGLCallList, 4864);
    renderStars(0.15f, 0.1f);
    glEndList();
    betaStarGLCallList = starGLCallList + 3;
    glNewList(betaStarGLCallList, 4864);
    renderStars(0.25f, 0.25f);
    glEndList();
    glPopMatrix();
    Tessellator& tessellator = Tessellator::instance;
    glSkyList = starGLCallList + 1;
    glNewList(glSkyList, 4864);
    int byte2 = 64;
    int i = 256 / byte2 + 2;
    float f = 16.0f;
    for (int j = -byte2 * i; j <= byte2 * i; j += byte2)
    {
        for (int l = -byte2 * i; l <= byte2 * i; l += byte2)
        {
            tessellator.startDrawingQuads();
            tessellator.addVertex(j + 0, f, l + 0);
            tessellator.addVertex(j + byte2, f, l + 0);
            tessellator.addVertex(j + byte2, f, l + byte2);
            tessellator.addVertex(j + 0, f, l + byte2);
            tessellator.draw();
        }
    }
    glEndList();
    // Pocket generated its sky plane on a 128-block grid out to 512 blocks,
    // which is wider and coarser than the Java plane above. Keeping the two
    // lists separate lets the Pocket pipeline draw its own sheet without changing Java or Beta.
    glSkyPocketList = starGLCallList + 4;
    glNewList(glSkyPocketList, 4864);
    {
        const int pocketStep = 128;
        const int pocketExtent = (256 / pocketStep) + 2;
        const float pocketY = 16.0f;
        tessellator.startDrawingQuads();
        for (int px = -pocketStep * pocketExtent; px <= pocketStep * pocketExtent; px += pocketStep)
        {
            for (int pz = -pocketStep * pocketExtent; pz <= pocketStep * pocketExtent; pz += pocketStep)
            {
                tessellator.addVertex(px + 0, pocketY, pz + 0);
                tessellator.addVertex(px + pocketStep, pocketY, pz + 0);
                tessellator.addVertex(px + pocketStep, pocketY, pz + pocketStep);
                tessellator.addVertex(px + 0, pocketY, pz + pocketStep);
            }
        }
        tessellator.draw();
    }
    glEndList();
    glSkyList2 = starGLCallList + 2;
    glNewList(glSkyList2, 4864);
    f = -16.0f;
    tessellator.startDrawingQuads();
    for (int k = -byte2 * i; k <= byte2 * i; k += byte2)
    {
        for (int i1 = -byte2 * i; i1 <= byte2 * i; i1 += byte2)
        {
            tessellator.addVertex(k + byte2, f, i1 + 0);
            tessellator.addVertex(k + 0, f, i1 + 0);
            tessellator.addVertex(k + 0, f, i1 + byte2);
            tessellator.addVertex(k + byte2, f, i1 + byte2);
        }
    }
    tessellator.draw();
    glEndList();
}

void RenderGlobal::renderStars(float baseSize, float spread)
{
    RevisionEngine::util::Random random(10842LL);
    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    for (int i = 0; i < 1500; i++)
    {
        double d = random.nextFloat() * 2.0f - 1.0f;
        double d1 = random.nextFloat() * 2.0f - 1.0f;
        double d2 = random.nextFloat() * 2.0f - 1.0f;
        double d3 = static_cast<double>(baseSize) + random.nextFloat() * static_cast<double>(spread);
        double d4 = d * d + d1 * d1 + d2 * d2;
        if (d4 >= 1.0 || d4 <= 0.01)
        {
            continue;
        }
        d4 = 1.0 / std::sqrt(d4);
        d *= d4;
        d1 *= d4;
        d2 *= d4;
        double d5 = d * 100.0;
        double d6 = d1 * 100.0;
        double d7 = d2 * 100.0;
        double d8 = std::atan2(d, d2);
        double d9 = std::sin(d8);
        double d10 = std::cos(d8);
        double d11 = std::atan2(std::sqrt(d * d + d2 * d2), d1);
        double d12 = std::sin(d11);
        double d13 = std::cos(d11);
        double d14 = random.nextDouble() * 3.1415926535897931 * 2.0;
        double d15 = std::sin(d14);
        double d16 = std::cos(d14);
        for (int j = 0; j < 4; j++)
        {
            double d17 = 0.0;
            double d18 = static_cast<double>((j & 2) - 1) * d3;
            double d19 = static_cast<double>((j + 1 & 2) - 1) * d3;
            double d20 = d17;
            double d21 = d18 * d16 - d19 * d15;
            double d22 = d19 * d16 + d18 * d15;
            double d23 = d22;
            double d24 = d21 * d12 + d20 * d13;
            double d25 = d20 * d12 - d21 * d13;
            double d26 = d25 * d9 - d23 * d10;
            double d27 = d24;
            double d28 = d23 * d9 + d25 * d10;
            tessellator.addVertex(d5 + d26, d6 + d27, d7 + d28);
        }
    }
    tessellator.draw();
}

void RenderGlobal::changeWorld(World* world)
{
    if (worldObj != nullptr)
    {
        worldObj->removeWorldAccess(this);
    }
    prevSortX = -9999.0;
    prevSortY = -9999.0;
    prevSortZ = -9999.0;
    RenderManager::getInstance()->set(world);
    if (globalRenderBlocks != nullptr)
    {
        delete globalRenderBlocks;
    }
    worldObj = world;
    globalRenderBlocks = new RenderBlocks(world);
    if (world != nullptr)
    {
        world->addWorldAccess(this);
        loadRenderers();
    }
}

void RenderGlobal::loadRenderers()
{
    if (worldObj == nullptr)
    {
        return;
    }
    Block::leaves->setGraphicsLevel(mc->gameSettings->fancyGraphics);
    if (Block::coral != nullptr)
    {
        // Coral follows the leaves graphics level.
        Block::coral->setGraphicsLevel(mc->gameSettings->fancyGraphics);
    }
    renderDistance = mc->gameSettings->renderDistance;
    WorldRenderer::clearVisibilityGraphCache();
    cullValid = false;
    cullRestricting = false;
    cullRevision = -1;
    if (!worldRenderers.empty())
    {
        for (int i = 0; i < static_cast<int>(worldRenderers.size()); i++)
        {
            worldRenderers[static_cast<std::size_t>(i)]->stopRendering();
        }
    }
    int j = 64 << (3 - renderDistance);
    if (j > 400)
    {
        j = 400;
    }
    renderChunksWide = j / 16 + 1;
    renderChunksTall = worldObj->worldHeight / 16;
    renderChunksDeep = j / 16 + 1;
    for (int i1 = 0; i1 < static_cast<int>(worldRenderersToUpdate.size()); i1++)
    {
        worldRenderersToUpdate[static_cast<std::size_t>(i1)]->needsUpdate = false;
    }
    worldRenderersToUpdate.clear();
    tileEntities.clear();
    // Java lets GC reclaim the old WorldRenderer[]; delete explicitly here
    // (stopRendering already released their display lists).
    for (WorldRenderer* worldrenderer : worldRenderers)
    {
        delete worldrenderer;
    }
    worldRenderers.resize(static_cast<std::size_t>(renderChunksWide) * static_cast<std::size_t>(renderChunksTall) * static_cast<std::size_t>(renderChunksDeep));
    sortedWorldRenderers.resize(static_cast<std::size_t>(renderChunksWide) * static_cast<std::size_t>(renderChunksTall) * static_cast<std::size_t>(renderChunksDeep));
    int k = 0;
    int l = 0;
    minBlockX = 0;
    minBlockY = 0;
    minBlockZ = 0;
    maxBlockX = renderChunksWide;
    maxBlockY = renderChunksTall;
    maxBlockZ = renderChunksDeep;
    for (int j1 = 0; j1 < renderChunksWide; j1++)
    {
        for (int k1 = 0; k1 < renderChunksTall; k1++)
        {
            for (int l1 = 0; l1 < renderChunksDeep; l1++)
            {
                const std::size_t index = static_cast<std::size_t>((l1 * renderChunksTall + k1) * renderChunksWide + j1);
                worldRenderers[index] = new WorldRenderer(worldObj, &tileEntities, j1 * 16, k1 * 16, l1 * 16, 16, glRenderListBase + k);
                if (occlusionEnabled)
                {
                    worldRenderers[index]->glOcclusionQuery = static_cast<int>(glOcclusionQueryBase.get(static_cast<std::size_t>(l)));
                }
                worldRenderers[index]->isWaitingOnOcclusionQuery = false;
                worldRenderers[index]->isVisible = true;
                worldRenderers[index]->isInFrustum = true;
                worldRenderers[index]->chunkIndex = static_cast<int>(index);
                const auto ringSlot = [this](int gridX, int gridY, int gridZ) -> int
                {
                    if (gridY < 0 || gridY >= renderChunksTall)
                    {
                        return -1;
                    }
                    if (gridX < 0)
                    {
                        gridX += renderChunksWide;
                    }
                    else if (gridX >= renderChunksWide)
                    {
                        gridX -= renderChunksWide;
                    }
                    if (gridZ < 0)
                    {
                        gridZ += renderChunksDeep;
                    }
                    else if (gridZ >= renderChunksDeep)
                    {
                        gridZ -= renderChunksDeep;
                    }
                    return (gridZ * renderChunksTall + gridY) * renderChunksWide + gridX;
                };
                worldRenderers[index]->neighbourIndex[0] = ringSlot(j1, k1 - 1, l1);
                worldRenderers[index]->neighbourIndex[1] = ringSlot(j1, k1 + 1, l1);
                worldRenderers[index]->neighbourIndex[2] = ringSlot(j1, k1, l1 - 1);
                worldRenderers[index]->neighbourIndex[3] = ringSlot(j1, k1, l1 + 1);
                worldRenderers[index]->neighbourIndex[4] = ringSlot(j1 - 1, k1, l1);
                worldRenderers[index]->neighbourIndex[5] = ringSlot(j1 + 1, k1, l1);
                // The query-array slot still advances once per renderer, in
                // creation order, exactly as before.
                ++l;
                worldRenderers[index]->markDirty();
                sortedWorldRenderers[index] = worldRenderers[index];
                worldRenderersToUpdate.push_back(worldRenderers[index]);
                k += 3;
            }
        }
    }
    if (worldObj != nullptr)
    {
        EntityLiving* entityliving = mc->renderViewEntity;
        if (entityliving != nullptr)
        {
            markRenderersForNewPosition(RevisionEngine::util::MathHelper::floor_double(entityliving->posX), RevisionEngine::util::MathHelper::floor_double(entityliving->posY), RevisionEngine::util::MathHelper::floor_double(entityliving->posZ));
            // Java Arrays.sort(sortedWorldRenderers, new EntitySorter(...)):
            // stable sort, ascending by sortByDistanceToEntity (< 0 first).
            EntitySorter entitysorter(entityliving);
            std::stable_sort(sortedWorldRenderers.begin(), sortedWorldRenderers.end(),
                [&entitysorter](WorldRenderer* a, WorldRenderer* b)
                {
                    return entitysorter.sortByDistanceToEntity(a, b) < 0;
                });
        }
    }
    renderEntitiesStartupCounter = 2;
}

void RenderGlobal::markRenderersForNewPosition(int i, int j, int k)
{
    i -= 8;
    j -= 8;
    k -= 8;
    minBlockX = 0x7fffffff;
    minBlockY = 0x7fffffff;
    minBlockZ = 0x7fffffff;
    maxBlockX = static_cast<int>(0x80000000u);
    maxBlockY = static_cast<int>(0x80000000u);
    maxBlockZ = static_cast<int>(0x80000000u);
    int l = renderChunksWide * 16;
    int i1 = l / 2;
    for (int j1 = 0; j1 < renderChunksWide; j1++)
    {
        int k1 = j1 * 16;
        int l1 = (k1 + i1) - i;
        if (l1 < 0)
        {
            l1 -= l - 1;
        }
        l1 /= l;
        k1 -= l1 * l;
        if (k1 < minBlockX)
        {
            minBlockX = k1;
        }
        if (k1 > maxBlockX)
        {
            maxBlockX = k1;
        }
        for (int i2 = 0; i2 < renderChunksDeep; i2++)
        {
            int j2 = i2 * 16;
            int k2 = (j2 + i1) - k;
            if (k2 < 0)
            {
                k2 -= l - 1;
            }
            k2 /= l;
            j2 -= k2 * l;
            if (j2 < minBlockZ)
            {
                minBlockZ = j2;
            }
            if (j2 > maxBlockZ)
            {
                maxBlockZ = j2;
            }
            for (int l2 = 0; l2 < renderChunksTall; l2++)
            {
                int i3 = l2 * 16;
                if (i3 < minBlockY)
                {
                    minBlockY = i3;
                }
                if (i3 > maxBlockY)
                {
                    maxBlockY = i3;
                }
                WorldRenderer* worldrenderer = worldRenderers[static_cast<std::size_t>((i2 * renderChunksTall + l2) * renderChunksWide + j1)];
                bool flag = worldrenderer->needsUpdate;
                worldrenderer->setPosition(k1, i3, j2);
                if (!flag && worldrenderer->needsUpdate)
                {
                    worldRenderersToUpdate.push_back(worldrenderer);
                }
            }
        }
    }

    ++cullingRevision;
}

int RenderGlobal::sortAndRender(EntityLiving* entityliving, int i, double d)
{
    RevisionEngine::util::Profiler::startSection("sortchunks");
    for (int j = 0; j < 10; j++)
    {
        worldRenderersCheckIndex = (worldRenderersCheckIndex + 1) % static_cast<int>(worldRenderers.size());
        WorldRenderer* worldrenderer = worldRenderers[static_cast<std::size_t>(worldRenderersCheckIndex)];
        if (worldrenderer->needsUpdate && std::find(worldRenderersToUpdate.begin(), worldRenderersToUpdate.end(), worldrenderer) == worldRenderersToUpdate.end())
        {
            worldRenderersToUpdate.push_back(worldrenderer);
        }
    }

    if (mc->gameSettings->renderDistance != renderDistance)
    {
        loadRenderers();
    }
    if (i == 0)
    {
        renderersLoaded = 0;
        dummyRenderInt = 0;
        renderersBeingClipped = 0;
        renderersBeingOccluded = 0;
        renderersBeingRendered = 0;
        renderersSkippingRenderPass = 0;
    }
    double d1 = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * d;
    double d2 = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * d;
    double d3 = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * d;
    double d4 = entityliving->posX - prevSortX;
    double d5 = entityliving->posY - prevSortY;
    double d6 = entityliving->posZ - prevSortZ;
    if (d4 * d4 + d5 * d5 + d6 * d6 > 16.0)
    {
        prevSortX = entityliving->posX;
        prevSortY = entityliving->posY;
        prevSortZ = entityliving->posZ;
        markRenderersForNewPosition(RevisionEngine::util::MathHelper::floor_double(entityliving->posX), RevisionEngine::util::MathHelper::floor_double(entityliving->posY), RevisionEngine::util::MathHelper::floor_double(entityliving->posZ));
        EntitySorter entitysorter(entityliving);
        std::stable_sort(sortedWorldRenderers.begin(), sortedWorldRenderers.end(),
            [&entitysorter](WorldRenderer* a, WorldRenderer* b)
            {
                return entitysorter.sortByDistanceToEntity(a, b) < 0;
            });
    }
    if (i == 0)
    {
        computeCullingVisibility(entityliving);
    }
    RenderHelper::disableStandardItemLighting();
    int k = 0;
    if (occlusionEnabled && mc->gameSettings->advancedOpengl && !mc->gameSettings->anaglyph && i == 0)
    {
        int l = 0;
        int i1 = 16;
        checkOcclusionQueryResult(l, i1);
        for (int j1 = l; j1 < i1; j1++)
        {
            sortedWorldRenderers[static_cast<std::size_t>(j1)]->isVisible = true;
        }

        RevisionEngine::util::Profiler::endStartSection("render");
        k += renderSortedRenderers(l, i1, i, d);
        do
        {
            RevisionEngine::util::Profiler::endStartSection("occ");
            int byte0 = i1;
            i1 *= 2;
            if (i1 > static_cast<int>(sortedWorldRenderers.size()))
            {
                i1 = static_cast<int>(sortedWorldRenderers.size());
            }
            glDisable(3553);
            glDisable(2896);
            glDisable(3008);
            glDisable(2912);
            glColorMask(false, false, false, false);
            glDepthMask(false);
            RevisionEngine::util::Profiler::startSection("check");
            checkOcclusionQueryResult(byte0, i1);
            RevisionEngine::util::Profiler::endSection();
            glPushMatrix();
            float f = 0.0f;
            float f1 = 0.0f;
            float f2 = 0.0f;
            for (int k1 = byte0; k1 < i1; k1++)
            {
                WorldRenderer* worldrenderer1 = sortedWorldRenderers[static_cast<std::size_t>(k1)];
                if (worldrenderer1->skipAllRenderPasses())
                {
                    worldrenderer1->isInFrustum = false;
                    continue;
                }
                if (!worldrenderer1->isInFrustum)
                {
                    worldrenderer1->isVisible = true;
                }
                if (!worldrenderer1->isInFrustum || !worldrenderer1->isVisibleByCulling ||
                    worldrenderer1->isWaitingOnOcclusionQuery)
                {
                    continue;
                }
                float f3 = RevisionEngine::util::MathHelper::sqrt_float(worldrenderer1->distanceToEntitySquared(entityliving));
                int l1 = static_cast<int>(1.0f + f3 / 128.0f);
                if (cloudOffsetX % l1 != k1 % l1)
                {
                    continue;
                }
                float f4 = static_cast<float>(static_cast<double>(worldrenderer1->posXMinus) - d1);
                float f5 = static_cast<float>(static_cast<double>(worldrenderer1->posYMinus) - d2);
                float f6 = static_cast<float>(static_cast<double>(worldrenderer1->posZMinus) - d3);
                float f7 = f4 - f;
                float f8 = f5 - f1;
                float f9 = f6 - f2;
                if (f7 != 0.0f || f8 != 0.0f || f9 != 0.0f)
                {
                    glTranslatef(f7, f8, f9);
                    f += f7;
                    f1 += f8;
                    f2 += f9;
                }
                RevisionEngine::util::Profiler::startSection("bb");
                RevisionEngine::platform::glBeginQueryARB(35092, static_cast<GLBuint>(worldrenderer1->glOcclusionQuery));
                worldrenderer1->callOcclusionQueryList();
                RevisionEngine::platform::glEndQueryARB(35092);
                RevisionEngine::util::Profiler::endSection();
                worldrenderer1->isWaitingOnOcclusionQuery = true;
            }

            glPopMatrix();
            if (mc->gameSettings->anaglyph)
            {
                if (EntityRenderer::anaglyphField == 0)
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
            glDepthMask(true);
            glEnable(3553);
            glEnable(3008);
            glEnable(2912);
            RevisionEngine::util::Profiler::endStartSection("render");
            k += renderSortedRenderers(byte0, i1, i, d);
        } while (i1 < static_cast<int>(sortedWorldRenderers.size()));
    }
    else
    {
        RevisionEngine::util::Profiler::endStartSection("render");
        k += renderSortedRenderers(0, static_cast<int>(sortedWorldRenderers.size()), i, d);
    }
    RevisionEngine::util::Profiler::endSection();
    return k;
}

void RenderGlobal::computeCullingVisibility(EntityLiving* viewer)
{
    if (worldRenderers.empty() || viewer == nullptr || worldObj == nullptr)
    {
        return;
    }

    static constexpr int oppositeFace[6] = {1, 0, 3, 2, 5, 4};
    static constexpr int MaxWalkSteps = 96;

    const int cameraX = RevisionEngine::util::MathHelper::floor_double(viewer->posX);
    const int cameraY = RevisionEngine::util::MathHelper::floor_double(viewer->posY + viewer->getEyeHeight());
    const int cameraZ = RevisionEngine::util::MathHelper::floor_double(viewer->posZ);

    const int sectionX = cameraX >> 4;
    const int sectionY = cameraY >> 4;
    const int sectionZ = cameraZ >> 4;
    if (cullValid && sectionX == cullSectionX && sectionY == cullSectionY &&
        sectionZ == cullSectionZ && cullRevision == cullingRevision)
    {
        return;
    }

    WorldRenderer* seed = nullptr;
    for (WorldRenderer* renderer : worldRenderers)
    {
        if (cameraX >= renderer->posX && cameraX < renderer->posX + renderer->sizeWidth &&
            cameraY >= renderer->posY && cameraY < renderer->posY + renderer->sizeHeight &&
            cameraZ >= renderer->posZ && cameraZ < renderer->posZ + renderer->sizeDepth)
        {
            seed = renderer;
            break;
        }
    }
    // Without a built camera section there is no graph to trust: render
    // everything rather than risk holes while the world is still loading.
    if (seed == nullptr)
    {
        clearCullingRestriction();
        return;
    }
    if (!seed->visibilityReady)
    {
        seed->computeVisibilityGraph();
        if (!seed->visibilityReady)
        {
            clearCullingRestriction();
            return;
        }
    }
    const int cameraBlock = worldObj->getBlockId(cameraX, cameraY, cameraZ);
    if (cameraBlock > 0 && Block::opaqueCubeLookup[static_cast<std::size_t>(cameraBlock)])
    {
        clearCullingRestriction();
        return;
    }

    for (WorldRenderer* renderer : worldRenderers)
    {
        renderer->isVisibleByCulling = false;
    }
    seed->isVisibleByCulling = true;

    const int count = static_cast<int>(worldRenderers.size());
    if (static_cast<int>(cullSeen.size()) != count)
    {
        cullSeen.assign(static_cast<std::size_t>(count), 0);
    }
    std::fill(cullSeen.begin(), cullSeen.end(), static_cast<unsigned char>(0));
    cullQueue.clear();
    cullQueue.reserve(static_cast<std::size_t>(count));
    int lazyGraphBuilds = 0;

    // Bit 6 marks the camera's own section, which has no entry face.
    const int seedIndex = seed->chunkIndex;
    cullSeen[static_cast<std::size_t>(seedIndex)] = 1u << 6;
    // Seed from the air pocket the camera is standing in, not from every face
    // of its section that happens to touch air somewhere.
    const unsigned char seedFaces = seed->openFacesAt(cameraX - seed->posX, cameraY - seed->posY, cameraZ - seed->posZ);
    for (int face = 0; face < 6; face++)
    {
        if ((seedFaces & (1u << face)) == 0)
        {
            continue;
        }
        const int neighbourIndex = seed->neighbourIndex[face];
        if (neighbourIndex < 0 || neighbourIndex >= count)
        {
            continue;
        }
        WorldRenderer* neighbour = worldRenderers[static_cast<std::size_t>(neighbourIndex)];
        const int nextEntry = oppositeFace[face];
        const unsigned char seenBit = static_cast<unsigned char>(1u << nextEntry);
        if ((cullSeen[static_cast<std::size_t>(neighbourIndex)] & seenBit) != 0)
        {
            continue;
        }
        cullSeen[static_cast<std::size_t>(neighbourIndex)] |= seenBit;
        neighbour->isVisibleByCulling = true;
        cullQueue.push_back(CullStep{neighbour, neighbour->visibilityReady ? nextEntry : 6, MaxWalkSteps - 1});
    }

    for (std::size_t head = 0; head < cullQueue.size(); head++)
    {
        const CullStep step = cullQueue[head];
        if (step.steps <= 0)
        {
            continue;
        }
        WorldRenderer* renderer = step.renderer;
        for (int face = 0; face < 6; face++)
        {
            if (step.entryFace == 6)
            {
                // The camera's own section, or a section whose graph has not
                // been built yet. Neither has a usable entry face, so every
                // face is a candidate; an unbuilt section must not cut the
                // search and blank out everything behind it.
                if (renderer->visibilityReady && !renderer->faceIsOpen(face))
                {
                    continue;
                }
            }
            else
            {
                if (face == oppositeFace[step.entryFace] ||
                    !renderer->canSeeThrough(step.entryFace, face))
                {
                    continue;
                }
            }

            const int neighbourIndex = renderer->neighbourIndex[face];
            if (neighbourIndex < 0 || neighbourIndex >= count)
            {
                continue;
            }
            WorldRenderer* neighbour = worldRenderers[static_cast<std::size_t>(neighbourIndex)];
            const int nextEntry = oppositeFace[face];

            if (!neighbour->visibilityReady && lazyGraphBuilds < 8)
            {
                neighbour->computeVisibilityGraph();
                ++lazyGraphBuilds;
            }

            const unsigned char seenBit = static_cast<unsigned char>(1u << nextEntry);
            if ((cullSeen[static_cast<std::size_t>(neighbourIndex)] & seenBit) != 0)
            {
                continue;
            }

            cullSeen[static_cast<std::size_t>(neighbourIndex)] |= seenBit;
            neighbour->isVisibleByCulling = true;
            cullQueue.push_back(CullStep{neighbour, neighbour->visibilityReady ? nextEntry : 6, step.steps - 1});
        }
    }

    cullValid = true;
    cullRestricting = true;
    cullSectionX = sectionX;
    cullSectionY = sectionY;
    cullSectionZ = sectionZ;
    cullRevision = cullingRevision;
}

void RenderGlobal::clearCullingRestriction()
{
    // Nothing below the surface is being hidden any more.
    if (!cullRestricting)
    {
        cullValid = false;
        return;
    }
    for (WorldRenderer* renderer : worldRenderers)
    {
        renderer->isVisibleByCulling = true;
    }
    cullRestricting = false;
    cullValid = false;
}

void RenderGlobal::checkOcclusionQueryResult(int i, int j)
{
    for (int k = i; k < j; k++)
    {
        WorldRenderer* worldrenderer = sortedWorldRenderers[static_cast<std::size_t>(k)];
        if (!worldrenderer->isWaitingOnOcclusionQuery)
        {
            continue;
        }
        occlusionResult.clear();
        RevisionEngine::platform::glGetQueryObjectuARB(static_cast<GLBuint>(worldrenderer->glOcclusionQuery), 34919, occlusionResult);
        if (occlusionResult.get(0) != 0)
        {
            worldrenderer->isWaitingOnOcclusionQuery = false;
            occlusionResult.clear();
            RevisionEngine::platform::glGetQueryObjectuARB(static_cast<GLBuint>(worldrenderer->glOcclusionQuery), 34918, occlusionResult);
            worldrenderer->isVisible = occlusionResult.get(0) != 0;
        }
    }
}

int RenderGlobal::renderSortedRenderers(int i, int j, int k, double d)
{
    glRenderLists.clear();
    int l = 0;
    const bool cullOccluded = occlusionEnabled && mc->gameSettings->advancedOpengl && !mc->gameSettings->anaglyph;
    for (int i1 = i; i1 < j; i1++)
    {
        WorldRenderer* worldrenderer = sortedWorldRenderers[static_cast<std::size_t>(i1)];
        if (k == 0)
        {
            renderersLoaded++;
            if (worldrenderer->skipRenderPass[static_cast<std::size_t>(k)])
            {
                renderersSkippingRenderPass++;
            }
            else if (!worldrenderer->isInFrustum)
            {
                renderersBeingClipped++;
            }
            else if (!worldrenderer->isVisibleByCulling || (cullOccluded && !worldrenderer->isVisible))
            {
                renderersBeingOccluded++;
            }
            else
            {
                renderersBeingRendered++;
            }
        }
        if (worldrenderer->skipRenderPass[static_cast<std::size_t>(k)] || !worldrenderer->isInFrustum ||
            !worldrenderer->isVisibleByCulling || (cullOccluded && !worldrenderer->isVisible))
        {
            continue;
        }
        int j1 = worldrenderer->getGLCallListForPass(k);
        if (j1 >= 0)
        {
            glRenderLists.push_back(worldrenderer);
            l++;
        }
    }

    EntityLiving* entityliving = mc->renderViewEntity;
    double d1 = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * d;
    double d2 = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * d;
    double d3 = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * d;
    int k1 = 0;
    for (int l1 = 0; l1 < static_cast<int>(allRenderLists.size()); l1++)
    {
        allRenderLists[static_cast<std::size_t>(l1)].func_859_b();
    }

    for (int i2 = 0; i2 < static_cast<int>(glRenderLists.size()); i2++)
    {
        WorldRenderer* worldrenderer = glRenderLists[static_cast<std::size_t>(i2)];
        int j2 = -1;
        for (int k2 = 0; k2 < k1; k2++)
        {
            if (allRenderLists[static_cast<std::size_t>(k2)].func_862_a(worldrenderer->posXMinus, worldrenderer->posYMinus, worldrenderer->posZMinus))
            {
                j2 = k2;
            }
        }

        if (j2 < 0)
        {
            j2 = k1++;
            allRenderLists[static_cast<std::size_t>(j2)].func_861_a(worldrenderer->posXMinus, worldrenderer->posYMinus, worldrenderer->posZMinus, d1, d2, d3);
        }
        allRenderLists[static_cast<std::size_t>(j2)].func_858_a(worldrenderer->getGLCallListForPass(k));
    }

    renderAllRenderLists(k, d);
    return l;
}

void RenderGlobal::renderAllRenderLists(int i, double d)
{
    // Display lists with packed brightness coordinates need the lightmap.
    // Several legacy block paths (water, plants, doors, ladders and others)
    // leave the brightness ramp to this lookup instead of baking it into their
    // vertex colours; disabling it renders those blocks full-bright.
    (void)i;
    mc->entityRenderer->enableLightmap(d);
    for (int j = 0; j < static_cast<int>(allRenderLists.size()); j++)
    {
        allRenderLists[static_cast<std::size_t>(j)].func_860_a();
    }
    mc->entityRenderer->disableLightmap(d);
}

void RenderGlobal::updateClouds()
{
    cloudOffsetX++;
}

void RenderGlobal::renderSky(float f)
{
    if (mc->theWorld->worldProvider->worldType == 1 &&
        mc->theWorld->worldProvider->hasNoSky)
    {
        glDisable(2912);
        glDisable(3008);
        glEnable(3042);
        glBlendFunc(770, 771);
        RenderHelper::disableStandardItemLighting();
        glDepthMask(false);
        renderEngine->bindTexture(renderEngine->getTexture("/misc/tunnel.png"));
        Tessellator& tessellator = Tessellator::instance;
        for (int i = 0; i < 6; i++)
        {
            glPushMatrix();
            if (i == 1)
            {
                glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            }
            if (i == 2)
            {
                glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            }
            if (i == 3)
            {
                glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
            }
            if (i == 4)
            {
                glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
            }
            if (i == 5)
            {
                glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
            }
            tessellator.startDrawingQuads();
            tessellator.setColorOpaque_I(0x282828); // Console uses 0x282828 for the tunnel cube.
            tessellator.addVertexWithUV(-100.0, -100.0, -100.0, 0.0, 0.0);
            tessellator.addVertexWithUV(-100.0, -100.0, 100.0, 0.0, 16.0);
            tessellator.addVertexWithUV(100.0, -100.0, 100.0, 16.0, 16.0);
            tessellator.addVertexWithUV(100.0, -100.0, -100.0, 16.0, 0.0);
            tessellator.draw();
            glPopMatrix();
        }

        glDepthMask(true);
        glEnable(3553);
        glEnable(3008);
        return;
    }
    if (mc->theWorld->worldProvider->isAlternateDimension &&
        mc->theWorld->worldProvider->hasNoSky)
    {
        return;
    }
    const bool betaSky = util::EnvironmentMode::isBeta();
    const bool pocketSky = util::EnvironmentMode::isPocket();
    // The Sky Islands is the one dimension with beta terrain but no sky roof.
    // It must skip the lower sky sheet under either rendering pipeline; otherwise
    // the Java pipeline draws its black void curtain below the islands.
    const bool betaSkyIslands = worldObj->worldProvider->worldType == 1 && !worldObj->worldProvider->hasNoSky;
    // Pocket follows beta's celestial orbit orientation but keeps the Java star field and moon phases.
    const bool legacyOrbit = betaSky || pocketSky;
    glDisable(3553);
    RevisionEngine::util::Vec3D* vec3d = worldObj->getSkyColor(mc->renderViewEntity, f);
    float f1 = static_cast<float>(vec3d->xCoord);
    float f2 = static_cast<float>(vec3d->yCoord);
    float f3 = static_cast<float>(vec3d->zCoord);
    if (mc->gameSettings->anaglyph)
    {
        float f4 = (f1 * 30.0f + f2 * 59.0f + f3 * 11.0f) / 100.0f;
        float f5 = (f1 * 30.0f + f2 * 70.0f) / 100.0f;
        float f6 = (f1 * 30.0f + f3 * 70.0f) / 100.0f;
        f1 = f4;
        f2 = f5;
        f3 = f6;
    }
    glColor3f(f1, f2, f3);
    Tessellator& tessellator1 = Tessellator::instance;
    glDepthMask(false);
    glEnable(2912);
    // Pocket clamped the blue term before drawing its sky sheet.
    glColor4f(f1, f2, std::min(1.0f, f3), 1.0f);
    if (pocketSky)
    {
        // Disables face culling around its sheet; without this the upper plane
        // is culled and reads as a dark sky when the Animated Character is rendered.
        glDisable(2884);
    }
    glCallList(pocketSky ? glSkyPocketList : glSkyList);
    if (pocketSky)
    {
        glEnable(2884);
    }
    glDisable(2912);
    glDisable(3008);
    glEnable(3042);
    glBlendFunc(770, 771);
    RenderHelper::disableStandardItemLighting();
    const bool consoleSunrise = !betaSky && mc->gameSettings->uiTheme == 1;
    float* af = worldObj->worldProvider->calcSunriseSunsetColors(worldObj->getCelestialAngle(f), f, consoleSunrise);
    // Pocket's sunrise contribution is fog-only; the pane itself is absent.
    if (af != nullptr && !pocketSky)
    {
        glDisable(3553);
        glShadeModel(7425);
        glPushMatrix();
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        if (betaSky)
        {
            // Beta oriented the pane purely from the celestial angle; the two
            // extra quarter turns came with the later sky rewrite.
            glRotatef(worldObj->getCelestialAngle(f) <= 0.5f ? 0.0f : 180.0f, 0.0f, 0.0f, 1.0f);
        }
        else
        {
            glRotatef(RevisionEngine::util::MathHelper::sin(worldObj->getCelestialAngleRadians(f)) >= 0.0f ? 0.0f : 180.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        }
        float f7 = af[0];
        float f9 = af[1];
        float f12 = af[2];
        // The fan has two colour components: the bright centre and the faded
        // outer ring. The console lightmap variance has to reach both, or the
        // rim stays Java-orange around the brown centre.
        float ringRed = af[0];
        float ringGreen = af[1];
        float ringBlue = af[2];
        if (mc->gameSettings->anaglyph)
        {
            float f15 = (f7 * 30.0f + f9 * 59.0f + f12 * 11.0f) / 100.0f;
            float f18 = (f7 * 30.0f + f9 * 70.0f) / 100.0f;
            float f21 = (f7 * 30.0f + f12 * 70.0f) / 100.0f;
            f7 = f15;
            f9 = f18;
            f12 = f21;
        }
        if (consoleSunrise)
        {
            // Console bug: the console Tesselator leaves the second
            // texture stage's UVs unset for this untextured fan
            // so the pane samples the terrain lightmap at the player's position.
            // At dawn/dusk that sky-light sample is ~0.6, which multiplies
            // the orange palette into the blackish brown color.
            const float skyBrightness = worldObj->func_35464_b(1.0f);
            const float skyLight = worldObj->worldProvider->lightBrightnessTable[15] * (skyBrightness * 0.95f + 0.05f);
            float redGreenShade = skyLight * (skyBrightness * 0.65f + 0.35f);
            redGreenShade = redGreenShade * 0.96f + 0.03f;
            float blueShade = skyLight * 0.96f + 0.03f;
            f7 *= redGreenShade;
            f9 *= redGreenShade;
            f12 *= blueShade;
            ringRed *= redGreenShade;
            ringGreen *= redGreenShade;
            ringBlue *= blueShade;
        }
        tessellator1.startDrawing(6);
        tessellator1.setColorRGBA_F(f7, f9, f12, af[3]);
        tessellator1.addVertex(0.0, 100.0, 0.0);
        int j = 16;
        tessellator1.setColorRGBA_F(ringRed, ringGreen, ringBlue, 0.0f);
        for (int k = 0; k <= j; k++)
        {
            float f22 = (static_cast<float>(k) * 3.141593f * 2.0f) / static_cast<float>(j);
            float f23 = RevisionEngine::util::MathHelper::sin(f22);
            float f24 = RevisionEngine::util::MathHelper::cos(f22);
            tessellator1.addVertex(f23 * 120.0f, f24 * 120.0f, -f24 * 40.0f * af[3]);
        }

        tessellator1.draw();
        glPopMatrix();
        glShadeModel(7424);
    }
    glEnable(3553);
    glBlendFunc(770, 1);
    glPushMatrix();
    // Pocket Edition had no weather, so its celestial bodies and star field
    // never received the rain fade Java applies here.
    float da = pocketSky ? 1.0f : 1.0f - worldObj->getRainStrength(f);
    float f8 = 0.0f;
    float f10 = 0.0f;
    float f13 = 0.0f;
    glColor4f(1.0f, 1.0f, 1.0f, da);
    glTranslatef(f8, f10, f13);
    if (!legacyOrbit)
    {
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    }
    glRotatef(worldObj->getCelestialAngle(f) * 360.0f, 1.0f, 0.0f, 0.0f);
    float f16 = 30.0f;
    // Pocket Edition placed the sun and moon on a 120-unit celestial plane rather
    // than Java's 100, so the same 30/20 quads subtend a smaller angle.
    const float celestialY = pocketSky ? 120.0f : 100.0f;
    renderEngine->bindTexture(renderEngine->getTexture("/terrain/sun.png"));
    tessellator1.startDrawingQuads();
    tessellator1.addVertexWithUV(-f16, celestialY, -f16, 0.0, 0.0);
    tessellator1.addVertexWithUV(f16, celestialY, -f16, 1.0, 0.0);
    tessellator1.addVertexWithUV(f16, celestialY, f16, 1.0, 1.0);
    tessellator1.addVertexWithUV(-f16, celestialY, f16, 0.0, 1.0);
    tessellator1.draw();
    f16 = 20.0f;
    renderEngine->bindTexture(renderEngine->getTexture("/terrain/moon_phases.png"));
    int f19a = worldObj->func_40475_d(f);
    int l = f19a % 4;
    int i1 = (f19a / 4) % 2;
    if (betaSky)
    {
        // Beta drew one unchanging moon.png. The full-moon cell of the phase
        // atlas is the same graphic, so no extra texture asset is required.
        // Pocket keeps the phase atlas while using beta's orbit.
        l = 0;
        i1 = 0;
    }
    float f25 = static_cast<float>(l + 0) / 4.0f;
    float f26 = static_cast<float>(i1 + 0) / 2.0f;
    float f27 = static_cast<float>(l + 1) / 4.0f;
    float f28 = static_cast<float>(i1 + 1) / 2.0f;
    tessellator1.startDrawingQuads();
    tessellator1.addVertexWithUV(-f16, -celestialY, f16, f27, f28);
    tessellator1.addVertexWithUV(f16, -celestialY, f16, f25, f28);
    tessellator1.addVertexWithUV(f16, -celestialY, -f16, f25, f26);
    tessellator1.addVertexWithUV(-f16, -celestialY, -f16, f27, f26);
    tessellator1.draw();
    glDisable(3553);
    float f19 = worldObj->getStarBrightness(f) * da;
    if (f19 > 0.0f)
    {
        glColor4f(f19, f19, f19, f19);
        glCallList(betaSky ? betaStarGLCallList : starGLCallList);
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(3042);
    glEnable(3008);
    glEnable(2912);
    glPopMatrix();
    glDisable(3553);
    if (betaSkyIslands)
    {
        // Beta's sky islands open directly onto the void. Do not draw a lower
        // sky sheet or the Java pipeline's black curtain beneath them.
        glEnable(3553);
        glDepthMask(true);
        return;
    }
    if (pocketSky)
    {
        // Pocket sky pass drew only the upper plane; there was no lower
        // "void" sheet beneath the world.
        glEnable(3553);
        glDepthMask(true);
        return;
    }
    if (betaSky)
    {
        // Beta has no void fog: the lower sky plane is simply drawn at y=-16
        // in the dark sky colour, with no black curtain under the world.
        if (worldObj->worldProvider->func_28112_c())
        {
            glColor3f(f1 * 0.2f + 0.04f, f2 * 0.2f + 0.04f, f3 * 0.6f + 0.1f);
        }
        else
        {
            glColor3f(f1, f2, f3);
        }
        glCallList(glSkyList2);
        glEnable(3553);
        glDepthMask(true);
        return;
    }
    glColor3f(0.0f, 0.0f, 0.0f);
    double d = mc->thePlayer->getPosition(f)->yCoord - worldObj->func_46068_G();
    if (d < 0.0)
    {
        glPushMatrix();
        glTranslatef(0.0f, 12.0f, 0.0f);
        glCallList(glSkyList2);
        glPopMatrix();
        float f11 = 1.0f;
        float f14 = -static_cast<float>(d + 65.0);
        float f17 = -f11;
        float f20 = f14;
        tessellator1.startDrawingQuads();
        tessellator1.setColorRGBA_I(0, 255);
        tessellator1.addVertex(-f11, f20, f11);
        tessellator1.addVertex(f11, f20, f11);
        tessellator1.addVertex(f11, f17, f11);
        tessellator1.addVertex(-f11, f17, f11);
        tessellator1.addVertex(-f11, f17, -f11);
        tessellator1.addVertex(f11, f17, -f11);
        tessellator1.addVertex(f11, f20, -f11);
        tessellator1.addVertex(-f11, f20, -f11);
        tessellator1.addVertex(f11, f17, -f11);
        tessellator1.addVertex(f11, f17, f11);
        tessellator1.addVertex(f11, f20, f11);
        tessellator1.addVertex(f11, f20, -f11);
        tessellator1.addVertex(-f11, f20, -f11);
        tessellator1.addVertex(-f11, f20, f11);
        tessellator1.addVertex(-f11, f17, f11);
        tessellator1.addVertex(-f11, f17, -f11);
        tessellator1.addVertex(-f11, f17, -f11);
        tessellator1.addVertex(-f11, f17, f11);
        tessellator1.addVertex(f11, f17, f11);
        tessellator1.addVertex(f11, f17, -f11);
        tessellator1.draw();
    }
    if (worldObj->worldProvider->func_28112_c())
    {
        glColor3f(f1 * 0.2f + 0.04f, f2 * 0.2f + 0.04f, f3 * 0.6f + 0.1f);
    }
    else
    {
        glColor3f(f1, f2, f3);
    }
    glPushMatrix();
    glTranslatef(0.0f, -static_cast<float>(d - 16.0), 0.0f);
    glCallList(glSkyList2);
    glPopMatrix();
    glEnable(3553);
    glDepthMask(true);
}

void RenderGlobal::renderClouds(float f)
{
    if (mc->theWorld->worldProvider->isAlternateDimension &&
        mc->theWorld->worldProvider->hasNoSky)
    {
        return;
    }
    // Pocket Edition only ever drew the flat 32-block cloud sheet,
    // so it ignores the fancy-cloud path entirely.
    if (!util::EnvironmentMode::isPocket() && mc->gameSettings->fancyGraphics)
    {
        renderCloudsFancy(f);
        return;
    }
    glDisable(2884);
    float f1 = static_cast<float>(mc->renderViewEntity->lastTickPosY + (mc->renderViewEntity->posY - mc->renderViewEntity->lastTickPosY) * static_cast<double>(f));
    int byte0 = 32;
    int i = 256 / byte0;
    Tessellator& tessellator = Tessellator::instance;
    renderEngine->bindTexture(renderEngine->getTexture("/environment/clouds.png"));
    glEnable(3042);
    glBlendFunc(770, 771);
    RevisionEngine::util::Vec3D* vec3d = worldObj->drawClouds(f);
    float f2 = static_cast<float>(vec3d->xCoord);
    float f3 = static_cast<float>(vec3d->yCoord);
    float f4 = static_cast<float>(vec3d->zCoord);
    if (mc->gameSettings->anaglyph)
    {
        float f5 = (f2 * 30.0f + f3 * 59.0f + f4 * 11.0f) / 100.0f;
        float f7 = (f2 * 30.0f + f3 * 70.0f) / 100.0f;
        float f8 = (f2 * 30.0f + f4 * 70.0f) / 100.0f;
        f2 = f5;
        f3 = f7;
        f4 = f8;
    }
    float f6 = 0.0004882813f;
    double d = static_cast<float>(cloudOffsetX) + f;
    double d1 = mc->renderViewEntity->prevPosX + (mc->renderViewEntity->posX - mc->renderViewEntity->prevPosX) * static_cast<double>(f) + d * 0.029999999329447746;
    double d2 = mc->renderViewEntity->prevPosZ + (mc->renderViewEntity->posZ - mc->renderViewEntity->prevPosZ) * static_cast<double>(f);
    int j = RevisionEngine::util::MathHelper::floor_double(d1 / 2048.0);
    int k = RevisionEngine::util::MathHelper::floor_double(d2 / 2048.0);
    d1 -= j * 2048;
    d2 -= k * 2048;
    float f9 = (worldObj->worldProvider->getCloudHeight() - f1) + 0.33f;
    float f10 = static_cast<float>(d1 * static_cast<double>(f6));
    float f11 = static_cast<float>(d2 * static_cast<double>(f6));
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_F(f2, f3, f4, 0.8f);
    for (int l = -byte0 * i; l < byte0 * i; l += byte0)
    {
        for (int i1 = -byte0 * i; i1 < byte0 * i; i1 += byte0)
        {
            tessellator.addVertexWithUV(l + 0, f9, i1 + byte0, static_cast<float>(l + 0) * f6 + f10, static_cast<float>(i1 + byte0) * f6 + f11);
            tessellator.addVertexWithUV(l + byte0, f9, i1 + byte0, static_cast<float>(l + byte0) * f6 + f10, static_cast<float>(i1 + byte0) * f6 + f11);
            tessellator.addVertexWithUV(l + byte0, f9, i1 + 0, static_cast<float>(l + byte0) * f6 + f10, static_cast<float>(i1 + 0) * f6 + f11);
            tessellator.addVertexWithUV(l + 0, f9, i1 + 0, static_cast<float>(l + 0) * f6 + f10, static_cast<float>(i1 + 0) * f6 + f11);
        }
    }

    tessellator.draw();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(3042);
    glEnable(2884);
}

bool RenderGlobal::func_27307_a(double d, double d1, double d2, float f)
{
    (void)d;
    (void)d1;
    (void)d2;
    (void)f;
    return false;
}

void RenderGlobal::renderCloudsFancy(float f)
{
    glDisable(2884);
    float f1 = static_cast<float>(mc->renderViewEntity->lastTickPosY + (mc->renderViewEntity->posY - mc->renderViewEntity->lastTickPosY) * static_cast<double>(f));
    Tessellator& tessellator = Tessellator::instance;
    float f2 = 12.0f;
    float f3 = 4.0f;
    double d = static_cast<float>(cloudOffsetX) + f;
    double d1 = (mc->renderViewEntity->prevPosX + (mc->renderViewEntity->posX - mc->renderViewEntity->prevPosX) * static_cast<double>(f) + d * 0.029999999329447746) / static_cast<double>(f2);
    double d2 = (mc->renderViewEntity->prevPosZ + (mc->renderViewEntity->posZ - mc->renderViewEntity->prevPosZ) * static_cast<double>(f)) / static_cast<double>(f2) + 0.33000001311302185;
    float f4 = (worldObj->worldProvider->getCloudHeight() - f1) + 0.33f;
    int i = RevisionEngine::util::MathHelper::floor_double(d1 / 2048.0);
    int j = RevisionEngine::util::MathHelper::floor_double(d2 / 2048.0);
    d1 -= i * 2048;
    d2 -= j * 2048;
    renderEngine->bindTexture(renderEngine->getTexture("/environment/clouds.png"));
    glEnable(3042);
    glBlendFunc(770, 771);
    RevisionEngine::util::Vec3D* vec3d = worldObj->drawClouds(f);
    float f5 = static_cast<float>(vec3d->xCoord);
    float f6 = static_cast<float>(vec3d->yCoord);
    float f7 = static_cast<float>(vec3d->zCoord);
    if (mc->gameSettings->anaglyph)
    {
        float f8 = (f5 * 30.0f + f6 * 59.0f + f7 * 11.0f) / 100.0f;
        float f10 = (f5 * 30.0f + f6 * 70.0f) / 100.0f;
        float f12 = (f5 * 30.0f + f7 * 70.0f) / 100.0f;
        f5 = f8;
        f6 = f10;
        f7 = f12;
    }
    float f9 = static_cast<float>(d1 * 0.0);
    float f11 = static_cast<float>(d2 * 0.0);
    float f13 = 0.00390625f;
    f9 = static_cast<float>(RevisionEngine::util::MathHelper::floor_double(d1)) * f13;
    f11 = static_cast<float>(RevisionEngine::util::MathHelper::floor_double(d2)) * f13;
    float f14 = static_cast<float>(d1 - static_cast<double>(RevisionEngine::util::MathHelper::floor_double(d1)));
    float f15 = static_cast<float>(d2 - static_cast<double>(RevisionEngine::util::MathHelper::floor_double(d2)));
    int k = 8;
    int byte0 = 4;
    float f16 = 0.0009765625f;
    glScalef(f2, 1.0f, f2);
    for (int l = 0; l < 2; l++)
    {
        if (l == 0)
        {
            glColorMask(false, false, false, false);
        }
        else if (mc->gameSettings->anaglyph)
        {
            if (EntityRenderer::anaglyphField == 0)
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
        for (int i1 = -byte0 + 1; i1 <= byte0; i1++)
        {
            for (int j1 = -byte0 + 1; j1 <= byte0; j1++)
            {
                tessellator.startDrawingQuads();
                float f17 = static_cast<float>(i1) * static_cast<float>(k);
                float f18 = static_cast<float>(j1) * static_cast<float>(k);
                float f19 = f17 - f14;
                float f20 = f18 - f15;
                if (f4 > -f3 - 1.0f)
                {
                    tessellator.setColorRGBA_F(f5 * 0.7f, f6 * 0.7f, f7 * 0.7f, 0.8f);
                    tessellator.setNormal(0.0f, -1.0f, 0.0f);
                    tessellator.addVertexWithUV(f19 + 0.0f, f4 + 0.0f, f20 + static_cast<float>(k), (f17 + 0.0f) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                    tessellator.addVertexWithUV(f19 + static_cast<float>(k), f4 + 0.0f, f20 + static_cast<float>(k), (f17 + static_cast<float>(k)) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                    tessellator.addVertexWithUV(f19 + static_cast<float>(k), f4 + 0.0f, f20 + 0.0f, (f17 + static_cast<float>(k)) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                    tessellator.addVertexWithUV(f19 + 0.0f, f4 + 0.0f, f20 + 0.0f, (f17 + 0.0f) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                }
                if (f4 <= f3 + 1.0f)
                {
                    tessellator.setColorRGBA_F(f5, f6, f7, 0.8f);
                    tessellator.setNormal(0.0f, 1.0f, 0.0f);
                    tessellator.addVertexWithUV(f19 + 0.0f, (f4 + f3) - f16, f20 + static_cast<float>(k), (f17 + 0.0f) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                    tessellator.addVertexWithUV(f19 + static_cast<float>(k), (f4 + f3) - f16, f20 + static_cast<float>(k), (f17 + static_cast<float>(k)) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                    tessellator.addVertexWithUV(f19 + static_cast<float>(k), (f4 + f3) - f16, f20 + 0.0f, (f17 + static_cast<float>(k)) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                    tessellator.addVertexWithUV(f19 + 0.0f, (f4 + f3) - f16, f20 + 0.0f, (f17 + 0.0f) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                }
                tessellator.setColorRGBA_F(f5 * 0.9f, f6 * 0.9f, f7 * 0.9f, 0.8f);
                if (i1 > -1)
                {
                    tessellator.setNormal(-1.0f, 0.0f, 0.0f);
                    for (int k1 = 0; k1 < k; k1++)
                    {
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k1) + 0.0f, f4 + 0.0f, f20 + static_cast<float>(k), (f17 + static_cast<float>(k1) + 0.5f) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k1) + 0.0f, f4 + f3, f20 + static_cast<float>(k), (f17 + static_cast<float>(k1) + 0.5f) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k1) + 0.0f, f4 + f3, f20 + 0.0f, (f17 + static_cast<float>(k1) + 0.5f) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k1) + 0.0f, f4 + 0.0f, f20 + 0.0f, (f17 + static_cast<float>(k1) + 0.5f) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                    }
                }
                if (i1 <= 1)
                {
                    tessellator.setNormal(1.0f, 0.0f, 0.0f);
                    for (int l1 = 0; l1 < k; l1++)
                    {
                        tessellator.addVertexWithUV((f19 + static_cast<float>(l1) + 1.0f) - f16, f4 + 0.0f, f20 + static_cast<float>(k), (f17 + static_cast<float>(l1) + 0.5f) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                        tessellator.addVertexWithUV((f19 + static_cast<float>(l1) + 1.0f) - f16, f4 + f3, f20 + static_cast<float>(k), (f17 + static_cast<float>(l1) + 0.5f) * f13 + f9, (f18 + static_cast<float>(k)) * f13 + f11);
                        tessellator.addVertexWithUV((f19 + static_cast<float>(l1) + 1.0f) - f16, f4 + f3, f20 + 0.0f, (f17 + static_cast<float>(l1) + 0.5f) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                        tessellator.addVertexWithUV((f19 + static_cast<float>(l1) + 1.0f) - f16, f4 + 0.0f, f20 + 0.0f, (f17 + static_cast<float>(l1) + 0.5f) * f13 + f9, (f18 + 0.0f) * f13 + f11);
                    }
                }
                tessellator.setColorRGBA_F(f5 * 0.8f, f6 * 0.8f, f7 * 0.8f, 0.8f);
                if (j1 > -1)
                {
                    tessellator.setNormal(0.0f, 0.0f, -1.0f);
                    for (int i2 = 0; i2 < k; i2++)
                    {
                        tessellator.addVertexWithUV(f19 + 0.0f, f4 + f3, f20 + static_cast<float>(i2) + 0.0f, (f17 + 0.0f) * f13 + f9, (f18 + static_cast<float>(i2) + 0.5f) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k), f4 + f3, f20 + static_cast<float>(i2) + 0.0f, (f17 + static_cast<float>(k)) * f13 + f9, (f18 + static_cast<float>(i2) + 0.5f) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k), f4 + 0.0f, f20 + static_cast<float>(i2) + 0.0f, (f17 + static_cast<float>(k)) * f13 + f9, (f18 + static_cast<float>(i2) + 0.5f) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + 0.0f, f4 + 0.0f, f20 + static_cast<float>(i2) + 0.0f, (f17 + 0.0f) * f13 + f9, (f18 + static_cast<float>(i2) + 0.5f) * f13 + f11);
                    }
                }
                if (j1 <= 1)
                {
                    tessellator.setNormal(0.0f, 0.0f, 1.0f);
                    for (int j2 = 0; j2 < k; j2++)
                    {
                        tessellator.addVertexWithUV(f19 + 0.0f, f4 + f3, (f20 + static_cast<float>(j2) + 1.0f) - f16, (f17 + 0.0f) * f13 + f9, (f18 + static_cast<float>(j2) + 0.5f) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k), f4 + f3, (f20 + static_cast<float>(j2) + 1.0f) - f16, (f17 + static_cast<float>(k)) * f13 + f9, (f18 + static_cast<float>(j2) + 0.5f) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + static_cast<float>(k), f4 + 0.0f, (f20 + static_cast<float>(j2) + 1.0f) - f16, (f17 + static_cast<float>(k)) * f13 + f9, (f18 + static_cast<float>(j2) + 0.5f) * f13 + f11);
                        tessellator.addVertexWithUV(f19 + 0.0f, f4 + 0.0f, (f20 + static_cast<float>(j2) + 1.0f) - f16, (f17 + 0.0f) * f13 + f9, (f18 + static_cast<float>(j2) + 0.5f) * f13 + f11);
                    }
                }
                tessellator.draw();
            }
        }
    }

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(3042);
    glEnable(2884);
}

bool RenderGlobal::updateRenderers(EntityLiving* entityliving, bool flag)
{
    // Java's first branch (`boolean flag1 = false; if (flag1) {...}`) is dead
    // code (flag1 is constant false) and is not ported.
    int byte0 = 2;
    RenderSorter rendersorter(entityliving);
    WorldRenderer* aworldrenderer[2] = { nullptr, nullptr };
    std::vector<WorldRenderer*>* arraylist = nullptr;
    int l = static_cast<int>(worldRenderersToUpdate.size());
    int i1 = 0;
    int nearCompiled = 0;
    for (int j1 = 0; j1 < l; j1++)
    {
        WorldRenderer* worldrenderer1 = worldRenderersToUpdate[static_cast<std::size_t>(j1)];
        if (!flag)
        {
            if (worldrenderer1->distanceToEntitySquared(entityliving) > 256.0f)
            {
                int k2;
                for (k2 = 0; k2 < byte0 && (aworldrenderer[static_cast<std::size_t>(k2)] == nullptr || rendersorter.doCompare(aworldrenderer[static_cast<std::size_t>(k2)], worldrenderer1) <= 0); k2++)
                {
                }
                if (--k2 <= 0)
                {
                    continue;
                }
                for (int i3 = k2; --i3 != 0;)
                {
                    aworldrenderer[static_cast<std::size_t>(i3) - 1] = aworldrenderer[static_cast<std::size_t>(i3)];
                }

                aworldrenderer[static_cast<std::size_t>(k2)] = worldrenderer1;
                continue;
            }
        }
        else if (!worldrenderer1->isInFrustum)
        {
            continue;
        }
        if (arraylist == nullptr)
        {
            arraylist = new std::vector<WorldRenderer*>();
        }
        i1++;
        arraylist->push_back(worldrenderer1);
        worldRenderersToUpdate[static_cast<std::size_t>(j1)] = nullptr;
    }

    if (arraylist != nullptr)
    {
        if (arraylist->size() > 1)
        {
            // Java Collections.sort(arraylist, rendersorter): stable,
            // ascending by doCompare (< 0 first).
            std::stable_sort(arraylist->begin(), arraylist->end(),
                [&rendersorter](WorldRenderer* a, WorldRenderer* b)
                {
                    return rendersorter.doCompare(a, b) < 0;
                });
        }
        for (int k1 = static_cast<int>(arraylist->size()) - 1; k1 >= 0; k1--)
        {
            WorldRenderer* worldrenderer2 = (*arraylist)[static_cast<std::size_t>(k1)];
            worldrenderer2->updateRenderer();
            worldrenderer2->needsUpdate = false;
            nearCompiled++;
        }
        delete arraylist;
    }
    int l1 = 0;
    for (int i2 = byte0 - 1; i2 >= 0; i2--)
    {
        WorldRenderer* worldrenderer3 = aworldrenderer[static_cast<std::size_t>(i2)];
        if (worldrenderer3 == nullptr)
        {
            continue;
        }
        if (!worldrenderer3->isInFrustum && i2 != byte0 - 1)
        {
            aworldrenderer[static_cast<std::size_t>(i2)] = nullptr;
            aworldrenderer[0] = nullptr;
            break;
        }
        worldrenderer3->updateRenderer();
        worldrenderer3->needsUpdate = false;
        l1++;
    }

    int j2 = 0;
    int l2 = 0;
    for (int j3 = static_cast<int>(worldRenderersToUpdate.size()); j2 != j3; j2++)
    {
        WorldRenderer* worldrenderer4 = worldRenderersToUpdate[static_cast<std::size_t>(j2)];
        if (worldrenderer4 == nullptr)
        {
            continue;
        }
        bool flag2 = false;
        for (int k3 = 0; k3 < byte0 && !flag2; k3++)
        {
            if (worldrenderer4 == aworldrenderer[static_cast<std::size_t>(k3)])
            {
                flag2 = true;
            }
        }

        if (flag2)
        {
            continue;
        }
        if (l2 != j2)
        {
            worldRenderersToUpdate[static_cast<std::size_t>(l2)] = worldrenderer4;
        }
        l2++;
    }

    while (--j2 >= l2)
    {
        worldRenderersToUpdate.erase(worldRenderersToUpdate.begin() + j2);
    }
    // Java: true iff every queued renderer was handled in this call.
    return l == i1 + l1;
}

void RenderGlobal::drawBlockBreaking(EntityPlayer* entityplayer, RevisionEngine::util::MovingObjectPosition* movingobjectposition, int i, ItemStack* itemstack, float f)
{
    Tessellator& tessellator = Tessellator::instance;
    glEnable(3042);
    glEnable(3008);
    glBlendFunc(770, 1);
    glColor4f(1.0f, 1.0f, 1.0f, (RevisionEngine::util::MathHelper::sin(static_cast<float>(currentTimeMillis()) / 100.0f) * 0.2f + 0.4f) * 0.5f);
    if (i == 0)
    {
        if (damagePartialTime > 0.0f)
        {
            glBlendFunc(774, 768);
            int j = renderEngine->getTexture("/terrain.png");
            renderEngine->bindTexture(j);
            glColor4f(1.0f, 1.0f, 1.0f, 0.5f);
            glPushMatrix();
            int k = worldObj->getBlockId(movingobjectposition->blockX, movingobjectposition->blockY, movingobjectposition->blockZ);
            Block* block = k <= 0 ? nullptr : Block::blocksList[static_cast<std::size_t>(k)];
            glDisable(3008);
            glPolygonOffset(-3.0f, -3.0f);
            glEnable(32823);
            double d = entityplayer->lastTickPosX + (entityplayer->posX - entityplayer->lastTickPosX) * static_cast<double>(f);
            double d1 = entityplayer->lastTickPosY + (entityplayer->posY - entityplayer->lastTickPosY) * static_cast<double>(f);
            double d2 = entityplayer->lastTickPosZ + (entityplayer->posZ - entityplayer->lastTickPosZ) * static_cast<double>(f);
            if (block == nullptr)
            {
                block = Block::stone;
            }
            glEnable(3008);
            tessellator.startDrawingQuads();
            tessellator.setTranslationD(-d, -d1, -d2);
            tessellator.disableColor();
            globalRenderBlocks->renderBlockUsingTexture(block, movingobjectposition->blockX, movingobjectposition->blockY, movingobjectposition->blockZ, 240 + static_cast<int>(damagePartialTime * 10.0f));
            tessellator.draw();
            tessellator.setTranslationD(0.0, 0.0, 0.0);
            glDisable(3008);
            glPolygonOffset(0.0f, 0.0f);
            glDisable(32823);
            glEnable(3008);
            glDepthMask(true);
            glPopMatrix();
        }
    }
    else if (itemstack != nullptr)
    {
        glBlendFunc(770, 771);
        float f1 = RevisionEngine::util::MathHelper::sin(static_cast<float>(currentTimeMillis()) / 100.0f) * 0.2f + 0.8f;
        glColor4f(f1, f1, f1, RevisionEngine::util::MathHelper::sin(static_cast<float>(currentTimeMillis()) / 200.0f) * 0.2f + 0.5f);
        int l = renderEngine->getTexture("/terrain.png");
        renderEngine->bindTexture(l);
        int i1 = movingobjectposition->blockX;
        int j1 = movingobjectposition->blockY;
        int k1 = movingobjectposition->blockZ;
        if (movingobjectposition->sideHit == 0)
        {
            j1--;
        }
        if (movingobjectposition->sideHit == 1)
        {
            j1++;
        }
        if (movingobjectposition->sideHit == 2)
        {
            k1--;
        }
        if (movingobjectposition->sideHit == 3)
        {
            k1++;
        }
        if (movingobjectposition->sideHit == 4)
        {
            i1--;
        }
        if (movingobjectposition->sideHit == 5)
        {
            i1++;
        }
        // Java assigns i1/j1/k1 above but never reads them (a decompiler
        // leftover); the (void) casts keep the port warning-clean.
        (void)i1;
        (void)j1;
        (void)k1;
    }
    glDisable(3042);
    glDisable(3008);
}

void RenderGlobal::drawSelectionBox(EntityPlayer* entityplayer, RevisionEngine::util::MovingObjectPosition* movingobjectposition, int i, ItemStack* itemstack, float f)
{
    if (i != 0 || movingobjectposition->typeOfHit != RevisionEngine::util::MovingObjectType::Tile)
    {
        (void)itemstack;
        return;
    }

    const int j = worldObj->getBlockId(movingobjectposition->blockX, movingobjectposition->blockY, movingobjectposition->blockZ);
    if (j <= 0)
    {
        (void)itemstack;
        return;
    }

    Block* block = Block::blocksList[static_cast<std::size_t>(j)];
    block->setBlockBoundsBasedOnState(worldObj, movingobjectposition->blockX, movingobjectposition->blockY, movingobjectposition->blockZ);
    const double d = entityplayer->lastTickPosX + (entityplayer->posX - entityplayer->lastTickPosX) * static_cast<double>(f);
    const double d1 = entityplayer->lastTickPosY + (entityplayer->posY - entityplayer->lastTickPosY) * static_cast<double>(f);
    const double d2 = entityplayer->lastTickPosZ + (entityplayer->posZ - entityplayer->lastTickPosZ) * static_cast<double>(f);

    if (mc->gameSettings->blockOutline != 0)
    {
        Tessellator& tessellator = Tessellator::instance;
        glEnable(3042);
        glBlendFunc(774, 768);
        glColor4f(0.65f, 0.65f, 0.65f, 0.65f);
        glDepthMask(true);
        glDisable(3008);
        glDisable(3553);
        glPolygonOffset(-1.0f, -1.0f);
        glEnable(32823); // GL_POLYGON_OFFSET_FILL
        tessellator.startDrawingQuads();
        tessellator.setTranslationD(-d, -d1, -d2);
        tessellator.disableColor();
        globalRenderBlocks->renderBlockByRenderType(block, movingobjectposition->blockX, movingobjectposition->blockY, movingobjectposition->blockZ);
        tessellator.draw();
        tessellator.setTranslationD(0.0, 0.0, 0.0);
        glPolygonOffset(0.0f, 0.0f);
        glDisable(32823);
        glDepthMask(true);
        glEnable(3553);
        glDisable(3042);
        // Restore the standard blend function the rest of the frame expects.
        glBlendFunc(770, 771);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        (void)itemstack;
        return;
    }

    glEnable(3042);
    glBlendFunc(770, 771);
    glColor4f(0.0f, 0.0f, 0.0f, 0.4f);
    glLineWidth(2.0f);
    glDisable(3553);
    glDepthMask(false);
    float f1 = 0.002f;
    drawOutlinedBoundingBox(*block->getSelectedBoundingBoxFromPool(worldObj, movingobjectposition->blockX, movingobjectposition->blockY, movingobjectposition->blockZ)->expand(f1, f1, f1)->getOffsetBoundingBox(-d, -d1, -d2));
    glDepthMask(true);
    glEnable(3553);
    glDisable(3042);
    (void)itemstack;
}

void RenderGlobal::drawOutlinedBoundingBox(const RevisionEngine::util::AxisAlignedBB& axisalignedbb)
{
    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawing(3);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.draw();
    tessellator.startDrawing(3);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.draw();
    tessellator.startDrawing(1);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.minZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.maxX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.minY, axisalignedbb.maxZ);
    tessellator.addVertex(axisalignedbb.minX, axisalignedbb.maxY, axisalignedbb.maxZ);
    tessellator.draw();
}

void RenderGlobal::markBlocksForUpdate(int i, int j, int k, int l, int i1, int j1)
{
    WorldRenderer::invalidateVisibilityGraph(i, j, k, l, i1, j1);
    ++cullingRevision;
    int k1 = RevisionEngine::util::MathHelper::bucketInt(i, 16);
    int l1 = RevisionEngine::util::MathHelper::bucketInt(j, 16);
    int i2 = RevisionEngine::util::MathHelper::bucketInt(k, 16);
    int j2 = RevisionEngine::util::MathHelper::bucketInt(l, 16);
    int k2 = RevisionEngine::util::MathHelper::bucketInt(i1, 16);
    int l2 = RevisionEngine::util::MathHelper::bucketInt(j1, 16);
    for (int i3 = k1; i3 <= j2; i3++)
    {
        int j3 = i3 % renderChunksWide;
        if (j3 < 0)
        {
            j3 += renderChunksWide;
        }
        for (int k3 = l1; k3 <= k2; k3++)
        {
            int l3 = k3 % renderChunksTall;
            if (l3 < 0)
            {
                l3 += renderChunksTall;
            }
            for (int i4 = i2; i4 <= l2; i4++)
            {
                int j4 = i4 % renderChunksDeep;
                if (j4 < 0)
                {
                    j4 += renderChunksDeep;
                }
                int k4 = (j4 * renderChunksTall + l3) * renderChunksWide + j3;
                WorldRenderer* worldrenderer = worldRenderers[static_cast<std::size_t>(k4)];
                if (!worldrenderer->needsUpdate)
                {
                    worldRenderersToUpdate.push_back(worldrenderer);
                    worldrenderer->markDirty();
                }
            }
        }
    }
}

void RenderGlobal::markBlockAndNeighborsNeedsUpdate(int i, int j, int k)
{
    markBlocksForUpdate(i - 1, j - 1, k - 1, i + 1, j + 1, k + 1);
}

void RenderGlobal::markBlockRangeNeedsUpdate(int i, int j, int k, int l, int i1, int j1)
{
    markBlocksForUpdate(i - 1, j - 1, k - 1, l + 1, i1 + 1, j1 + 1);
}

void RenderGlobal::updateAllRenderers()
{
    // Beta 1.7.3: queue every lit chunk that is not already waiting
    // so its baked light colors pick up the new skylightSubtracted value.
    for (WorldRenderer* worldrenderer : worldRenderers)
    {
        if (worldrenderer->isChunkLit && !worldrenderer->needsUpdate)
        {
            worldRenderersToUpdate.push_back(worldrenderer);
            worldrenderer->markDirty();
        }
    }
}

void RenderGlobal::clipRenderersByFrustrum(ICamera* icamera, float f)
{
    for (int i = 0; i < static_cast<int>(worldRenderers.size()); i++)
    {
        WorldRenderer* worldrenderer = worldRenderers[static_cast<std::size_t>(i)];
        if (!worldrenderer->skipAllRenderPasses() && (!worldrenderer->isInFrustum || (i + frustrumCheckOffset & 0xf) == 0))
        {
            worldrenderer->updateInFrustrum(icamera);
        }
    }

    frustrumCheckOffset++;
    (void)f;
}

void RenderGlobal::playRecord(const std::string& s, const std::string& displayName, int i, int j, int k)
{
    if (!s.empty() && mc->ingameGUI != nullptr)
    {
        mc->ingameGUI->setRecordPlayingMessage(displayName.empty() ? "C418 - " + s : displayName);
    }
    if (mc->sndManager != nullptr)
    {
        mc->sndManager->playStreaming(s, static_cast<float>(i), static_cast<float>(j), static_cast<float>(k), 1.0f, 1.0f);
    }
}

void RenderGlobal::playSound(const std::string& s, double d, double d1, double d2, float f, float f1)
{
    // Console dragon audio is audible to 100 blocks.
    const bool dragonSound = s.rfind("mob.enderdragon.", 0) == 0;
    float f2 = dragonSound ? 100.0f : 16.0f;
    if (!dragonSound && f > 1.0f)
    {
        f2 *= f;
    }
    if (mc->renderViewEntity != nullptr &&
        mc->renderViewEntity->getDistanceSq(d, d1, d2) < static_cast<double>(f2 * f2))
    {
        if (mc->sndManager != nullptr)
        {
            mc->sndManager->playSound(s, static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2), f, f1);
        }
    }
}

void RenderGlobal::spawnParticle(const std::string& s, double d, double d1, double d2, double d3, double d4, double d5)
{
    func_40193_b(s, d, d1, d2, d3, d4, d5);
}

void RenderGlobal::spawnFootprint(double d, double d1, double d2, float yaw, float alpha)
{
    // Sprint footprints on top snow are decals, not particles: they carry a
    // rotation and are culled like the entity pass rather than by 16 blocks of particle distance.
    if (mc == nullptr || mc->renderViewEntity == nullptr || mc->effectRenderer == nullptr || mc->gameSettings == nullptr)
    {
        return;
    }
    if (mc->gameSettings->particles > 1)
    {
        return;
    }
    const double d6 = mc->renderViewEntity->posX - d;
    const double d7 = mc->renderViewEntity->posY - d1;
    const double d8 = mc->renderViewEntity->posZ - d2;
    if (d6 * d6 + d7 * d7 + d8 * d8 > 256.0)
    {
        return;
    }
    mc->effectRenderer->addEffect(new EntityFootStepFX(renderEngine, worldObj, d, d1, d2, yaw, alpha));
}

EntityFX* RenderGlobal::func_40193_b(const std::string& s, double d, double d1, double d2, double d3, double d4, double d5)
{
    if (mc == nullptr || mc->renderViewEntity == nullptr || mc->effectRenderer == nullptr)
    {
        return nullptr;
    }
    if (util::EnvironmentMode::usesLegacyLighting() &&
        (s == "depthsuspend" || s == "suspended"))
    {
        // The Beta/Pocket particle engines have neither the void/bedrock aura
        // nor the underwater suspension effect.
        return nullptr;
    }
    int i = mc->gameSettings->particles;
    if (i == 1 && worldObj->rand->nextInt(3) == 0)
    {
        i = 2;
    }
    double d6 = mc->renderViewEntity->posX - d;
    double d7 = mc->renderViewEntity->posY - d1;
    double d8 = mc->renderViewEntity->posZ - d2;
    EntityFX* obj = nullptr;
    if (s == "hugeexplosion")
    {
        mc->effectRenderer->addEffect(obj = new EntityHugeExplodeFX(worldObj, d, d1, d2, d3, d4, d5));
    }
    else if (s == "largeexplode")
    {
        mc->effectRenderer->addEffect(obj = new EntityLargeExplodeFX(renderEngine, worldObj, d, d1, d2, d3, d4, d5));
    }
    else if (s == "dragonbreath")
    {
        mc->effectRenderer->addEffect(obj = new EntityDragonBreathFX(worldObj, d, d1, d2, d3, d4, d5));
    }
    if (obj != nullptr)
    {
        return obj;
    }
    double d9 = 16.0;
    if (d6 * d6 + d7 * d7 + d8 * d8 > d9 * d9)
    {
        return nullptr;
    }
    if (i > 1)
    {
        return nullptr;
    }
    if (s == "bubble")
    {
        obj = new EntityBubbleFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "suspended")
    {
        obj = new EntitySuspendFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "depthsuspend")
    {
        obj = new EntityAuraFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "townaura")
    {
        obj = new EntityAuraFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "crit")
    {
        obj = new EntityCritFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "magicCrit")
    {
        obj = new EntityCritFX(worldObj, d, d1, d2, d3, d4, d5);
        obj->func_40097_b(obj->func_40098_n() * 0.3f, obj->func_40101_o() * 0.8f, obj->func_40102_p());
        obj->setParticleTextureIndex(obj->getParticleTextureIndex() + 1);
    }
    else if (s == "smoke")
    {
        obj = new EntitySmokeFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "mobSpell")
    {
        obj = new EntitySpellParticleFX(worldObj, d, d1, d2, 0.0, 0.0, 0.0);
        obj->func_40097_b(static_cast<float>(d3), static_cast<float>(d4), static_cast<float>(d5));
    }
    else if (s == "spell")
    {
        obj = new EntitySpellParticleFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "instantSpell")
    {
        obj = new EntitySpellParticleFX(worldObj, d, d1, d2, d3, d4, d5);
        static_cast<EntitySpellParticleFX*>(obj)->func_40110_b(144);
    }
    else if (s == "note")
    {
        obj = new EntityNoteFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "portal")
    {
        obj = new EntityPortalFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "enchantmenttable")
    {
        obj = new EntityEnchantmentTableParticleFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "explode")
    {
        obj = new EntityExplodeFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "flame")
    {
        obj = new EntityFlameFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "lava")
    {
        obj = new EntityLavaFX(worldObj, d, d1, d2);
    }
    else if (s == "footstep")
    {
        obj = new EntityFootStepFX(renderEngine, worldObj, d, d1, d2);
    }
    else if (s == "splash")
    {
        obj = new EntitySplashFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "largesmoke")
    {
        obj = new EntitySmokeFX(worldObj, d, d1, d2, d3, d4, d5, 2.5f);
    }
    else if (s == "cloud")
    {
        obj = new EntityCloudFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "reddust")
    {
        obj = new EntityReddustFX(worldObj, d, d1, d2, static_cast<float>(d3), static_cast<float>(d4), static_cast<float>(d5));
    }
    else if (s == "snowballpoof")
    {
        obj = new EntityBreakingFX(worldObj, d, d1, d2, Item::snowball);
    }
    else if (s == "dripWater")
    {
        obj = new EntityDropParticleFX(worldObj, d, d1, d2, Material::water);
    }
    else if (s == "dripLava")
    {
        obj = new EntityDropParticleFX(worldObj, d, d1, d2, Material::lava);
    }
    else if (s == "snowshovel")
    {
        obj = new EntitySnowShovelFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s == "slime")
    {
        obj = new EntityBreakingFX(worldObj, d, d1, d2, Item::slimeBall);
    }
    else if (s == "heart")
    {
        obj = new EntityHeartFX(worldObj, d, d1, d2, d3, d4, d5);
    }
    else if (s.compare(0, 10, "iconcrack_") == 0)
    {
        int j = std::stoi(s.substr(s.find('_') + 1));
        obj = new EntityBreakingFX(worldObj, d, d1, d2, d3, d4, d5, Item::itemsList[static_cast<std::size_t>(j)]);
    }
    else if (s.compare(0, 10, "tilecrack_") == 0)
    {
        int k = std::stoi(s.substr(s.find('_') + 1));
        obj = new EntityDiggingFX(worldObj, d, d1, d2, d3, d4, d5, Block::blocksList[static_cast<std::size_t>(k)], 0, 0);
    }
    if (obj != nullptr)
    {
        mc->effectRenderer->addEffect(obj);
    }
    return obj;
}

void RenderGlobal::obtainEntitySkin(Entity* entity)
{
    // DEFERRED: entity.updateCloak() + renderEngine.obtainImageData,
    // new ImageBufferDownload()) - ImageBufferDownload and the
    // downloadable-image path are not ported.
    (void)entity;
}

void RenderGlobal::releaseEntitySkin(Entity* entity)
{
    // DEFERRED: renderEngine.releaseImageData - not ported.
    (void)entity;
}

void RenderGlobal::doNothingWithTileEntity(int i, int j, int k, TileEntity* tileentity)
{
    (void)i;
    (void)j;
    (void)k;
    (void)tileentity;
}

void RenderGlobal::func_28137_f()
{
    GLAllocation::deleteDisplayLists(glRenderListBase);
}

void RenderGlobal::takePicture(EntityCamera* camera)
{
    // Only the client world renderer owns a Minecraft instance; the photo is
    // captured at the end of the next render, when the frame is complete.
    if (mc != nullptr)
    {
        mc->requestCameraScreenshot(camera);
    }
}

void RenderGlobal::playAuxSFX(EntityPlayer* entityplayer, int i, int j, int k, int l, int i1)
{
    if (worldObj == nullptr) return;

    util::Random& random = *worldObj->rand;
    switch (i)
    {
        default:
            break;

        // dispenser activate
        case 1001:
            worldObj->playSoundEffect(j, k, l, "random.click", 1.0f, 1.2f);
            break;

        // dispenser fire
        case 1000:
            worldObj->playSoundEffect(j, k, l, "random.click", 1.0f, 1.0f);
            break;

        // bow shoot
        case 1002:
            worldObj->playSoundEffect(j, k, l, "random.bow", 1.0f, 1.2f);
            break;

        // door open/close
        case 1003:
            if (std::fabs(random.nextDouble()) < 0.5)
            {
                worldObj->playSoundEffect(
                    static_cast<double>(j) + 0.5,
                    static_cast<double>(k) + 0.5,
                    static_cast<double>(l) + 0.5,
                    "random.door_open", 1.0f,
                    random.nextFloat() * 0.1f + 0.9f);
            }
            else
            {
                worldObj->playSoundEffect(
                    static_cast<double>(j) + 0.5,
                    static_cast<double>(k) + 0.5,
                    static_cast<double>(l) + 0.5,
                    "random.door_close", 1.0f,
                    random.nextFloat() * 0.1f + 0.9f);
            }
            break;

        // fizz
        case 1004:
            worldObj->playSoundEffect(
                static_cast<double>(j) + 0.5,
                static_cast<double>(k) + 0.5,
                static_cast<double>(l) + 0.5,
                "random.fizz", 0.5f,
                2.6f + (random.nextFloat() - random.nextFloat()) * 0.8f);
            break;

        // record placed/removed
        case 1005:
        {
            int itemId = i1;
            if (itemId >= 0 && itemId < 32000 && Item::itemsList[itemId] != nullptr)
            {
                ItemRecord* rec = dynamic_cast<ItemRecord*>(Item::itemsList[itemId]);
                if (rec != nullptr)
                {
                    worldObj->playRecord(rec->recordName, rec->getRecordDisplayText(), j, k, l);
                }
                else
                {
                    worldObj->playRecord("", "", j, k, l);
                }
            }
            else
            {
                worldObj->playRecord("", "", j, k, l);
            }
            break;
        }

        // ghast charge
        case 1007:
            worldObj->playSoundEffect(
                static_cast<double>(j) + 0.5,
                static_cast<double>(k) + 0.5,
                static_cast<double>(l) + 0.5,
                "mob.ghast.charge", 10.0f,
                (random.nextFloat() - random.nextFloat()) * 0.2f + 1.0f);
            break;

        // ghast fireball (large)
        case 1008:
            worldObj->playSoundEffect(
                static_cast<double>(j) + 0.5,
                static_cast<double>(k) + 0.5,
                static_cast<double>(l) + 0.5,
                "mob.ghast.fireball", 10.0f,
                (random.nextFloat() - random.nextFloat()) * 0.2f + 1.0f);
            break;

        // ghast fireball (small)
        case 1009:
            worldObj->playSoundEffect(
                static_cast<double>(j) + 0.5,
                static_cast<double>(k) + 0.5,
                static_cast<double>(l) + 0.5,
                "mob.ghast.fireball", 1.0f,
                (random.nextFloat() - random.nextFloat()) * 0.2f + 1.0f);
            break;

        // explosion smoke particles
        case 2000:
        {
            int j1 = i1 % 3 - 1;
            int i2 = (i1 / 3) % 3 - 1;
            double d3 = static_cast<double>(j) + static_cast<double>(j1) * 0.6 + 0.5;
            double d7 = static_cast<double>(k) + 0.5;
            double d11 = static_cast<double>(l) + static_cast<double>(i2) * 0.6 + 0.5;
            for (int i3 = 0; i3 < 10; i3++)
            {
                double d13 = random.nextDouble() * 0.2 + 0.01;
                double d14 = d3 + static_cast<double>(j1) * 0.01 + (random.nextDouble() - 0.5) * static_cast<double>(i2) * 0.5;
                double d15 = d7 + (random.nextDouble() - 0.5) * 0.5;
                double d17 = d11 + static_cast<double>(i2) * 0.01 + (random.nextDouble() - 0.5) * static_cast<double>(j1) * 0.5;
                double d19 = static_cast<double>(j1) * d13 + random.nextGaussian() * 0.01;
                double d21 = -0.03 + random.nextGaussian() * 0.01;
                double d23 = static_cast<double>(i2) * d13 + random.nextGaussian() * 0.01;
                spawnParticle("smoke", d14, d15, d17, d19, d21, d23);
            }
            break;
        }

        // block break
        case 2001:
        {
            int k1 = i1 & 0xff;
            if (k1 > 0 && k1 < 32000 && Block::blocksList[k1] != nullptr)
            {
                Block* block = Block::blocksList[k1];
                if (block->stepSound != nullptr && mc != nullptr && mc->sndManager != nullptr)
                {
                    mc->sndManager->playSound(block->stepSound->stepSoundDir(), static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, static_cast<float>(l) + 0.5f, (block->stepSound->getVolume() + 1.0f) / 2.0f, block->stepSound->getPitch() * 0.8f);
                }
            }
            if (mc != nullptr && mc->effectRenderer != nullptr)
            {
                mc->effectRenderer->addBlockDestroyEffects(j, k, l, i1 & 0xff, (i1 >> 8) & 0xff);
            }
            break;
        }

        // potion splash
        case 2002:
        {
            double d1 = static_cast<double>(j);
            double d5 = static_cast<double>(k);
            double d9 = static_cast<double>(l);
            std::string s1 = "iconcrack_" + std::to_string(Item::potion->shiftedIndex);
            for (int k2 = 0; k2 < 8; k2++)
            {
                spawnParticle(s1, d1, d5, d9,
                    random.nextGaussian() * 0.15,
                    random.nextDouble() * 0.2,
                    random.nextGaussian() * 0.15);
            }
            int l2 = Item::potion->getColorFromDamage(i1, 0);
            float f = static_cast<float>(l2 >> 16 & 0xff) / 255.0f;
            float f1 = static_cast<float>(l2 >> 8 & 0xff) / 255.0f;
            float f2 = static_cast<float>(l2 >> 0 & 0xff) / 255.0f;
            std::string s2 = "spell";
            if (Item::potion->isEffectInstant(i1))
            {
                s2 = "instantSpell";
            }
            for (int j3 = 0; j3 < 100; j3++)
            {
                double d16 = random.nextDouble() * 4.0;
                double d18 = random.nextDouble() * 3.1415926535897931 * 2.0;
                double d20 = std::cos(d18) * d16;
                double d22 = 0.01 + random.nextDouble() * 0.5;
                double d24 = std::sin(d18) * d16;
                EntityFX* entityfx = func_40193_b(s2, d1 + d20 * 0.1, d5 + 0.3, d9 + d24 * 0.1, d20, d22, d24);
                if (entityfx != nullptr)
                {
                    float f3 = 0.75f + random.nextFloat() * 0.25f;
                    entityfx->func_40097_b(f * f3, f1 * f3, f2 * f3);
                    entityfx->multiplyVelocity(static_cast<float>(d16));
                }
            }
            // Shatter glass sound
            worldObj->playSoundEffect(
                static_cast<double>(j) + 0.5,
                static_cast<double>(k) + 0.5,
                static_cast<double>(l) + 0.5,
                "random.glass", 1.0f,
                random.nextFloat() * 0.1f + 0.9f);
            break;
        }

        // ender eye particles
        case 2003:
        {
            double d = static_cast<double>(j) + 0.5;
            double d4 = static_cast<double>(k);
            double d8 = static_cast<double>(l) + 0.5;
            for (int j2 = 0; j2 < 8; j2++)
            {
                spawnParticle("iconcrack_" + std::to_string(Item::eyeOfEnder->shiftedIndex), d, d4, d8, random.nextGaussian() * 0.15, random.nextDouble() * 0.2, random.nextGaussian() * 0.15);
            }
            for (double d12 = 0.0; d12 < 6.2831853071795862; d12 += 0.15707963267948966)
            {
                spawnParticle("portal", d + std::cos(d12) * 5.0, d4 - 0.4, d8 + std::sin(d12) * 5.0, std::cos(d12) * -5.0, 0.0, std::sin(d12) * -5.0);
                spawnParticle("portal", d + std::cos(d12) * 5.0, d4 - 0.4, d8 + std::sin(d12) * 5.0, std::cos(d12) * -7.0, 0.0, std::sin(d12) * -7.0);
            }
            break;
        }

        // firework/smoke+flame particles
        case 2004:
            for (int l1 = 0; l1 < 20; l1++)
            {
                double d2 = static_cast<double>(j) + 0.5 + (random.nextDouble() - 0.5) * 2.0;
                double d6 = static_cast<double>(k) + 0.5 + (random.nextDouble() - 0.5) * 2.0;
                double d10 = static_cast<double>(l) + 0.5 + (random.nextDouble() - 0.5) * 2.0;
                worldObj->spawnParticle("smoke", d2, d6, d10, 0.0, 0.0, 0.0);
                worldObj->spawnParticle("flame", d2, d6, d10, 0.0, 0.0, 0.0);
            }
            break;
    }
    (void)entityplayer;
}

void RenderGlobal::renderEntities(RevisionEngine::util::Vec3D* vec3d, ICamera* icamera, float f)
{
    if (renderEntitiesStartupCounter > 0)
    {
        renderEntitiesStartupCounter--;
        return;
    }
    RevisionEngine::util::Profiler::startSection("prepare");
    TileEntityRenderer::instance->cacheActiveRenderInfo(worldObj, renderEngine, mc->fontRenderer, mc->renderViewEntity, f);
    RenderManager::getInstance()->cacheActiveRenderInfo(worldObj, renderEngine, mc->fontRenderer, mc->renderViewEntity, mc->gameSettings, f);
    TileEntityRenderer::instance->func_40742_a();
    countEntitiesTotal = 0;
    countEntitiesRendered = 0;
    countEntitiesHidden = 0;
    EntityLiving* entityliving = mc->renderViewEntity;
    RenderManager::renderPosX = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * static_cast<double>(f);
    RenderManager::renderPosY = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f);
    RenderManager::renderPosZ = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * static_cast<double>(f);
    TileEntityRenderer::staticPlayerX = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * static_cast<double>(f);
    TileEntityRenderer::staticPlayerY = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f);
    TileEntityRenderer::staticPlayerZ = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * static_cast<double>(f);
    mc->entityRenderer->enableLightmap(f);
    RevisionEngine::util::Profiler::endStartSection("global");
    std::vector<Entity*>& list = worldObj->getLoadedEntityList();
    countEntitiesTotal = static_cast<int>(list.size());
    for (int i = 0; i < static_cast<int>(worldObj->weatherEffects.size()); i++)
    {
        Entity* entity = worldObj->weatherEffects[static_cast<std::size_t>(i)];
        countEntitiesRendered++;
        if (entity->isInRangeToRenderVec3D(vec3d))
        {
            RenderManager::getInstance()->renderEntity(entity, f);
        }
    }

    RevisionEngine::util::Profiler::endStartSection("entities");
    for (int j = 0; j < static_cast<int>(list.size()); j++)
    {
        Entity* entity1 = list[static_cast<std::size_t>(j)];
        if (!entity1->isInRangeToRenderVec3D(vec3d) || (!entity1->ignoreFrustumCheck && !icamera->isBoundingBoxInFrustum(*entity1->boundingBox)) || (entity1 == mc->renderViewEntity && mc->gameSettings->thirdPersonView == 0 && !mc->renderViewEntity->isPlayerSleeping()))
        {
            continue;
        }
        int l = RevisionEngine::util::MathHelper::floor_double(entity1->posY);
        if (l < 0)
        {
            l = 0;
        }
        if (l >= worldObj->worldHeight)
        {
            l = worldObj->worldHeight - 1;
        }
        if (worldObj->blockExists(RevisionEngine::util::MathHelper::floor_double(entity1->posX), l, RevisionEngine::util::MathHelper::floor_double(entity1->posZ)))
        {
            countEntitiesRendered++;
            RenderManager::getInstance()->renderEntity(entity1, f);
        }
    }

    RevisionEngine::util::Profiler::endStartSection("tileentities");
    RevisionEngine::RenderHelper::enableStandardItemLighting();
    for (int k = 0; k < static_cast<int>(tileEntities.size()); k++)
    {
        TileEntityRenderer::instance->renderTileEntity(tileEntities[static_cast<std::size_t>(k)], f);
    }

    mc->entityRenderer->disableLightmap(f);
    RevisionEngine::util::Profiler::endSection();
}

std::string RenderGlobal::getDebugInfoRenders()
{
    std::string s = "C: ";
    s += std::to_string(renderersBeingRendered);
    s += "/";
    s += std::to_string(renderersLoaded);
    s += ". F: ";
    s += std::to_string(renderersBeingClipped);
    s += ", O: ";
    s += std::to_string(renderersBeingOccluded);
    s += ", E: ";
    s += std::to_string(renderersSkippingRenderPass);
    return s;
}

std::string RenderGlobal::getDebugInfoEntities()
{
    std::string s = "E: ";
    s += std::to_string(countEntitiesRendered);
    s += "/";
    s += std::to_string(countEntitiesTotal);
    s += ". B: ";
    s += std::to_string(countEntitiesHidden);
    s += ", I: ";
    s += std::to_string(countEntitiesTotal - countEntitiesHidden - countEntitiesRendered);
    return s;
}

} // namespace RevisionEngine


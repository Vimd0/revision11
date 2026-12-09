#include "client/renderer/culling/ActiveRenderInfo.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFluid.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/renderer/GLAllocation.h"
#include "world/level/World.h"

#include "platform/GL.h"
#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

float ActiveRenderInfo::objectX = 0.0f;
float ActiveRenderInfo::objectY = 0.0f;
float ActiveRenderInfo::objectZ = 0.0f;
float ActiveRenderInfo::rotationX = 0.0f;
float ActiveRenderInfo::rotationXZ = 0.0f;
float ActiveRenderInfo::rotationZ = 0.0f;
float ActiveRenderInfo::rotationYZ = 0.0f;
float ActiveRenderInfo::rotationXY = 0.0f;

RevisionEngine::platform::GLIntBuffer ActiveRenderInfo::viewport = GLAllocation::createDirectIntBuffer(16);
RevisionEngine::platform::GLFloatBuffer ActiveRenderInfo::modelview = GLAllocation::createDirectFloatBuffer(16);
RevisionEngine::platform::GLFloatBuffer ActiveRenderInfo::projection = GLAllocation::createDirectFloatBuffer(16);
RevisionEngine::platform::GLFloatBuffer ActiveRenderInfo::objectCoords = GLAllocation::createDirectFloatBuffer(3);

ActiveRenderInfo::ActiveRenderInfo()
{
}

void ActiveRenderInfo::updateRenderInfo(EntityPlayer* entityplayer, bool flag)
{
    RevisionEngine::platform::glGetFloat(2982, modelview);
    RevisionEngine::platform::glGetFloat(2983, projection);
    RevisionEngine::platform::glGetInteger(2978, viewport);
    float f = (static_cast<float>(viewport.get(0)) + static_cast<float>(viewport.get(2))) / 2;
    float f1 = (static_cast<float>(viewport.get(1)) + static_cast<float>(viewport.get(3))) / 2;
    RevisionEngine::platform::gluUnProject(f, f1, 0.0f, modelview, projection, viewport, objectCoords);
    objectX = objectCoords.get(0);
    objectY = objectCoords.get(1);
    objectZ = objectCoords.get(2);
    int i = flag ? 1 : 0;
    float f2 = entityplayer->rotationPitch;
    float f3 = entityplayer->rotationYaw;
    rotationX = RevisionEngine::util::MathHelper::cos((f3 * 3.141593f) / 180.0f) * static_cast<float>(1 - i * 2);
    rotationZ = RevisionEngine::util::MathHelper::sin((f3 * 3.141593f) / 180.0f) * static_cast<float>(1 - i * 2);
    rotationYZ = -rotationZ * RevisionEngine::util::MathHelper::sin((f2 * 3.141593f) / 180.0f) * static_cast<float>(1 - i * 2);
    rotationXY = rotationX * RevisionEngine::util::MathHelper::sin((f2 * 3.141593f) / 180.0f) * static_cast<float>(1 - i * 2);
    rotationXZ = RevisionEngine::util::MathHelper::cos((f2 * 3.141593f) / 180.0f);
}

RevisionEngine::util::Vec3D* ActiveRenderInfo::projectViewFromEntity(EntityLiving* entityliving, double d)
{
    double d1 = entityliving->prevPosX + (entityliving->posX - entityliving->prevPosX) * d;
    double d2 = entityliving->prevPosY + (entityliving->posY - entityliving->prevPosY) * d + static_cast<double>(entityliving->getEyeHeight());
    double d3 = entityliving->prevPosZ + (entityliving->posZ - entityliving->prevPosZ) * d;
    double d4 = d1 + static_cast<double>(objectX * 1.0f);
    double d5 = d2 + static_cast<double>(objectY * 1.0f);
    double d6 = d3 + static_cast<double>(objectZ * 1.0f);
    return RevisionEngine::util::Vec3D::createVector(d4, d5, d6);
}

int ActiveRenderInfo::getBlockIdAtEntityViewpoint(World* world, EntityLiving* entityliving, float f)
{
    RevisionEngine::util::Vec3D* vec3d = projectViewFromEntity(entityliving, f);
    ChunkPosition chunkposition(RevisionEngine::util::MathHelper::floor_double(vec3d->xCoord), RevisionEngine::util::MathHelper::floor_double(vec3d->yCoord), RevisionEngine::util::MathHelper::floor_double(vec3d->zCoord));
    int i = world->getBlockId(chunkposition.x, chunkposition.y, chunkposition.z);
    if (i != 0 && Block::blocksList[static_cast<std::size_t>(i)]->blockMaterial->getIsLiquid())
    {
        float f1 = BlockFluid::getFluidHeightPercent(world->getBlockMetadata(chunkposition.x, chunkposition.y, chunkposition.z)) - 0.1111111f;
        float f2 = static_cast<float>(chunkposition.y + 1) - f1;
        if (vec3d->yCoord >= static_cast<double>(f2))
        {
            i = world->getBlockId(chunkposition.x, chunkposition.y + 1, chunkposition.z);
        }
    }
    return i;
}

} // namespace RevisionEngine

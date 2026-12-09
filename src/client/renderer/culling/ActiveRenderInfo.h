#pragma once

#include "platform/GLTypes.h"

namespace RevisionEngine::util
{
class Vec3D;
}

namespace RevisionEngine
{

class EntityLiving;
class EntityPlayer;
class World;

// Keeps the camera position, the view vectors and the block under the camera.
class ActiveRenderInfo
{
public:
    static float objectX;
    static float objectY;
    static float objectZ;
    static float rotationX;
    static float rotationXZ;
    static float rotationZ;
    static float rotationYZ;
    static float rotationXY;

    static void updateRenderInfo(EntityPlayer* entityplayer, bool flag);
    static RevisionEngine::util::Vec3D* projectViewFromEntity(EntityLiving* entityliving, double d);
    static int getBlockIdAtEntityViewpoint(World* world, EntityLiving* entityliving, float f);

private:
    ActiveRenderInfo();

    static RevisionEngine::platform::GLIntBuffer viewport;
    static RevisionEngine::platform::GLFloatBuffer modelview;
    static RevisionEngine::platform::GLFloatBuffer projection;
    static RevisionEngine::platform::GLFloatBuffer objectCoords;
};

} // namespace RevisionEngine

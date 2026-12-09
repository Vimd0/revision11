#pragma once

#include <string>

namespace RevisionEngine
{

class Entity;
class EntityPlayer;
class TileEntity;

// Receives world events such as sounds, particles and entity skins.
class IWorldAccess
{
public:
    virtual ~IWorldAccess() = default;

    virtual void markBlockAndNeighborsNeedsUpdate(int i, int j, int k) = 0;
    virtual void markBlockRangeNeedsUpdate(int i, int j, int k, int l, int i1, int j1) = 0;
    virtual void updateAllRenderers() = 0;
    virtual void playSound(const std::string& s, double d, double d1, double d2, float f, float f1) = 0;
    virtual void spawnParticle(const std::string& s, double d, double d1, double d2, double d3, double d4, double d5) = 0;
    virtual void spawnFootprint(double d, double d1, double d2, float yaw, float alpha)
    {
        (void)d;
        (void)d1;
        (void)d2;
        (void)yaw;
        (void)alpha;
    }
    virtual void takePicture(class EntityCamera* camera)
    {
        (void)camera;
    }
    virtual void obtainEntitySkin(Entity* entity) = 0;
    virtual void releaseEntitySkin(Entity* entity) = 0;
    virtual void playRecord(const std::string& s, const std::string& displayName, int i, int j, int k) = 0;
    virtual void doNothingWithTileEntity(int i, int j, int k, TileEntity* tileentity) = 0;
    virtual void playAuxSFX(EntityPlayer* entityplayer, int i, int j, int k, int l, int i1) = 0;
};

} // namespace RevisionEngine

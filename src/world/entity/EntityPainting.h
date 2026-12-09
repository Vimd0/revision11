#pragma once

#include "world/entity/EntityHanging.h"
#include "client/renderer/entity/EnumArt.h"

namespace RevisionEngine
{

class EntityLightningBolt;

// A hanging entity that picks a random artwork
// that attempts to fit on the wall it is placed on.
class EntityPainting : public EntityHanging
{
public:
    EntityPainting(World* world);
    EntityPainting(World* world, int x, int y, int z, int direction);
    EntityPainting(World* world, int x, int y, int z, int direction, const std::string& artTitle);

    const std::string getEntityString() override;

    EnumArt art;

    int getWidthPixels() const override;
    int getHeightPixels() const override;
    void dropItemStack() override;

protected:
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;
};

} // namespace RevisionEngine

#pragma once

#include "world/entity/animal/EntityCow.h"

namespace RevisionEngine
{

class EntityMooshroom : public EntityCow
{
public:
    explicit EntityMooshroom(World* world);

    const std::string getEntityString() override;
    bool interact(EntityPlayer* entityplayer) override;

protected:
    EntityAnimal* spawnBabyAnimal(EntityAnimal* mate) override;
};

} // namespace RevisionEngine

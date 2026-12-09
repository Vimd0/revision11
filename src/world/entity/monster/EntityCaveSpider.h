#pragma once

#include "world/entity/monster/EntitySpider.h"

namespace RevisionEngine
{

// Small, fast spider that poisons on hit.
class EntityCaveSpider : public EntitySpider
{
public:
    explicit EntityCaveSpider(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool attackEntityAsMob(Entity* entity) override;
    float spiderScaleAmount() override;
};

} // namespace RevisionEngine

#pragma once

#include "world/entity/monster/EntitySpider.h"

namespace RevisionEngine
{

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

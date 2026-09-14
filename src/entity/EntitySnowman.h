#pragma once

#include "entity/EntitySnowmanBase.h"

namespace RevisionEngine
{

class EntityPlayer;

class EntitySnowman : public EntitySnowmanBase
{
public:
    explicit EntitySnowman(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onLivingUpdate() override;
    std::string getEntityTexture() override;

protected:
    void entityInit() override;
    void attackEntity(Entity* entity, float f) override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;
};

} // namespace RevisionEngine

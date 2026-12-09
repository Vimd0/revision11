#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class ModelSnowMan;

class RenderSnowMan : public RenderLiving
{
public:
    RenderSnowMan();

protected:
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;
    void renderEquippedItems(EntityLiving* entityliving, float f) override;

private:
    ModelSnowMan* snowmanModel;
};

} // namespace RevisionEngine

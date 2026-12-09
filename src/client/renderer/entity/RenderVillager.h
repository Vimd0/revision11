#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;

class RenderVillager : public RenderLiving
{
public:
    RenderVillager();

protected:
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;
    void preRenderCallback(EntityLiving* entityliving, float f) override;
};

} // namespace RevisionEngine

#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;

class RenderSpider : public RenderLiving
{
public:
    RenderSpider();

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;
    float getDeathMaxRotation(EntityLiving* entityliving) override;
};

} // namespace RevisionEngine

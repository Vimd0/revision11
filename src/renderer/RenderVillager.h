#pragma once

#include "renderer/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class ModelBiped;

class RenderVillager : public RenderLiving
{
public:
    RenderVillager();

protected:
    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void renderModel(EntityLiving* entityliving, float f, float f1, float f2, float f3, float f4, float f5) override;
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;
    void preRenderCallback(EntityLiving* entityliving, float f) override;

private:
    ModelBiped* modelBiped;
};

} // namespace RevisionEngine

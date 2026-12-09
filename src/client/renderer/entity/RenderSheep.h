#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class EntitySheep;
class ModelBase;

// Draws a sheep with the shorn body and the wool pass, tinted by the fleece colour.
class RenderSheep : public RenderLiving
{
public:
    RenderSheep(ModelBase* modelbase, ModelBase* modelbase1, float f);

    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

protected:
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;

private:
    void func_40271_a(EntitySheep* entitysheep, double d, double d1, double d2, float f, float f1);
    int setWoolColorAndRender(EntitySheep* entitysheep, int i, float f);
};

} // namespace RevisionEngine


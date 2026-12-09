#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class EntityWolf;
class ModelBase;

// Draws a wolf with its tail, collar and sitting pose.
class RenderWolf : public RenderLiving
{
public:
    RenderWolf();

    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

protected:
    float func_25004_a(EntityWolf* entitywolf, float f);
    void func_25006_b(EntityWolf* entitywolf, float f);
    void preRenderCallback(EntityLiving* entityliving, float f) override;
    float handleRotationFloat(EntityLiving* entityliving, float f) override;

private:
    void renderWolf(EntityWolf* entitywolf, double d, double d1, double d2, float f, float f1);
};

} // namespace RevisionEngine

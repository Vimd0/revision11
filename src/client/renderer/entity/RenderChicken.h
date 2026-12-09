#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityChicken;
class EntityLiving;
class ModelBase;

// Draws a chicken with the wing flap animation.
class RenderChicken : public RenderLiving
{
public:
    RenderChicken();

    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

protected:
    float getWingRotation(EntityChicken* entitychicken, float f);
    float handleRotationFloat(EntityLiving* entityliving, float f) override;

private:
    void renderChicken(EntityChicken* entitychicken, double d, double d1, double d2, float f, float f1);
};

} // namespace RevisionEngine

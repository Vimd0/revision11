#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class EntityPig;
class ModelBase;

// Draws a pig with the saddle overlay when it is saddled.
class RenderPig : public RenderLiving
{
public:
    RenderPig();

    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

protected:
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;

private:
    void func_40286_a(EntityPig* entitypig, double d, double d1, double d2, float f, float f1);
    int renderSaddledPig(EntityPig* entitypig, int i, float f);
};

} // namespace RevisionEngine


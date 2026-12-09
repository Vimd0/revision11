#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class EntityMooshroom;
class ModelBase;
class ModelCowBeta;

// Draws a mooshroom with its mushrooms.
class RenderMooshroom : public RenderLiving
{
public:
    RenderMooshroom(ModelBase* modelbase, float f);

    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

protected:
    void renderEquippedItems(EntityLiving* entityliving, float f) override;

private:
    void func_40273_a(EntityMooshroom* entitymooshroom, double d, double d1, double d2, float f, float f1);
    void func_40272_a(EntityMooshroom* entitymooshroom, float f);

    ModelBase* javaModel;
    ModelCowBeta* betaModel;
};

} // namespace RevisionEngine


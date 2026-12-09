#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityCow;
class EntityLiving;
class ModelBase;
class ModelCowBeta;

// Draws a cow with either the Java model or the beta cow model.
class RenderCow : public RenderLiving
{
public:
    RenderCow();

    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    void renderCow(EntityCow* entitycow, double d, double d1, double d2, float f, float f1);

    ModelBase* javaModel;
    ModelCowBeta* betaModel;
};

} // namespace RevisionEngine


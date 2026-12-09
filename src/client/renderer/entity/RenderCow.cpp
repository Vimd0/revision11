#include "client/renderer/entity/RenderCow.h"

#include "world/entity/animal/EntityCow.h"
#include "client/model/ModelBase.h"
#include "client/model/ModelCow.h"
#include "util/EnvironmentMode.h"
#include "world/level/World.h"

namespace RevisionEngine
{

RenderCow::RenderCow() : RenderLiving(new ModelCow(), 0.7f), javaModel(mainModel), betaModel(new ModelCowBeta())
{
}

void RenderCow::renderCow(EntityCow* entitycow, double d, double d1, double d2, float f, float f1)
{
    const bool betaTerrain = util::EnvironmentMode::isBetaTerrain();
    mainModel = (util::EnvironmentMode::isBeta() || betaTerrain) ? betaModel : javaModel;
    RenderLiving::doRenderLiving(entitycow, d, d1, d2, f, f1);
}

void RenderCow::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    renderCow(static_cast<EntityCow*>(entityliving), d, d1, d2, f, f1);
}

void RenderCow::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderCow(static_cast<EntityCow*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine


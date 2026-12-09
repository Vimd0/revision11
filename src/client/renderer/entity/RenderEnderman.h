#pragma once

#include "client/renderer/entity/RenderLiving.h"
#include "util/Random.h"

namespace RevisionEngine
{

class EntityEnderman;
class ModelEnderman;

// Draws an enderman with glowing eyes and any carried block.
class RenderEnderman : public RenderLiving
{
public:
    RenderEnderman();

protected:
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void renderEquippedItems(EntityLiving* entityliving, float f) override;
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;

private:
    ModelEnderman* endermanModel;
    RevisionEngine::util::Random rnd;
    void renderEnderman(EntityEnderman* entityenderman, double d, double d1, double d2, float f, float f1);
    void renderCarrying(EntityEnderman* entityenderman, float f);
    int renderEyes(EntityEnderman* entityenderman, int i, float f);
};

} // namespace RevisionEngine

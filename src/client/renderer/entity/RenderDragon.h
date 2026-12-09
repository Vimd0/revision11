#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class Entity;
class EntityDragon;
class EntityLiving;
class ModelDragon;

// Extends RenderLiving with the dragon-specific body rotation (rotateDragonBody),
// the body-wave alpha pass (func_40280_a), the death-corruption pass
// (renderDragonDying), the healing beam (renderDragon), and the eye glow.
class RenderDragon : public RenderLiving
{
public:
    RenderDragon();

    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

    static EntityDragon* entityDragon;
    static int field_40284_d;

protected:
    int shouldRenderPass(EntityLiving* entityliving, int pass, float f) override;
    float getDeathMaxRotation(EntityLiving* entityliving) override;
    void renderModel(EntityLiving* entityliving, float f, float f1, float f2, float f3, float f4, float f5) override;
    void renderEquippedItems(EntityLiving* entityliving, float f) override;
    void rotateCorpse(EntityLiving* entityliving, float f, float f1, float f2) override;

    void renderDragon(EntityDragon* entitydragon, double d, double d1, double d2, float f, float f1);

private:
    void rotateDragonBody(EntityDragon* entitydragon, float f, float f1, float f2);
    void func_40280_a(EntityDragon* entitydragon, float f, float f1, float f2, float f3, float f4, float f5);
    void renderDragonDying(EntityDragon* entitydragon, float f);
    int func_40283_a(EntityDragon* entitydragon, int i, float f);

    ModelDragon* modelDragon;
};

} // namespace RevisionEngine

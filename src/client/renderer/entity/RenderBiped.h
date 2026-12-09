#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class ModelBiped;

// Renderer for humanoid entities with held items and armour.
class RenderBiped : public RenderLiving
{
public:
    RenderBiped(ModelBiped* modelbiped, float f);

protected:
    void doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1) override;
    void renderEquippedItems(EntityLiving* entityliving, float f) override;

    ModelBiped* modelBipedMain;
};

} // namespace RevisionEngine

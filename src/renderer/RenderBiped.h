#pragma once

#include "renderer/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class ModelBiped;

class RenderBiped : public RenderLiving
{
public:
    RenderBiped(ModelBiped* modelbiped, float f);

protected:
    void renderEquippedItems(EntityLiving* entityliving, float f) override;

    ModelBiped* modelBipedMain;
};

} // namespace RevisionEngine

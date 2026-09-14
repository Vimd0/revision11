#pragma once

#include "renderer/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class ModelBase;

class RenderGiantZombie : public RenderLiving
{
public:
    RenderGiantZombie(ModelBase* modelbase, float f, float f1);

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;

private:
    float scale;
};

} // namespace RevisionEngine

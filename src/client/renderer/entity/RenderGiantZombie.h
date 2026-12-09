#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class Entity;
class EntityGiantZombie;
class EntityLiving;
class ModelBase;

// Draws a giant zombie at its configured scale.
class RenderGiantZombie : public RenderLiving
{
public:
    RenderGiantZombie(ModelBase* modelbase, float f, float f1);

    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

    static EntityGiantZombie* entityGiant;

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;

private:
    float scale;
};

} // namespace RevisionEngine

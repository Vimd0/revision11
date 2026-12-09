#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class Entity;
class ModelBase;

class RenderEnderCrystal : public Render
{
public:
    RenderEnderCrystal();

    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    ModelBase* crystalModel;
};

} // namespace RevisionEngine

#pragma once

#include "renderer/Render.h"

namespace RevisionEngine
{

class EntityMinecart;
class ModelMinecart;

class RenderMinecart : public Render
{
public:
    RenderMinecart();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    void func_152_a(EntityMinecart* entityminecart, double d, double d1, double d2, float f, float f1);

    ModelMinecart* modelMinecart;
};

} // namespace RevisionEngine


#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityPainting;

class RenderPainting : public Render
{
public:
    RenderPainting();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    void func_159_a(EntityPainting* entitypainting, int i, int j, int k, int l);
    void func_160_a(EntityPainting* entitypainting, float f, float f1);
};

} // namespace RevisionEngine


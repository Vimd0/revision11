#pragma once

#include "renderer/Render.h"

namespace RevisionEngine
{

class RenderFireball : public Render
{
public:
    explicit RenderFireball(float scale);
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    float field_40295_a;
};

} // namespace RevisionEngine

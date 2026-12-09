#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

// Draws a fireball as a billboard item icon.
class RenderFireball : public Render
{
public:
    explicit RenderFireball(float scale, int icon = 46);
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    float field_40295_a;
    int field_40296_b;
};

} // namespace RevisionEngine

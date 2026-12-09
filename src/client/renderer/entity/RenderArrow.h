#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

// Draws a flying arrow in the world.
class RenderArrow : public Render
{
public:
    RenderArrow();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
};

} // namespace RevisionEngine

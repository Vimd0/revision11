#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

// Draws a falling sand or gravel block.
class RenderFallingSand : public Render
{
public:
    RenderFallingSand();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
};

} // namespace RevisionEngine

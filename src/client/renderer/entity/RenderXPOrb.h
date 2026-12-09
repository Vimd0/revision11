#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

// Draws an experience orb as a billboard icon.
class RenderXPOrb : public Render
{
public:
    RenderXPOrb();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
};

} // namespace RevisionEngine

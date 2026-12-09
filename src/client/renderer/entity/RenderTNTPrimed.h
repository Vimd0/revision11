#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

// Draws primed TNT with the flash that grows as the fuse burns.
class RenderTNTPrimed : public Render
{
public:
    RenderTNTPrimed();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
};

} // namespace RevisionEngine

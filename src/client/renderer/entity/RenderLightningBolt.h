#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

// Draws the lightning bolt as a stack of translucent ribbons.
class RenderLightningBolt : public Render
{
public:
    RenderLightningBolt();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
};

} // namespace RevisionEngine

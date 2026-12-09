#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class Tessellator;

// Draws a snowball or egg as a billboard item icon.
class RenderSnowball : public Render
{
public:
    explicit RenderSnowball(int itemIconIndex);
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    int itemIconIndex;
    void renderSnowballIcon(Tessellator& tessellator, int iconIndex);
};

} // namespace RevisionEngine

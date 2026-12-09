#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class RenderArrow : public Render
{
public:
    RenderArrow();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
};

} // namespace RevisionEngine

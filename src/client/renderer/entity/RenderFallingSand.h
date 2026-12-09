#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class RenderFallingSand : public Render
{
public:
    RenderFallingSand();
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
};

} // namespace RevisionEngine

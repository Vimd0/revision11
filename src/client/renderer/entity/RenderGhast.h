#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

// Draws a ghast with its scale animation.
class RenderGhast : public RenderLiving
{
public:
    RenderGhast();

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;
};

} // namespace RevisionEngine

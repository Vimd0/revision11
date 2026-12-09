#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

// Draws a magma cube with its squash and stretch.
class RenderMagmaCube : public RenderLiving
{
public:
    RenderMagmaCube();

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;
};

} // namespace RevisionEngine

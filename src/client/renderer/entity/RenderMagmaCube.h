#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class RenderMagmaCube : public RenderLiving
{
public:
    RenderMagmaCube();

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;
};

} // namespace RevisionEngine

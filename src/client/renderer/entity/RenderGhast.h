#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class RenderGhast : public RenderLiving
{
public:
    RenderGhast();

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;
};

} // namespace RevisionEngine

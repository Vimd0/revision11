#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;

// Draws a slime with its size scale and the translucent outer layer.
class RenderSlime : public RenderLiving
{
public:
    RenderSlime();

protected:
    void preRenderCallback(EntityLiving* entityliving, float f) override;
    int shouldRenderPass(EntityLiving* entityliving, int i, float f) override;
};

} // namespace RevisionEngine

#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

class EntityLiving;
class EntitySquid;

// Draws a squid with its tentacle rotation.
class RenderSquid : public RenderLiving
{
public:
    RenderSquid();

protected:
    void rotateCorpse(EntityLiving* entityliving, float f, float f1, float f2) override;
    float handleRotationFloat(EntityLiving* entityliving, float f) override;
};

} // namespace RevisionEngine

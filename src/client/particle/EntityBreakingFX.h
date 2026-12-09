#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

class Item;

// Item break particle that draws the item icon on its own texture layer.
class EntityBreakingFX : public EntityFX
{
public:
    EntityBreakingFX(World* world, double d, double d1, double d2, Item* item);
    EntityBreakingFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, Item* item);
    int getFXLayer() override;
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
};

} // namespace RevisionEngine

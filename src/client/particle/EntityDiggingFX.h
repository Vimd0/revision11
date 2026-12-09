#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

class Block;

// Block digging particle that samples the block texture for the given metadata and side.
class EntityDiggingFX : public EntityFX
{
public:
    EntityDiggingFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, Block* block, int i, int j);
    EntityDiggingFX* func_4041_a(int i, int j, int k);
    int getFXLayer() override;
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;

private:
    Block* blockInstance;
};

} // namespace RevisionEngine

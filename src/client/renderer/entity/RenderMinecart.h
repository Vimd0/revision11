#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityMinecart;
class ModelMinecart;
class RenderBlocks;

// Draws a minecart and the block or chest it carries.
class RenderMinecart : public Render
{
public:
    RenderMinecart();
    ~RenderMinecart() override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    void func_152_a(EntityMinecart* entityminecart, double d, double d1, double d2, float f, float f1);
    void renderBlockInMinecart(EntityMinecart* entityminecart, float f, Block* block, int i);

    ModelMinecart* modelMinecart;
    RenderBlocks* renderBlocksInstance;
};

} // namespace RevisionEngine


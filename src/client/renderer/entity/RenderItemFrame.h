#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine
{

class EntityItemFrame;
class RenderBlocks;

// Draws an item frame and the item or map it holds.
class RenderItemFrame : public Render
{
public:
    RenderItemFrame();
    ~RenderItemFrame() override;
    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;

private:
    void func_82404_a(EntityItemFrame* entityitemframe, double d, double d1, double d2, float f, float f1);
    void renderFrameItemAsBlock(EntityItemFrame* entityitemframe);
    void func_82402_b(EntityItemFrame* entityitemframe);

    RenderBlocks* renderBlocksInstance;
    int field_94147_f; // "itemframe_back" icon tile (terrain.png index)
};

} // namespace RevisionEngine

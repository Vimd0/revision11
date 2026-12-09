#pragma once

#include "client/renderer/RenderBlocks.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class Block;
class EntityLiving;
class ItemStack;
class MapItemRenderer;
class RenderEngine;
class Tessellator;

// Draws the held item, the first-person hand and the overlays of the local player.
class ItemRenderer
{
public:
    ItemRenderer(client::Minecraft* minecraft);
    ~ItemRenderer();

    static void renderItemIn2D(Tessellator& tessellator, float u0, float v0, float u1, float v1, int sheetWidth, int sheetHeight, float thickness, bool smoothUv = false);
    static void renderGlintBox(RenderEngine* renderengine, RenderBlocks* renderblocks, Block* block, int damage);

    void renderItem(EntityLiving* entityliving, ItemStack* itemstack, int i);
    void renderItemInFirstPerson(float f);
    void renderOverlays(float f);
    void updateEquippedItem();
    void func_9449_b();
    void func_9450_c();

    RenderBlocks renderBlocksInstance;
    ItemStack* itemToRender;
    float equippedProgress;
    float prevEquippedProgress;
    client::Minecraft* mc;
    int field_20099_f;
    MapItemRenderer* mapItemRenderer;

private:
    void setItemToRender(ItemStack* stack);
    static bool sameRenderStack(ItemStack* first, ItemStack* second);
    void renderInsideOfBlock(float f, int i);
    void renderWarpedTextureOverlay(float f);
    void renderFireInFirstPerson(float f);
};

} // namespace RevisionEngine


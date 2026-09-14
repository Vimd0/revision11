#pragma once

#include "renderer/RenderBlocks.h"

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class EntityLiving;
class ItemStack;
class MapItemRenderer;
class Tessellator;

class ItemRenderer
{
public:
    ItemRenderer(client::Minecraft* minecraft);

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
    void func_40686_a(Tessellator& tessellator, float f, float f1, float f2, float f3);
    void renderInsideOfBlock(float f, int i);
    void renderWarpedTextureOverlay(float f);
    void renderFireInFirstPerson(float f);
};

} // namespace RevisionEngine


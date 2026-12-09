#pragma once

#include "client/renderer/Render.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class EntityItem;
class FontRenderer;
class ItemStack;
class RenderBlocks;
class RenderEngine;
class Tessellator;

// Draws dropped items and the item icons in GUIs.
class RenderItem : public Render
{
public:
    RenderItem();
    static bool renderInFrame;

    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
    void doRenderItem(EntityItem* entityitem, double d, double d1, double d2, float f, float f1);

    void drawItemIntoGui(FontRenderer* fontrenderer, RenderEngine* renderengine, int itemID, int damage, int iconIndex, int x, int y, bool hotbarIcon = false);
    void renderItemIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y, bool hotbarIcon = false);
    void renderItemOverlayIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y, bool renderCount = true);
    void renderItemOverlayIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y, const std::string& altText);

    bool field_27004_a;
    float zLevel;
    float guiAlpha; // GUI icon alpha tint; 1.0 = opaque, scaled for HUD opacity.

private:
    void renderDroppedItem(EntityItem* entityitem, int iconIndex, int copyCount, float partialTicks, float r, float g, float b);
    void renderTexturedQuad(int i, int j, int k, int l, int i1, int j1);
    void renderQuad(Tessellator& tessellator, int i, int j, int k, int l, int i1);
    void func_40266_a(int seed, float x, float y, float w, float h, bool additive = false);

    RenderBlocks* renderBlocks;
    RevisionEngine::util::Random* random;
};

} // namespace RevisionEngine


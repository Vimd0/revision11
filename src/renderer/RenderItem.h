#pragma once

#include "renderer/Render.h"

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

class RenderItem : public Render
{
public:
    RenderItem();
    static bool renderInFrame;

    void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) override;
    void doRenderItem(EntityItem* entityitem, double d, double d1, double d2, float f, float f1);

    void drawItemIntoGui(FontRenderer* fontrenderer, RenderEngine* renderengine, int itemID, int damage, int iconIndex, int x, int y);
    void renderItemIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y);
    void renderItemOverlayIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y);
    void renderItemOverlayIntoGUI(FontRenderer* fontrenderer, RenderEngine* renderengine, ItemStack* itemstack, int x, int y, const std::string& altText);

    bool field_27004_a;
    float zLevel;

private:
    void renderDroppedItem(EntityItem* entityitem, int iconIndex, int copyCount, float partialTicks, float r, float g, float b);
    void renderTexturedQuad(int i, int j, int k, int l, int i1, int j1);
    void renderQuad(Tessellator& tessellator, int i, int j, int k, int l, int i1);
    void func_40266_a(int seed, int x, int y, int w, int h);
    void func_40267_a(int i, int j);

    RenderBlocks* renderBlocks;
    RevisionEngine::util::Random* random;
};

} // namespace RevisionEngine


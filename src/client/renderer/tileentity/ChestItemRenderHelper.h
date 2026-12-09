#pragma once

namespace RevisionEngine
{

class Block;
class TileEntityChest;

// Draws a chest as an item and keeps the temporary tile entity it needs.
class ChestItemRenderHelper
{
public:
    static ChestItemRenderHelper* instance;

    ChestItemRenderHelper();
    void func_35609_a(Block* block, int i, float f, float alpha = 1.0f);
    float getItemAlpha() const;

private:
    TileEntityChest* field_35610_b;
    float itemAlpha;
};

} // namespace RevisionEngine


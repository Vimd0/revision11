#pragma once

namespace RevisionEngine
{

class Block;
class TileEntityChest;

class ChestItemRenderHelper
{
public:
    static ChestItemRenderHelper* instance;

    ChestItemRenderHelper();
    void func_35609_a(Block* block, int i, float f);

private:
    TileEntityChest* field_35610_b;
};

} // namespace RevisionEngine


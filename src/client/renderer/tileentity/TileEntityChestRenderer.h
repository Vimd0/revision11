#pragma once

#include "client/renderer/tileentity/TileEntitySpecialRenderer.h"

namespace RevisionEngine
{

class ModelChest;
class TileEntity;
class TileEntityChest;

// Draws a single chest or a double chest with the lid animation.
class TileEntityChestRenderer : public TileEntitySpecialRenderer
{
public:
    TileEntityChestRenderer();

    void func_35376_a(TileEntityChest* tileentitychest, double d, double d1, double d2, float f);
    void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f) override;

private:
    ModelChest* field_35377_b;
    ModelChest* field_35378_c;
};

} // namespace RevisionEngine


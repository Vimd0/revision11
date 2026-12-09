#pragma once

#include "client/renderer/tileentity/TileEntitySpecialRenderer.h"

namespace RevisionEngine
{

class ModelBook;
class TileEntity;
class TileEntityEnchantmentTable;

// draws the floating, wobbling book above the table using the interpolated
// table animation state.
class RenderEnchantmentTable : public TileEntitySpecialRenderer
{
public:
    RenderEnchantmentTable();

    void func_40449_a(TileEntityEnchantmentTable* tileentityenchantmenttable, double d, double d1, double d2, float f);
    void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f) override;

private:
    ModelBook* field_40450_a;
};

} // namespace RevisionEngine


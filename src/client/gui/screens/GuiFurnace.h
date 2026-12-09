#pragma once
#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class InventoryPlayer;
class TileEntityFurnace;

// Furnace inventory screen with progress and flame indicators.
class GuiFurnace : public GuiContainer
{
public:
    GuiFurnace(InventoryPlayer* inventoryplayer, TileEntityFurnace* tileentityfurnace);

protected:
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;
    void drawGuiContainerBackgroundLayer(float f, int i, int j) override;

private:
    TileEntityFurnace* furnaceInventory;
};

} // namespace RevisionEngine

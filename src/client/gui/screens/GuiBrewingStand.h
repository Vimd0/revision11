#pragma once
#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class InventoryPlayer;
class TileEntityBrewingStand;

// Brewing stand inventory screen.
class GuiBrewingStand : public GuiContainer
{
public:
    GuiBrewingStand(InventoryPlayer* inventoryplayer, TileEntityBrewingStand* tileentitybrewingstand);

protected:
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;
    void drawGuiContainerBackgroundLayer(float f, int i, int j) override;

private:
    TileEntityBrewingStand* brewingStandInventory;
};

} // namespace RevisionEngine

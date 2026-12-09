#pragma once
#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class InventoryPlayer;
class TileEntityDispenser;

// Dispenser inventory screen.
class GuiDispenser : public GuiContainer
{
public:
    GuiDispenser(InventoryPlayer* inventoryplayer, TileEntityDispenser* tileentitydispenser);

protected:
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;
    void drawGuiContainerBackgroundLayer(float f, int i, int j) override;
};

} // namespace RevisionEngine

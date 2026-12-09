#pragma once
#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class IInventory;

// Chest and other container inventory screen.
class GuiChest : public GuiContainer
{
public:
    GuiChest(IInventory* iinventory, IInventory* iinventory1);

protected:
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;
    void drawGuiContainerBackgroundLayer(float f, int i, int j) override;

private:
    IInventory* upperChestInventory;
    IInventory* lowerChestInventory;
    int inventoryRows;
};

} // namespace RevisionEngine

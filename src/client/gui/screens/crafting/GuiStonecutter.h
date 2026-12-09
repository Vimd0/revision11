#pragma once

#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class InventoryPlayer;
class World;

// Stonecutter screen for stone crafting recipes.
class GuiStonecutter : public GuiContainer
{
public:
    GuiStonecutter(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k);

    void drawGuiContainerBackgroundLayer(float partialTicks, int mouseX, int mouseY) override;
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;
};

} // namespace RevisionEngine

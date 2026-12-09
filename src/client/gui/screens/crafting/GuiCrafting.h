#pragma once

#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class InventoryPlayer;
class World;

// Crafting table screen.
class GuiCrafting : public GuiContainer
{
public:
    GuiCrafting(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k);

    void drawGuiContainerBackgroundLayer(float partialTicks, int mouseX, int mouseY) override;
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;
};

} // namespace RevisionEngine

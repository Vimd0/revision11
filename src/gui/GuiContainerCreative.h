#pragma once

#include "gui/GuiContainer.h"

namespace RevisionEngine
{

class EntityPlayer;
class InventoryBasic;

class GuiContainerCreative : public GuiContainer
{
public:
    explicit GuiContainerCreative(EntityPlayer* entityplayer);

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void handleMouseInput() override;

    static InventoryBasic* getInventory();

protected:
    void handleMouseClick(Slot* slot, int slotId, int mouseButton, bool shift) override;
    void drawGuiContainerBackgroundLayer(float partialTicks, int mouseX, int mouseY) override;
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;

private:
    float currentScroll;
    bool isScrolling;
    bool wasClicking;
};

} // namespace RevisionEngine


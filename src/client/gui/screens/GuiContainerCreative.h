#pragma once

#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class EntityPlayer;
class InventoryBasic;

// Creative inventory screen with item tabs and search.
class GuiContainerCreative : public GuiContainer
{
public:
    explicit GuiContainerCreative(EntityPlayer* entityplayer);

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void handleMouseInput() override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    void scrollScreen(float amount) override;

    static InventoryBasic* getInventory();

protected:
    void handleMouseClick(Slot* slot, int slotId, int mouseButton, bool shift) override;
    void drawGuiContainerBackgroundLayer(float partialTicks, int mouseX, int mouseY) override;
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;

private:
    float currentScroll;
    bool isScrolling;
    bool wasClicking;
    bool touchScrolling = false;
    void updateCreativeScroll(int mouseY);
    bool isCreativeSliderHit(int mouseX, int mouseY) const;
};

} // namespace RevisionEngine


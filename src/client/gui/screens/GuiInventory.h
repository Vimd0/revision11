#pragma once

#include "client/gui/GuiContainer.h"

namespace RevisionEngine
{

class EntityPlayer;

// Player inventory and crafting screen.
class GuiInventory : public GuiContainer
{
public:
    explicit GuiInventory(EntityPlayer* entityplayer, bool forceSurvival = false);

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void drawGuiContainerBackgroundLayer(float partialTicks, int mouseX, int mouseY) override;
    void drawGuiContainerForegroundLayer(int mouseX, int mouseY) override;

private:
    void func_40218_g();

    EntityPlayer* player;
    float mouseX_f;
    float mouseY_f;
    bool forceSurvival;
};

} // namespace RevisionEngine

#pragma once

#include "client/gui/GuiScreen.h"
#include <string>

namespace RevisionEngine
{

class GuiSlotStatsGeneral;
class GuiSlotStatsItem;
class GuiSlotStatsBlock;
class GuiSlot;
class StatFileWriter;
class Tessellator;

// Statistics screen with general, block and item tabs.
class GuiStats : public GuiScreen
{
public:
    GuiStats(GuiScreen* guiscreen, StatFileWriter* statfilewriter);

    void initGui() override;
    void actionPerformed(GuiButton* guibutton) override;
    void drawScreen(int i, int j, float f) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void scrollScreen(float amount) override;

    void drawItemSprite(int i, int j, int k);
    void drawButtonBackground(int i, int j);
    void drawSprite(int i, int j, int k, int l);

    static client::Minecraft* getMinecraft(GuiStats* guistats);
    static FontRenderer* getFontRenderer1(GuiStats* guistats);
    static StatFileWriter* getStatsFileWriter(GuiStats* guistats);
    static void drawStringSt(GuiStats* guistats, FontRenderer* fontrenderer, const std::string& s, int x, int y, int color);
    static void drawSpriteSt(GuiStats* guistats, int i, int j, int k, int l);
    static void drawGradientRectSt(GuiStats* guistats, int i, int j, int k, int l, int i1, int j1);
    static void drawItemSpriteSt(GuiStats* guistats, int i, int j, int k);

    GuiScreen* parentGui;
    std::string statsTitle;

private:
    void addHeaderButtons();

    GuiSlotStatsGeneral* slotGeneral;
    GuiSlotStatsItem* slotItem;
    GuiSlotStatsBlock* slotBlock;
    StatFileWriter* statFileWriter;
    GuiSlot* selectedSlot;
};

} // namespace RevisionEngine

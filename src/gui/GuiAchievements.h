#pragma once

#include "GuiScreen.h"

namespace RevisionEngine
{

class StatFileWriter;
class Achievement;

class GuiAchievements : public GuiScreen
{
public:
    GuiAchievements(StatFileWriter* statfilewriter);

    void initGui() override;
    void actionPerformed(GuiButton* guibutton) override;
    void keyTyped(const std::string& c, int i) override;
    void drawScreen(int i, int j, float f) override;
    void updateScreen() override;
    bool doesGuiPauseGame() override;

private:
    void func_27110_k();
    void genAchievementBackground(int i, int j, float f);

    int achievementsPaneWidth;
    int achievementsPaneHeight;
    int mouseX;
    int mouseY;
    double field_27116_m;
    double field_27115_n;
    double guiMapX;
    double guiMapY;
    double field_27112_q;
    double field_27111_r;
    int isMouseButtonDown;
    StatFileWriter* statFileWriter;

    static int guiMapTop;
    static int guiMapLeft;
    static int guiMapBottom;
    static int guiMapRight;
};

} // namespace RevisionEngine

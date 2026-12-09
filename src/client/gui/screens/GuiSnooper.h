#pragma once

#include "client/gui/GuiScreen.h"

#include <string>
#include <vector>

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class GuiSnooperList;

// Screen that lists the data the game may send to Mojang.
class GuiSnooper : public GuiScreen
{
public:
    GuiSnooper(GuiScreen* parent, util::GameSettings* gamesettings);
    ~GuiSnooper() override;

    void initGui() override;
    void actionPerformed(GuiButton* guibutton) override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void scrollScreen(float amount) override;

    // Accessed by GuiSnooperList (Java synthetic accessors).
    const std::vector<std::string>& getSnooperLines() const { return field_74098_c; }
    const std::vector<std::string>& getSnooperValues() const { return field_74096_d; }

private:
    void collectSnooperStats();

    GuiScreen* snooperGuiScreen;
    util::GameSettings* snooperGameSettings;
    std::vector<std::string> field_74098_c;
    std::vector<std::string> field_74096_d;
    std::string snooperTitle;
    std::vector<std::string> field_74101_n;
    GuiSnooperList* snooperList;
    GuiButton* buttonAllowSnooping;
};

} // namespace RevisionEngine

#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine::util
{
    enum class EnumOptions;
    class GameSettings;
}

namespace RevisionEngine
{

// Options menu that links to the settings screens.
class GuiOptions : public GuiScreen
{
public:
    GuiOptions(GuiScreen* parent, util::GameSettings* gamesettings);
    ~GuiOptions() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void actionPerformed(GuiButton* button) override;

private:
    GuiScreen* parentScreen;
    std::string screenTitle;
    util::GameSettings* options;
};

} // namespace RevisionEngine


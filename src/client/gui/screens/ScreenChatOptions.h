#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

// Chat display settings screen.
class ScreenChatOptions : public GuiScreen
{
public:
    ScreenChatOptions(GuiScreen* parent, util::GameSettings* settings);
    ~ScreenChatOptions() = default;

    void initGui() override;
    void actionPerformed(GuiButton* button) override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

private:
    GuiScreen* theGuiScreen;
    util::GameSettings* theSettings;
    std::string theChatOptions;
    std::string field_82268_n;
    int field_82269_o;
};

} // namespace RevisionEngine

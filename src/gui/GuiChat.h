#pragma once

#include "GuiScreen.h"

#include <string>

namespace RevisionEngine
{

// Shown when the player presses the chat key; renders a semi-transparent
// text bar at the bottom of the screen and handles message input/send.
class GuiChat : public GuiScreen
{
public:
    GuiChat();
    ~GuiChat() = default;

    void initGui() override;
    void onGuiClosed() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void keyTyped(char c, int keyCode) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;

private:
    std::string message;
    int updateCounter;

protected:
    // Used by GuiSleepMP (which extends GuiChat) to read/clear the message.
    const std::string& getMessage() const { return message; }
    void setMessage(const std::string& s)
    {
        message = s;
    }
    void clearMessage()
    {
        message.clear();
    }
};

} // namespace RevisionEngine


#pragma once

#include "client/gui/GuiScreen.h"
#include "client/gui/components/GuiTextField.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

// Shown when the player presses the chat key; renders a semi-transparent
// text bar at the bottom of the screen and handles message input/send.
class GuiChat : public GuiScreen
{
public:
    GuiChat();
    explicit GuiChat(const std::string& defaultText);
    explicit GuiChat(bool pauseGame);
    ~GuiChat() override;

    void initGui() override;
    void onGuiClosed() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void keyTyped(const std::string& c, int keyCode) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void handleMouseInput() override;
    void scrollScreen(float amount) override;
    void actionPerformed(GuiButton* button) override;
    void confirmClicked(bool flag, int id) override;
    bool doesGuiPauseGame() override;
    bool keyboardPansScreen() const override { return true; }

private:
    GuiTextField* inputField;
    GuiButton* buttonSend;
    bool pauseGame;

    bool completing;
    std::vector<std::string> completionOptions;
    int completionIndex;
    std::string lastCandidate;

    std::string defaultInputFieldText;

    int sentHistoryCursor;
    std::string field_73898_b;

    std::string clickedURI;

    void completePlayerName();
    std::vector<std::string> gatherPlayerNames() const;
    void getSentHistory(int amount);
    void sendMessageAndExit();
    void func_73896_a(const std::string& uri);

};

} // namespace RevisionEngine

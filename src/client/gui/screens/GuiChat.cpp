#include "client/gui/screens/GuiChat.h"

#include "client/gui/screens/ChatAllowedCharacters.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/ChatClickData.h"
#include "client/gui/screens/GuiConfirmOpenLink.h"
#include "network/command/CommandBase.h"
#include "network/command/ServerCommandManager.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/screens/GuiIngame.h"
#include "client/GameSettings.h"
#include "util/Utf8.h"
#include "world/level/World.h"

#include "client/Minecraft.h"

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#include <algorithm>
#include <cmath>

namespace RevisionEngine
{

GuiChat::GuiChat() : inputField(nullptr), buttonSend(nullptr), pauseGame(true), completing(false), completionIndex(0), defaultInputFieldText(""), sentHistoryCursor(-1), clickedURI("")
{
}

GuiChat::GuiChat(const std::string& defaultText) : inputField(nullptr), buttonSend(nullptr), pauseGame(true), completing(false), completionIndex(0), defaultInputFieldText(defaultText), sentHistoryCursor(-1), clickedURI("")
{
}

GuiChat::GuiChat(bool pauseGame) : inputField(nullptr), buttonSend(nullptr), pauseGame(pauseGame), completing(false), completionIndex(0), defaultInputFieldText(""), sentHistoryCursor(-1), clickedURI("")
{
}

GuiChat::~GuiChat()
{
    delete inputField;
    inputField = nullptr;
}

void GuiChat::initGui()
{
    const std::string previousText = inputField != nullptr ? inputField->getText() : defaultInputFieldText;
    delete inputField;
    if (mc != nullptr && mc->gameSettings != nullptr && mc->gameSettings->touchscreen)
    {
        const int sendWidth = 40;
        const int sendHeight = 20;
        const int sendX = width - sendWidth;
        const int sendY = height - sendHeight;
        const int fieldWidth = std::max(1, sendX - 6);
        inputField = new GuiTextField(this, fontRenderer, 4, height - 12, fieldWidth, 12, previousText);
        inputField->setEnableBackgroundDrawing(false);
        buttonSend = new GuiButton(100, sendX, sendY, sendWidth, sendHeight, "Send");
        controlList.push_back(buttonSend);
    }
    else
    {
        inputField = new GuiTextField(this, fontRenderer, 4, height - 12, width - 4, 12, previousText);
        inputField->setEnableBackgroundDrawing(false);
        buttonSend = nullptr;
    }
    inputField->setMaxStringLength(100);
    inputField->setFocused(true);
    inputField->setCanLoseFocus(false);

    completing = false;
    completionOptions.clear();
    completionIndex = 0;
    lastCandidate.clear();

    sentHistoryCursor = mc->ingameGUI->getSentHistorySize();
    if (previousText.empty() && !defaultInputFieldText.empty())
    {
        inputField->setText(defaultInputFieldText);
    }
}

void GuiChat::onGuiClosed()
{
    if (inputField != nullptr)
    {
        inputField->setFocused(false);
    }
    if (mc->ingameGUI != nullptr)
    {
        mc->ingameGUI->resetScroll();
    }
}

bool GuiChat::doesGuiPauseGame()
{
    return pauseGame;
}

void GuiChat::updateScreen()
{
    inputField->updateCursorCounter();
}

void GuiChat::keyTyped(const std::string& c, int i)
{
    if (i == 15) // Tab
    {
        completePlayerName();
    }
    else
    {
        completing = false; // Java: field_73897_d = false
    }
    if (i == 1)
    {
        mc->displayGuiScreen(nullptr);
        return;
    }
    if (i == 28)
    {
        sendMessageAndExit();
        return;
    }
    if (i == 200) // Up
    {
        getSentHistory(-1);
    }
    else if (i == 208) // Down
    {
        getSentHistory(1);
    }
    else if (i == 201) // Page up
    {
        mc->ingameGUI->scroll(mc->ingameGUI->getVisibleLineCount() - 1);
    }
    else if (i == 209) // Page down
    {
        mc->ingameGUI->scroll(-mc->ingameGUI->getVisibleLineCount() + 1);
    }
    else
    {
        // Java: everything else (characters, backspace, left/right, home/end,
        // delete, clipboard shortcuts) goes through the text field.
        inputField->textboxKeyTyped(c, i);
    }
}

void GuiChat::handleMouseInput()
{
    // Java GuiChat.handleMouseInput: wheel scrolls the chat; each notch is
    // worth 7 lines unless shift is held.
    GuiScreen::handleMouseInput();
    int wheel = mc->getMouseDWheel();
    if (wheel != 0)
    {
        if (wheel > 1)
        {
            wheel = 1;
        }
        if (wheel < -1)
        {
            wheel = -1;
        }
        const bool shiftDown = (SDL_GetModState() & KMOD_SHIFT) != 0;
        if (!shiftDown)
        {
            wheel *= 7;
        }
        mc->ingameGUI->scroll(wheel);
    }
}

void GuiChat::scrollScreen(float amount)
{
    const int lines = static_cast<int>(std::lround(amount * 7.0f));
    if (lines != 0)
    {
        mc->ingameGUI->scroll(lines);
    }
}

void GuiChat::getSentHistory(int par1)
{
    // Java GuiChat.getSentHistory: walks the sent-message history with
    // Up/Down, stashing the in-progress text at the boundary.
    int var2 = sentHistoryCursor + par1;
    const int var3 = mc->ingameGUI->getSentHistorySize();

    if (var2 < 0)
    {
        var2 = 0;
    }
    if (var2 > var3)
    {
        var2 = var3;
    }
    if (var2 == sentHistoryCursor)
    {
        return;
    }

    if (var2 == var3)
    {
        sentHistoryCursor = var3;
        inputField->setText(field_73898_b);
    }
    else
    {
        if (sentHistoryCursor == var3)
        {
            field_73898_b = inputField->getText();
        }
        inputField->setText(mc->ingameGUI->getSentMessages()[static_cast<std::size_t>(var2)]);
        sentHistoryCursor = var2;
    }
}

void GuiChat::drawScreen(int mouseX, int mouseY, float f)
{
    drawRect(2, height - 14, width - 2, height - 2, 0x80000000);
    inputField->drawTextBox();
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

void GuiChat::sendMessageAndExit()
{
    std::string trimmed = inputField->getText();
    auto start = trimmed.find_first_not_of(" \t\r\n");
    auto end = trimmed.find_last_not_of(" \t\r\n");
    if (start != std::string::npos)
    {
        trimmed = trimmed.substr(start, end - start + 1);
    }
    if (!trimmed.empty())
    {
        mc->ingameGUI->addToSentMessages(trimmed);
        RevisionEngine::EntityPlayerSP* sp = dynamic_cast<RevisionEngine::EntityPlayerSP*>(mc->thePlayer);
        if (sp != nullptr)
        {
            sp->sendChatMessage(trimmed);
        }
    }
    mc->displayGuiScreen(nullptr);
}

void GuiChat::actionPerformed(GuiButton* button)
{
    if (button != nullptr && button == buttonSend)
    {
        sendMessageAndExit();
    }
}

void GuiChat::completePlayerName()
{
    std::string word;
    std::string prefix;
    bool wordIsCommand = false;
    if (!completing)
    {
        const int cursor = inputField->getCursorPosition();
        prefix = inputField->getText().substr(0, static_cast<std::size_t>(cursor));
        std::size_t lastSpace = prefix.find_last_of(" \t");
        const std::size_t wordStart = lastSpace == std::string::npos ? 0 : lastSpace + 1;
        word = prefix.substr(wordStart);
        wordIsCommand = wordStart == 0;

        std::vector<std::string> options;
        if (wordIsCommand && !word.empty() && word[0] == '/' && client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->getCommandManager() != nullptr && mc->thePlayer != nullptr)
        {
            options = client::Minecraft::theMinecraft->getCommandManager()->getPossibleCommands(mc->thePlayer, word.substr(1));
        }
        for (const std::string& name : gatherPlayerNames())
        {
            if (std::find(options.begin(), options.end(), name) == options.end())
            {
                options.push_back(name);
            }
        }

        options.erase(std::remove_if(options.begin(), options.end(), [&word](const std::string& option) {return !CommandBase::doesStringStartWith(word, option);}), options.end());
        std::sort(options.begin(), options.end());

        if (options.empty())
        {
            return;
        }
        completionOptions = options;
        completionIndex = 0;
        completing = true;
        inputField->deleteFromCursor(cursor - utf8::codePointCount(inputField->getText(), 0, static_cast<std::size_t>(wordStart)));
    }
    else
    {
        if (completionIndex >= static_cast<int>(completionOptions.size()))
        {
            completionIndex = 0;
        }
    }

    if (completionOptions.size() > 1)
    {
        // Java lists all candidates once (", "-delimited) in chat.
        std::string joined;
        for (const std::string& option : completionOptions)
        {
            if (!joined.empty())
            {
                joined += ", ";
            }
            joined += option;
        }
        if (mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->addChatMessage(joined);
        }
    }

    const std::string& candidate = completionOptions[static_cast<std::size_t>(completionIndex % completionOptions.size())];
    completionIndex++;

    // First Tab only: strip the word already typed before the caret so the
    // candidate lands in its place (Java pre-deletes it via deleteFromCursor).
    if (!completing)
    {
        completing = true;
        inputField->deleteFromCursor(-utf8::length(word));
    }
    else
    {
        inputField->deleteFromCursor(-utf8::length(lastCandidate));
    }
    lastCandidate = candidate;

    inputField->writeText(candidate);
}

std::vector<std::string> GuiChat::gatherPlayerNames() const
{
    std::vector<std::string> names;
    if (mc == nullptr || mc->theWorld == nullptr)
    {
        return names;
    }
    for (EntityPlayer* player : mc->theWorld->playerEntities)
    {
        if (player != nullptr && !player->username.empty())
        {
            names.push_back(player->username);
        }
    }
    return names;
}

void GuiChat::mouseClicked(int mouseX, int mouseY, int button)
{
    if (button == 0 && mc->gameSettings != nullptr && mc->gameSettings->touchscreen &&
        inputField != nullptr)
    {
        const bool onField = inputField->isMouseOver(mouseX, mouseY);
        // Leave the Send button alone: its action sends and closes the screen.
        const bool onSend = buttonSend != nullptr && buttonSend->isMouseOver(mouseX, mouseY);
        if (onField)
        {
            inputField->setFocused(true);
        }
        else if (!onSend)
        {
            // displayGuiScreen releases this screen; do not touch members after it.
            mc->displayGuiScreen(nullptr);
            return;
        }
    }

    // Java: left click + chatLinks enabled hit-tests the chat for a URL.
    if (button == 0 && mc->gameSettings->chatLinks && mc->ingameGUI != nullptr)
    {
        ChatClickData* var4 = mc->ingameGUI->func_73766_a(mouseX, mouseY);
        if (var4 != nullptr)
        {
            const std::string var5 = var4->getURI();
            if (!var5.empty())
            {
                delete var4;
                if (mc->gameSettings->chatLinksPrompt)
                {
                    clickedURI = var5;
                    mc->displayGuiScreen(new GuiConfirmOpenLink(this, clickedURI, 0, false));
                }
                else
                {
                    func_73896_a(var5);
                }
                return;
            }
            delete var4;
        }
    }

    // Java: inputField.mouseClicked(par1, par2, par3) — clicking inside the
    // entry box repositions the caret; then super.mouseClicked for the
    // hovered-player-name click path.
    inputField->mouseClicked(mouseX, mouseY, button);
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    // Java: if mc.ingameGUI.field_933_a != null, append hovered name to the
    // input field at the caret.
    if (mc->ingameGUI == nullptr)
    {
        return;
    }
    if (mc->ingameGUI->field_933_a.empty())
    {
        return;
    }
    if (!inputField->getText().empty() && inputField->getText().back() != ' ')
    {
        inputField->writeText(" ");
    }
    inputField->writeText(mc->ingameGUI->field_933_a);
}

void GuiChat::confirmClicked(bool flag, int id)
{
    if (id == 0)
    {
        if (flag && !clickedURI.empty())
        {
            func_73896_a(clickedURI);
        }
        clickedURI.clear();
        mc->displayGuiScreen(this);
    }
}

void GuiChat::func_73896_a(const std::string& uri)
{
    if (uri.empty())
    {
        return;
    }
    if (SDL_OpenURL(uri.c_str()) != 0)
    {
        // Java logs the failure; keep the game running either way.
    }
}

} // namespace RevisionEngine

#include "GuiChat.h"

#include "ChatAllowedCharacters.h"
#include "entity/EntityPlayerSP.h"
#include "renderer/FontRenderer.h"
#include "GuiIngame.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiChat::GuiChat()
    : message(""),
      updateCounter(0)
      {
}

void GuiChat::initGui()
{
    // Java: Keyboard.enableRepeatEvents(true) — no direct SDL equivalent;
    // repeat-key behavior is synthesized via Minecraft::pollMouseAndKeyboard
    // using per-frame key state, so this is a no-op.
}

void GuiChat::onGuiClosed()
{
    // Java: Keyboard.enableRepeatEvents(false) — same rationale as initGui.
}

void GuiChat::updateScreen()
{
    updateCounter++;
}

void GuiChat::keyTyped(char c, int i)
{
    if (i == 1)
    {
        mc->displayGuiScreen(nullptr);
        return;
    }
    if (i == 28)
    {
        // Enter: send message
        std::string trimmed = message;
        // Trim leading/trailing whitespace
        auto start = trimmed.find_first_not_of(" \t\r\n");
        auto end = trimmed.find_last_not_of(" \t\r\n");
        if (start != std::string::npos)
        {
            trimmed = trimmed.substr(start, end - start + 1);
        }
        if (!trimmed.empty())
        {
            if (!mc->lineIsCommand(trimmed))
            {
                RevisionEngine::EntityPlayerSP* sp = dynamic_cast<RevisionEngine::EntityPlayerSP*>(mc->thePlayer);
                if (sp != nullptr)
                {
                    sp->sendChatMessage(trimmed);
                }
            }
        }
        mc->displayGuiScreen(nullptr);
        return;
    }
    if (i == 14 && !message.empty())
    {
        message.pop_back();
    }
    if ((ChatAllowedCharacters::allowedCharacters.find(c) != std::string::npos || c > ' ') &&
        message.size() < 100)
    {
        message += c;
    }
}

void GuiChat::drawScreen(int mouseX, int mouseY, float f)
{
    drawRect(2, height - 14, width - 2, height - 2, 0x80000000);
    std::string prompt = "> " + message + ((updateCounter / 6) % 2 != 0 ? "" : "_");
    drawString(fontRenderer, prompt, 4, height - 12, 0xe0e0e0);
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

void GuiChat::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    if (button != 0)
    {
        return;
    }
    // Java: if mc.ingameGUI.field_933_a != null, append hovered name to message
    if (mc->ingameGUI == nullptr)
    {
        return;
    }
    if (mc->ingameGUI->field_933_a.empty())
    {
        return;
    }
    if (!message.empty() && message.back() != ' ')
    {
        message += ' ';
    }
    message += mc->ingameGUI->field_933_a;
    if (message.size() > 100)
    {
        message = message.substr(0, 100);
    }
}

} // namespace RevisionEngine

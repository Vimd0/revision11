#include "client/gui/screens/GuiConnecting.h"

#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiDisconnected.h"
#include "client/gui/screens/GuiMainMenu.h"
#include "client/gui/FontRenderer.h"
#include "locale/StringTranslate.h"

#include "client/Minecraft.h"
#include "client/multiplayer/ThreadConnectToServer.h"
#include "network/NetClientHandler.h"

#include <cstdio>

#include "platform/AppPlatform.h"
#include <mutex>

namespace RevisionEngine
{

GuiConnecting::GuiConnecting(client::Minecraft* minecraft, const std::string& s, int i) : state(std::make_shared<GuiConnectingState>()), host(s), port(i)
{
    this->mc = minecraft;
    REV11_LOG_DEBUG("Connecting to %s, %d\n", host.c_str(), port);
    minecraft->changeWorld1(nullptr);

    (new ThreadConnectToServer(minecraft, s, i, state))->start();
}

void GuiConnecting::updateScreen()
{
    NetClientHandler* handler = nullptr;
    bool showError = false;
    std::string error;
    {
        std::lock_guard<std::mutex> lock(state->mutex);
        if (state->hasError)
        {
            state->hasError = false;
            error = state->error;
            state->error.clear();
            showError = true;
        }
        else
        {
            handler = state->handler;
        }
    }
    if (showError)
    {
        mc->displayGuiScreen(new GuiDisconnected(nullptr, "connect.failed", "disconnect.genericReason", { error }));
        return;
    }
    if (handler != nullptr)
    {
        handler->processReadPackets();
    }
}

void GuiConnecting::keyTyped(const std::string&, int)
{
}

void GuiConnecting::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 120 + 12,
        stringtranslate->translateKey("gui.cancel")));
}

void GuiConnecting::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 0)
    {
        NetClientHandler* handler = nullptr;
        {
            std::lock_guard<std::mutex> lock(state->mutex);
            state->cancelled = true;
            handler = state->handler;
        }
        if (handler != nullptr)
        {
            handler->disconnect();
        }
        mc->displayGuiScreen(new GuiMainMenu());
    }
}

void GuiConnecting::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    NetClientHandler* handler = nullptr;
    std::string authorization;
    {
        std::lock_guard<std::mutex> lock(state->mutex);
        handler = state->handler;
        if (handler != nullptr)
        {
            authorization = handler->field_1209_a;
        }
    }
    if (handler == nullptr)
    {
        drawCenteredString(fontRenderer, stringtranslate->translateKey("connect.connecting"),
            width / 2, height / 2 - 50, 0xffffff);
        drawCenteredString(fontRenderer, "", width / 2, height / 2 - 10, 0xffffff);
    }
    else
    {
        drawCenteredString(fontRenderer, stringtranslate->translateKey("connect.authorizing"), width / 2, height / 2 - 50, 0xffffff);
        drawCenteredString(fontRenderer, authorization, width / 2, height / 2 - 10, 0xffffff);
    }
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine
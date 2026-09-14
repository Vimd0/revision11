#include "GuiConnecting.h"
#include "GuiButton.h"
#include "GuiMainMenu.h"
#include "renderer/FontRenderer.h"
#include "common/StringTranslate.h"

#include "client/Minecraft.h"

#include <cstdio>

namespace RevisionEngine
{

GuiConnecting::GuiConnecting(client::Minecraft* minecraft, const std::string& host, int port)
    : clientHandler(nullptr), cancelled(false), host(host), port(port)
{
    this->mc = minecraft;
    std::fprintf(stdout, "Connecting to %s, %d\n", host.c_str(), port);
    minecraft->changeWorld1(nullptr);

    // deferred: ThreadConnectToServer — networking not implemented yet.
    // In Java, this starts: (new ThreadConnectToServer(this, minecraft, host, port)).start()
    // which creates a NetClientHandler and transitions to GuiDownloadTerrain on success.
}

void GuiConnecting::updateScreen()
{
    if (clientHandler != nullptr)
    {
        // deferred: clientHandler->processReadPackets();
    }
}

void GuiConnecting::keyTyped(char c, int keyCode)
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
        cancelled = true;
        if (clientHandler != nullptr)
        {
            // deferred: clientHandler->disconnect();
        }
        mc->displayGuiScreen(new GuiMainMenu());
    }
}

void GuiConnecting::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    if (clientHandler == nullptr)
    {
        drawCenteredString(fontRenderer, stringtranslate->translateKey("connect.connecting"),
            width / 2, height / 2 - 50, 0xffffff);
        drawCenteredString(fontRenderer, "", width / 2, height / 2 - 10, 0xffffff);
    }
    else
    {
        drawCenteredString(fontRenderer, stringtranslate->translateKey("connect.authorizing"), width / 2, height / 2 - 50, 0xffffff);
        // deferred: drawCenteredString(fontRenderer, clientHandler->field_1209_a, ...);
    }
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

#include "client/gui/screens/GuiScreenAddServer.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/components/GuiTextField.h"
#include "world/level/storage/ServerNBTStorage.h"
#include "client/gui/FontRenderer.h"
#include "locale/StringTranslate.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiScreenAddServer::GuiScreenAddServer(GuiScreen* parent, ServerNBTStorage* server) : parentScreen(parent), serverName(nullptr), serverAddress(nullptr), serverNBTStorage(server)
{
}

void GuiScreenAddServer::updateScreen()
{
    serverName->updateCursorCounter();
    serverAddress->updateCursorCounter();
}

void GuiScreenAddServer::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 96 + 12, stringtranslate->translateKey("addServer.add")));
    controlList.push_back(new GuiButton(1, width / 2 - 100, height / 4 + 120 + 12, stringtranslate->translateKey("gui.cancel")));
    serverName = new GuiTextField(this, fontRenderer, width / 2 - 100, 76, 200, 20, serverNBTStorage->name);
    serverName->setFocused(true);
    serverName->setMaxStringLength(32);
    serverAddress = new GuiTextField(this, fontRenderer, width / 2 - 100, 116, 200, 20, serverNBTStorage->host);
    serverAddress->setMaxStringLength(128);
    controlList[0]->enabled = serverAddress->getText().length() > 0 && serverName->getText().length() > 0;
}

void GuiScreenAddServer::onGuiClosed()
{
    // Java: Keyboard.enableRepeatEvents(false) — no-op, see initGui.
}

void GuiScreenAddServer::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == 1)
    {
        parentScreen->deleteWorld(false, 0);
    }
    else if (guibutton->id == 0)
    {
        serverNBTStorage->name = serverName->getText();
        serverNBTStorage->host = serverAddress->getText();
        parentScreen->deleteWorld(true, 0);
    }
}

void GuiScreenAddServer::keyTyped(const std::string& c, int keyCode)
{
    serverName->textboxKeyTyped(c, keyCode);
    serverAddress->textboxKeyTyped(c, keyCode);
    if (c == "\t")
    {
        if (serverName->isFocused)
        {
            serverName->setFocused(false);
            serverAddress->setFocused(true);
        }
        else
        {
            serverName->setFocused(true);
            serverAddress->setFocused(false);
        }
    }
    if (c == "\r")
    {
        actionPerformed(controlList[0]);
    }
    controlList[0]->enabled = serverAddress->getText().length() > 0
        && serverName->getText().length() > 0;
    if (controlList[0]->enabled)
    {
        std::string s = serverAddress->getText();
        // trim
        auto start = s.find_first_not_of(" \t\r\n");
        auto end = s.find_last_not_of(" \t\r\n");
        if (start != std::string::npos)
        {
            s = s.substr(start, end - start + 1);
        }
        // Split on ':' — if more than 2 parts, the address is malformed
        size_t pos = 0;
        int colonCount = 0;
        while ((pos = s.find(':', pos + 1)) != std::string::npos)
        {
            colonCount++;
        }
        if (colonCount > 1)
        {
            controlList[0]->enabled = false;
        }
    }
}

void GuiScreenAddServer::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    serverAddress->mouseClicked(mouseX, mouseY, button);
    serverName->mouseClicked(mouseX, mouseY, button);
}

void GuiScreenAddServer::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawDefaultBackground();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("addServer.title"), width / 2, (height / 4 - 60) + 20, 0xffffff);
    drawString(fontRenderer, stringtranslate->translateKey("addServer.enterName"), width / 2 - 100, 63, 0xa0a0a0);
    drawString(fontRenderer, stringtranslate->translateKey("addServer.enterIp"), width / 2 - 100, 104, 0xa0a0a0);
    serverName->drawTextBox();
    serverAddress->drawTextBox();
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

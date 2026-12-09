#include "client/gui/screens/GuiScreenServerList.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/components/GuiTextField.h"
#include "world/level/storage/ServerNBTStorage.h"
#include "client/gui/FontRenderer.h"
#include "locale/StringTranslate.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiScreenServerList::GuiScreenServerList(GuiScreen* parent, ServerNBTStorage* server) : parentScreen(parent), serverTextField(nullptr), serverNBTStorage(server)
{
}

void GuiScreenServerList::updateScreen()
{
    serverTextField->updateCursorCounter();
}

void GuiScreenServerList::initGui()
{
    // Java: Keyboard.enableRepeatEvents(true) — no-op, see GuiChat.cpp.
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 96 + 12, stringtranslate->translateKey("selectServer.select")));
    controlList.push_back(new GuiButton(1, width / 2 - 100, height / 4 + 120 + 12, stringtranslate->translateKey("gui.cancel")));
    serverTextField = new GuiTextField(this, fontRenderer, width / 2 - 100, 116, 200, 20, serverNBTStorage->host);
    serverTextField->setMaxStringLength(128);
    controlList[0]->enabled = serverTextField->getText().length() > 0;
}

void GuiScreenServerList::onGuiClosed()
{
    // Java: Keyboard.enableRepeatEvents(false) — no-op, see initGui.
}

void GuiScreenServerList::actionPerformed(GuiButton* guibutton)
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
        serverNBTStorage->host = serverTextField->getText();
        parentScreen->deleteWorld(true, 0);
    }
}

void GuiScreenServerList::keyTyped(const std::string& c, int keyCode)
{
    serverTextField->textboxKeyTyped(c, keyCode);
    if (c == "\r")
    {
        actionPerformed(controlList[0]);
    }
    controlList[0]->enabled = serverTextField->getText().length() > 0;
}

void GuiScreenServerList::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    serverTextField->mouseClicked(mouseX, mouseY, button);
}

void GuiScreenServerList::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawDefaultBackground();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("selectServer.direct"), width / 2, (height / 4 - 60) + 20, 0xffffff);
    drawString(fontRenderer, stringtranslate->translateKey("addServer.enterIp"), width / 2 - 100, 100, 0xa0a0a0);
    serverTextField->drawTextBox();
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

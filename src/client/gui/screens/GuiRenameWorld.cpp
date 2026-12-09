#include "client/gui/screens/GuiRenameWorld.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/components/GuiTextField.h"
#include "world/level/storage/ISaveFormat.h"
#include "locale/StringTranslate.h"
#include "world/level/WorldInfo.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiRenameWorld::GuiRenameWorld(GuiScreen* parent, const std::string& s) : parentGuiScreen(parent), theGuiTextField(nullptr), worldName(s)
{
}

void GuiRenameWorld::updateScreen()
{
    theGuiTextField->updateCursorCounter();
}

void GuiRenameWorld::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 96 + 12, stringtranslate->translateKey("selectWorld.renameButton")));
    controlList.push_back(new GuiButton(1, width / 2 - 100, height / 4 + 120 + 12, stringtranslate->translateKey("gui.cancel")));
    ISaveFormat* isaveformat = mc->getSaveLoader();
    WorldInfo* worldinfo = isaveformat->getWorldInfo(worldName);
    std::string s;
    if (worldinfo != nullptr)
    {
        s = worldinfo->getWorldName();
    }
    theGuiTextField = new GuiTextField(this, fontRenderer, width / 2 - 100, 60, 200, 20, s);
    theGuiTextField->setFocused(true);
    theGuiTextField->setMaxStringLength(32);
}

void GuiRenameWorld::onGuiClosed()
{
    // Java: Keyboard.enableRepeatEvents(false) — no-op, see initGui.
}

void GuiRenameWorld::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == 1)
    {
        mc->displayGuiScreen(parentGuiScreen);
    }
    else if (guibutton->id == 0)
    {
        ISaveFormat* isaveformat = mc->getSaveLoader();
        // Java: isaveformat.renameWorld(worldName, theGuiTextField.getText().trim())
        std::string newName = theGuiTextField->getText();
        // trim
        auto start = newName.find_first_not_of(" \t\r\n");
        auto end = newName.find_last_not_of(" \t\r\n");
        if (start != std::string::npos)
        {
            newName = newName.substr(start, end - start + 1);
        }
        else
        {
            newName.clear();
        }
        isaveformat->renameWorld(worldName, newName);
        mc->displayGuiScreen(parentGuiScreen);
    }
}

void GuiRenameWorld::keyTyped(const std::string& c, int i)
{
    theGuiTextField->textboxKeyTyped(c, i);
    // Enable Rename button only when text field is non-empty (after trim).
    std::string s = theGuiTextField->getText();
    auto start = s.find_first_not_of(" \t\r\n");
    controlList[0]->enabled = (start != std::string::npos);
    if (c == "\r")
    {
        actionPerformed(controlList[0]);
    }
}

void GuiRenameWorld::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    theGuiTextField->mouseClicked(mouseX, mouseY, button);
}

void GuiRenameWorld::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawDefaultBackground();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("selectWorld.renameTitle"), width / 2, (height / 4 - 60) + 20, 0xffffff);
    drawString(fontRenderer, stringtranslate->translateKey("selectWorld.enterName"), width / 2 - 100, 47, 0xa0a0a0);
    theGuiTextField->drawTextBox();
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

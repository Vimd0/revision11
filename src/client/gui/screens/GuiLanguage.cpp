#include "client/gui/screens/GuiLanguage.h"
#include "client/gui/components/GuiSlotLanguage.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiSmallButton.h"
#include "locale/StringTranslate.h"
#include "client/skins/TexturePackList.h"

#include "client/Minecraft.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

GuiLanguage::GuiLanguage(GuiScreen* parent, util::GameSettings* gamesettings) : parentScreen(parent), refreshCounter(-1), slotLanguage(nullptr), gameSettings(gamesettings), doneButton(nullptr)
{
}

void GuiLanguage::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    doneButton = new GuiSmallButton(6, width / 2 - 75, height - 38, stringtranslate->translateKey("gui.done"));
    controlList.push_back(doneButton);
    slotLanguage = new GuiSlotLanguage(this);
    slotLanguage->registerScrollButtons(7, 8);
}

void GuiLanguage::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id != 5)
    {
        if (guibutton->id == 6)
        {
            gameSettings->saveOptions();
            mc->displayGuiScreen(parentScreen);
        }
        else
        {
            slotLanguage->actionPerformed(guibutton);
        }
    }
}

void GuiLanguage::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    slotLanguage->drawScreen(mouseX, mouseY, partialTicks);
    if (refreshCounter <= 0)
    {
        mc->texturePackList->updateAvaliableTexturePacks();
        refreshCounter += 20;
    }
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("options.language"), width / 2, 16, 0xffffff);
    drawCenteredString(fontRenderer, std::string("(") + stringtranslate->translateKey("options.languageWarning") + ")", width / 2, height - 56, 0x808080);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

void GuiLanguage::updateScreen()
{
    GuiScreen::updateScreen();
    refreshCounter--;
}

void GuiLanguage::mouseClicked(int mouseX, int mouseY, int button)
{
    if (button == 0 && slotLanguage != nullptr)
    {
        slotLanguage->touchDown(mouseX, mouseY);
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiLanguage::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    GuiScreen::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
    if (clickedButton == 0 && slotLanguage != nullptr)
    {
        slotLanguage->touchDrag(mouseX, mouseY);
    }
}

void GuiLanguage::scrollScreen(float amount)
{
    if (slotLanguage != nullptr)
    {
        slotLanguage->scrollBy(amount);
    }
}

void GuiLanguage::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (button == 0 && slotLanguage != nullptr && slotLanguage->touchUp(mouseX, mouseY))
    {
        return;
    }
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
}

} // namespace RevisionEngine

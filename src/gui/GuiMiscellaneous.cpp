#include "GuiMiscellaneous.h"

#include "renderer/FontRenderer.h"
#include "GuiSmallButton.h"
#include "GuiSlider.h"
#include "common/StringTranslate.h"

#include "client/Minecraft.h"
#include "util/EnumOptions.h"
#include "util/GameSettings.h"

namespace RevisionEngine
{

static util::EnumOptions miscellaneousOptions[] = {util::EnumOptions::Logo, util::EnumOptions::Interaction, util::EnumOptions::Flight
};

GuiMiscellaneous::GuiMiscellaneous(GuiScreen* parent, util::GameSettings* gamesettings) : parentGuiScreen(parent), screenTitle("Miscellaneous Settings"), guiGameSettings(gamesettings)
{
}

void GuiMiscellaneous::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    screenTitle = stringtranslate->translateKey("options.miscellaneousTitle");
    int i = 0;
    constexpr int numOptions = sizeof(miscellaneousOptions) / sizeof(miscellaneousOptions[0]);
    for (int k = 0; k < numOptions; k++)
    {
        util::EnumOptions enumoptions = miscellaneousOptions[k];
        if (!util::isFloatOption(enumoptions))
        {
            controlList.push_back(new GuiSmallButton(static_cast<int>(enumoptions), (width / 2 - 155) + (i % 2) * 160, height / 6 + 24 * (i >> 1), &miscellaneousOptions[k], guiGameSettings->getKeyBinding(enumoptions)));
        }
        else
        {
            controlList.push_back(new GuiSlider(static_cast<int>(enumoptions), (width / 2 - 155) + (i % 2) * 160, height / 6 + 24 * (i >> 1), &miscellaneousOptions[k], guiGameSettings->getKeyBinding(enumoptions), guiGameSettings->getOptionFloatValue(enumoptions)));
        }
        i++;
    }

    controlList.push_back(new GuiButton(200, width / 2 - 100, height / 6 + 168, stringtranslate->translateKey("gui.done")));
}

void GuiMiscellaneous::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id < 100 && dynamic_cast<GuiSmallButton*>(guibutton) != nullptr)
    {
        GuiSmallButton* smallbtn = static_cast<GuiSmallButton*>(guibutton);
        guiGameSettings->setOptionValue(*smallbtn->returnEnumOptions(), 1);
        guibutton->displayString = guiGameSettings->getKeyBinding(util::enumOptionsFromOrdinal(guibutton->id));
    }
    if (guibutton->id == 200)
    {
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(parentGuiScreen);
    }
}

void GuiMiscellaneous::drawScreen(int mouseX, int mouseY, float f)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, screenTitle, width / 2, 15, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

} // namespace RevisionEngine
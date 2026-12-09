#include "client/gui/screens/GuiOptions.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/screens/GuiControls.h"
#include "client/gui/screens/GuiLanguage.h"
#include "client/gui/screens/GuiAdvancedOptions.h"
#include "client/gui/screens/ScreenChatOptions.h"
#include "client/gui/screens/GuiSnooper.h"
#include "client/gui/screens/GuiTexturePacks.h"
#include "client/gui/components/GuiSmallButton.h"
#include "client/gui/components/GuiSlider.h"
#include "client/gui/screens/GuiVideoSettings.h"
#include "locale/StatCollector.h"
#include "locale/StringTranslate.h"

#include "client/Minecraft.h"
#include "platform/AppPlatform.h"
#include "client/EnumOptions.h"
#include "client/GameSettings.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

namespace RevisionEngine
{

static util::EnumOptions relevantOptions[] = {util::EnumOptions::Music, util::EnumOptions::Sound, util::EnumOptions::InvertMouse, util::EnumOptions::Sensitivity, util::EnumOptions::Fov, util::EnumOptions::Difficulty, util::EnumOptions::Touchscreen
};

GuiOptions::GuiOptions(GuiScreen* parent, util::GameSettings* gamesettings) : parentScreen(parent), screenTitle("Options"), options(gamesettings)
{
}

void GuiOptions::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    screenTitle = stringtranslate->translateKey("options.title");
    int i = 0;
    constexpr int numOptions = sizeof(relevantOptions) / sizeof(relevantOptions[0]);
    for (int k = 0; k < numOptions; k++)
    {
        util::EnumOptions enumoptions = relevantOptions[k];
        if (!util::isFloatOption(enumoptions))
        {
            GuiSmallButton* btn = new GuiSmallButton(static_cast<int>(enumoptions), (width / 2 - 155) + (i % 2) * 160, height / 6 - 12 + 24 * (i >> 1), &relevantOptions[k], options->getKeyBinding(enumoptions));
            // Touch-native platforms lock Touchscreen Mode on.
            if (platform::AppPlatform::get().isTouchscreen() && enumoptions == util::EnumOptions::Touchscreen)
            {
                btn->enabled = false;
            }
            // Disable difficulty button in hardcore mode
            if (enumoptions == util::EnumOptions::Difficulty
                && mc->theWorld != nullptr
                && mc->theWorld->getWorldInfo()->isHardcoreModeEnabled())
            {
                btn->enabled = false;
                btn->displayString = std::string(StatCollector::translateToLocal("options.difficulty")) + ": " + StatCollector::translateToLocal("options.difficulty.hardcore");
            }
            controlList.push_back(btn);
        }
        else
        {
            // Float: GuiSlider with drag-to-set value
            controlList.push_back(new GuiSlider(static_cast<int>(enumoptions), (width / 2 - 155) + (i % 2) * 160, height / 6 - 12 + 24 * (i >> 1), &relevantOptions[k], options->getKeyBinding(enumoptions), options->getOptionFloatValue(enumoptions)));
        }
        i++;
    }

    controlList.push_back(new GuiButton(101, width / 2 - 155, (height / 6 + 96) - 6, 150, 20, stringtranslate->translateKey("options.video")));
    controlList.push_back(new GuiButton(100, (width / 2 - 155) + 160, (height / 6 + 96) - 6, 150, 20, stringtranslate->translateKey("options.controls")));
    controlList.push_back(new GuiButton(102, width / 2 - 155, (height / 6 + 120) - 6, 150, 20, stringtranslate->translateKey("options.language")));
    controlList.push_back(new GuiButton(103, (width / 2 - 155) + 160, (height / 6 + 120) - 6, 150, 20, stringtranslate->translateKey("options.multiplayer.title")));
    controlList.push_back(new GuiButton(105, width / 2 - 155, (height / 6 + 144) - 6, 150, 20, stringtranslate->translateKey("options.texture.pack")));
    controlList.push_back(new GuiButton(104, (width / 2 - 155) + 160, (height / 6 + 144) - 6, 150, 20, stringtranslate->translateKey("options.snooper.view")));
    controlList.push_back(new GuiButton(106, (width / 2 - 155) + 160, height / 6 - 12 + 24 * 3, 150, 20, stringtranslate->translateKey("options.advanced")));
    controlList.push_back(new GuiButton(200, width / 2 - 100, height / 6 + 168, stringtranslate->translateKey("gui.done")));
}

void GuiOptions::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id < 100 && dynamic_cast<GuiSmallButton*>(guibutton) != nullptr)
    {
        GuiSmallButton* smallbtn = static_cast<GuiSmallButton*>(guibutton);
        options->setOptionValue(*smallbtn->returnEnumOptions(), 1);
        guibutton->displayString = options->getKeyBinding(
            util::enumOptionsFromOrdinal(guibutton->id));
    }
    if (guibutton->id == 101)
    {
        // Video Settings
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(new GuiVideoSettings(this, options));
    }
    if (guibutton->id == 100)
    {
        // Controls
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(new GuiControls(this, options));
    }
    if (guibutton->id == 102)
    {
        // Language
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(new GuiLanguage(this, options));
    }
    if (guibutton->id == 103)
    {
        // Chat settings (Java opens ScreenChatOptions from this button)
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(new ScreenChatOptions(this, options));
    }
    if (guibutton->id == 105)
    {
        // Texture Packs
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(new GuiTexturePacks(this, options));
    }
    if (guibutton->id == 104)
    {
        // Snooper Settings
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(new GuiSnooper(this, options));
    }
    if (guibutton->id == 106)
    {
        // Advanced Settings
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(new GuiAdvancedOptions(this, options));
    }
    if (guibutton->id == 200)
    {
        // Done — save and return to parent screen
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(parentScreen);
    }
}

void GuiOptions::drawScreen(int mouseX, int mouseY, float f)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, screenTitle, width / 2, 15, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

} // namespace RevisionEngine


#include "client/gui/screens/GuiVideoSettings.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiSmallButton.h"
#include "client/gui/components/GuiSlider.h"
#include "client/gui/ScaledResolution.h"
#include "locale/StatCollector.h"
#include "locale/StringTranslate.h"

#include "client/Minecraft.h"
#include "platform/AppPlatform.h"
#include "client/EnumOptions.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

static util::EnumOptions videoOptions[] = {
    util::EnumOptions::Graphics,
    util::EnumOptions::RenderDistance,
    util::EnumOptions::AmbientOcclusion,
    util::EnumOptions::FramerateLimit,
    util::EnumOptions::Anaglyph,
    util::EnumOptions::ViewBobbing,
    util::EnumOptions::GuiScale,
    util::EnumOptions::AdvancedOpengl,
    util::EnumOptions::Gamma,
    util::EnumOptions::RenderClouds,
    util::EnumOptions::Particles,
    util::EnumOptions::ServerTextures,
    util::EnumOptions::FullScreen,
    util::EnumOptions::Vsync
};

GuiVideoSettings::GuiVideoSettings(GuiScreen* parent, util::GameSettings* gamesettings) : parentGuiScreen(parent), screenTitle("Video Settings"), guiGameSettings(gamesettings), field_40231_d(false)
{
}

void GuiVideoSettings::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    screenTitle = stringtranslate->translateKey("options.videoTitle");
    // Java checks the JVM bitness first; the row anchor shifts by -15 on 32-bit.
    // In C++ the compiled architecture decides — 64-bit builds always use 64-bit pointers.
    if constexpr (sizeof(void*) == 8)
    {
        field_40231_d = true;
    }
    else
    {
        field_40231_d = false;
    }
    int i = 0;
    // Java: int var4 = this.is64bit ? 0 : -15; applied to the row anchor
    int var4 = field_40231_d ? 0 : -15;
    constexpr int numOptions = sizeof(videoOptions) / sizeof(videoOptions[0]);
    for (int k = 0; k < numOptions; k++)
    {
        util::EnumOptions enumoptions = videoOptions[k];
        if (!util::isFloatOption(enumoptions))
        {
            GuiSmallButton* button = new GuiSmallButton(static_cast<int>(enumoptions), (width / 2 - 155) + (i % 2) * 160, height / 7 + var4 + 24 * (i >> 1), &videoOptions[k], guiGameSettings->getKeyBinding(enumoptions));
            // Touch-native platforms are always fullscreen; the option is locked on.
            if (platform::AppPlatform::get().isTouchscreen() && enumoptions == util::EnumOptions::FullScreen)
            {
                button->enabled = false;
            }
            // Touch-native platforms cannot use the desktop colour pipeline
            // controls, so they stay at their defaults with a disabled face.
            if (guiGameSettings->isOptionLocked(enumoptions))
            {
                button->enabled = false;
            }
            controlList.push_back(button);
        }
        else
        {
            GuiSlider* slider = new GuiSlider(static_cast<int>(enumoptions), (width / 2 - 155) + (i % 2) * 160, height / 7 + var4 + 24 * (i >> 1), &videoOptions[k], guiGameSettings->getKeyBinding(enumoptions), guiGameSettings->getOptionFloatValue(enumoptions));
            if (guiGameSettings->isOptionLocked(enumoptions))
            {
                slider->enabled = false;
            }
            controlList.push_back(slider);
        }
        i++;
    }

    controlList.push_back(new GuiButton(200, width / 2 - 100, height / 6 + 168, stringtranslate->translateKey("gui.done")));
}

void GuiVideoSettings::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    int prevGuiScale = guiGameSettings->guiScale;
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
    if (guiGameSettings->guiScale != prevGuiScale)
    {
        ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
        setWorldAndResolution(mc, scaledresolution.getScaledWidth(), scaledresolution.getScaledHeight());
        mc->updatePixelCalc();
    }
}

void GuiVideoSettings::drawScreen(int mouseX, int mouseY, float f)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, screenTitle, width / 2, field_40231_d ? 20 : 5, 0xffffff);
    // Java GuiVideoSettings: warn when far render distance is selected on
    // a 32-bit JVM (insufficient memory). Matches the original quirk.
    if (!field_40231_d && guiGameSettings->renderDistance == 0)
    {
        drawCenteredString(fontRenderer, StatCollector::translateToLocal("options.farWarning1"), width / 2, height / 6 + 145, 0xaf0000);
        drawCenteredString(fontRenderer, StatCollector::translateToLocal("options.farWarning2"), width / 2, height / 6 + 157, 0xaf0000);
    }
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

} // namespace RevisionEngine

#include "client/gui/screens/ScreenChatOptions.h"

#include "client/gui/components/GuiSmallButton.h"
#include "client/gui/components/GuiSlider.h"
#include "locale/StringTranslate.h"

#include "client/Minecraft.h"
#include "client/EnumOptions.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

static util::EnumOptions allScreenChatOptions[] = {
    util::EnumOptions::ChatVisibility,
    util::EnumOptions::ChatColor,
    util::EnumOptions::ChatLinks,
    util::EnumOptions::ChatOpacity,
    util::EnumOptions::ChatLinksPrompt,
    util::EnumOptions::ChatScale,
    util::EnumOptions::ChatHeightFocused,
    util::EnumOptions::ChatHeightUnfocused,
    util::EnumOptions::ChatWidth,
};

static util::EnumOptions allMultiplayerOptions[] = {
    util::EnumOptions::ShowCape,
};

ScreenChatOptions::ScreenChatOptions(GuiScreen* parent, util::GameSettings* settings)
    : theGuiScreen(parent), theSettings(settings), theChatOptions(""), field_82268_n(""), field_82269_o(0)
{
}

void ScreenChatOptions::initGui()
{
    StringTranslate* var1 = StringTranslate::getInstance();
    int var2 = 0;
    theChatOptions = var1->translateKey("options.chat.title");
    field_82268_n = var1->translateKey("options.multiplayer.title");

    constexpr int numChatOptions = sizeof(allScreenChatOptions) / sizeof(allScreenChatOptions[0]);
    for (int var5 = 0; var5 < numChatOptions; ++var5)
    {
        util::EnumOptions var6 = allScreenChatOptions[var5];
        if (util::isFloatOption(var6))
        {
            controlList.push_back(new GuiSlider(static_cast<int>(var6), (width / 2 - 155) + (var2 % 2) * 160, height / 6 + 24 * (var2 >> 1), &allScreenChatOptions[var5], theSettings->getKeyBinding(var6), theSettings->getOptionFloatValue(var6)));
        }
        else
        {
            controlList.push_back(new GuiSmallButton(static_cast<int>(var6), (width / 2 - 155) + (var2 % 2) * 160, height / 6 + 24 * (var2 >> 1), &allScreenChatOptions[var5], theSettings->getKeyBinding(var6)));
        }
        ++var2;
    }

    if (var2 % 2 == 1)
    {
        ++var2;
    }

    field_82269_o = height / 6 + 24 * (var2 >> 1);
    var2 += 2;

    constexpr int numMultiplayerOptions = sizeof(allMultiplayerOptions) / sizeof(allMultiplayerOptions[0]);
    for (int var5 = 0; var5 < numMultiplayerOptions; ++var5)
    {
        util::EnumOptions var6 = allMultiplayerOptions[var5];
        if (util::isFloatOption(var6))
        {
            controlList.push_back(new GuiSlider(static_cast<int>(var6), (width / 2 - 155) + (var2 % 2) * 160, height / 6 + 24 * (var2 >> 1), &allMultiplayerOptions[var5], theSettings->getKeyBinding(var6), theSettings->getOptionFloatValue(var6)));
        }
        else
        {
            controlList.push_back(new GuiSmallButton(static_cast<int>(var6), (width / 2 - 155) + (var2 % 2) * 160, height / 6 + 24 * (var2 >> 1), &allMultiplayerOptions[var5], theSettings->getKeyBinding(var6)));
        }
        ++var2;
    }

    controlList.push_back(new GuiButton(200, width / 2 - 100, height / 6 + 168, var1->translateKey("gui.done")));
}

void ScreenChatOptions::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id < 100 && dynamic_cast<GuiSmallButton*>(guibutton) != nullptr)
    {
        GuiSmallButton* smallbtn = static_cast<GuiSmallButton*>(guibutton);
        theSettings->setOptionValue(*smallbtn->returnEnumOptions(), 1);
        guibutton->displayString = theSettings->getKeyBinding(util::enumOptionsFromOrdinal(guibutton->id));
    }

    if (guibutton->id == 200)
    {
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(theGuiScreen);
    }
}

void ScreenChatOptions::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, theChatOptions, width / 2, 20, 0xffffff);
    drawCenteredString(fontRenderer, field_82268_n, width / 2, field_82269_o + 7, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

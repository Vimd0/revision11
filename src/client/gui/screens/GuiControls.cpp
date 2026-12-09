#include "client/gui/screens/GuiControls.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiSmallButton.h"
#include "locale/StringTranslate.h"

#include "client/Minecraft.h"
#include "platform/AppPlatform.h"
#include "client/GameSettings.h"
#include "client/KeyBinding.h"

namespace RevisionEngine
{

GuiControls::GuiControls(GuiScreen* parent, util::GameSettings* gamesettings) : parentScreen(parent), screenTitle("Controls"), options(gamesettings), buttonId(-1)
{
}

static int getLeftColumnX(int screenWidth)
{
    return screenWidth / 2 - 155;
}

static int getRowHeight(int screenHeight, int count)
{
    int rows = (count + 1) / 2;
    int top = screenHeight / 6;
    int rowHeight = 24;
    while (rowHeight > 14 && top + rowHeight * rows + 32 > screenHeight)
    {
        rowHeight--;
    }
    return rowHeight;
}

void GuiControls::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    int colX = getLeftColumnX(width);
    int bindingCount = static_cast<int>(options->keyBindings.size());
    int rowHeight = getRowHeight(height, bindingCount);
    const bool touchscreen = platform::AppPlatform::get().isTouchscreen();
    for (size_t j = 0; j < options->keyBindings.size(); j++)
    {
        GuiSmallButton* bindingButton = new GuiSmallButton(static_cast<int>(j),colX + (static_cast<int>(j) % 2) * 160, height / 6 + rowHeight * (static_cast<int>(j) >> 1), 70, 20, options->getOptionDisplayString(static_cast<int>(j)));
        // Touch has no hardware key to capture, so keybind buttons are inert.
        bindingButton->enabled = !touchscreen;
        controlList.push_back(bindingButton);
    }
    int rows = (bindingCount + 1) / 2;
    constexpr int doneButtonHeight = 20;
    int optionsBottom = height / 6 + rowHeight * rows;
    int doneButtonY = optionsBottom + (height - optionsBottom - doneButtonHeight) / 2;
    controlList.push_back(new GuiButton(200, width / 2 - 100, doneButtonY, stringtranslate->translateKey("gui.done")));
    screenTitle = stringtranslate->translateKey("controls.title");
}

void GuiControls::actionPerformed(GuiButton* guibutton)
{
    // Java GuiControls.actionPerformed: refresh all display strings first
    for (size_t i = 0; i < options->keyBindings.size(); i++)
    {
        controlList[i]->displayString = options->getOptionDisplayString(static_cast<int>(i));
    }

    if (guibutton->id == 200)
    {
        mc->displayGuiScreen(parentScreen);
    }
    else
    {
        // Start rebinding: set buttonId and show "> keybind <" prompt
        buttonId = guibutton->id;
        guibutton->displayString = std::string("> ") + options->getOptionDisplayString(guibutton->id) + " <";
    }
}

void GuiControls::mouseClicked(int mouseX, int mouseY, int button)
{
    if (buttonId >= 0)
    {
        // Java GuiControls.mouseClicked: assign mouse button to the
        // active binding. LWJGL button numbering: left=0, right=1,
        // middle=2. The keybind keyCode is (lwjglButton - 100).
        options->setKeyBinding(buttonId, -100 + button);
        controlList[buttonId]->displayString = options->getOptionDisplayString(buttonId);
        buttonId = -1;
        util::KeyBinding::resetKeyBindingArrayAndHash();
    }
    else
    {
        GuiScreen::mouseClicked(mouseX, mouseY, button);
    }
}

void GuiControls::keyTyped(const std::string& c, int keyCode)
{
    if (buttonId >= 0)
    {
        // Java GuiControls.keyTyped: assign the pressed key to the active binding.
        options->setKeyBinding(buttonId, keyCode);
        controlList[buttonId]->displayString = options->getOptionDisplayString(buttonId);
        buttonId = -1;
        util::KeyBinding::resetKeyBindingArrayAndHash();
    }
    else
    {
        GuiScreen::keyTyped(c, keyCode);
    }
}

void GuiControls::drawScreen(int mouseX, int mouseY, float f)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, screenTitle, width / 2, 20, 0xffffff);
    int colX = getLeftColumnX(width);
    int rowHeight = getRowHeight(height, static_cast<int>(options->keyBindings.size()));
    for (size_t l = 0; l < options->keyBindings.size(); l++)
    {
        bool conflict = false;
        for (size_t i1 = 0; i1 < options->keyBindings.size(); i1++)
        {
            if (i1 != l && options->keyBindings[l]->keyCode == options->keyBindings[i1]->keyCode)
            {
                conflict = true;
            }
        }

        int idx = static_cast<int>(l);
        if (buttonId == idx)
        {
            // §f = white (0xffffff), §e = yellow (0xffff55)
            controlList[idx]->displayString = "\xc2\xa7""f> \xc2\xa7""e??? \xc2\xa7""f<";
        }
        else if (conflict)
        {
            // §c = red (0xff5555)
            controlList[idx]->displayString = std::string("\xc2\xa7""c") + options->getOptionDisplayString(idx);
        }
        else
        {
            controlList[idx]->displayString = options->getOptionDisplayString(idx);
        }
        // Draw key name label next to the button
        drawString(fontRenderer, options->getKeyBindingDescription(idx), colX + (idx % 2) * 160 + 70 + 6, height / 6 + rowHeight * (idx >> 1) + 7, -1);
    }

    GuiScreen::drawScreen(mouseX, mouseY, f);
}

} // namespace RevisionEngine

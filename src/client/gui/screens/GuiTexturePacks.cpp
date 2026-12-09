#include "client/gui/screens/GuiTexturePacks.h"
#include "client/gui/components/GuiTexturePackSlot.h"
#include "client/gui/components/GuiSmallButton.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/RenderEngine.h"
#include "locale/StringTranslate.h"
#include "client/skins/TexturePackList.h"
#include "client/Minecraft.h"
#include "platform/AppPlatform.h"
#include "client/GameSettings.h"
#include <filesystem>

namespace RevisionEngine
{

GuiTexturePacks::GuiTexturePacks(GuiScreen* parent) : guiScreen(parent), refreshTimer(-1), fileLocation(""), guiTexturePackSlot(nullptr), packAtOpen(nullptr)
{
}

GuiTexturePacks::GuiTexturePacks(GuiScreen* parent, util::GameSettings*) : guiScreen(parent), refreshTimer(-1), fileLocation(""), guiTexturePackSlot(nullptr), packAtOpen(nullptr)
{
}

void GuiTexturePacks::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    GuiSmallButton* folderButton = new GuiSmallButton(5, width / 2 - 154, height - 48, stringtranslate->translateKey("texturePack.openFolder"));
    // Touch-native platforms have no usable window manager to open a folder in.
    folderButton->enabled = !platform::AppPlatform::get().isTouchscreen();
    controlList.push_back(folderButton);
    controlList.push_back(new GuiSmallButton(6, width / 2 + 4, height - 48, stringtranslate->translateKey("gui.done")));
    mc->texturePackList->updateAvaliableTexturePacks();
    packAtOpen = mc->texturePackList->selectedTexturePack;
    const std::filesystem::path packDir = mc->texturePackList->texturePackDirPath();
    std::error_code ec;
    std::filesystem::create_directories(packDir, ec);
    fileLocation = packDir.string();

    guiTexturePackSlot = new GuiTexturePackSlot(this);
    guiTexturePackSlot->registerScrollButtons(7, 8);
}

void GuiTexturePacks::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == 5)
    {
        platform::openFolder(fileLocation);
    }
    else if (guibutton->id == 6)
    {
        if (mc->texturePackList->selectedTexturePack != packAtOpen)
        {
            mc->renderEngine->refreshTextures();
            mc->renderEngine->resetBoundTexture();
            packAtOpen = mc->texturePackList->selectedTexturePack;
        }
        mc->displayGuiScreen(guiScreen);
    }
    else
    {
        guiTexturePackSlot->actionPerformed(guibutton);
    }
}

void GuiTexturePacks::noteTexturePackApplied()
{
    if (mc != nullptr && mc->texturePackList != nullptr)
    {
        packAtOpen = mc->texturePackList->selectedTexturePack;
    }
}

void GuiTexturePacks::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    guiTexturePackSlot->drawScreen(mouseX, mouseY, partialTicks);
    if (refreshTimer <= 0)
    {
        mc->texturePackList->updateAvaliableTexturePacks();
        refreshTimer += 20;
    }
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("texturePack.title"), width / 2, 16, 0xffffff);
    drawCenteredString(fontRenderer, stringtranslate->translateKey("texturePack.folderInfo"), width / 2 - 77, height - 26, 0x808080);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

void GuiTexturePacks::updateScreen()
{
    GuiScreen::updateScreen();
    refreshTimer--;
}

void GuiTexturePacks::mouseClicked(int mouseX, int mouseY, int button)
{
    if (button == 0 && guiTexturePackSlot != nullptr)
    {
        guiTexturePackSlot->touchDown(mouseX, mouseY);
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiTexturePacks::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    GuiScreen::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
    if (clickedButton == 0 && guiTexturePackSlot != nullptr)
    {
        guiTexturePackSlot->touchDrag(mouseX, mouseY);
    }
}

void GuiTexturePacks::scrollScreen(float amount)
{
    if (guiTexturePackSlot != nullptr)
    {
        guiTexturePackSlot->scrollBy(amount);
    }
}

void GuiTexturePacks::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (button == 0 && guiTexturePackSlot != nullptr &&
        guiTexturePackSlot->touchUp(mouseX, mouseY))
    {
        return;
    }
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
}

} // namespace RevisionEngine

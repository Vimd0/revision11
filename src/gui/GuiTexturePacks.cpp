#include "GuiTexturePacks.h"
#include "GuiTexturePackSlot.h"
#include "GuiSmallButton.h"
#include "renderer/FontRenderer.h"
#include "renderer/RenderEngine.h"
#include "common/StringTranslate.h"
#include "renderer/TexturePackList.h"
#include "client/Minecraft.h"
#include "util/GameSettings.h"

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif
#include <filesystem>

namespace RevisionEngine
{

GuiTexturePacks::GuiTexturePacks(GuiScreen* parent) : guiScreen(parent), refreshTimer(-1), fileLocation(""), guiTexturePackSlot(nullptr)
{
}

GuiTexturePacks::GuiTexturePacks(GuiScreen* parent, util::GameSettings*) : guiScreen(parent), refreshTimer(-1), fileLocation(""), guiTexturePackSlot(nullptr)
{
}

void GuiTexturePacks::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.push_back(new GuiSmallButton(5, width / 2 - 154, height - 48, stringtranslate->translateKey("texturePack.openFolder")));
    controlList.push_back(new GuiSmallButton(6, width / 2 + 4, height - 48, stringtranslate->translateKey("gui.done")));
    mc->texturePackList->updateAvaliableTexturePacks();
    const std::filesystem::path packDir = mc->texturePackList->texturePackDirPath();
#ifdef _WIN32
    CreateDirectoryA(packDir.string().c_str(), nullptr);
#endif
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
#ifdef _WIN32
        ShellExecuteA(nullptr, "open", fileLocation.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#endif
    }
    else if (guibutton->id == 6)
    {
        mc->renderEngine->refreshTextures();
        mc->displayGuiScreen(guiScreen);
    }
    else
    {
        guiTexturePackSlot->actionPerformed(guibutton);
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

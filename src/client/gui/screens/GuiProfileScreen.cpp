#include "client/gui/screens/GuiProfileScreen.h"

#include "client/gui/FontRenderer.h"
#include "client/renderer/RenderEngine.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/components/GuiTextField.h"
#include "client/Session.h"
#include "locale/StringTranslate.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/GameSettings.h"

#include "client/Minecraft.h"
#include "platform/AppPlatform.h"

#include <algorithm>
#include <filesystem>
#include <system_error>

namespace RevisionEngine
{

namespace
{
constexpr int kDoneButtonId = 1;
constexpr int kUploadButtonId = 2;
constexpr int kSkinLeftButtonId = 10;
constexpr int kSkinRightButtonId = 11;
constexpr float kPreviewScale = 41.0f;
constexpr float kPreviewYOffsetBlocks = 22.0f;
constexpr int kPreviewCenterYOffset = 40;
constexpr float kModelUnitsPerBlock = 1.0f / 16.0f;
constexpr int kPreviewHitMarginX = 30;
constexpr int kPreviewHitMarginY = 4;
constexpr float kPreviewRotateDeadzone = 0.30f;
constexpr float kPreviewAnimateDeadzone = 0.75f;
}

GuiProfileScreen::GuiProfileScreen(GuiScreen* parent) : parent(parent), nameBox(nullptr), doneButton(nullptr), uploadSkinButton(nullptr), skinLeftButton(nullptr), skinRightButton(nullptr), preview(), rotatingPreview(false), lastPreviewMouseX(0)
{
}

bool GuiProfileScreen::doesGuiPauseGame()
{
    return false;
}

void GuiProfileScreen::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();

    nameBox = new GuiTextField(this, fontRenderer, width / 2 - 100, 60, 200, 20, mc->gameSettings->username);
    nameBox->setMaxStringLength(32);

    doneButton = new GuiButton(kDoneButtonId, width / 2 - 100, height - 35, 200, 20, stringtranslate->translateKey("gui.done"));
    uploadSkinButton = new GuiButton(kUploadButtonId, width / 2 - 100, height - 60, 200, 20, stringtranslate->translateKey("profile.uploadSkin"));

    skinLeftButton = new GuiButton(kSkinLeftButtonId, width / 2 - 90, height / 2 - 10, 20, 20, "<");
    skinRightButton = new GuiButton(kSkinRightButtonId, width / 2 + 70, height / 2 - 10, 20, 20, ">");

    controlList.push_back(doneButton);
    controlList.push_back(uploadSkinButton);
    controlList.push_back(skinLeftButton);
    controlList.push_back(skinRightButton);
}

void GuiProfileScreen::updateScreen()
{
    nameBox->updateCursorCounter();
}

void GuiProfileScreen::cycleSkin(int dir)
{
    mc->gameSettings->cycleSkin(dir);
    mc->gameSettings->saveOptions();
    if (mc->thePlayer != nullptr)
    {
        mc->thePlayer->applySkin();
    }
}

void GuiProfileScreen::uploadSkin()
{
    const std::filesystem::path source = platform::showOpenFileDialog("Upload Skin", "PNG images", "*.png");
    if (source.empty())
    {
        return;
    }

    const std::filesystem::path destination = mc->gameSettings->skinFile();
    std::error_code ec;
    std::filesystem::create_directories(destination.parent_path(), ec);
    std::filesystem::copy_file(source, destination, std::filesystem::copy_options::overwrite_existing, ec);
    if (ec)
    {
        return;
    }

    mc->gameSettings->playerSkin = 9;
    mc->gameSettings->saveOptions();
    if (mc->thePlayer != nullptr)
    {
        mc->thePlayer->applySkin();
    }

    // The texture name is unchanged ("%file%<path>"), so drop the cached
    // entry to force a reload from the freshly-copied file.
    mc->renderEngine->deleteTexture("%file%" + destination.string());
}

void GuiProfileScreen::actionPerformed(GuiButton* button)
{
    if (!button->enabled)
    {
        return;
    }
    if (button->id == kDoneButtonId)
    {
        const std::string name = nameBox->getText();
        if (!name.empty())
        {
            mc->gameSettings->username = name;
            if (mc->session != nullptr)
            {
                mc->session->username = name;
            }
            mc->gameSettings->saveOptions();
        }
        mc->displayGuiScreen(parent);
    }
    else if (button->id == kUploadButtonId)
    {
        uploadSkin();
    }
    else if (button->id == kSkinLeftButtonId)
    {
        cycleSkin(-1);
    }
    else if (button->id == kSkinRightButtonId)
    {
        cycleSkin(1);
    }
}

void GuiProfileScreen::keyTyped(const std::string& c, int keyCode)
{
    // Give the name field first refusal: when focused it consumes UP/DOWN as text.
    if (nameBox->textboxKeyTyped(c, keyCode))
    {
        if (c == "\r")
        {
            actionPerformed(doneButton);
        }
        return;
    }

    // W / UP cycles forward, S / DOWN cycles backward.
    if (keyCode == 200 || keyCode == 17)
    {
        preview.cycleAnimation(1);
        return;
    }
    if (keyCode == 208 || keyCode == 31)
    {
        preview.cycleAnimation(-1);
        return;
    }

    if (c == "\r")
    {
        actionPerformed(doneButton);
    }
}

void GuiProfileScreen::animatePreview(int direction)
{
    preview.cycleAnimation(direction);
}

float GuiProfileScreen::previewRotateDeadzone() const
{
    return kPreviewRotateDeadzone;
}

float GuiProfileScreen::previewAnimateDeadzone() const
{
    return kPreviewAnimateDeadzone;
}

void GuiProfileScreen::shoulderButton(int direction)
{
    cycleSkin(direction < 0 ? -1 : 1);
}

void GuiProfileScreen::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    nameBox->mouseClicked(mouseX, mouseY, button);

    if (button == 0 && isInsidePreview(mouseX, mouseY))
    {
        rotatingPreview = true;
        lastPreviewMouseX = mouseX;
    }
}

void GuiProfileScreen::rotatePreview(float degrees)
{
    preview.rotateBy(degrees);
}

void GuiProfileScreen::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
    if (button == 0)
    {
        rotatingPreview = false;
    }
}

bool GuiProfileScreen::isInsidePreview(int mouseX, int mouseY) const
{
    if (mc->gameSettings->playerSkin == 9 && !mc->gameSettings->hasSkin())
    {
        return false;
    }
    const int centerX = width / 2;
    const int centerY = height / 2 + kPreviewCenterYOffset;

    const float offsetY = kPreviewYOffsetBlocks * kModelUnitsPerBlock + 1.0f / 128.0f;
    const int top = centerY + static_cast<int>(kPreviewScale * (-8.0f * kModelUnitsPerBlock - offsetY));
    const int bottom = centerY + static_cast<int>(kPreviewScale * (24.0f * kModelUnitsPerBlock - offsetY));
    const int halfWidth = static_cast<int>(8.0f * kPreviewScale * kModelUnitsPerBlock) + kPreviewHitMarginX;

    return mouseX >= centerX - halfWidth && mouseX <= centerX + halfWidth && mouseY >= top - kPreviewHitMarginY && mouseY <= bottom + kPreviewHitMarginY;
}

void GuiProfileScreen::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawDefaultBackground();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("profile.title"), width / 2, 20, 0xffffff);

    drawString(fontRenderer, stringtranslate->translateKey("options.username"), width / 2 - 100, 47, 0xa0a0a0);
    nameBox->drawTextBox();

    const int skinIndex = std::max(0, std::min(9, mc->gameSettings->playerSkin));
    const std::string skinName = stringtranslate->translateKey(util::GameSettings::SKINS[skinIndex]);
    drawCenteredString(fontRenderer, stringtranslate->translateKey("options.skin") + ": " + skinName, width / 2, height - 72, 0xffffff);

    renderPlayerPreview(mouseX, mouseY, partialTicks);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

void GuiProfileScreen::renderPlayerPreview(int mouseX, int, float partialTicks)
{
    // The custom skin slot has no model to preview until a "skin.png" exists.
    if (mc->gameSettings->playerSkin == 9 && !mc->gameSettings->hasSkin())
    {
        return;
    }
    if (rotatingPreview)
    {
        preview.rotateBy(static_cast<float>(mouseX - lastPreviewMouseX));
        lastPreviewMouseX = mouseX;
    }
    preview.render(mc, width / 2, height / 2 + kPreviewCenterYOffset, kPreviewScale, kPreviewYOffsetBlocks, partialTicks,
        mc->gameSettings->interfaceOpacity);
}

} // namespace RevisionEngine

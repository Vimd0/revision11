#include "client/gui/screens/GuiMainMenu.h"

#include "client/gui/FontRenderer.h"
#include "client/renderer/GLAllocation.h"
#include "client/model/ModelBiped.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/gui/ScaledResolution.h"
#include "client/renderer/Tessellator.h"
#include "world/level/block/Block.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiButtonLanguage.h"
#include "client/gui/screens/GuiLanguage.h"
#include "client/gui/screens/GuiMultiplayer.h"
#include "client/gui/screens/GuiOptions.h"
#include "client/gui/screens/GuiProfileScreen.h"
#include "client/gui/screens/GuiSelectWorld.h"
#include "client/gui/screens/GuiTexturePacks.h"
#include "client/gui/screens/GuiWinGame.h"
#include "util/ImageData.h"
#include "locale/StatCollector.h"
#include "locale/StringTranslate.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"

#include "client/Minecraft.h"
#include "platform/GL.h"

#include <chrono>
#include <cstring>
#include <ctime>

namespace RevisionEngine
{

namespace
{
constexpr int kLogoHeight = 5;
constexpr float kIdleFadeDelayTicks = 30.0f * 20.0f;
constexpr float kIdleFadeSeconds = 1.0f;
constexpr int kLogoY = 30;
constexpr int kLogoPixelHeight = 44;
// Right-stick dead zones for the title-screen model, modelled on the console
// "Change Skin" screen. Turning the model is analogue and starts on a light
// tilt, while cycling the pose is a discrete press that needs a firm push, so
// a stick held for rotation cannot also spin through the animations.
constexpr float kPreviewRotateDeadzone = 0.30f;
constexpr float kPreviewAnimateDeadzone = 0.75f;

const char* const kMinecraftLogo[kLogoHeight] =
{
    " *   * * *   * *** *** *** *** *** ***",
    " ** ** * **  * *   *   * * * * *    * ",
    " * * * * * * * **  *   **  *** **   * ",
    " *   * * *  ** *   *   * * * * *    * ",
    " *   * * *   * *** *** * * * * *    * "
};

// The 1%-chance rare variant (from b1.2_02-20110517).
const char* const kMinecraftLogoRare[kLogoHeight] =
{
    " *   * * *   * *** *** *** *** *** ***",
    " ** ** * **  * *   *   * * * * *    * ",
    " * * * * * * * **  *   **  *** **   * ",
    " *   * * *  ** *   *   * * * * *    * ",
    " *   * * *   * *   *** * * * * *    * "
};

// Draws a single textured cube (centred on the origin) as part of the logo.
void renderLogoCube(RenderBlocks& renderBlocks, Block* block, float alpha)
{
    Tessellator& tessellator = Tessellator::instance;
    renderBlocks.setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);

    const float bottomShade = 1.0f;
    const float topShade = 0.5f;
    const float sideShade = 0.8f;
    const float endShade = 0.6f;

    glPushMatrix();
    glTranslatef(-0.5f, -0.5f, -0.5f);

    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_F(bottomShade, bottomShade, bottomShade, alpha);
    renderBlocks.renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(0));
    tessellator.setColorRGBA_F(topShade, topShade, topShade, alpha);
    renderBlocks.renderTopFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(1));
    tessellator.setColorRGBA_F(sideShade, sideShade, sideShade, alpha);
    renderBlocks.renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(2));
    tessellator.setColorRGBA_F(sideShade, sideShade, sideShade, alpha);
    renderBlocks.renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(3));
    tessellator.setColorRGBA_F(endShade, endShade, endShade, alpha);
    renderBlocks.renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(4));
    tessellator.setColorRGBA_F(endShade, endShade, endShade, alpha);
    renderBlocks.renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(5));
    tessellator.draw();

    glPopMatrix();
}
}

std::mt19937 GuiMainMenu::rand(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count()));

GuiMainMenu::GuiMainMenu() : updateCounter(0.0f), splashText("missingno"), multiplayerButton(nullptr), field_35357_f(0), viewportTexture(0), logoWidth(0), rareLogo(false), rotatingPreview(false), lastPreviewMouseX(0), idleTicks(0.0f), idleFade(0.0f), lastIdleFrameTime(-1.0), hasLastMouse(false), lastMouseX(0), lastMouseY(0)
{
    std::vector<std::string> splashes;
    StringTranslate::loadJsonStringList(StringTranslate::resourcePath("title/splashes.json"), splashes);
    if (!splashes.empty())
    {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(splashes.size()) - 1);
        do
        {
            splashText = splashes[dist(rand)];
        }
        while (splashText == "missingno");
    }
    updateCounter = static_cast<float>(rand()) / static_cast<float>(rand.max());

    // TODO
    noticeText = "\247lNotice!\247r This is a placeholder notice.";

    logoWidth = static_cast<int>(std::strlen(kMinecraftLogo[0]));
    rareLogo = std::uniform_int_distribution<int>(0, 99)(rand) == 0;
}

void GuiMainMenu::updateScreen()
{
    field_35357_f++;
    tickLogo();

    if (idleTicks < kIdleFadeDelayTicks)
    {
        idleTicks++;
    }
}

void GuiMainMenu::resetIdleTimer()
{
    idleTicks = 0.0f;
}

float GuiMainMenu::idleLogoEase() const
{
    if (idleFade <= 0.0f)
    {
        return 0.0f;
    }
    // Sine ease so the logo accelerates out of its resting spot and settles
    // into the middle of the screen instead of snapping.
    return 0.5f - 0.5f * util::MathHelper::cos(idleFade * 3.1415927f);
}

float GuiMainMenu::idleLogoShift() const
{
    const float eased = idleLogoEase();
    if (eased <= 0.0f)
    {
        return 0.0f;
    }
    float target = (static_cast<float>(height) / 2.0f) - static_cast<float>(kLogoPixelHeight) / 2.0f;
    float shift = (target - static_cast<float>(kLogoY)) * eased;
    if (shift < 0.0f)
    {
        shift = 0.0f;
    }
    return shift;
}

void GuiMainMenu::drawNotice()
{
    if (noticeText.empty())
    {
        return;
    }
    const int buttonY = !controlList.empty() ? controlList[0]->yPosition : (height / 4 + 48);
    const int textWidth = fontRenderer->getStringWidth(noticeText);
    const int left = (width - textWidth) / 2;
    const int top = buttonY - 24;
    drawRect(left - 2, top - 2, left + textWidth + 2, top + 12, 0x55200000);
    drawString(fontRenderer, noticeText, left, top, 0xffffff);
}

bool GuiMainMenu::isInsidePreview(int mouseX, int mouseY) const
{
    for (GuiButton* button : controlList)
    {
        if (button->id != 8)
        {
            continue;
        }
        const int centerX = button->xPosition + button->width / 2;
        const int centerY = button->yPosition - 5;
        return mouseX >= centerX - 30 && mouseX <= centerX + 30 && mouseY >= centerY - 85 && mouseY <= centerY;
    }
    return false;
}

bool GuiMainMenu::isInsideLogo(int mouseX, int mouseY) const
{
    // Buttons keep their own hit boxes even on short screens, where the logo
    // area below would otherwise reach into the first row.
    for (GuiButton* button : controlList)
    {
        if (mouseX >= button->xPosition && mouseX < button->xPosition + button->width &&
            mouseY >= button->yPosition && mouseY < button->yPosition + button->height)
        {
            return false;
        }
    }

    const int shift = static_cast<int>(idleLogoShift());
    const int left = width / 2 - 125;
    const int right = width / 2 + 125;
    const int top = kLogoY + 4 + shift;
    const int bottom = kLogoY + 48 + shift;
    return mouseX >= left && mouseX <= right && mouseY >= top && mouseY <= bottom;
}

void GuiMainMenu::mouseClicked(int mouseX, int mouseY, int button)
{
    resetIdleTimer();
    if (idleFade > 0.01f)
    {
        // While the menu is faded the click only brings it back; it must not
        // press a button the player cannot see.
        return;
    }
    if (button == 0 && isInsideLogo(mouseX, mouseY))
    {
        // Title-screen easter egg: the credits-only end sequence, with one of
        // the trailer clips replacing the menu music.
        mc->displayGuiScreen(new GuiWinGame(true));
        return;
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    if (button == 0 && isInsidePreview(mouseX, mouseY))
    {
        rotatingPreview = true;
        lastPreviewMouseX = mouseX;
    }
}

void GuiMainMenu::rotatePreview(float degrees)
{
    preview.rotateBy(degrees);
}

void GuiMainMenu::animatePreview(int direction)
{
    // Right-stick up/down performs the same preview animation cycle as W/S.
    preview.cycleAnimation(direction);
}

float GuiMainMenu::previewRotateDeadzone() const
{
    return kPreviewRotateDeadzone;
}

float GuiMainMenu::previewAnimateDeadzone() const
{
    return kPreviewAnimateDeadzone;
}

void GuiMainMenu::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    resetIdleTimer();
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
    if (button == 0)
    {
        rotatingPreview = false;
    }
}

void GuiMainMenu::tickLogo()
{
    for (std::vector<LetterBlock>& column : letterBlocks)
    {
        for (LetterBlock& block : column)
        {
            block.yO = block.y;
            if (block.y > 0.0f)
            {
                block.ya -= 0.6f;
            }
            block.y += block.ya;
            block.ya *= 0.9f;
            if (block.y < 0.0f)
            {
                block.y = 0.0f;
                block.ya = 0.0f;
            }
        }
    }
}

bool GuiMainMenu::doesGuiPauseGame()
{
    return false;
}

void GuiMainMenu::keyTyped(const std::string&, int keyCode)
{
    resetIdleTimer();
    if (idleFade > 0.01f)
    {
        // A key press only wakes the faded menu up.
        return;
    }
    // W / UP cycles forward, S / DOWN cycles backward.
    if (keyCode == 200 || keyCode == 17)
    {
        preview.cycleAnimation(1);
    }
    else if (keyCode == 208 || keyCode == 31)
    {
        preview.cycleAnimation(-1);
    }
}

void GuiMainMenu::initGui()
{
    // Entering the screen (or resizing it) starts the idle countdown over.
    idleTicks = 0.0f;
    idleFade = 0.0f;
    Gui::setGuiAlpha(1.0f);

    // calendar-based splash overrides
    std::time_t now = std::time(nullptr);
    std::tm* calendar = std::localtime(&now);
    int month = calendar->tm_mon + 1;
    int day = calendar->tm_mday;
    if (month == 11 && day == 9)
    {
        splashText = "Happy birthday, ez!";
    }
    else if (month == 6 && day == 1)
    {
        splashText = "Happy birthday, Notch!";
    }
    else if (month == 12 && day == 24)
    {
        splashText = "Merry X-mas!";
    }
    else if (month == 1 && day == 1)
    {
        splashText = "Happy new year!";
    }

    // Java GuiMainMenu.initGui: allocate 256x256 panorama viewport texture.
    // The initial pixel data is blank; glCopyTexSubImage2D overwrites it
    // every frame with the rendered skybox.
    viewportTexture = mc->renderEngine->allocateAndSetupTexture(ImageData::create(256, 256));

    // Seed the falling 3D logo blocks (they drop into place when the screen first appears).
    letterBlocks.assign(static_cast<std::size_t>(logoWidth), std::vector<LetterBlock>(kLogoHeight));
    {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        for (int x = 0; x < logoWidth; x++)
        {
            for (int y = 0; y < kLogoHeight; y++)
            {
                LetterBlock& lb = letterBlocks[x][y];
                lb.y = lb.yO = (10.0f + static_cast<float>(y)) + dist(rand) * 32.0f + static_cast<float>(x);
                lb.ya = 0.0f;
            }
        }
    }

    StringTranslate* stringtranslate = StringTranslate::getInstance();
    int i = height / 4 + 48;
    controlList.push_back(new GuiButton(1, width / 2 - 100, i, stringtranslate->translateKey("menu.singleplayer")));
    multiplayerButton = new GuiButton(2, width / 2 - 100, i + 24, stringtranslate->translateKey("menu.multiplayer"));
    controlList.push_back(multiplayerButton);

    // Java 1.5.2 doesn't have the "Texture Packs" (menu.mods) button from
    // the main menu; texture packs are reachable from Options instead.
    // Button id 3 is reserved for the realms button in 1.5.2.

    // Disabled because there is no tutorial to launch yet.
    GuiButton* tutorialButton = new GuiButton(6, width / 2 - 100, i + 48, stringtranslate->translateKey("menu.tutorial"));
    tutorialButton->enabled = false;
    controlList.push_back(tutorialButton);

    if (mc->hideQuitButton)
    {
        controlList.push_back(new GuiButton(0, width / 2 - 100, i + 72, stringtranslate->translateKey("menu.options")));
    }
    else
    {
        controlList.push_back(new GuiButton(0, width / 2 - 100, i + 72 + 12, 98, 20, stringtranslate->translateKey("menu.options")));
        controlList.push_back(new GuiButton(4, width / 2 + 2, i + 72 + 12, 98, 20, stringtranslate->translateKey("menu.quit")));
    }
    controlList.push_back(new GuiButtonLanguage(5, width / 2 - 124, i + 72 + 12));

    // Taken form Cobble Edition.
    {
        const int profileWidth = 52;
        const int profileX = (width + (width / 2 + 100)) / 2 - profileWidth / 2;
        controlList.push_back(new GuiButton(8, profileX, i + 72 + 12, profileWidth, 20, stringtranslate->translateKey("menu.profile")));
    }

    if (mc->session == nullptr)
    {
        multiplayerButton->enabled = false;
    }
}

void GuiMainMenu::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 0)
    {
        mc->displayGuiScreen(new GuiOptions(this, mc->gameSettings));
    }
    if (guibutton->id == 5)
    {
        mc->displayGuiScreen(new GuiLanguage(this, mc->gameSettings));
    }
    if (guibutton->id == 1)
    {
        mc->displayGuiScreen(new GuiSelectWorld(this));
    }
    if (guibutton->id == 2)
    {
        mc->displayGuiScreen(new GuiMultiplayer(this));
    }
    if (guibutton->id == 4)
    {
        mc->shutdown();
    }
    if (guibutton->id == 8)
    {
        mc->displayGuiScreen(new GuiProfileScreen(this));
    }
}

void GuiMainMenu::func_35355_b(int, int, float f) // panorama
{
    using RevisionEngine::platform::gluPerspective;

    Tessellator& tessellator = Tessellator::instance;
    glMatrixMode(5889);
    glPushMatrix();
    glLoadIdentity();
    gluPerspective(120.0f, 1.0f, 0.05f, 10.0f);
    glMatrixMode(5888);
    glPushMatrix();
    glLoadIdentity();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    glEnable(3042);
    glDisable(3008);
    glDisable(2884);
    glDepthMask(false);
    glBlendFunc(770, 771);

    int k = 8;
    for (int l = 0; l < k * k; l++)
    {
        glPushMatrix();
        float f1 = (static_cast<float>(l % k) / static_cast<float>(k) - 0.5f) / 64.0f;
        float f2 = (static_cast<float>(l / k) / static_cast<float>(k) - 0.5f) / 64.0f;
        float f3 = 0.0f;
        glTranslatef(f1, f2, f3);
        glRotatef(util::MathHelper::sin((static_cast<float>(field_35357_f) + f) / 400.0f) * 25.0f + 20.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(-(static_cast<float>(field_35357_f) + f) * 0.1f, 0.0f, 1.0f, 0.0f);

        for (int i1 = 0; i1 < 6; i1++)
        {
            glPushMatrix();
            if (i1 == 1) glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
            if (i1 == 2) glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            if (i1 == 3) glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
            if (i1 == 4) glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            if (i1 == 5) glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

            mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/title/bg/panorama" + std::to_string(i1) + ".png"));

            tessellator.startDrawingQuads();
            tessellator.setColorRGBA_I(0xffffff, 255 / (l + 1));
            tessellator.addVertexWithUV(-1.0, -1.0, 1.0, 0.0, 0.0);
            tessellator.addVertexWithUV(1.0, -1.0, 1.0, 1.0, 0.0);
            tessellator.addVertexWithUV(1.0, 1.0, 1.0, 1.0, 1.0);
            tessellator.addVertexWithUV(-1.0, 1.0, 1.0, 0.0, 1.0);
            tessellator.draw();
            glPopMatrix();
        }

        glPopMatrix();
        glColorMask(true, true, true, false);
    }

    tessellator.setTranslationD(0.0, 0.0, 0.0);
    glColorMask(true, true, true, true);
    glMatrixMode(5889);
    glPopMatrix();
    glMatrixMode(5888);
    glPopMatrix();
    glDepthMask(true);
    glEnable(2884);
    glEnable(3008);
    glEnable(2929);
}

void GuiMainMenu::rotateAndBlurSkybox(float)
{
    glBindTexture(3553, viewportTexture);
    mc->renderEngine->resetBoundTexture();
    glCopyTexSubImage2D(3553, 0, 0, 0, 0, 0, 256, 256);
    glEnable(3042);
    glBlendFunc(770, 771);
    glColorMask(true, true, true, false);

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    int byte0 = 3;
    for (int i = 0; i < byte0; i++)
    {
        tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, 1.0f / static_cast<float>(i + 1));
        float f1 = static_cast<float>(i - byte0 / 2) / 256.0f;
        tessellator.addVertexWithUV(static_cast<double>(width), static_cast<double>(height), zLevel, 0.0 + f1, 0.0);
        tessellator.addVertexWithUV(static_cast<double>(width), 0.0, zLevel, 1.0 + f1, 0.0);
        tessellator.addVertexWithUV(0.0, 0.0, zLevel, 1.0 + f1, 1.0);
        tessellator.addVertexWithUV(0.0, static_cast<double>(height), zLevel, 0.0 + f1, 1.0);
    }

    tessellator.draw();
    glColorMask(true, true, true, true);
}

void GuiMainMenu::renderSkybox(int mouseX, int mouseY, float f)
{
    glViewport(0, 0, 256, 256);
    func_35355_b(mouseX, mouseY, f);
    glDisable(3553);
    glEnable(3553);
    rotateAndBlurSkybox(f);
    rotateAndBlurSkybox(f);
    rotateAndBlurSkybox(f);
    rotateAndBlurSkybox(f);
    rotateAndBlurSkybox(f);
    rotateAndBlurSkybox(f);
    rotateAndBlurSkybox(f);
    rotateAndBlurSkybox(f);
    glViewport(0, 0, mc->displayWidth, mc->displayHeight);

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    float f1 = (width <= height) ? 120.0f / static_cast<float>(height) : 120.0f / static_cast<float>(width);
    float f2 = (static_cast<float>(height) * f1) / 256.0f;
    float f3 = (static_cast<float>(width) * f1) / 256.0f;
    glTexParameteri(3553, 10241, 9729);
    glTexParameteri(3553, 10240, 9729);
    tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, 1.0f);
    int kk = width;
    int ll = height;
    tessellator.addVertexWithUV(0.0, ll, zLevel, 0.5 - f2, 0.5 + f3);
    tessellator.addVertexWithUV(kk, ll, zLevel, 0.5 - f2, 0.5 - f3);
    tessellator.addVertexWithUV(kk, 0.0, zLevel, 0.5 + f2, 0.5 - f3);
    tessellator.addVertexWithUV(0.0, 0.0, zLevel, 0.5 + f2, 0.5 + f3);
    tessellator.draw();
}

void GuiMainMenu::drawScreen(int mouseX, int mouseY, float f)
{
    // Java's 3D panorama is the one background the GLES pipeline cannot
    // render reliably; GLES builds only offer the Console and Beta types for now :(
    if (mc->gameSettings->backgroundType == 0 && !util::GameSettings::isGLESPlatform())
    {
        // Java: the 3D-cube panorama with its gradient overlays.
        renderSkybox(mouseX, mouseY, f);
        drawGradientRect(0, 0, width, height, 0x80ffffff, 0xffffff);
        drawGradientRect(0, 0, width, height, 0, 0x80000000);
    }
    else if (usesConsoleBackground(mc))
    {
        // Console: the scrolling 2D panorama.
        drawConsolePanoramaBackground(mc, width, height, zLevel);
    }
    else
    {
        // Beta: tiled dirt grid.
        drawBackground(0);
    }

    // Mouse movement counts as interaction: it restarts the idle countdown and wakes a faded menu up.
    if (hasLastMouse && (mouseX != lastMouseX || mouseY != lastMouseY))
    {
        resetIdleTimer();
    }
    lastMouseX = mouseX;
    lastMouseY = mouseY;
    hasLastMouse = true;

    // Everything except the logo fades out while the menu is idle.
    // The fade runs off wall-clock time so it is not quantised to the 20 Hz tick.
    const double nowSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    if (lastIdleFrameTime < 0.0)
    {
        lastIdleFrameTime = nowSeconds;
    }
    double frameSeconds = nowSeconds - lastIdleFrameTime;
    lastIdleFrameTime = nowSeconds;
    if (frameSeconds < 0.0)
    {
        frameSeconds = 0.0;
    }
    else if (frameSeconds > 0.1)
    {
        // Do not let a stalled frame (world load, alt-tab) snap the fade.
        frameSeconds = 0.1;
    }
    const bool idle = idleTicks >= kIdleFadeDelayTicks;
    const float fadeStep = static_cast<float>(frameSeconds) / kIdleFadeSeconds;
    idleFade += idle ? fadeStep : -fadeStep;
    if (idleFade < 0.0f)
    {
        idleFade = 0.0f;
    }
    else if (idleFade > 1.0f)
    {
        idleFade = 1.0f;
    }

    const float idleAlpha = 1.0f - idleFade;
    const float logoShift = idleLogoShift();

    // Title logo (stays fully opaque, drifting to the middle of the screen).
    setGuiAlpha(1.0f);
    if (mc->gameSettings->logo == 2)
    {
        // Render the 3D block logo.
        renderMinecraftLogo(f, idleLogoEase());
    }
    else
    {
        static const char* const logoTextures[2] = {"/title/mclogo.png", "/title/revlogo.png"};
        const bool revision11Logo = mc->gameSettings->logo == 1;
        const char* logoTexture = logoTextures[revision11Logo ? 1 : 0];
        const int logoLeftOffset = revision11Logo ? 2 : 0;
        const int logoRightOffset = revision11Logo ? -11 : 0;
        int c = 274;
        int k = width / 2 - c / 2;
        int kLeft = k + logoLeftOffset;
        int logoY = kLogoY;
        mc->renderEngine->bindTexture(mc->renderEngine->getTexture(logoTexture));
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glPushMatrix();
        glTranslatef(0.0f, logoShift, 0.0f);
        if (static_cast<double>(updateCounter) < 0.0001)
        {
            drawTexturedModalRect(kLeft + 0, logoY + 0, 0, 0, 99, 44);
            drawTexturedModalRect(kLeft + 99, logoY + 0, 129, 0, 27, 44);
            drawTexturedModalRect(kLeft + 99 + 26, logoY + 0, 126, 0, 3, 44);
            drawTexturedModalRect(kLeft + 99 + 26 + 3, logoY + 0, 99, 0, 26, 44);
            drawTexturedModalRect(k + 155 + logoRightOffset, logoY + 0, 0, 45, 155, 44);
        }
        else
        {
            drawTexturedModalRect(kLeft + 0, logoY + 0, 0, 0, 155, 44);
            drawTexturedModalRect(k + 155 + logoRightOffset, logoY + 0, 0, 45, 155, 44);
        }
        glPopMatrix();
    }

    // The rest of the menu fades with the idle timer.
    setGuiAlpha(idleAlpha);

    // Splash text with sine-wave scale animation
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setColorOpaque_I(0xffffff);
    glPushMatrix();
    glTranslatef(static_cast<float>(width / 2 + 90), 70.0f, 0.0f);
    glRotatef(-20.0f, 0.0f, 0.0f, 1.0f);
    float nowMs = static_cast<float>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count() % 1000) / 1000.0f;
    float f1 = 1.8f - util::MathHelper::abs(util::MathHelper::sin(nowMs * 3.141593f * 2.0f) * 0.1f);
    f1 = (f1 * 100.0f) / static_cast<float>(fontRenderer->getStringWidth(splashText) + 32);
    glScalef(f1, f1, f1);
    drawCenteredString(fontRenderer, splashText, 0, -8, 0xffff00);
    glPopMatrix();

    // Version and copyright
    const std::string versionLine = std::string("Minecraft 1.1 / Revision11 ") + client::Minecraft::VERSION;
    drawString(fontRenderer, versionLine, 2, height - 10, 0xffffff);
    std::string copyright = "Not affiliated with Mojang AB"; // Copyright Mojang AB. Do not distribute!
    drawString(fontRenderer, copyright, width - fontRenderer->getStringWidth(copyright) - 2, height - 10, 0xffffff);

    // Profile skin preview.
    for (GuiButton* button : controlList)
    {
        if (button->id != 8)
        {
            continue;
        }
        const int centerX = button->xPosition + button->width / 2;
        const int centerY = button->yPosition - 5;

        // Manual rotation: polled every render frame.
        if (rotatingPreview)
        {
            preview.rotateBy(static_cast<float>(mouseX - lastPreviewMouseX));
            lastPreviewMouseX = mouseX;
        }
        preview.render(mc, centerX, centerY, 35.0f, 24.0f, f, idleAlpha * mc->gameSettings->interfaceOpacity);

        const std::string& name = mc->gameSettings->username;
        const int nameWidth = fontRenderer->getStringWidth(name);
        const int nameY = centerY - 85;
        const int nameLeft = centerX - nameWidth / 2 - 1;
        const int nameTop = nameY - 1;
        drawRect(nameLeft, nameTop, nameLeft + nameWidth + 2, nameTop + fontRenderer->FONT_HEIGHT, 0x40000000);
        drawCenteredString(fontRenderer, name, centerX, nameY, 0xffffff, false);
        break;
    }

    drawNotice();

    GuiScreen::drawScreen(mouseX, mouseY, f);

    setGuiAlpha(1.0f);
}

void GuiMainMenu::renderMinecraftLogo(float a, float idleEase)
{
    using RevisionEngine::platform::gluPerspective;

    // The logo is drawn into a separate, shorter viewport pinned to the top of
    // the screen, with its own perspective projection.
    ScaledResolution scaled(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    int h = static_cast<int>(120.0f * static_cast<float>(scaled.scaleFactor));
    if (h < 1)
    {
        h = 1;
    }
    if (h > mc->displayHeight)
    {
        h = mc->displayHeight;
    }

    glMatrixMode(5889); // GL_PROJECTION
    glPushMatrix();
    glLoadIdentity();
    gluPerspective(70.0f, static_cast<float>(mc->displayWidth) / static_cast<float>(h), 0.05f, 100.0f);
    // Idle fade: the viewport slides down so the logo comes to rest in the
    // middle of the screen instead of hugging the top edge.
    const int idleShift = static_cast<int>(static_cast<float>(mc->displayHeight - h) / 2.0f * idleEase);
    glViewport(0, mc->displayHeight - h - idleShift, mc->displayWidth, h);

    glMatrixMode(5888); // GL_MODELVIEW
    glPushMatrix();
    glLoadIdentity();

    glDisable(2884); // GL_CULL_FACE
    glDisable(2896); // GL_LIGHTING
    glEnable(3553);  // GL_TEXTURE_2D
    glEnable(2929);  // GL_DEPTH_TEST
    glDepthMask(true);
    glClear(0x100);  // GL_DEPTH_BUFFER_BIT

    const char* const* logo = rareLogo ? kMinecraftLogoRare : kMinecraftLogo;

    RenderBlocks renderBlocks;
    const int terrainTexture = mc->renderEngine->getTexture("/terrain.png");
    const int shadowTexture = mc->renderEngine->getTexture("/title/black.png");

    for (int pass = 0; pass < 3; pass++)
    {
        glPushMatrix();
        glTranslatef(0.4f, 0.6f, -13.0f);

        if (pass == 0)
        {
            glTranslatef(0.0f, -0.4f, 0.0f);
            glScalef(0.98f, 1.0f, 1.0f);
            glEnable(3042); // GL_BLEND
            glBlendFunc(770, 771); // GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA
        }
        else if (pass == 1)
        {
            glDisable(3042); // GL_BLEND
        }
        else
        {
            glEnable(3042); // GL_BLEND
            glBlendFunc(768, 1); // GL_SRC_COLOR, GL_ONE
        }

        glScalef(1.0f, -1.0f, 1.0f);
        glRotatef(15.0f, 1.0f, 0.0f, 0.0f);
        glScalef(0.89f, 1.0f, 0.4f);
        glTranslatef(-static_cast<float>(logoWidth) * 0.5f, -static_cast<float>(kLogoHeight) * 0.5f, 0.0f);

        if (pass == 0)
        {
            glClear(0x100); // GL_DEPTH_BUFFER_BIT
            mc->renderEngine->bindTexture(shadowTexture);
        }
        else
        {
            if (pass == 1)
            {
                glClear(0x100); // GL_DEPTH_BUFFER_BIT
            }
            mc->renderEngine->bindTexture(terrainTexture);
        }

        for (int y = 0; y < kLogoHeight; y++)
        {
            for (int x = 0; x < logoWidth; x++)
            {
                if (x >= static_cast<int>(std::strlen(logo[y])) || logo[y][x] == ' ')
                {
                    continue;
                }

                const LetterBlock& lb = letterBlocks[x][y];
                float z = lb.yO + (lb.y - lb.yO) * a;
                float scale = 1.0f;
                float alpha = 1.0f;
                if (pass == 0)
                {
                    // The shadow grows and fades as a block falls toward its
                    // resting position.
                    scale = z * 0.04f + 1.0f;
                    alpha = 1.0f / scale;
                    z = 0.0f;
                }

                glPushMatrix();
                glTranslatef(static_cast<float>(x), static_cast<float>(y), z);
                glScalef(scale, scale, scale);
                renderLogoCube(renderBlocks, Block::stone, alpha);
                glPopMatrix();
            }
        }
        glPopMatrix();
    }

    glDisable(3042); // GL_BLEND
    glBlendFunc(770, 771);
    glDepthMask(true);
    glEnable(2929); // GL_DEPTH_TEST - restore the normal GUI state
    glEnable(2884); // GL_CULL_FACE

    glMatrixMode(5888); // GL_MODELVIEW
    glPopMatrix();
    glMatrixMode(5889); // GL_PROJECTION
    glPopMatrix();
    glMatrixMode(5888); // GL_MODELVIEW
    glViewport(0, 0, mc->displayWidth, mc->displayHeight);
}

} // namespace RevisionEngine

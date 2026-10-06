#include "GuiMainMenu.h"

#include "renderer/FontRenderer.h"
#include "renderer/GLAllocation.h"
#include "GuiButton.h"
#include "GuiButtonLanguage.h"
#include "GuiLanguage.h"
#include "GuiMultiplayer.h"
#include "GuiOptions.h"
#include "GuiSelectWorld.h"
#include "GuiTexturePacks.h"
#include "common/ImageData.h"
#include "renderer/RenderEngine.h"
#include "common/StatCollector.h"
#include "common/StringTranslate.h"
#include "util/GameSettings.h"
#include "util/MathHelper.h"

#include "client/Minecraft.h"
#include "platform/GL.h"
#include "renderer/Tessellator.h"

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#include <chrono>
#include <ctime>

namespace RevisionEngine
{

std::mt19937 GuiMainMenu::rand(static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count()));

GuiMainMenu::GuiMainMenu() : updateCounter(0.0f), splashText("missingno"), multiplayerButton(nullptr), field_35357_f(0), viewportTexture(0)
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
}

void GuiMainMenu::updateScreen()
{
    field_35357_f++;
}

bool GuiMainMenu::doesGuiPauseGame()
{
    return false;
}

void GuiMainMenu::keyTyped(const std::string&, int)
{
}

void GuiMainMenu::initGui()
{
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

    StringTranslate* stringtranslate = StringTranslate::getInstance();
    int i = height / 4 + 48;
    controlList.push_back(new GuiButton(1, width / 2 - 100, i, stringtranslate->translateKey("menu.singleplayer")));
    multiplayerButton = new GuiButton(2, width / 2 - 100, i + 24, stringtranslate->translateKey("menu.multiplayer"));
    controlList.push_back(multiplayerButton);

    // Custom buttons for Revision11: GitHub and Discord links
    controlList.push_back(new GuiButton(6, width / 2 - 100, i + 48, 98, 20, stringtranslate->translateKey("menu.github")));
    controlList.push_back(new GuiButton(7, width / 2 + 2, i + 48, 98, 20, stringtranslate->translateKey("menu.discord")));

    // Java 1.5.2 doesn't have the "Texture Packs" (menu.mods) button from
    // the main menu; texture packs are reachable from Options instead.
    // Button id 3 is reserved for the realms button in 1.5.2.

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
    if (guibutton->id == 6)
    {
        // GitHub
        if (SDL_OpenURL("https://github.com/Vimd0/revision11") != 0)
        {
            // Java logs the failure; keep the game running either way.
        }
    }
    if (guibutton->id == 7)
    {
        // Discord
        if (SDL_OpenURL("https://discord.gg/E6XwUDYvsz") != 0)
        {
            // Java logs the failure; keep the game running either way.
        }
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
    renderSkybox(mouseX, mouseY, f);

    // Gradient overlays
    drawGradientRect(0, 0, width, height, 0x80ffffff, 0xffffff);
    drawGradientRect(0, 0, width, height, 0, 0x80000000);

    // Title logo
    static const char* const logoTextures[2] = {"/title/mclogo.png", "/title/revlogo.png"};
    const bool revision11Logo = mc->gameSettings->logo > 0;
    const char* logoTexture = logoTextures[revision11Logo ? 1 : 0];
    const int logoLeftOffset = revision11Logo ? 2 : 0;
    const int logoRightOffset = revision11Logo ? -11 : 0;
    int c = 274;
    int k = width / 2 - c / 2;
    int kLeft = k + logoLeftOffset;
    int logoY = 30;
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture(logoTexture));
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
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
    drawString(fontRenderer, "Minecraft 1.1 / Revision11 v1.0.0", 2, height - 10, 0xffffff);
    std::string copyright = "Not affiliated with Mojang AB"; // Copyright Mojang AB. Do not distribute!
    drawString(fontRenderer, copyright, width - fontRenderer->getStringWidth(copyright) - 2, height - 10, 0xffffff);

    GuiScreen::drawScreen(mouseX, mouseY, f);
}

} // namespace RevisionEngine

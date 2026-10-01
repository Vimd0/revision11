#include "GuiScreen.h"

#include "ChatAllowedCharacters.h"
#include "renderer/FontRenderer.h"
#include "GuiButton.h"
#include "GuiParticle.h"
#include "client/Minecraft.h"

#include "common/SoundManager.h"
#include "renderer/Tessellator.h"
#include "platform/GL.h"
#include "platform/Window.h"
#include "renderer/RenderEngine.h"

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

namespace RevisionEngine
{

GuiScreen::GuiScreen() : mc(nullptr), width(0), height(0), allowUserInput(false), fontRenderer(nullptr), guiParticles(nullptr), selectedButton(nullptr)
{
}

GuiScreen::~GuiScreen()
{
    for (GuiButton* button : controlList)
    {
        delete button;
    }
    controlList.clear();
}

void GuiScreen::drawScreen(int mouseX, int mouseY, float)
{
    for (size_t i = 0; i < controlList.size(); i++)
    {
        GuiButton* button = controlList[i];
        button->drawButton(mc, mouseX, mouseY);
    }
}

void GuiScreen::keyTyped(const std::string&, int keyCode)
{
    if (keyCode == 1)
    {
        mc->displayGuiScreen(nullptr);
        mc->setIngameFocus();
    }
}

std::string GuiScreen::getClipboardString()
{
    const char* text = SDL_GetClipboardText();
    if (text == nullptr)
    {
        return "";
    }
    return std::string(text);
}

void GuiScreen::setClipboardString(const std::string& s)
{
    SDL_SetClipboardText(s.c_str());
}

void GuiScreen::mouseClicked(int mouseX, int mouseY, int button)
{
    if (button == 0)
    {
        for (size_t i = 0; i < controlList.size(); i++)
        {
            GuiButton* guibutton = controlList[i];
            if (guibutton->mousePressed(mc, mouseX, mouseY))
            {
                selectedButton = guibutton;
                if (mc->sndManager != nullptr)
                {
                    mc->sndManager->playSoundFX("random.click", 1.0f, 1.0f);
                }
                actionPerformed(guibutton);
            }
        }
    }
}

void GuiScreen::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (selectedButton != nullptr && button == 0)
    {
        selectedButton->mouseReleased(mouseX, mouseY);
        selectedButton = nullptr;
    }
}

void GuiScreen::actionPerformed(GuiButton*)
{
}

void GuiScreen::setWorldAndResolution(client::Minecraft* minecraft, int w, int h)
{
    guiParticles = new GuiParticle(minecraft);
    mc = minecraft;
    fontRenderer = minecraft->fontRenderer;
    width = w;
    height = h;
    controlList.clear();
    initGui();
}

void GuiScreen::initGui()
{
}

void GuiScreen::handleInput()
{
    handleMouseInput();
}

void GuiScreen::handleMouseInput()
{
    // In Java, this drains Mouse.next()/Keyboard.next() queues.
    // Our port synthesizes these from Window state in
    // Minecraft::pollMouseAndKeyboard(). When a screen is open, the
    // mouse clicks are forwarded here.
}

void GuiScreen::handleKeyboardInput()
{
    // In Java, this drains Keyboard.next(). Our port forwards
    // key events through Minecraft::handleKeyboardInput() when
    // currentScreen != null.
}

void GuiScreen::updateScreen()
{
}

void GuiScreen::mouseClickMove(int, int, int, long)
{
}

void GuiScreen::onGuiClosed()
{
}

void GuiScreen::drawDefaultBackground()
{
    drawWorldBackground(0);
}

void GuiScreen::drawWorldBackground(int tint)
{
    if (mc->theWorld != nullptr)
    {
        drawGradientRect(0, 0, width, height, 0xc0101010, 0xd0101010);
    }
    else
    {
        drawBackground(tint);
    }
}

void GuiScreen::drawBackground(int tint)
{
    glDisable(2896);
    glDisable(2912);

    Tessellator& tessellator = Tessellator::instance;
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/background.png"));
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    float f = 32.0f;
    tessellator.startDrawingQuads();
    tessellator.setColorOpaque_I(0x404040);
    tessellator.addVertexWithUV(0.0, height, 0.0, 0.0, static_cast<double>(height) / f + static_cast<double>(tint));
    tessellator.addVertexWithUV(width, height, 0.0, static_cast<double>(width) / f, static_cast<double>(height) / f + static_cast<double>(tint));
    tessellator.addVertexWithUV(width, 0.0, 0.0, static_cast<double>(width) / f, 0.0 + tint);
    tessellator.addVertexWithUV(0.0, 0.0, 0.0, 0.0, 0.0 + tint);
    tessellator.draw();
}

bool GuiScreen::doesGuiPauseGame()
{
    return true;
}

void GuiScreen::deleteWorld(bool, int)
{
}

void GuiScreen::confirmClicked(bool, int)
{
}

void GuiScreen::selectNextField()
{
}

} // namespace RevisionEngine

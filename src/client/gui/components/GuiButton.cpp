#include "client/gui/components/GuiButton.h"

#include "client/gui/FontRenderer.h"
#include "client/Minecraft.h"
#include "client/GameSettings.h"

#include "platform/GL.h"
#include "client/renderer/RenderEngine.h"

#include <chrono>
#include <cmath>

namespace RevisionEngine
{

namespace
{
float guiPulseSeconds()
{
    using namespace std::chrono;
    return static_cast<float>(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count() % 1000000) / 1000.0f;
}
}

GuiButton::GuiButton(int buttonId, int x, int y, const std::string& text) : GuiButton(buttonId, x, y, 200, 20, text)
{
}

GuiButton::GuiButton(int buttonId, int x, int y, int w, int h, const std::string& text) : id(buttonId), xPosition(x), yPosition(y), width(200), height(20), displayString(text), enabled(true), visible(true)
{
    width = w;
    height = h;
}

int GuiButton::getHoverState(bool mouseOver)
{
    int state = 1;
    if (!enabled)
    {
        state = 0;
    }
    else if (mouseOver)
    {
        state = 2;
    }
    return state;
}

void GuiButton::drawButton(client::Minecraft* minecraft, int mouseX, int mouseY)
{
    if (!visible)
    {
        return;
    }

    FontRenderer* fontrenderer = minecraft->fontRenderer;
    minecraft->renderEngine->bindTexture(minecraft->renderEngine->getTexture("/gui/gui.png"));
    glColor4f(1.0f, 1.0f, 1.0f, getGuiAlpha());

    bool mouseOver = hoverHighlightEnabled && mouseX >= xPosition && mouseY >= yPosition && mouseX < xPosition + width && mouseY < yPosition + height;

    int hoverState = getHoverState(mouseOver);
    drawTexturedModalRect(xPosition, yPosition, 0, 46 + hoverState * 20, width / 2, height);
    drawTexturedModalRect(xPosition + width / 2, yPosition, 200 - width / 2, 46 + hoverState * 20, width / 2, height);

    drawHoverHighlight(mouseOver);

    mouseDragged(minecraft, mouseX, mouseY);

    if (!enabled)
    {
        drawCenteredString(fontrenderer, displayString, xPosition + width / 2, yPosition + (height - 8) / 2, 0xffa0a0a0);
    }
    else if (mouseOver)
    {
        drawCenteredString(fontrenderer, displayString, xPosition + width / 2, yPosition + (height - 8) / 2, 0xffffa0);
    }
    else
    {
        drawCenteredString(fontrenderer, displayString, xPosition + width / 2, yPosition + (height - 8) / 2, 0xe0e0e0);
    }
}

void GuiButton::drawHoverHighlight(bool mouseOver)
{
    const bool highlightPulse = client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr && client::Minecraft::theMinecraft->gameSettings->buttonHighlight;
    if (!highlightPulse || !enabled || !visible || !mouseOver)
    {
        return;
    }

    const float pulse = 0.5f + 0.5f * std::sin(guiPulseSeconds() * 6.2831853f);
    const int fillAlpha = static_cast<int>(28.0f + 48.0f * pulse);
    const int borderAlpha = static_cast<int>(120.0f + 135.0f * pulse);
    drawGradientRect(xPosition + 1, yPosition + 1, xPosition + width - 1, yPosition + height - 1, (fillAlpha << 24) | 0x00ffffff, (fillAlpha << 24) | 0x00ffffff);
    const int borderColor = (borderAlpha << 24) | 0x00ffffff;
    drawHorizontalLine(xPosition, xPosition + width - 1, yPosition, borderColor);
    drawHorizontalLine(xPosition, xPosition + width - 1, yPosition + height - 1, borderColor);
    drawVerticalLine(xPosition, yPosition, yPosition + height - 1, borderColor);
    drawVerticalLine(xPosition + width - 1, yPosition, yPosition + height - 1, borderColor);
}

void GuiButton::mouseDragged(client::Minecraft*, int, int)
{
}

void GuiButton::mouseReleased(int, int)
{
}

bool GuiButton::mousePressed(client::Minecraft*, int mouseX, int mouseY)
{
    return enabled && visible && isMouseOver(mouseX, mouseY);
}

bool GuiButton::isMouseOver(int mouseX, int mouseY) const
{
    return mouseX >= xPosition && mouseY >= yPosition && mouseX < xPosition + width && mouseY < yPosition + height;
}

} // namespace RevisionEngine

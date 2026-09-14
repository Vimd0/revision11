#include "GuiButton.h"

#include "renderer/FontRenderer.h"
#include "client/Minecraft.h"

#include "platform/GL.h"
#include "renderer/RenderEngine.h"

namespace RevisionEngine
{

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
    glBindTexture(3553, minecraft->renderEngine->getTexture("/gui/gui.png"));
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    bool mouseOver = mouseX >= xPosition && mouseY >= yPosition && mouseX < xPosition + width && mouseY < yPosition + height;

    int hoverState = getHoverState(mouseOver);
    drawTexturedModalRect(xPosition, yPosition, 0, 46 + hoverState * 20, width / 2, height);
    drawTexturedModalRect(xPosition + width / 2, yPosition, 200 - width / 2, 46 + hoverState * 20, width / 2, height);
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

void GuiButton::mouseDragged(client::Minecraft* minecraft, int mouseX, int mouseY)
{
}

void GuiButton::mouseReleased(int mouseX, int mouseY)
{
}

bool GuiButton::mousePressed(client::Minecraft* minecraft, int mouseX, int mouseY)
{
    return enabled && visible && mouseX >= xPosition && mouseY >= yPosition && mouseX < xPosition + width && mouseY < yPosition + height;
}

} // namespace RevisionEngine

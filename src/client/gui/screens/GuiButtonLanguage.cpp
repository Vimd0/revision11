#include "client/gui/screens/GuiButtonLanguage.h"

#include "client/Minecraft.h"

#include "platform/GL.h"
#include "client/renderer/RenderEngine.h"

namespace RevisionEngine
{

GuiButtonLanguage::GuiButtonLanguage(int buttonId, int x, int y) : GuiButton(buttonId, x, y, 20, 20, "")
{
}

void GuiButtonLanguage::drawButton(client::Minecraft* minecraft, int mouseX, int mouseY)
{
    if (!visible)
    {
        return;
    }

    minecraft->renderEngine->bindTexture(minecraft->renderEngine->getTexture("/gui/gui.png"));
    glColor4f(1.0f, 1.0f, 1.0f, getGuiAlpha());

    bool mouseOver = mouseX >= xPosition && mouseY >= yPosition && mouseX < xPosition + width && mouseY < yPosition + height;

    int v = 106;
    if (mouseOver)
    {
        v += height;
    }
    drawTexturedModalRect(xPosition, yPosition, 0, v, width, height);

    // This button paints its own face, so it must opt in to the shared focus
    // highlight; the base GuiButton::drawButton is not involved here.
    drawHoverHighlight(mouseOver);
}

} // namespace RevisionEngine

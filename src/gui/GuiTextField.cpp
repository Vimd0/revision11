#include "GuiTextField.h"

#include "ChatAllowedCharacters.h"
#include "renderer/FontRenderer.h"
#include "GuiScreen.h"

namespace RevisionEngine
{

GuiTextField::GuiTextField(GuiScreen* parent, FontRenderer* fontrenderer, int x, int y, int w, int h, const std::string& s) : isFocused(false), isEnabled(true), parentGuiScreen(parent), fontRenderer(fontrenderer), xPos(x), yPos(y), field_(w), height(h), text(s), maxStringLength(0), cursorCounter(0)
{
}

void GuiTextField::setText(const std::string& s)
{
    text = s;
}

void GuiTextField::updateCursorCounter()
{
    cursorCounter++;
}

void GuiTextField::textboxKeyTyped(char c, int i)
{
    if (!isEnabled || !isFocused)
    {
        return;
    }
    // Tab key -> select next field
    if (c == '\t')
    {
        parentGuiScreen->selectNextField();
    }
    // Ctrl+V paste
    if (c == '\026')
    {
        std::string clip = GuiScreen::getClipboardString();
        if (clip.empty())
        {
            return;
        }
        int remaining = 32 - static_cast<int>(text.length());
        if (remaining > static_cast<int>(clip.length()))
        {
            remaining = static_cast<int>(clip.length());
        }
        if (remaining > 0)
        {
            text += clip.substr(0, remaining);
        }
    }
    // Backspace
    if (i == 14 && !text.empty())
    {
        text = text.substr(0, text.length() - 1);
    }
    // Printable characters
    if ((ChatAllowedCharacters::allowedCharacters.find(c) != std::string::npos || c > ' ')
        && (static_cast<int>(text.length()) < maxStringLength || maxStringLength == 0))
    {
        text += c;
    }
}

void GuiTextField::mouseClicked(int mouseX, int mouseY, int button)
{
    (void)button;
    bool inBounds = isEnabled && mouseX >= xPos && mouseX < xPos + field_ && mouseY >= yPos && mouseY < yPos + height;
    setFocused(inBounds);
}

void GuiTextField::setFocused(bool focused)
{
    if (focused && !isFocused)
    {
        cursorCounter = 0;
    }
    isFocused = focused;
}

void GuiTextField::drawTextBox()
{
    drawRect(xPos - 1, yPos - 1, xPos + field_ + 1, yPos + height + 1, 0xffa0a0a0);
    drawRect(xPos, yPos, xPos + field_, yPos + height, 0xff000000);
    if (isEnabled)
    {
        bool showCursor = isFocused && (cursorCounter / 6) % 2 == 0;
        drawString(fontRenderer, text + (showCursor ? "_" : ""), xPos + 4, yPos + (height - 8) / 2, 0xe0e0e0);
    }
    else
    {
        drawString(fontRenderer, text, xPos + 4, yPos + (height - 8) / 2, 0x707070);
    }
}

void GuiTextField::setMaxStringLength(int len)
{
    maxStringLength = len;
}

} // namespace RevisionEngine

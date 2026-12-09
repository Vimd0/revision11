#include "client/gui/components/GuiTextField.h"

#include "client/gui/screens/ChatAllowedCharacters.h"
#include "client/Minecraft.h"
#include "platform/AppPlatform.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/GuiScreen.h"
#include "util/Utf8.h"

namespace RevisionEngine
{

GuiTextField::GuiTextField(GuiScreen* parent, FontRenderer* fontrenderer, int x, int y, int w, int h, const std::string& s) : isFocused(false), isEnabled(true),parentGuiScreen(parent), fontRenderer(fontrenderer), xPos(x), yPos(y), field_(w), height(h), text(s), maxStringLength(32), cursorCounter(0), enableBackgroundDrawing(true), canLoseFocus(true), isFocusedFlag(false), visible(true), lineScrollOffset(0), cursorPosition(0), selectionEnd(0), enabledColor(14737632), disabledColor(7368816)
{
    setCursorPositionEnd();
}

void GuiTextField::setText(const std::string& s)
{
    // Java: text = s.substring(0, maxStringLength) when too long, counting
    // chars — code points here.
    if (utf8::length(s) > maxStringLength)
    {
        text = s.substr(0, utf8::advance(s, 0, maxStringLength));
    }
    else
    {
        text = s;
    }

    setCursorPositionEnd();
}

std::string GuiTextField::getSelectedText() const
{
    int i = cursorPosition < selectionEnd ? cursorPosition : selectionEnd;
    int j = cursorPosition < selectionEnd ? selectionEnd : cursorPosition;
    const std::size_t from = utf8::advance(text, 0, i);
    return text.substr(from, utf8::advance(text, 0, j) - from);
}

void GuiTextField::writeText(const std::string& s)
{
    std::string s1 = ChatAllowedCharacters::filerAllowedCharacters(s);
    int i = cursorPosition < selectionEnd ? cursorPosition : selectionEnd;
    int j = cursorPosition < selectionEnd ? selectionEnd : cursorPosition;
    // Java: k = maxStringLength - text.length() - (i - selectionEnd), all in
    // chars; (i - selectionEnd) is the negative selected span in code points.
    int k = maxStringLength - utf8::length(text) - (i - selectionEnd);
    std::string s2;

    if (!text.empty())
    {
        s2 = text.substr(0, utf8::advance(text, 0, i));
    }

    int l;

    if (k < utf8::length(s1))
    {
        s2 = s2 + s1.substr(0, utf8::advance(s1, 0, k));
        l = k;
    }
    else
    {
        s2 = s2 + s1;
        l = utf8::length(s1);
    }

    if (!text.empty() && j < utf8::length(text))
    {
        s2 = s2 + text.substr(utf8::advance(text, 0, j));
    }

    text = s2;
    moveCursorBy(i - selectionEnd + l);
}

void GuiTextField::deleteWords(int num)
{
    if (!text.empty())
    {
        if (selectionEnd != cursorPosition)
        {
            writeText("");
        }
        else
        {
            deleteFromCursor(getNthWordFromCursor(num) - cursorPosition);
        }
    }
}

void GuiTextField::deleteFromCursor(int num)
{
    if (!text.empty())
    {
        if (selectionEnd != cursorPosition)
        {
            writeText("");
        }
        else
        {
            bool flag = num < 0;
            int i = flag ? cursorPosition + num : cursorPosition;
            int j = flag ? cursorPosition : cursorPosition + num;
            std::string s;

            if (i >= 0)
            {
                s = text.substr(0, utf8::advance(text, 0, i));
            }

            if (j < utf8::length(text))
            {
                s = s + text.substr(utf8::advance(text, 0, j));
            }

            text = s;

            if (flag)
            {
                moveCursorBy(num);
            }
        }
    }
}

int GuiTextField::getNthWordFromCursor(int num)
{
    return getNthWordFromPos(num, getCursorPosition());
}

int GuiTextField::getNthWordFromPos(int num, int)
{
    // Java also ignores par2 and re-anchors on cursorPosition (vanilla quirk).
    return func_73798_a(num, getCursorPosition(), true);
}

int GuiTextField::func_73798_a(int num, int pos, bool skipTrailingSpaces)
{
    // Java scans char by char for ASCII spaces; walk code points. i is a
    // code-point index, converted to bytes only for the text[] lookups.
    int i = pos;
    bool flag = num < 0;
    int j = num < 0 ? -num : num;
    const int total = utf8::length(text);

    for (int k = 0; k < j; k++)
    {
        if (flag)
        {
            while (skipTrailingSpaces && i > 0 && text[utf8::advance(text, 0, i) - 1] == ' ')
            {
                i--;
            }

            while (i > 0 && text[utf8::advance(text, 0, i) - 1] != ' ')
            {
                i--;
            }
        }
        else
        {
            std::size_t next = text.find(' ', utf8::advance(text, 0, i));
            i = next == std::string::npos ? total : utf8::codePointCount(text, 0, next);

            if (skipTrailingSpaces)
            {
                while (i < total && text[utf8::advance(text, 0, i)] == ' ')
                {
                    i++;
                }
            }
        }
    }

    return i;
}

void GuiTextField::moveCursorBy(int diff)
{
    setCursorPosition(selectionEnd + diff);
}

void GuiTextField::setCursorPosition(int pos)
{
    cursorPosition = pos;
    int i = utf8::length(text);

    if (cursorPosition < 0)
    {
        cursorPosition = 0;
    }

    if (cursorPosition > i)
    {
        cursorPosition = i;
    }

    setSelectionPos(cursorPosition);
}

void GuiTextField::setCursorPositionZero()
{
    setCursorPosition(0);
}

void GuiTextField::setCursorPositionEnd()
{
    setCursorPosition(utf8::length(text));
}

bool GuiTextField::textboxKeyTyped(const std::string& c, int i)
{
    if (isEnabled && isFocused)
    {
        switch (c.empty() ? '\0' : c[0])
        {
            case '\001': // Ctrl+A: home with everything selected
                setCursorPositionEnd();
                setSelectionPos(0);
                return true;

            case '\003': // Ctrl+C
                GuiScreen::setClipboardString(getSelectedText());
                return true;

            case '\026': // Ctrl+V
                writeText(GuiScreen::getClipboardString());
                return true;

            case '\030': // Ctrl+X
                GuiScreen::setClipboardString(getSelectedText());
                writeText("");
                return true;

            // Android soft keyboards (and SDL's text-input path) deliver
            // backspace as a control character with keyCode 0 instead of the
            // hardware LWJGL key code, so handle both forms here.
            case '\b':
            case '\x7f':
                if (client::Minecraft::theMinecraft->isCtrlKeyDown())
                {
                    deleteWords(-1);
                }
                else
                {
                    deleteFromCursor(-1);
                }
                return true;

            default:
                switch (i)
                {
                    case 14: // Backspace
                        if (client::Minecraft::theMinecraft->isCtrlKeyDown())
                        {
                            deleteWords(-1);
                        }
                        else
                        {
                            deleteFromCursor(-1);
                        }

                        return true;

                    case 199: // Home
                        if (client::Minecraft::theMinecraft->isShiftKeyDown())
                        {
                            setSelectionPos(0);
                        }
                        else
                        {
                            setCursorPositionZero();
                        }

                        return true;

                    case 203: // Left arrow
                        if (client::Minecraft::theMinecraft->isShiftKeyDown())
                        {
                            if (client::Minecraft::theMinecraft->isCtrlKeyDown())
                            {
                                setSelectionPos(getNthWordFromPos(-1, getSelectionEnd()));
                            }
                            else
                            {
                                setSelectionPos(getSelectionEnd() - 1);
                            }
                        }
                        else if (client::Minecraft::theMinecraft->isCtrlKeyDown())
                        {
                            setCursorPosition(getNthWordFromCursor(-1));
                        }
                        else
                        {
                            moveCursorBy(-1);
                        }

                        return true;

                    case 205: // Right arrow
                        if (client::Minecraft::theMinecraft->isShiftKeyDown())
                        {
                            if (client::Minecraft::theMinecraft->isCtrlKeyDown())
                            {
                                setSelectionPos(getNthWordFromPos(1, getSelectionEnd()));
                            }
                            else
                            {
                                setSelectionPos(getSelectionEnd() + 1);
                            }
                        }
                        else if (client::Minecraft::theMinecraft->isCtrlKeyDown())
                        {
                            setCursorPosition(getNthWordFromCursor(1));
                        }
                        else
                        {
                            moveCursorBy(1);
                        }

                        return true;

                    case 207: // End
                        if (client::Minecraft::theMinecraft->isShiftKeyDown())
                        {
                            setSelectionPos(utf8::length(text));
                        }
                        else
                        {
                            setCursorPositionEnd();
                        }

                        return true;

                    case 211: // Delete
                        if (client::Minecraft::theMinecraft->isCtrlKeyDown())
                        {
                            deleteWords(1);
                        }
                        else
                        {
                            deleteFromCursor(1);
                        }

                        return true;

                    default:
                        // c carries one whole UTF-8 code point
                        if (!c.empty() && ChatAllowedCharacters::isAllowedCharacter(utf8::codePointAt(c, 0)))
                        {
                            writeText(c);
                            return true;
                        }
                        return false;
                }
        }
    }
    else
    {
        return false;
    }
}

bool GuiTextField::isMouseOver(int mouseX, int mouseY) const
{
    return visible && mouseX >= xPos && mouseX < xPos + field_ &&
        mouseY >= yPos && mouseY < yPos + height;
}

void GuiTextField::mouseClicked(int mouseX, int mouseY, int button)
{
    bool flag = mouseX >= xPos && mouseX < xPos + field_ && mouseY >= yPos && mouseY < yPos + height;

    if (canLoseFocus)
    {
        setFocused(isEnabled && flag);
    }

    if (isFocused && button == 0)
    {
        int i = mouseX - xPos;

        if (enableBackgroundDrawing)
        {
            i -= 4;
        }

        // Java: setCursorPosition(trimStringToWidth(s, i).length() +
        // lineScrollOffset) — chars; code points here.
        std::string s = fontRenderer->trimStringToWidth(text.substr(utf8::advance(text, 0, lineScrollOffset)), getWidth());
        setCursorPosition(utf8::length(fontRenderer->trimStringToWidth(s, i)) + lineScrollOffset);
    }
}

void GuiTextField::updateCursorCounter()
{
    cursorCounter++;
}

void GuiTextField::setFocused(bool focused)
{
    if (focused && !isFocused)
    {
        cursorCounter = 0;
    }
    if (focused != isFocused)
    {
        // Android shows the IME only for the focused field; desktop ignores it.
        // Only the chat screen asks the window to pan out of the IME's way.
        RevisionEngine::platform::setTextInputActive(focused, parentGuiScreen != nullptr && parentGuiScreen->keyboardPansScreen());
    }
    isFocused = focused;
}

void GuiTextField::drawTextBox()
{
    if (!getVisible())
    {
        return;
    }

    if (getEnableBackgroundDrawing())
    {
        drawRect(xPos - 1, yPos - 1, xPos + field_ + 1, yPos + height + 1, -6250336);
        drawRect(xPos, yPos, xPos + field_, yPos + height, -16777216);
    }

    int i = isEnabled ? enabledColor : disabledColor;
    int j = cursorPosition - lineScrollOffset;
    int k = selectionEnd - lineScrollOffset;
    std::string s = fontRenderer->trimStringToWidth(text.substr(utf8::advance(text, 0, lineScrollOffset)), getWidth());
    bool flag = j >= 0 && j <= utf8::length(s);
    bool flag1 = isFocused && cursorCounter / 6 % 2 == 0 && flag;
    int l = enableBackgroundDrawing ? xPos + 4 : xPos;
    int i1 = enableBackgroundDrawing ? yPos + (height - 8) / 2 : yPos;
    int j1 = l;

    if (k > utf8::length(s))
    {
        k = utf8::length(s);
    }

    if (!s.empty())
    {
        std::string s1 = flag ? s.substr(0, utf8::advance(s, 0, j)) : s;
        j1 = fontRenderer->drawStringWithShadow(s1, l, i1, i);
    }

    bool flag2 = cursorPosition < utf8::length(text) || utf8::length(text) >= getMaxStringLength();
    int k1 = j1;

    if (!flag)
    {
        k1 = j > 0 ? l + field_ : l;
    }
    else if (flag2)
    {
        k1 = j1 - 1;
        j1--;
    }

    if (!s.empty() && flag && j < utf8::length(s))
    {
        fontRenderer->drawStringWithShadow(s.substr(utf8::advance(s, 0, j)), j1, i1, i);
    }

    if (flag1)
    {
        if (flag2)
        {
            Gui::drawRect(k1, i1 - 1, k1 + 1, i1 + 1 + fontRenderer->FONT_HEIGHT, -3092272);
        }
        else
        {
            fontRenderer->drawStringWithShadow("_", k1, i1, i);
        }
    }

    if (k != j)
    {
        int l1 = l + fontRenderer->getStringWidth(s.substr(0, utf8::advance(s, 0, k)));
        drawCursorVertical(k1, i1 - 1, l1 - 1, i1 + 1 + fontRenderer->FONT_HEIGHT);
    }
}

void GuiTextField::drawCursorVertical(int startLoc, int endLoc, int heightLoc, int bottom)
{
    // Java renders an inverted OR-reverse quad for the selection highlight.
    drawRect(startLoc, endLoc, heightLoc, bottom, 0x805050ff);
}

void GuiTextField::setMaxStringLength(int len)
{
    maxStringLength = len;

    if (utf8::length(text) > len)
    {
        text = text.substr(0, utf8::advance(text, 0, len));
    }
}

void GuiTextField::setTextColor(int enabledColorIn, int disabledColorIn)
{
    enabledColor = enabledColorIn;
    disabledColor = disabledColorIn;
}

int GuiTextField::getWidth() const
{
    return getEnableBackgroundDrawing() ? field_ - 8 : field_;
}

void GuiTextField::setSelectionPos(int pos)
{
    // Java mirrors its lineScrollOffset arithmetic in chars.
    int i = utf8::length(text);

    if (pos > i)
    {
        pos = i;
    }

    if (pos < 0)
    {
        pos = 0;
    }

    selectionEnd = pos;

    if (fontRenderer != nullptr)
    {
        if (lineScrollOffset > i)
        {
            lineScrollOffset = i;
        }

        int j = getWidth();
        std::string s =
            fontRenderer->trimStringToWidth(text.substr(utf8::advance(text, 0, lineScrollOffset)), j);
        int k = utf8::length(s) + lineScrollOffset;

        if (pos > k)
        {
            lineScrollOffset += pos - k;
        }
        else if (pos <= lineScrollOffset)
        {
            lineScrollOffset -= lineScrollOffset - pos;
        }

        if (lineScrollOffset < 0)
        {
            lineScrollOffset = 0;
        }

        if (lineScrollOffset > i)
        {
            lineScrollOffset = i;
        }
    }
}

} // namespace RevisionEngine

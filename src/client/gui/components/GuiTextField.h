#pragma once

#include "client/gui/Gui.h"

#include <string>

namespace RevisionEngine
{

class FontRenderer;

// Editable single-line text field with selection and scrolling.
class GuiTextField : public Gui
{
public:
    GuiTextField(class GuiScreen* parent, FontRenderer* fontrenderer, int x, int y, int width, int height, const std::string& text);
    ~GuiTextField() = default;

    void setText(const std::string& s);
    const std::string& getText() const { return text; }
    std::string getSelectedText() const;
    void writeText(const std::string& s);
    void deleteWords(int num);
    void deleteFromCursor(int num);
    int getNthWordFromCursor(int num);
    int getNthWordFromPos(int num, int pos);
    int func_73798_a(int num, int pos, bool skipTrailingSpaces);
    void moveCursorBy(int diff);
    void setCursorPosition(int pos);
    void setCursorPositionZero();
    void setCursorPositionEnd();
    bool textboxKeyTyped(const std::string& c, int i);
    void mouseClicked(int mouseX, int mouseY, int button);
    void updateCursorCounter();
    void setFocused(bool focused);
    void drawTextBox();
    void setMaxStringLength(int len);
    int getMaxStringLength() const { return maxStringLength; }
    int getCursorPosition() const { return cursorPosition; }
    bool getEnableBackgroundDrawing() const { return enableBackgroundDrawing; }
    void setEnableBackgroundDrawing(bool enabled) { enableBackgroundDrawing = enabled; }
    void setVisible(bool visibleIn) { visible = visibleIn; }
    bool getVisible() const { return visible; }
    void setCanLoseFocus(bool canLoseFocusIn) { canLoseFocus = canLoseFocusIn; }
    int getSelectionEnd() const { return selectionEnd; }
    void setSelectionPos(int pos);
    int getWidth() const;
    int getX() const { return xPos; }
    int getY() const { return yPos; }
    int getHeight() const { return height; }
    bool isMouseOver(int mouseX, int mouseY) const;

    bool isFocused;
    bool isEnabled;

private:
    void drawCursorVertical(int startLoc, int endLoc, int heightLoc, int bottom);

    GuiScreen* parentGuiScreen;
    FontRenderer* fontRenderer;
    int xPos;
    int yPos;
    int field_;  // width (shadowed by Gui::drawRect but matches Java)
    int height;
    std::string text;
    int maxStringLength;
    int cursorCounter;
    bool enableBackgroundDrawing;
    bool canLoseFocus;
    bool isFocusedFlag;
    bool visible;
    int lineScrollOffset;
    int cursorPosition;
    int selectionEnd;
    int enabledColor;
    int disabledColor;
};

} // namespace RevisionEngine

#pragma once

#include "Gui.h"

#include <string>

namespace RevisionEngine
{

class FontRenderer;

class GuiTextField : public Gui
{
public:
    GuiTextField(class GuiScreen* parent, FontRenderer* fontrenderer, int x, int y, int width, int height, const std::string& text);
    ~GuiTextField() = default;

    void setText(const std::string& s);
    const std::string& getText() const { return text; }
    void updateCursorCounter();
    void textboxKeyTyped(char c, int i);
    void mouseClicked(int mouseX, int mouseY, int button);
    void setFocused(bool focused);
    void drawTextBox();
    void setMaxStringLength(int len);

    bool isFocused;
    bool isEnabled;

private:
    GuiScreen* parentGuiScreen;
    FontRenderer* fontRenderer;
    int xPos;
    int yPos;
    int field_;  // width (shadowed by Gui::drawRect but matches Java)
    int height;
    std::string text;
    int maxStringLength;
    int cursorCounter;
};

} // namespace RevisionEngine


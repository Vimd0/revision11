#pragma once

#include "client/gui/Gui.h"

#include <string>

namespace RevisionEngine::client
{
    class Minecraft;
}

namespace RevisionEngine
{

class FontRenderer;

// widget drawn from the /gui/gui.png texture atlas.
class GuiButton : public Gui
{
public:
    GuiButton(int id, int x, int y, const std::string& text);
    GuiButton(int id, int x, int y, int width, int height, const std::string& text);
    virtual ~GuiButton() = default;

    virtual void drawButton(client::Minecraft* minecraft, int mouseX, int mouseY);
    virtual void mouseDragged(client::Minecraft* minecraft, int mouseX, int mouseY);
    virtual void mouseReleased(int mouseX, int mouseY);
    virtual bool mousePressed(client::Minecraft* minecraft, int mouseX, int mouseY);
    bool isMouseOver(int mouseX, int mouseY) const;

    int id;
    int xPosition;
    int yPosition;
    int width;
    int height;
    std::string displayString;
    bool enabled;
    bool visible;
    bool hoverHighlightEnabled = true;

protected:
    virtual int getHoverState(bool mouseOver);
    void drawHoverHighlight(bool mouseOver);
};

} // namespace RevisionEngine


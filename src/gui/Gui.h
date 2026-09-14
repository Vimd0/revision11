#pragma once

#include <string>

namespace RevisionEngine
{

class FontRenderer;

// Elements. Provides draw primitives (drawRect, drawGradientRect,
// drawTexturedModalRect, drawHorizontalLine, drawVerticalLine) and the
// text helpers (drawCenteredString, drawString). zLevel controls the
// depth offset for textured quads.
class Gui
{
public:
    Gui();
    virtual ~Gui() = default;

    float zLevel;

protected:
    void drawHorizontalLine(int x1, int x2, int y, int color);
    void drawVerticalLine(int x, int y1, int y2, int color);
    static void drawRect(int left, int top, int right, int bottom, int color);
    void drawGradientRect(int left, int top, int right, int bottom, int colorTop, int colorBottom);
    void drawCenteredString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color);
    void drawString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color);
    void drawTexturedModalRect(int x, int y, int u, int v, int width, int height);
};

} // namespace RevisionEngine


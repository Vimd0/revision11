#include "Gui.h"

#include "renderer/FontRenderer.h"
#include "renderer/Tessellator.h"

#include "platform/GL.h"

namespace RevisionEngine
{

Gui::Gui() : zLevel(0.0f)
{
}

void Gui::drawHorizontalLine(int x1, int x2, int y, int color)
{
    if (x2 < x1)
    {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }
    drawRect(x1, y, x2 + 1, y + 1, color);
}

void Gui::drawVerticalLine(int x, int y1, int y2, int color)
{
    if (y2 < y1)
    {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }
    drawRect(x, y1 + 1, x + 1, y2, color);
}

void Gui::drawRect(int left, int top, int right, int bottom, int color)
{
    if (left < right)
    {
        int temp = left;
        left = right;
        right = temp;
    }
    if (top < bottom)
    {
        int temp = top;
        top = bottom;
        bottom = temp;
    }

    float a = static_cast<float>((color >> 24) & 0xff) / 255.0f;
    float r = static_cast<float>((color >> 16) & 0xff) / 255.0f;
    float g = static_cast<float>((color >> 8) & 0xff) / 255.0f;
    float b = static_cast<float>(color & 0xff) / 255.0f;

    Tessellator& tessellator = Tessellator::instance;
    glEnable(3042);
    glDisable(3553);
    glBlendFunc(770, 771);
    glColor4f(r, g, b, a);
    tessellator.startDrawingQuads();
    tessellator.addVertex(left, bottom, 0.0);
    tessellator.addVertex(right, bottom, 0.0);
    tessellator.addVertex(right, top, 0.0);
    tessellator.addVertex(left, top, 0.0);
    tessellator.draw();
    glEnable(3553);
    glDisable(3042);
}

void Gui::drawGradientRect(int left, int top, int right, int bottom, int colorTop, int colorBottom)
{
    float a1 = static_cast<float>((colorTop >> 24) & 0xff) / 255.0f;
    float r1 = static_cast<float>((colorTop >> 16) & 0xff) / 255.0f;
    float g1 = static_cast<float>((colorTop >> 8) & 0xff) / 255.0f;
    float b1 = static_cast<float>(colorTop & 0xff) / 255.0f;

    float a2 = static_cast<float>((colorBottom >> 24) & 0xff) / 255.0f;
    float r2 = static_cast<float>((colorBottom >> 16) & 0xff) / 255.0f;
    float g2 = static_cast<float>((colorBottom >> 8) & 0xff) / 255.0f;
    float b2 = static_cast<float>(colorBottom & 0xff) / 255.0f;

    glDisable(3553);
    glEnable(3042);
    glDisable(3008);
    glBlendFunc(770, 771);
    glShadeModel(7425);

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_F(r1, g1, b1, a1);
    tessellator.addVertex(right, top, zLevel);
    tessellator.addVertex(left, top, zLevel);
    tessellator.setColorRGBA_F(r2, g2, b2, a2);
    tessellator.addVertex(left, bottom, zLevel);
    tessellator.addVertex(right, bottom, zLevel);
    tessellator.draw();

    glShadeModel(7424);
    glDisable(3042);
    glEnable(3008);
    glEnable(3553);
}

void Gui::drawCenteredString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color)
{
    fontrenderer->drawStringWithShadow(s, x - fontrenderer->getStringWidth(s) / 2, y, color);
}

void Gui::drawString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color)
{
    fontrenderer->drawStringWithShadow(s, x, y, color);
}

void Gui::drawTexturedModalRect(int x, int y, int u, int v, int width, int height)
{
    constexpr float f = 0.00390625f;  // 1.0F / 256.0F

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(x + 0, y + height, zLevel,
        static_cast<float>(u + 0) * f, static_cast<float>(v + height) * f);
    tessellator.addVertexWithUV(x + width, y + height, zLevel,
        static_cast<float>(u + width) * f, static_cast<float>(v + height) * f);
    tessellator.addVertexWithUV(x + width, y + 0, zLevel,
        static_cast<float>(u + width) * f, static_cast<float>(v + 0) * f);
    tessellator.addVertexWithUV(x + 0, y + 0, zLevel,
        static_cast<float>(u + 0) * f, static_cast<float>(v + 0) * f);
    tessellator.draw();
}

} // namespace RevisionEngine

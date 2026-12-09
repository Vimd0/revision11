#pragma once

#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class FontRenderer;
class ModelBiped;

void playMenuClickSound(client::Minecraft* minecraft);

void drawPlayerModelPreview(client::Minecraft* minecraft, ModelBiped* model, int centerX, int centerY, float scale, float yOffsetBlocks);

bool usesConsoleBackground(client::Minecraft* minecraft);
void drawConsolePanoramaBackground(client::Minecraft* minecraft, int width, int height, float zLevel);
void drawTitleBlockLogo(client::Minecraft* minecraft, int centerX, int centerY);

class PlayerSkinPreview
{
public:
    enum Animation
    {
        Walking = 0,
        Sneaking = 1,
        Attacking = 2
    };

    PlayerSkinPreview();
    ~PlayerSkinPreview();

    // dir: +1 -> next, -1 -> previous.
    void cycleAnimation(int dir);
    // Manual rotation in degrees
    void rotateBy(float degrees);

    // alpha (0..1) fades the whole model, used by the title screen idle fade.
    void render(client::Minecraft* minecraft, int centerX, int centerY, float scale, float yOffsetBlocks, float partialTicks, float alpha = 1.0f);

    Animation getAnimation() const { return animation; }

private:
    void advanceAnimation();

    ModelBiped* model;
    Animation animation;
    float walkAnimSpeedO;
    float walkAnimSpeed;
    float walkAnimPos;
    float swingTime;
    float rotation;
};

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

    // Alpha applied to every primitive drawn through Gui (and to widgets that
    // set their own colours). Screens leave it at 1.0; the title screen lowers it while the menu is idle.
    static void setGuiAlpha(float alpha);
    static float getGuiAlpha();

protected:
    void drawHorizontalLine(int x1, int x2, int y, int color);
    void drawVerticalLine(int x, int y1, int y2, int color);
    static void drawRect(int left, int top, int right, int bottom, int color);
    // Multiplies a 0xRRGGBB(AA) colour by the current GUI alpha.
    static int applyGuiAlpha(int color);
    void drawGradientRect(int left, int top, int right, int bottom, int colorTop, int colorBottom);
    void drawCenteredString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color, bool shadow = true);
    void drawString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color);
    void drawTexturedModalRect(int x, int y, int u, int v, int width, int height);
    void drawTexturedModalRect(int x, int y, int u, int v, int width, int height, int textureWidth, int textureHeight);
};

} // namespace RevisionEngine


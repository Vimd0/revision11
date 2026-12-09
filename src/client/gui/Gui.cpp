#include "client/gui/Gui.h"

#include "client/gui/GuiScreen.h"
#include "world/level/block/Block.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/RenderBlocks.h"
#include "client/model/ModelBiped.h"
#include "client/model/ModelRenderer.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/Tessellator.h"

#include "client/Minecraft.h"
#include "client/sound/SoundManager.h"
#include "client/GameSettings.h"

#include "platform/GL.h"

#include <chrono>
#include <cmath>
#include <vector>

namespace RevisionEngine
{

namespace
{
float g_guiAlpha = 1.0f;
}

Gui::Gui() : zLevel(0.0f)
{
}

void Gui::setGuiAlpha(float alpha)
{
    g_guiAlpha = alpha < 0.0f ? 0.0f : (alpha > 1.0f ? 1.0f : alpha);
}

float Gui::getGuiAlpha()
{
    return g_guiAlpha;
}

int Gui::applyGuiAlpha(int color)
{
    if (g_guiAlpha >= 1.0f)
    {
        return color;
    }
    int alpha = (color >> 24) & 0xff;
    if (alpha == 0)
    {
        // Colours passed without an explicit alpha are opaque.
        alpha = 255;
    }
    return (color & 0x00ffffff) | (static_cast<int>(static_cast<float>(alpha) * g_guiAlpha) << 24);
}

namespace
{
int textColorWithGuiAlpha(int color)
{
    if (g_guiAlpha >= 1.0f)
    {
        return color;
    }
    int alpha = (color >> 24) & 0xff;
    if (alpha == 0)
    {
        alpha = 255;
    }
    int scaled = static_cast<int>(static_cast<float>(alpha) * g_guiAlpha);
    if (scaled < 4)
    {
        scaled = 4;
    }
    return (color & 0x00ffffff) | (scaled << 24);
}
} // namespace

void playMenuClickSound(client::Minecraft* minecraft)
{
    if (minecraft == nullptr || minecraft->sndManager == nullptr)
    {
        return;
    }

    const bool woodClick = minecraft->gameSettings != nullptr && minecraft->gameSettings->clickSound != 0;
    minecraft->sndManager->playSoundFX(woodClick ? "random.wood click" : "random.click", 1.0f, 1.0f);
}

bool usesConsoleBackground(client::Minecraft* minecraft)
{
    return minecraft != nullptr && minecraft->gameSettings != nullptr && minecraft->gameSettings->backgroundType == 1;
}

namespace
{
constexpr int kPanoramaBlurRadius = 2;
constexpr int kPanoramaBlurPasses = 3;

struct PanoramaBlurCache
{
    RevisionEngine::RenderEngine* engine = nullptr;
    int texture[2] = {-1, -1}; // 0 = day (_S), 1 = night (_N)
};

PanoramaBlurCache g_panoramaBlur;

void blurPanoramaHorizontal(const std::vector<int>& source, std::vector<int>& target, int width, int height, int radius)
{
    const int taps = radius * 2 + 1;
    for (int y = 0; y < height; y++)
    {
        const std::size_t row = static_cast<std::size_t>(y) * static_cast<std::size_t>(width);
        for (int x = 0; x < width; x++)
        {
            int a = 0;
            int r = 0;
            int g = 0;
            int b = 0;
            for (int tap = -radius; tap <= radius; tap++)
            {
                // The strip scrolls as a loop, so the edges must wrap rather
                // than fade to black where the left and right meet.
                const int sampleX = ((x + tap) % width + width) % width;
                const int color = source[row + static_cast<std::size_t>(sampleX)];
                a += (color >> 24) & 0xff;
                r += (color >> 16) & 0xff;
                g += (color >> 8) & 0xff;
                b += color & 0xff;
            }
            target[row + static_cast<std::size_t>(x)] = ((a / taps) << 24) | ((r / taps) << 16) | ((g / taps) << 8) | (b / taps);
        }
    }
}

void blurPanoramaVertical(const std::vector<int>& source, std::vector<int>& target, int width, int height, int radius)
{
    const int taps = radius * 2 + 1;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int a = 0;
            int r = 0;
            int g = 0;
            int b = 0;
            for (int tap = -radius; tap <= radius; tap++)
            {
                // Vertical edges are clamped: the band has real sky above and
                // ground below, so there is nothing to wrap into.
                int sampleY = y + tap;
                if (sampleY < 0)
                {
                    sampleY = 0;
                }
                else if (sampleY >= height)
                {
                    sampleY = height - 1;
                }
                const int color = source[static_cast<std::size_t>(sampleY) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)];
                a += (color >> 24) & 0xff;
                r += (color >> 16) & 0xff;
                g += (color >> 8) & 0xff;
                b += color & 0xff;
            }
            target[static_cast<std::size_t>(y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)] = ((a / taps) << 24) | ((r / taps) << 16) | ((g / taps) << 8) | (b / taps);
        }
    }
}

int blurredPanoramaTexture(client::Minecraft* minecraft, const std::string& path, bool night)
{
    RevisionEngine::RenderEngine* engine = minecraft->renderEngine;
    if (g_panoramaBlur.engine != engine)
    {
        g_panoramaBlur = PanoramaBlurCache();
        g_panoramaBlur.engine = engine;
    }

    int& cached = g_panoramaBlur.texture[night ? 1 : 0];
    if (cached >= 0)
    {
        return cached;
    }

    std::shared_ptr<ImageData> image = engine->loadTextureImage(path);
    if (image == nullptr || image->width <= 1 || image->height <= 1)
    {
        return -1;
    }

    // Three box passes on each axis approximate a Gaussian closely enough that
    // the softened strip has no visible box-shaped banding.
    std::vector<int> pixels = image->argb;
    std::vector<int> scratch(pixels.size());
    for (int pass = 0; pass < kPanoramaBlurPasses; pass++)
    {
        blurPanoramaHorizontal(pixels, scratch, image->width, image->height, kPanoramaBlurRadius);
        blurPanoramaVertical(scratch, pixels, image->width, image->height, kPanoramaBlurRadius);
    }

    std::shared_ptr<ImageData> blurred = ImageData::create(image->width, image->height);
    blurred->argb = std::move(pixels);
    cached = engine->allocateAndSetupTexture(blurred);
    engine->bindTexture(cached);
    return cached;
}
} // namespace

void drawConsolePanoramaBackground(client::Minecraft* minecraft, int width, int height, float zLevel)
{
    if (minecraft == nullptr || minecraft->renderEngine == nullptr || width <= 0 || height <= 0)
    {
        return;
    }

    glDisable(2896);
    glDisable(2912);

    // a wide 820x144 strip that scrolls horizontally and loops.
    const bool night = GuiScreen::isPanoramaNight();
    const char* path = night ? "/title/Panorama_Background_N.png" : "/title/Panorama_Background_S.png";
    int texture = blurredPanoramaTexture(minecraft, path, night);
    if (texture < 0)
    {
        texture = minecraft->renderEngine->getTexture(path);
    }
    minecraft->renderEngine->bindTexture(texture);
    // Applied per draw because a texture refresh resets the filter to nearest.
    minecraft->renderEngine->setBoundTextureFilter(false);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    const float scale = static_cast<float>(height) / 144.0f;
    const float texWidth = 820.0f * scale;
    const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    const float offset = static_cast<float>(std::fmod(seconds, 90.0)) / 90.0f * texWidth;

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.setColorOpaque_I(0xffffff);
    for (float x = -offset; x < static_cast<float>(width); x += texWidth)
    {
        tessellator.addVertexWithUV(static_cast<double>(x), static_cast<double>(height), zLevel, 0.0, 1.0);
        tessellator.addVertexWithUV(static_cast<double>(x) + texWidth, static_cast<double>(height), zLevel, 1.0, 1.0);
        tessellator.addVertexWithUV(static_cast<double>(x) + texWidth, 0.0, zLevel, 1.0, 0.0);
        tessellator.addVertexWithUV(static_cast<double>(x), 0.0, zLevel, 0.0, 0.0);
    }
    tessellator.draw();
}

void drawPlayerModelPreview(client::Minecraft* minecraft, ModelBiped* model, int centerX, int centerY, float scale, float yOffsetBlocks)
{
    if (minecraft == nullptr || model == nullptr)
    {
        return;
    }

    // Slow idle turn: ~12 seconds per revolution.
    const long nowMs = static_cast<long>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count());
    const float bodyRotY = static_cast<float>((nowMs / 30) % 360);

    const bool shading = minecraft->gameSettings != nullptr && minecraft->gameSettings->entityShading;

    glEnable(32826); // GL_RESCALE_NORMAL
    glEnable(2903);  // GL_COLOR_MATERIAL
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glPushMatrix();

    glTranslatef(static_cast<float>(centerX), static_cast<float>(centerY), 50.0f);
    glScalef(-scale, scale, scale);
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

    glRotatef(135.0f, 0.0f, 1.0f, 0.0f);
    RenderHelper::enableStandardItemLighting(shading);
    glRotatef(-135.0f, 0.0f, 1.0f, 0.0f);

    minecraft->renderEngine->bindTexture(minecraft->renderEngine->getTexture("/mob/char.png"));
    glEnable(3008); // GL_ALPHA_TEST

    glRotatef(180.0f - bodyRotY, 0.0f, 1.0f, 0.0f);
    glScalef(-1.0f, -1.0f, 1.0f);

    const float fs = 0.0625f;
    glTranslatef(0.0f, -yOffsetBlocks * fs - (1.0f / 128.0f), 0.0f);

    model->render(nullptr, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, fs);

    glPopMatrix();
    RenderHelper::disableStandardItemLighting();
    glDisable(2903);
    glDisable(32826);
}

namespace
{
constexpr float kSwingCycle = 18.0f;
} // namespace

PlayerSkinPreview::PlayerSkinPreview() : model(new ModelBiped()), animation(Walking), walkAnimSpeedO(0.0f), walkAnimSpeed(0.0f), walkAnimPos(0.0f), swingTime(0.0f), rotation(0.0f)
{
}

PlayerSkinPreview::~PlayerSkinPreview()
{
    delete model;
}

void PlayerSkinPreview::advanceAnimation()
{
    // Console advances the walk anim on every render frame.
    // The walk speed eases toward 0.1 and the position advances by it.
    walkAnimSpeedO = walkAnimSpeed;
    walkAnimSpeed += (0.1f - walkAnimSpeed) * 0.4f;
    walkAnimPos += walkAnimSpeed;

    if (animation == Attacking)
    {
        swingTime += 1.0f;
        if (swingTime >= kSwingCycle)
        {
            swingTime = 0.0f;
        }
    }
}

void PlayerSkinPreview::cycleAnimation(int dir)
{
    const int count = 3;
    int value = static_cast<int>(animation) + dir;
    value = (value % count + count) % count;
    animation = static_cast<Animation>(value);
    swingTime = 0.0f;
}

void PlayerSkinPreview::rotateBy(float degrees)
{
    rotation += degrees;
    while (rotation > 180.0f)
    {
        rotation -= 360.0f;
    }
    while (rotation < -180.0f)
    {
        rotation += 360.0f;
    }
}

void PlayerSkinPreview::render(client::Minecraft* minecraft, int centerX, int centerY, float scale, float yOffsetBlocks, float partialTicks, float alpha)
{
    if (minecraft == nullptr || model == nullptr || minecraft->renderEngine == nullptr)
    {
        return;
    }

    // Advance the pose once per render frame.
    advanceAnimation();
    const float a = partialTicks;
    float ws = walkAnimSpeedO + (walkAnimSpeed - walkAnimSpeedO) * a;
    const float wp = walkAnimPos - walkAnimSpeed * (1.0f - a);
    if (ws > 1.0f)
    {
        ws = 1.0f;
    }

    if (animation != Attacking)
    {
        swingTime = 0.0f;
    }

    model->isRiding = false;
    model->isSneak = (animation == Sneaking);
    model->heldItemLeft = 0;
    model->heldItemRight = (animation == Attacking) ? 1 : 0;
    model->aimedBow = false;
    // ModelBiped drives the arm-swing pose through the (misnamed) onGround field; -9990 disables it entirely.
    model->onGround = (animation == Attacking) ? (swingTime / kSwingCycle) : -9990.0f;
    if (animation != Attacking)
    {
        // ModelBiped::setRotationAngles only writes the body yaw and the arm
        // pivot offsets while swinging, so at -9990 those fields would keep
        // their last swing values and the pose would freeze. Reset them to the model's neutral pose.
        model->bipedBody->rotateAngleY = 0.0f;
        model->bipedRightArm->rotationPointX = -5.0f;
        model->bipedRightArm->rotationPointZ = 0.0f;
        model->bipedLeftArm->rotationPointX = 5.0f;
        model->bipedLeftArm->rotationPointZ = 0.0f;
    }

    const bool shading = minecraft->gameSettings != nullptr && minecraft->gameSettings->entityShading;
    const bool fading = alpha < 1.0f;
    if (fading)
    {
        glEnable(3042); // GL_BLEND
        glBlendColor(0.0f, 0.0f, 0.0f, alpha);
        glBlendFunc(32771, 32772); // GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA
    }

    glEnable(32826); // GL_RESCALE_NORMAL
    glEnable(2903);  // GL_COLOR_MATERIAL
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glPushMatrix();

    glTranslatef(static_cast<float>(centerX), static_cast<float>(centerY), 50.0f);
    glScalef(-scale, scale, scale);
    glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

    glRotatef(135.0f, 0.0f, 1.0f, 0.0f);
    RenderHelper::enableStandardItemLighting(shading);
    glRotatef(-135.0f, 0.0f, 1.0f, 0.0f);

    std::string skin = "/mob/char.png";
    if (minecraft->gameSettings != nullptr)
    {
        const std::string path = minecraft->gameSettings->getSkinTexturePath();
        if (!path.empty())
        {
            skin = path;
        }
    }
    minecraft->renderEngine->bindTexture(minecraft->renderEngine->getTexture(skin));
    glEnable(3008); // GL_ALPHA_TEST

    glRotatef(180.0f - rotation, 0.0f, 1.0f, 0.0f);
    glScalef(-1.0f, -1.0f, 1.0f);

    const float fs = 0.0625f;
    glTranslatef(0.0f, -yOffsetBlocks * fs - (1.0f / 128.0f), 0.0f);

    model->render(nullptr, wp, ws, 0.0f, 0.0f, 0.0f, fs);

    glPopMatrix();
    RenderHelper::disableStandardItemLighting();
    glDisable(2903);
    glDisable(32826);
    if (fading)
    {
        glBlendFunc(770, 771);
        glDisable(3042);
    }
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

    float a = static_cast<float>((color >> 24) & 0xff) / 255.0f * g_guiAlpha;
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
    // While the GUI is fading, keep blending on for whatever is drawn next
    // (text and textured quads rely on the caller's blend state).
    if (g_guiAlpha < 1.0f)
    {
        glEnable(3042);
    }
    else
    {
        glDisable(3042);
    }
}

void Gui::drawGradientRect(int left, int top, int right, int bottom, int colorTop, int colorBottom)
{
    float a1 = static_cast<float>((colorTop >> 24) & 0xff) / 255.0f * g_guiAlpha;
    float r1 = static_cast<float>((colorTop >> 16) & 0xff) / 255.0f;
    float g1 = static_cast<float>((colorTop >> 8) & 0xff) / 255.0f;
    float b1 = static_cast<float>(colorTop & 0xff) / 255.0f;

    float a2 = static_cast<float>((colorBottom >> 24) & 0xff) / 255.0f * g_guiAlpha;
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
    if (g_guiAlpha < 1.0f)
    {
        glEnable(3042);
    }
    else
    {
        glDisable(3042);
    }
    glEnable(3008);
    glEnable(3553);
}

void Gui::drawCenteredString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color, bool shadow)
{
    if (g_guiAlpha <= 0.0f)
    {
        return;
    }
    if (g_guiAlpha < 1.0f)
    {
        glEnable(3042);
        glBlendFunc(770, 771);
    }
    const int left = x - fontrenderer->getStringWidth(s) / 2;
    if (shadow)
    {
        fontrenderer->drawStringWithShadow(s, left, y, textColorWithGuiAlpha(color));
    }
    else
    {
        fontrenderer->drawString(s, left, y, textColorWithGuiAlpha(color));
    }
}

void Gui::drawString(FontRenderer* fontrenderer, const std::string& s, int x, int y, int color)
{
    if (g_guiAlpha <= 0.0f)
    {
        return;
    }
    if (g_guiAlpha < 1.0f)
    {
        glEnable(3042);
        glBlendFunc(770, 771);
    }
    fontrenderer->drawStringWithShadow(s, x, y, textColorWithGuiAlpha(color));
}

void Gui::drawTexturedModalRect(int x, int y, int u, int v, int width, int height)
{
    drawTexturedModalRect(x, y, u, v, width, height, width, height);
}

void Gui::drawTexturedModalRect(int x, int y, int u, int v, int width, int height, int textureWidth, int textureHeight)
{
    constexpr float f = 0.00390625f;  // 1.0F / 256.0F

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    if (g_guiAlpha < 1.0f)
    {
        // Quads drawn without an explicit colour use the GL colour state; give
        // them an explicit one so the GUI alpha is applied.
        tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, g_guiAlpha);
        glEnable(3042);
        glBlendFunc(770, 771);
    }
    tessellator.addVertexWithUV(x + 0, y + height, zLevel, static_cast<float>(u + 0) * f, static_cast<float>(v + textureHeight) * f);
    tessellator.addVertexWithUV(x + width, y + height, zLevel, static_cast<float>(u + textureWidth) * f, static_cast<float>(v + textureHeight) * f);
    tessellator.addVertexWithUV(x + width, y + 0, zLevel, static_cast<float>(u + textureWidth) * f, static_cast<float>(v + 0) * f);
    tessellator.addVertexWithUV(x + 0, y + 0, zLevel, static_cast<float>(u + 0) * f, static_cast<float>(v + 0) * f);
    tessellator.draw();
}

namespace
{

constexpr int kTitleLogoRows = 5;
constexpr float kTitleLogoPixelsPerBlock = 7.0f;

const char* const kTitleLogo[kTitleLogoRows] =
{
    " *   * * *   * *** *** *** *** *** ***",
    " ** ** * **  * *   *   * * * * *    * ",
    " * * * * * * * **  *   **  *** **   * ",
    " *   * * *  ** *   *   * * * * *    * ",
    " *   * * *   * *** *** * * * * *    * "
};

constexpr int kTitleLogoWidth = 39;

void renderTitleLogoCube(RenderBlocks& renderBlocks, Block* block)
{
    Tessellator& tessellator = Tessellator::instance;
    renderBlocks.setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);

    glPushMatrix();
    glTranslatef(-0.5f, -0.5f, -0.5f);
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, 1.0f);
    renderBlocks.renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(0));
    tessellator.setColorRGBA_F(0.5f, 0.5f, 0.5f, 1.0f);
    renderBlocks.renderTopFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(1));
    tessellator.setColorRGBA_F(0.8f, 0.8f, 0.8f, 1.0f);
    renderBlocks.renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(2));
    renderBlocks.renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(3));
    tessellator.setColorRGBA_F(0.6f, 0.6f, 0.6f, 1.0f);
    renderBlocks.renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(4));
    renderBlocks.renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(5));
    tessellator.draw();
    glPopMatrix();
}

} // namespace

void drawTitleBlockLogo(client::Minecraft* minecraft, int centerX, int centerY)
{
    if (minecraft == nullptr || minecraft->renderEngine == nullptr)
    {
        return;
    }

    RenderBlocks renderBlocks;
    minecraft->renderEngine->bindTexture(minecraft->renderEngine->getTexture("/terrain.png"));
    glEnable(3553);
    glDisable(2896);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(static_cast<float>(centerX), static_cast<float>(centerY), 0.0f);
    glScalef(kTitleLogoPixelsPerBlock, kTitleLogoPixelsPerBlock, kTitleLogoPixelsPerBlock);
    glRotatef(-18.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(14.0f, 0.0f, 1.0f, 0.0f);
    glTranslatef(-static_cast<float>(kTitleLogoWidth) * 0.5f, static_cast<float>(kTitleLogoRows) * 0.5f, 0.0f);

    for (int y = 0; y < kTitleLogoRows; y++)
    {
        for (int x = 0; x < kTitleLogoWidth; x++)
        {
            if (kTitleLogo[y][x] == ' ')
            {
                continue;
            }
            glPushMatrix();
            glTranslatef(static_cast<float>(x), -static_cast<float>(y), 0.0f);
            renderTitleLogoCube(renderBlocks, Block::stone);
            glPopMatrix();
        }
    }
    glPopMatrix();

    glEnable(2896);
}

} // namespace RevisionEngine

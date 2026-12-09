#include "client/gui/screens/GuiIntro.h"

#include "client/gui/screens/GuiMainMenu.h"
#include "client/Minecraft.h"
#include "client/sound/SoundManager.h"
#include "platform/GL.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

namespace
{
const int kMovieFps = 30;
const int kTickRate = 20;

// Per-stage fade-in / hold / fade-out lengths, in movie frames.
const int kFadeInFrames[2] = {9, 9};
const int kHoldFrames[2] = {76, 82};
const int kFadeOutFrames[2] = {8, 8};

int stageIndex(int stage)
{
    return stage > 1 ? 1 : (stage < 0 ? 0 : stage);
}

// Convert a duration from movie frames (30 fps) to game ticks (20 tps),
// rounded to the nearest tick.
int framesToTicks(int frames)
{
    return (frames * kTickRate + kMovieFps / 2) / kMovieFps;
}

const char* const kLogos[2] = {"/title/mojang.png", "/title/vimdo.png"};
const int kLogoSizes[2] = {256, 256};
} // anonymous namespace

GuiIntro::GuiIntro() : ticks(0), stage(0), musicStarted(false)
{
}

void GuiIntro::initGui()
{
    ticks = 0;
    stage = 0;
    musicStarted = false;
    controlList.clear();
}

int GuiIntro::currentStageLength() const
{
    const int i = stageIndex(stage);
    return framesToTicks(kFadeInFrames[i]) + framesToTicks(kHoldFrames[i]) + framesToTicks(kFadeOutFrames[i]);
}

float GuiIntro::currentAlpha() const
{
    const int i = stageIndex(stage);
    const int fadeIn = framesToTicks(kFadeInFrames[i]);
    const int hold = framesToTicks(kHoldFrames[i]);
    const int fadeOut = framesToTicks(kFadeOutFrames[i]);
    const int stageLength = fadeIn + hold + fadeOut;

    if (ticks < fadeIn)
    {
        return static_cast<float>(ticks) / static_cast<float>(fadeIn);
    }
    if (ticks < fadeIn + hold)
    {
        return 1.0f;
    }
    if (ticks < stageLength)
    {
        return static_cast<float>(stageLength - ticks) / static_cast<float>(fadeOut);
    }
    return 0.0f;
}

const char* GuiIntro::currentLogo() const
{
    return kLogos[stage > 0 ? 1 : 0];
}

int GuiIntro::currentLogoSize() const
{
    return kLogoSizes[stage > 0 ? 1 : 0];
}

void GuiIntro::advanceStage()
{
    stage++;
    ticks = 0;
    if (stage > 1)
    {
        mc->displayGuiScreen(new GuiMainMenu());
    }
}

void GuiIntro::updateScreen()
{
    // When the Music Delay setting is off, begin playback as soon as the
    // intro appears instead of waiting for the in-world music timer.
    if (!musicStarted && !mc->gameSettings->musicDelay)
    {
        mc->sndManager->playRandomMusicIfReady();
        musicStarted = true;
    }

    ticks++;
    if (ticks >= currentStageLength())
    {
        advanceStage();
    }
}

void GuiIntro::drawScreen(int, int, float)
{
    // Solid white backdrop so the logo reads over the loading screen.
    drawRect(0, 0, width, height, 0xffffffff);

    const int size = currentLogoSize();
    const int x = width / 2 - size / 2;
    const int y = height / 2 - size / 2;
    const float alpha = currentAlpha();

    mc->renderEngine->bindTexture(mc->renderEngine->getTexture(currentLogo()));
    glEnable(3042);
    glBlendFunc(770, 771);
    glColor4f(1.0f, 1.0f, 1.0f, alpha);

    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_F(1.0f, 1.0f, 1.0f, alpha);
    tessellator.addVertexWithUV(static_cast<double>(x), static_cast<double>(y + size), 0.0, 0.0, 1.0);
    tessellator.addVertexWithUV(static_cast<double>(x + size), static_cast<double>(y + size), 0.0, 1.0, 1.0);
    tessellator.addVertexWithUV(static_cast<double>(x + size), static_cast<double>(y), 0.0, 1.0, 0.0);
    tessellator.addVertexWithUV(static_cast<double>(x), static_cast<double>(y), 0.0, 0.0, 0.0);
    tessellator.draw();

    glDisable(3042);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

bool GuiIntro::doesGuiPauseGame()
{
    return false;
}

void GuiIntro::keyTyped(const std::string&, int)
{
    advanceStage();
}

void GuiIntro::mouseClicked(int, int, int)
{
    advanceStage();
}

} // namespace RevisionEngine

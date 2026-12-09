#include "client/gui/LoadingScreenRenderer.h"
#include "client/Minecraft.h"
#include "client/gui/Gui.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/ScaledResolution.h"
#include "client/renderer/Tessellator.h"
#include "client/renderer/RenderEngine.h"

#include "platform/GL.h"

#include <chrono>

namespace RevisionEngine
{

namespace
{

std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

LoadingScreenRenderer::LoadingScreenRenderer(client::Minecraft* minecraft) : mc(minecraft), lastUpdateTime(0), isSaving(false)
{
}

void LoadingScreenRenderer::printText(const std::string& s)
{
    isSaving = false;
    setupDisplay(s);
}

void LoadingScreenRenderer::displaySavingString(const std::string&)
{
    if (!mc->running())
    {
        if (isSaving)
        {
            return;
        }
        else
        {
            throw std::runtime_error("Not running");
        }
    }
    isSaving = true;
    setupDisplay(currentString);
}

void LoadingScreenRenderer::setupDisplay(const std::string& s)
{
    if (!mc->running())
    {
        if (isSaving)
        {
            return;
        }
        else
        {
            throw std::runtime_error("Not running");
        }
    }
    currentString = s;
    // Use the live framebuffer size (displayWidth/displayHeight), not
    // getWidth()/getHeight(): the latter are frozen at the launch-time window
    // size (Minecraft.width/height are only set during init), so a resized
    // window would stretch the loading screen.
    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    glClear(256);
    glMatrixMode(5889);
    glLoadIdentity();
    glOrtho(0.0, scaledresolution.scaledWidthD, scaledresolution.scaledHeightD, 0.0, 100.0, 300.0);
    glMatrixMode(5888);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -200.0f);
}

void LoadingScreenRenderer::displayLoadingString(const std::string& s)
{
    if (!mc->running())
    {
        if (isSaving)
        {
            return;
        }
        else
        {
            throw std::runtime_error("Not running");
        }
    }
    lastUpdateTime = 0;
    lowerString = s;
    setLoadingProgress(-1);
    lastUpdateTime = 0;
}

void LoadingScreenRenderer::setLoadingProgress(int i)
{
    if (!mc->running())
    {
        if (isSaving)
        {
            return;
        }
        else
        {
            throw std::runtime_error("Not running");
        }
    }
    std::int64_t now = currentTimeMillis();
    if (now - lastUpdateTime < 20)
    {
        return;
    }
    lastUpdateTime = now;

    ScaledResolution scaledresolution(*mc->gameSettings, mc->displayWidth, mc->displayHeight);
    int j = scaledresolution.getScaledWidth();
    int k = scaledresolution.getScaledHeight();

    glClear(256);
    glMatrixMode(5889);
    glLoadIdentity();
    glOrtho(0.0, scaledresolution.scaledWidthD, scaledresolution.scaledHeightD, 0.0, 100.0, 300.0);
    glMatrixMode(5888);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -200.0f);
    glDisable(3042); // GL_BLEND
    glColorMask(true, true, true, true);
    glEnable(2929); // GL_DEPTH_TEST
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(16640);
    mc->markFrameRepainted();

    Tessellator& tessellator = Tessellator::instance;
    if (usesConsoleBackground(mc))
    {
        drawConsolePanoramaBackground(mc, j, k, 0.0f);
    }
    else
    {
        int tex = mc->renderEngine->getTexture("/gui/background.png");
        mc->renderEngine->bindTexture(tex);
        float f = 32.0f;
        tessellator.startDrawingQuads();
        tessellator.setColorOpaque_I(0x404040);
        tessellator.addVertexWithUV(0.0, k, 0.0, 0.0, static_cast<double>(k) / f);
        tessellator.addVertexWithUV(j, k, 0.0, static_cast<double>(j) / f, static_cast<double>(k) / f);
        tessellator.addVertexWithUV(j, 0.0, 0.0, static_cast<double>(j) / f, 0.0);
        tessellator.addVertexWithUV(0.0, 0.0, 0.0, 0.0, 0.0);
        tessellator.draw();
    }

    if (i >= 0)
    {
        int barWidth = 100;
        int barHeight = 2;
        int x1 = j / 2 - barWidth / 2;
        int y1 = k / 2 + 16;
        glDisable(3553);
        tessellator.startDrawingQuads();
        tessellator.setColorOpaque_I(0x808080);
        tessellator.addVertex(x1, y1, 0.0);
        tessellator.addVertex(x1, y1 + barHeight, 0.0);
        tessellator.addVertex(x1 + barWidth, y1 + barHeight, 0.0);
        tessellator.addVertex(x1 + barWidth, y1, 0.0);
        tessellator.setColorOpaque_I(0x80ff80);
        tessellator.addVertex(x1, y1, 0.0);
        tessellator.addVertex(x1, y1 + barHeight, 0.0);
        tessellator.addVertex(x1 + i, y1 + barHeight, 0.0);
        tessellator.addVertex(x1 + i, y1, 0.0);
        tessellator.draw();
        glEnable(3553);
    }

    if (!currentString.empty())
    {
        mc->fontRenderer->drawStringWithShadow(
            currentString,
            (j - mc->fontRenderer->getStringWidth(currentString)) / 2,
            k / 2 - 4 - 16, 0xffffff);
    }
    if (!lowerString.empty())
    {
        mc->fontRenderer->drawStringWithShadow(
            lowerString,
            (j - mc->fontRenderer->getStringWidth(lowerString)) / 2,
            (k / 2 - 4) + 8, 0xffffff);
    }

    mc->swapBuffers();
}

} // namespace RevisionEngine


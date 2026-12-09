#include "client/gui/components/GuiSlotServer.h"
#include "client/gui/screens/GuiMultiplayer.h"
#include "client/gui/components/GuiButton.h"
#include "client/multiplayer/ThreadPollServers.h"
#include "world/level/storage/ServerNBTStorage.h"
#include "server/LanServer.h"
#include "locale/StatCollector.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"

#include "client/Minecraft.h"
#include "platform/GL.h"

#include <chrono>
#include <memory>
#include <mutex>
#include <string>

namespace RevisionEngine
{

GuiSlotServer::GuiSlotServer(GuiMultiplayer* guiMultiplayer) : GuiSlot(guiMultiplayer->mc, guiMultiplayer->width, guiMultiplayer->height, 32, guiMultiplayer->height - 64, 36), owner(guiMultiplayer)
{
}

int GuiSlotServer::getSize()
{
    return static_cast<int>(owner->serverList.size()) + static_cast<int>(owner->listofLanServers.size()) + 1;
}

void GuiSlotServer::elementClicked(int index, bool doubleClick)
{
    const int internetCount = static_cast<int>(owner->serverList.size());
    const int total = internetCount + static_cast<int>(owner->listofLanServers.size());
    if (index >= total)
    {
        return;
    }
    owner->selectedServer = index;
    const bool canSelect = owner->selectedServer >= 0 && owner->selectedServer < getSize();
    const bool isInternet = owner->selectedServer < internetCount;
    owner->buttonSelect->enabled = canSelect;
    owner->buttonEdit->enabled = isInternet;
    owner->buttonDelete->enabled = isInternet;
    if (doubleClick && canSelect)
    {
        owner->joinServer(index);
    }
}

bool GuiSlotServer::isSelected(int index)
{
    return index == owner->selectedServer;
}

int GuiSlotServer::getContentHeight()
{
    return getSize() * 36;
}

void GuiSlotServer::drawBackground()
{
    owner->drawDefaultBackground();
}

void GuiSlotServer::drawSlot(int i, int j, int k, int, Tessellator* tessellator)
{
    const int internetCount = static_cast<int>(owner->serverList.size());
    if (i < internetCount)
    {
        drawInternetSlot(i, j, k, tessellator);
    }
    else if (i < internetCount + static_cast<int>(owner->listofLanServers.size()))
    {
        drawLanSlot(i, j, k, tessellator);
    }
    else
    {
        drawScanningSlot(j, k, tessellator);
    }
}

void GuiSlotServer::drawLanSlot(int index, int j, int k, Tessellator* /*tessellator*/)
{
    const std::shared_ptr<LanServer> lan = owner->listofLanServers[index - static_cast<int>(owner->serverList.size())];
    mc->fontRenderer->drawStringWithShadow(StatCollector::translateToLocal("lanServer.title"), j + 2, k + 1, 0xffffff);
    mc->fontRenderer->drawStringWithShadow(lan->getServerMotd(), j + 2, k + 12, 0x808080);
    mc->fontRenderer->drawStringWithShadow(lan->getServerIpPort(), j + 2, k + 12 + 11, 0x303030);
}

void GuiSlotServer::drawScanningSlot(int /*j*/, int k, Tessellator* /*tessellator*/)
{
    const std::string text = StatCollector::translateToLocal("lanServer.scanning");
    mc->fontRenderer->drawStringWithShadow(text, owner->width / 2 - mc->fontRenderer->getStringWidth(text) / 2, k + 1, 0xffffff);

    std::string spinner;
    switch (owner->ticksOpened / 3 % 4)
    {
    case 0:
    default:
        spinner = "O o o";
        break;
    case 1:
    case 3:
        spinner = "o O o";
        break;
    case 2:
        spinner = "o o O";
        break;
    }
    mc->fontRenderer->drawStringWithShadow(spinner, owner->width / 2 - mc->fontRenderer->getStringWidth(spinner) / 2, k + 12, 0x808080);
}

void GuiSlotServer::drawInternetSlot(int i, int j, int k, Tessellator* tessellator)
{
    std::shared_ptr<ServerNBTStorage> server = owner->serverList[i];

    // Start a background poll if this slot has not been polled yet
    {
        std::lock_guard<std::mutex> lock(GuiMultiplayer::getLock());
        if (GuiMultiplayer::getThreadsPending() < 5 && !server->polled)
        {
            server->polled = true;
            server->lag = -2;
            server->motd = "";
            server->playerCount = "";
            GuiMultiplayer::incrementThreadsPending();
            (new ThreadPollServers(server))->start();
        }
    }

    // Use mc->fontRenderer->drawStringWithShadow (public) instead of
    // owner->drawString (protected on Gui, inaccessible from GuiSlot subclass).
    mc->fontRenderer->drawStringWithShadow(server->name, j + 2, k + 1, 0xffffff);
    mc->fontRenderer->drawStringWithShadow(server->motd, j + 2, k + 12, 0x808080);

    int playerCountWidth = mc->fontRenderer->getStringWidth(server->playerCount);
    mc->fontRenderer->drawStringWithShadow(server->playerCount, (j + 215) - playerCountWidth, k + 12, 0x808080);

    mc->fontRenderer->drawStringWithShadow(server->host, j + 2, k + 12 + 11, 0x303030);

    // Connection status icon — draw from /gui/icons.png atlas.
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/icons.png"));

    int iconU = 0;
    int iconV = 0;
    std::string tooltip;

    if (server->polled && server->lag != -2)
    {
        iconU = 0;
        if (server->lag < 0)
        {
            iconV = 5;
        }
        else if (server->lag < 150)
        {
            iconV = 0;
        }
        else if (server->lag < 300)
        {
            iconV = 1;
        }
        else if (server->lag < 600)
        {
            iconV = 2;
        }
        else if (server->lag < 1000)
        {
            iconV = 3;
        }
        else
        {
            iconV = 4;
        }
        if (server->lag < 0)
        {
            tooltip = "(no connection)";
        }
        else
        {
            tooltip = std::to_string(server->lag) + "ms";
        }
    }
    else
    {
        // Poll in-flight — animated polling indicator.
        iconU = 1;
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        int animFrame = static_cast<int>((now / 100 + static_cast<long long>(i * 2)) & 7LL);
        if (animFrame > 4)
        {
            animFrame = 8 - animFrame;
        }
        iconV = animFrame;
        tooltip = "Polling..";
    }

    // Inline drawTexturedModalRect (protected on Gui, not accessible here).
    constexpr float f = 0.00390625f;  // 1.0F / 256.0F
    int iconX = j + 205;
    int iconY = k;
    int iconW = 10;
    int iconH = 8;
    int srcU = 0 + iconU * 10;
    int srcV = 176 + iconV * 8;
    tessellator->startDrawingQuads();
    tessellator->addVertexWithUV(iconX + 0, iconY + iconH, 0.0, static_cast<float>(srcU + 0) * f, static_cast<float>(srcV + iconH) * f);
    tessellator->addVertexWithUV(iconX + iconW, iconY + iconH, 0.0, static_cast<float>(srcU + iconW) * f, static_cast<float>(srcV + iconH) * f);
    tessellator->addVertexWithUV(iconX + iconW, iconY + 0, 0.0, static_cast<float>(srcU + iconW) * f, static_cast<float>(srcV + 0) * f);
    tessellator->addVertexWithUV(iconX + 0, iconY + 0, 0.0, static_cast<float>(srcU + 0) * f, static_cast<float>(srcV + 0) * f);
    tessellator->draw();

    // Tooltip for the connection icon (hover detection).
    int hoverPad = 4;
    if (field_35409_k >= iconX - hoverPad && field_35408_l >= iconY - hoverPad && field_35409_k <= iconX + iconW + hoverPad && field_35408_l <= iconY + iconH + hoverPad)
    {
        owner->tooltipText = tooltip;
    }
}

} // namespace RevisionEngine

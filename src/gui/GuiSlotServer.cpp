#include "GuiSlotServer.h"
#include "GuiMultiplayer.h"
#include "GuiButton.h"
#include "world/ServerNBTStorage.h"
#include "renderer/FontRenderer.h"
#include "renderer/RenderEngine.h"
#include "renderer/Tessellator.h"

#include "client/Minecraft.h"
#include "platform/GL.h"

#include <chrono>
#include <string>

namespace RevisionEngine
{

GuiSlotServer::GuiSlotServer(GuiMultiplayer* guiMultiplayer) : GuiSlot(guiMultiplayer->mc, guiMultiplayer->width, guiMultiplayer->height, 32, guiMultiplayer->height - 64, 36), owner(guiMultiplayer)
{
}

int GuiSlotServer::getSize()
{
    return static_cast<int>(owner->serverList.size());
}

void GuiSlotServer::elementClicked(int index, bool doubleClick)
{
    owner->selectedServer = index;
    bool valid = owner->selectedServer >= 0 && owner->selectedServer < getSize();
    owner->buttonSelect->enabled = valid;
    owner->buttonEdit->enabled = valid;
    owner->buttonDelete->enabled = valid;
    if (doubleClick && valid)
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
    return static_cast<int>(owner->serverList.size()) * 36;
}

void GuiSlotServer::drawBackground()
{
    owner->drawDefaultBackground();
}

void GuiSlotServer::drawSlot(int i, int j, int k, int l, Tessellator* tessellator)
{
    ServerNBTStorage* server = owner->serverList[i];

    // Use mc->fontRenderer->drawStringWithShadow (public) instead of
    // owner->drawString (protected on Gui, inaccessible from GuiSlot subclass).
    mc->fontRenderer->drawStringWithShadow(server->name, static_cast<float>(j + 2), static_cast<float>(k + 1), 0xffffff);
    mc->fontRenderer->drawStringWithShadow(server->motd, static_cast<float>(j + 2), static_cast<float>(k + 12), 0x808080);

    int playerCountWidth = mc->fontRenderer->getStringWidth(server->playerCount);
    mc->fontRenderer->drawStringWithShadow(server->playerCount, static_cast<float>((j + 215) - playerCountWidth), static_cast<float>(k + 12), 0x808080);

    mc->fontRenderer->drawStringWithShadow(server->host, static_cast<float>(j + 2), static_cast<float>(k + 12 + 11), 0x303030);

    // Connection status icon — draw from /gui/icons.png atlas.
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBindTexture(3553,
        mc->renderEngine->getTexture("/gui/icons.png"));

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
        // Not yet polled — animated polling indicator.
        // deferred: ThreadPollServers — server polling not implemented yet.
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

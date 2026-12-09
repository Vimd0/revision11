#include "client/gui/screens/GuiDownloadTerrain.h"
#include "network/NetClientHandler.h"
#include "network/packet/Packet0KeepAlive.h"
#include "client/gui/FontRenderer.h"
#include "locale/StringTranslate.h"

namespace RevisionEngine
{

GuiDownloadTerrain::GuiDownloadTerrain(NetClientHandler* netHandler) : netHandler(netHandler), updateCounter(0)
{
}

void GuiDownloadTerrain::keyTyped(const std::string&, int)
{
}

void GuiDownloadTerrain::initGui()
{
    controlList.clear();
}

void GuiDownloadTerrain::updateScreen()
{
    updateCounter++;
    if (updateCounter % 20 == 0)
    {
        netHandler->addToSendQueue(new Packet0KeepAlive());
    }
    if (netHandler != nullptr)
    {
        netHandler->processReadPackets();
    }
}

void GuiDownloadTerrain::actionPerformed(GuiButton*)
{
}

void GuiDownloadTerrain::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawBackground(0);
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("multiplayer.downloadingTerrain"), width / 2, height / 2 - 50, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

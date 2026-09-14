#include "GuiDownloadTerrain.h"
#include "renderer/FontRenderer.h"
#include "common/StringTranslate.h"

namespace RevisionEngine
{

GuiDownloadTerrain::GuiDownloadTerrain(NetClientHandler* netHandler) : netHandler(netHandler), updateCounter(0)
{
}

void GuiDownloadTerrain::keyTyped(char c, int keyCode)
{
}

void GuiDownloadTerrain::initGui()
{
    controlList.clear();
}

void GuiDownloadTerrain::updateScreen()
{
    updateCounter++;
    // deferred: Packet0KeepAlive — networking not implemented yet.
    // if (updateCounter % 20 == 0) { netHandler->addToSendQueue(new Packet0KeepAlive()); }
    if (netHandler != nullptr)
    {
        // deferred: netHandler->processReadPackets();
    }
}

void GuiDownloadTerrain::actionPerformed(GuiButton* guibutton)
{
}

void GuiDownloadTerrain::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawBackground(0);
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("multiplayer.downloadingTerrain"),
        width / 2, height / 2 - 50, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine

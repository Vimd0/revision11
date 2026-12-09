#include "client/gui/screens/GuiDispenser.h"
#include "client/Minecraft.h"
#include "world/inventory/ContainerDispenser.h"
#include "client/gui/FontRenderer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "client/renderer/RenderEngine.h"
#include "locale/StatCollector.h"
#include "world/level/block/entity/TileEntityDispenser.h"
#include "platform/GL.h"

namespace RevisionEngine
{

GuiDispenser::GuiDispenser(InventoryPlayer* inventoryplayer, TileEntityDispenser* tileentitydispenser) : GuiContainer(new ContainerDispenser(inventoryplayer, tileentitydispenser))
{
}

void GuiDispenser::drawGuiContainerForegroundLayer(int, int)
{
    mc->fontRenderer->drawString("Dispenser", 60, 6, 0x404040);
    mc->fontRenderer->drawString("Inventory", 8, (ySize - 96) + 2, 0x404040);
}

void GuiDispenser::drawGuiContainerBackgroundLayer(float f, int i, int j)
{
    (void)f;
    (void)i;
    (void)j;
    int k = mc->renderEngine->getTexture("/gui/trap.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(k);
    int l = (width - xSize) / 2;
    int i1 = (height - ySize) / 2;
    drawTexturedModalRect(l, i1, 0, 0, xSize, ySize);
}

} // namespace RevisionEngine

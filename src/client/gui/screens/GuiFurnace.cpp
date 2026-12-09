#include "client/gui/screens/GuiFurnace.h"
#include "client/Minecraft.h"
#include "world/inventory/ContainerFurnace.h"
#include "client/gui/FontRenderer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "client/renderer/RenderEngine.h"
#include "locale/StatCollector.h"
#include "world/level/block/entity/TileEntityFurnace.h"
#include "platform/GL.h"

namespace RevisionEngine
{

GuiFurnace::GuiFurnace(InventoryPlayer* inventoryplayer, TileEntityFurnace* tileentityfurnace) : GuiContainer(new ContainerFurnace(inventoryplayer, tileentityfurnace)), furnaceInventory(tileentityfurnace)
{
}

void GuiFurnace::drawGuiContainerForegroundLayer(int, int)
{
    mc->fontRenderer->drawString("Furnace", 60, 6, 0x404040);
    mc->fontRenderer->drawString("Inventory", 8, (ySize - 96) + 2, 0x404040);
}

void GuiFurnace::drawGuiContainerBackgroundLayer(float f, int i, int j)
{
    (void)f;
    (void)i;
    (void)j;
    int k = mc->renderEngine->getTexture("/gui/furnace.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(k);
    int l = (width - xSize) / 2;
    int i1 = (height - ySize) / 2;
    drawTexturedModalRect(l, i1, 0, 0, xSize, ySize);
    if (furnaceInventory->isBurning())
    {
        int j1 = furnaceInventory->getBurnTimeRemainingScaled(12);
        drawTexturedModalRect(l + 56, (i1 + 36 + 12) - j1, 176, 12 - j1, 14, j1 + 2);
    }
    int k1 = furnaceInventory->getCookProgressScaled(24);
    drawTexturedModalRect(l + 79, i1 + 34, 176, 14, k1 + 1, 16);
}

} // namespace RevisionEngine

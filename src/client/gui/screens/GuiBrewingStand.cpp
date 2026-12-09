#include "client/gui/screens/GuiBrewingStand.h"
#include "client/Minecraft.h"
#include "world/inventory/ContainerBrewingStand.h"
#include "client/gui/FontRenderer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "client/renderer/RenderEngine.h"
#include "locale/StatCollector.h"
#include "world/level/block/entity/TileEntityBrewingStand.h"
#include "platform/GL.h"

namespace RevisionEngine
{

GuiBrewingStand::GuiBrewingStand(InventoryPlayer* inventoryplayer, TileEntityBrewingStand* tileentitybrewingstand) : GuiContainer(new ContainerBrewingStand(inventoryplayer, tileentitybrewingstand)), brewingStandInventory(tileentitybrewingstand)
{
}

void GuiBrewingStand::drawGuiContainerForegroundLayer(int, int)
{
    mc->fontRenderer->drawString("Brewing Stand", 56, 6, 0x404040);
    mc->fontRenderer->drawString("Inventory", 8, (ySize - 96) + 2, 0x404040);
}

void GuiBrewingStand::drawGuiContainerBackgroundLayer(float f, int i, int j)
{
    (void)f;
    (void)i;
    (void)j;
    int k = mc->renderEngine->getTexture("/gui/alchemy.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(k);
    int l = (width - xSize) / 2;
    int i1 = (height - ySize) / 2;
    drawTexturedModalRect(l, i1, 0, 0, xSize, ySize);
    int j1 = brewingStandInventory->getBrewTime();
    if (j1 > 0)
    {
        int k1 = static_cast<int>(28.0f * (1.0f - static_cast<float>(j1) / 400.0f));
        if (k1 > 0)
        {
            drawTexturedModalRect(l + 97, i1 + 16, 176, 0, 9, k1);
        }
        int l1 = (j1 / 2) % 7;
        switch (l1)
        {
            case 6: k1 = 0; break;
            case 5: k1 = 6; break;
            case 4: k1 = 11; break;
            case 3: k1 = 16; break;
            case 2: k1 = 20; break;
            case 1: k1 = 24; break;
            case 0: k1 = 29; break;
        }
        if (k1 > 0)
        {
            drawTexturedModalRect(l + 65, (i1 + 14 + 29) - k1, 185, 29 - k1, 12, k1);
        }
    }
}

} // namespace RevisionEngine

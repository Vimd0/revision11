#include "client/gui/screens/GuiChest.h"
#include "client/Minecraft.h"
#include "world/inventory/ContainerChest.h"
#include "client/gui/FontRenderer.h"
#include "world/inventory/IInventory.h"
#include "client/renderer/RenderEngine.h"
#include "platform/GL.h"

namespace RevisionEngine
{

GuiChest::GuiChest(IInventory* iinventory, IInventory* iinventory1) : GuiContainer(new ContainerChest(iinventory, iinventory1)), upperChestInventory(iinventory), lowerChestInventory(iinventory1), inventoryRows(0)
{
    allowUserInput = false;
    int c = 222;
    int i = c - 108;
    inventoryRows = iinventory1->getSizeInventory() / 9;
    ySize = i + inventoryRows * 18;
}

void GuiChest::drawGuiContainerForegroundLayer(int, int)
{
    mc->fontRenderer->drawString(lowerChestInventory->getInvName(), 8, 6, 0x404040);
    mc->fontRenderer->drawString(upperChestInventory->getInvName(), 8, (ySize - 96) + 2, 0x404040);
}

void GuiChest::drawGuiContainerBackgroundLayer(float f, int i, int j)
{
    (void)f;
    (void)i;
    (void)j;
    int k = mc->renderEngine->getTexture("/gui/container.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(k);
    int l = (width - xSize) / 2;
    int i1 = (height - ySize) / 2;
    drawTexturedModalRect(l, i1, 0, 0, xSize, inventoryRows * 18 + 17);
    drawTexturedModalRect(l, i1 + inventoryRows * 18 + 17, 0, 126, xSize, 96);
}

} // namespace RevisionEngine

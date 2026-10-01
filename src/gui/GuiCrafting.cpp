#include "gui/GuiCrafting.h"

#include "inventory/ContainerWorkbench.h"
#include "renderer/FontRenderer.h"
#include "inventory/InventoryPlayer.h"
#include "renderer/RenderEngine.h"
#include "common/StatCollector.h"
#include "world/World.h"
#include "platform/GL.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiCrafting::GuiCrafting(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k) : GuiContainer(new ContainerWorkbench(inventoryplayer, world, i, j, k))
{
}

void GuiCrafting::drawGuiContainerBackgroundLayer(float, int, int)
{
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/crafting.png"));
    int i = (width - xSize) / 2;
    int j = (height - ySize) / 2;
    drawTexturedModalRect(i, j, 0, 0, xSize, ySize);
}

void GuiCrafting::drawGuiContainerForegroundLayer(int, int)
{
    fontRenderer->drawString("Crafting", 28, 6, 0x404040);
    fontRenderer->drawString("Inventory", 8, ySize - 96 + 2, 0x404040);
}

} // namespace RevisionEngine


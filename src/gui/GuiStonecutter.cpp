#include "gui/GuiStonecutter.h"

#include "inventory/ContainerWorkbench.h"
#include "inventory/InventoryPlayer.h"
#include "renderer/FontRenderer.h"
#include "renderer/RenderEngine.h"
#include "world/World.h"
#include "platform/GL.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiStonecutter::GuiStonecutter(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k) : GuiContainer(new ContainerWorkbench(inventoryplayer, world, i, j, k))
{
}

void GuiStonecutter::drawGuiContainerBackgroundLayer(float, int, int)
{
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(mc->renderEngine->getTexture("/gui/crafting.png"));
    int i = (width - xSize) / 2;
    int j = (height - ySize) / 2;
    drawTexturedModalRect(i, j, 0, 0, xSize, ySize);
}

void GuiStonecutter::drawGuiContainerForegroundLayer(int, int)
{
    fontRenderer->drawString("Stonecutter", 28, 6, 0x404040);
    fontRenderer->drawString("Inventory", 8, ySize - 96 + 2, 0x404040);
}

} // namespace RevisionEngine

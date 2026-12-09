#include "client/gui/screens/GuiStats.h"
#include "client/gui/components/GuiSlotStatsGeneral.h"
#include "client/gui/components/GuiSlotStatsItem.h"
#include "client/gui/components/GuiSlotStatsBlock.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/entity/RenderItem.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"
#include "world/item/Item.h"
#include "locale/StringTranslate.h"
#include "locale/StatCollector.h"

#include "client/Minecraft.h"
#include "platform/GL.h"

namespace RevisionEngine
{

static RenderItem* s_renderItem = new RenderItem();

GuiStats::GuiStats(GuiScreen* guiscreen, StatFileWriter* statfilewriter) : parentGui(guiscreen), statFileWriter(statfilewriter), slotGeneral(nullptr), slotItem(nullptr), slotBlock(nullptr), selectedSlot(nullptr)
{
    statsTitle = "Select world";
}

void GuiStats::initGui()
{
    statsTitle = StatCollector::translateToLocal("gui.stats");
    slotGeneral = new GuiSlotStatsGeneral(this);
    slotGeneral->registerScrollButtons(1, 1);
    slotItem = new GuiSlotStatsItem(this);
    slotItem->registerScrollButtons(1, 1);
    slotBlock = new GuiSlotStatsBlock(this);
    slotBlock->registerScrollButtons(1, 1);
    selectedSlot = slotGeneral;
    addHeaderButtons();
}

void GuiStats::addHeaderButtons()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.push_back(new GuiButton(0, width / 2 + 4, height - 28, 150, 20, stringtranslate->translateKey("gui.done")));
    controlList.push_back(new GuiButton(1, width / 2 - 154, height - 52, 100, 20, stringtranslate->translateKey("stat.generalButton")));
    GuiButton* blocksBtn = new GuiButton(2, width / 2 - 46, height - 52, 100, 20, stringtranslate->translateKey("stat.blocksButton"));
    GuiButton* itemsBtn = new GuiButton(3, width / 2 + 62, height - 52, 100, 20, stringtranslate->translateKey("stat.itemsButton"));
    if (slotBlock->getSize() == 0)
    {
        blocksBtn->enabled = false;
    }
    if (slotItem->getSize() == 0)
    {
        itemsBtn->enabled = false;
    }
    controlList.push_back(blocksBtn);
    controlList.push_back(itemsBtn);
}

void GuiStats::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == 0)
    {
        mc->displayGuiScreen(parentGui);
    }
    else if (guibutton->id == 1)
    {
        selectedSlot = slotGeneral;
    }
    else if (guibutton->id == 3)
    {
        selectedSlot = slotItem;
    }
    else if (guibutton->id == 2)
    {
        selectedSlot = slotBlock;
    }
    else
    {
        selectedSlot->actionPerformed(guibutton);
    }
}

void GuiStats::drawScreen(int i, int j, float f)
{
    selectedSlot->drawScreen(i, j, f);
    drawCenteredString(fontRenderer, statsTitle, width / 2, 20, 0xffffff);
    GuiScreen::drawScreen(i, j, f);
}

void GuiStats::mouseClicked(int mouseX, int mouseY, int button)
{
    if (button == 0 && selectedSlot != nullptr)
    {
        selectedSlot->touchDown(mouseX, mouseY);
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiStats::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    GuiScreen::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
    if (clickedButton == 0 && selectedSlot != nullptr)
    {
        selectedSlot->touchDrag(mouseX, mouseY);
    }
}

void GuiStats::scrollScreen(float amount)
{
    if (selectedSlot != nullptr)
    {
        selectedSlot->scrollBy(amount);
    }
}

void GuiStats::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (button == 0 && selectedSlot != nullptr && selectedSlot->touchUp(mouseX, mouseY))
    {
        return;
    }
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
}

void GuiStats::drawItemSprite(int i, int j, int k)
{
    drawButtonBackground(i + 1, j + 1);
    glEnable(32826);
    RenderHelper::func_41089_c();
    s_renderItem->drawItemIntoGui(fontRenderer, mc->renderEngine, k, 0, Item::itemsList[static_cast<std::size_t>(k)]->getIconFromDamage(0), i + 2, j + 2);
    RenderHelper::disableStandardItemLighting();
    glDisable(32826);
}

void GuiStats::drawButtonBackground(int i, int j)
{
    drawSprite(i, j, 0, 0);
}

void GuiStats::drawSprite(int i, int j, int k, int l)
{
    int i1 = mc->renderEngine->getTexture("/gui/slot.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    mc->renderEngine->bindTexture(i1);
    Tessellator* tessellator = &Tessellator::instance;
    tessellator->startDrawingQuads();
    tessellator->addVertexWithUV(i + 0, j + 18, zLevel, (float)(k + 0) * 0.0078125f, (float)(l + 18) * 0.0078125f);
    tessellator->addVertexWithUV(i + 18, j + 18, zLevel, (float)(k + 18) * 0.0078125f, (float)(l + 18) * 0.0078125f);
    tessellator->addVertexWithUV(i + 18, j + 0, zLevel, (float)(k + 18) * 0.0078125f, (float)(l + 0) * 0.0078125f);
    tessellator->addVertexWithUV(i + 0, j + 0, zLevel, (float)(k + 0) * 0.0078125f, (float)(l + 0) * 0.0078125f);
    tessellator->draw();
}

client::Minecraft* GuiStats::getMinecraft(GuiStats* guistats)
{
    return guistats->mc;
}

FontRenderer* GuiStats::getFontRenderer1(GuiStats* guistats)
{
    return guistats->fontRenderer;
}

StatFileWriter* GuiStats::getStatsFileWriter(GuiStats* guistats)
{
    return guistats->statFileWriter;
}

void GuiStats::drawStringSt(GuiStats* guistats, FontRenderer* fontrenderer, const std::string& s, int x, int y, int color)
{
    guistats->drawString(fontrenderer, s, x, y, color);
}

void GuiStats::drawSpriteSt(GuiStats* guistats, int i, int j, int k, int l)
{
    guistats->drawSprite(i, j, k, l);
}

void GuiStats::drawGradientRectSt(GuiStats* guistats, int i, int j, int k, int l, int i1, int j1)
{
    guistats->drawGradientRect(i, j, k, l, i1, j1);
}

void GuiStats::drawItemSpriteSt(GuiStats* guistats, int i, int j, int k)
{
    guistats->drawItemSprite(i, j, k);
}

} // namespace RevisionEngine

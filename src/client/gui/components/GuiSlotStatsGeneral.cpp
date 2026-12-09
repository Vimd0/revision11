#include "client/gui/components/GuiSlotStatsGeneral.h"
#include "client/gui/screens/GuiStats.h"
#include "stats/StatList.h"
#include "stats/StatBase.h"
#include "stats/StatFileWriter.h"
#include "client/gui/FontRenderer.h"
#include "locale/StatCollector.h"
#include "client/renderer/Tessellator.h"

namespace RevisionEngine
{

GuiSlotStatsGeneral::GuiSlotStatsGeneral(GuiStats* guistats) : GuiSlot(GuiStats::getMinecraft(guistats), guistats->width, guistats->height, 32, guistats->height - 64, 10), field_27276_a(guistats)
{
    setAllowSelectionHighlight(false);
}

int GuiSlotStatsGeneral::getSize()
{
    return static_cast<int>(StatList::generalStats.size());
}

void GuiSlotStatsGeneral::elementClicked(int, bool)
{
}

bool GuiSlotStatsGeneral::isSelected(int)
{
    return false;
}

int GuiSlotStatsGeneral::getContentHeight()
{
    return getSize() * 10;
}

void GuiSlotStatsGeneral::drawBackground()
{
    field_27276_a->drawDefaultBackground();
}

void GuiSlotStatsGeneral::drawSlot(int i, int j, int k, int, Tessellator*)
{
    StatBase* statbase = StatList::generalStats[i];
    GuiStats::drawStringSt(field_27276_a, GuiStats::getFontRenderer1(field_27276_a), StatCollector::translateToLocal(statbase->func_44020_i()), j + 2, k + 1, i % 2 != 0 ? 0x909090 : 0xffffff);
    std::string s = statbase->func_27084_a(GuiStats::getStatsFileWriter(field_27276_a)->writeStat(statbase));
    GuiStats::drawStringSt(field_27276_a, GuiStats::getFontRenderer1(field_27276_a), s, (j + 2 + 213) - GuiStats::getFontRenderer1(field_27276_a)->getStringWidth(s), k + 1, i % 2 != 0 ? 0x909090 : 0xffffff);
}

} // namespace RevisionEngine

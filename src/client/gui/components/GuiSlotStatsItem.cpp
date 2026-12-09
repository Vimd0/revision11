#include "client/gui/components/GuiSlotStatsItem.h"
#include "client/gui/screens/GuiStats.h"
#include "stats/SorterStatsItem.h"
#include "stats/StatList.h"
#include "stats/StatFileWriter.h"
#include "client/renderer/Tessellator.h"

namespace RevisionEngine
{

GuiSlotStatsItem::GuiSlotStatsItem(GuiStats* guistats) : GuiSlotStats(guistats), field_27275_a(guistats)
{
    field_27273_c.clear();
    for (int idx = 0; idx < static_cast<int>(StatList::itemStats.size()); idx++)
    {
        StatCrafting* statcrafting = static_cast<StatCrafting*>(StatList::itemStats[idx]);
        if (statcrafting == nullptr) continue;
        bool flag = false;
        int i = statcrafting->func_25072_b();
        if (GuiStats::getStatsFileWriter(guistats)->writeStat(statcrafting) > 0)
        {
            flag = true;
        }
        else if (StatList::objectBreakStats[i] != nullptr && GuiStats::getStatsFileWriter(guistats)->writeStat(StatList::objectBreakStats[i]) > 0)
        {
            flag = true;
        }
        else if (StatList::objectCraftStats[i] != nullptr && GuiStats::getStatsFileWriter(guistats)->writeStat(StatList::objectCraftStats[i]) > 0)
        {
            flag = true;
        }
        if (flag)
        {
            field_27273_c.push_back(statcrafting);
        }
    }
    SorterStatsItem* sorter = new SorterStatsItem(this, guistats);
    field_27272_d = [sorter](StatCrafting* a, StatCrafting* b) -> bool {return sorter->operator()(a, b);
    };
}

void GuiSlotStatsItem::drawHeader(int i, int j, Tessellator* tessellator)
{
    GuiSlotStats::drawHeader(i, j, tessellator);
    if (field_27268_b == 0)
    {
        GuiStats::drawSpriteSt(field_27275_a, ((i + 115) - 18) + 1, j + 1 + 1, 72, 18);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27275_a, (i + 115) - 18, j + 1, 72, 18);
    }
    if (field_27268_b == 1)
    {
        GuiStats::drawSpriteSt(field_27275_a, ((i + 165) - 18) + 1, j + 1 + 1, 18, 18);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27275_a, (i + 165) - 18, j + 1, 18, 18);
    }
    if (field_27268_b == 2)
    {
        GuiStats::drawSpriteSt(field_27275_a, ((i + 215) - 18) + 1, j + 1 + 1, 36, 18);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27275_a, (i + 215) - 18, j + 1, 36, 18);
    }
}

void GuiSlotStatsItem::drawSlot(int i, int j, int k, int, Tessellator*)
{
    StatCrafting* statcrafting = func_27264_b(i);
    int i1 = statcrafting->func_25072_b();
    GuiStats::drawItemSpriteSt(field_27275_a, j + 40, k, i1);
    func_27265_a(static_cast<StatCrafting*>(StatList::objectBreakStats[i1]), j + 115, k, i % 2 == 0);
    func_27265_a(static_cast<StatCrafting*>(StatList::objectCraftStats[i1]), j + 165, k, i % 2 == 0);
    func_27265_a(statcrafting, j + 215, k, i % 2 == 0);
}

std::string GuiSlotStatsItem::func_27263_a(int i)
{
    if (i == 1) return "stat.crafted";
    if (i == 2) return "stat.used";
    return "stat.depleted";
}

} // namespace RevisionEngine

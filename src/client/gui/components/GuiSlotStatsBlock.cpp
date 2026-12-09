#include "client/gui/components/GuiSlotStatsBlock.h"
#include "client/gui/screens/GuiStats.h"
#include "stats/SorterStatsBlock.h"
#include "stats/StatList.h"
#include "stats/StatFileWriter.h"
#include "client/renderer/Tessellator.h"

namespace RevisionEngine
{

GuiSlotStatsBlock::GuiSlotStatsBlock(GuiStats* guistats) : GuiSlotStats(guistats), field_27274_a(guistats)
{
    field_27273_c.clear();
    for (int idx = 0; idx < static_cast<int>(StatList::objectMineStats.size()); idx++)
    {
        StatCrafting* statcrafting = static_cast<StatCrafting*>(StatList::objectMineStats[idx]);
        if (statcrafting == nullptr) continue;
        bool flag = false;
        int i = statcrafting->func_25072_b();
        if (GuiStats::getStatsFileWriter(guistats)->writeStat(statcrafting) > 0)
        {
            flag = true;
        }
        else if (StatList::objectUseStats[i] != nullptr && GuiStats::getStatsFileWriter(guistats)->writeStat(StatList::objectUseStats[i]) > 0)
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
    SorterStatsBlock* sorter = new SorterStatsBlock(this, guistats);
    field_27272_d = [sorter](StatCrafting* a, StatCrafting* b) -> bool {return sorter->operator()(a, b);
    };
}

void GuiSlotStatsBlock::drawHeader(int i, int j, Tessellator* tessellator)
{
    GuiSlotStats::drawHeader(i, j, tessellator);
    if (field_27268_b == 0)
    {
        GuiStats::drawSpriteSt(field_27274_a, ((i + 115) - 18) + 1, j + 1 + 1, 18, 18);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27274_a, (i + 115) - 18, j + 1, 18, 18);
    }
    if (field_27268_b == 1)
    {
        GuiStats::drawSpriteSt(field_27274_a, ((i + 165) - 18) + 1, j + 1 + 1, 36, 18);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27274_a, (i + 165) - 18, j + 1, 36, 18);
    }
    if (field_27268_b == 2)
    {
        GuiStats::drawSpriteSt(field_27274_a, ((i + 215) - 18) + 1, j + 1 + 1, 54, 18);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27274_a, (i + 215) - 18, j + 1, 54, 18);
    }
}

void GuiSlotStatsBlock::drawSlot(int i, int j, int k, int, Tessellator*)
{
    StatCrafting* statcrafting = func_27264_b(i);
    int i1 = statcrafting->func_25072_b();
    GuiStats::drawItemSpriteSt(field_27274_a, j + 40, k, i1);
    func_27265_a(static_cast<StatCrafting*>(StatList::objectCraftStats[i1]), j + 115, k, i % 2 == 0);
    func_27265_a(static_cast<StatCrafting*>(StatList::objectUseStats[i1]), j + 165, k, i % 2 == 0);
    func_27265_a(statcrafting, j + 215, k, i % 2 == 0);
}

std::string GuiSlotStatsBlock::func_27263_a(int i)
{
    if (i == 0) return "stat.crafted";
    if (i == 1) return "stat.used";
    return "stat.mined";
}

} // namespace RevisionEngine

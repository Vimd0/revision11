#include "stats/SorterStatsBlock.h"
#include "client/gui/components/GuiSlotStatsBlock.h"
#include "client/gui/screens/GuiStats.h"
#include "stats/StatList.h"
#include "stats/StatFileWriter.h"

namespace RevisionEngine
{

SorterStatsBlock::SorterStatsBlock(GuiSlotStatsBlock* guislotstatsblock, GuiStats* guistats) : slotStatsBlockGUI(guislotstatsblock), statsGUI(guistats)
{
}

int SorterStatsBlock::func_27297_a(StatCrafting* a, StatCrafting* b)
{
    int i = a->func_25072_b();
    int j = b->func_25072_b();
    StatBase* statbase = nullptr;
    StatBase* statbase1 = nullptr;
    if (slotStatsBlockGUI->field_27271_e == 2)
    {
        statbase = StatList::mineBlockStatArray[i];
        statbase1 = StatList::mineBlockStatArray[j];
    }
    else if (slotStatsBlockGUI->field_27271_e == 0)
    {
        statbase = StatList::objectCraftStats[i];
        statbase1 = StatList::objectCraftStats[j];
    }
    else if (slotStatsBlockGUI->field_27271_e == 1)
    {
        statbase = StatList::objectUseStats[i];
        statbase1 = StatList::objectUseStats[j];
    }
    if (statbase != nullptr || statbase1 != nullptr)
    {
        if (statbase == nullptr) return 1;
        if (statbase1 == nullptr) return -1;
        int k = GuiStats::getStatsFileWriter(slotStatsBlockGUI->field_27274_a)->writeStat(statbase);
        int l = GuiStats::getStatsFileWriter(slotStatsBlockGUI->field_27274_a)->writeStat(statbase1);
        if (k != l) return (k - l) * slotStatsBlockGUI->field_27270_f;
    }
    return i - j;
}

bool SorterStatsBlock::operator()(StatCrafting* a, StatCrafting* b)
{
    return func_27297_a(a, b) < 0;
}

} // namespace RevisionEngine

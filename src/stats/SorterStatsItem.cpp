#include "stats/SorterStatsItem.h"
#include "client/gui/components/GuiSlotStatsItem.h"
#include "client/gui/screens/GuiStats.h"
#include "stats/StatList.h"
#include "stats/StatFileWriter.h"

namespace RevisionEngine
{

SorterStatsItem::SorterStatsItem(GuiSlotStatsItem* guislotstatsitem, GuiStats* guistats) : slotStatsItemGUI(guislotstatsitem), statsGUI(guistats)
{
}

int SorterStatsItem::func_27371_a(StatCrafting* a, StatCrafting* b)
{
    int i = a->func_25072_b();
    int j = b->func_25072_b();
    StatBase* statbase = nullptr;
    StatBase* statbase1 = nullptr;
    if (slotStatsItemGUI->field_27271_e == 0)
    {
        statbase = StatList::objectBreakStats[i];
        statbase1 = StatList::objectBreakStats[j];
    }
    else if (slotStatsItemGUI->field_27271_e == 1)
    {
        statbase = StatList::objectCraftStats[i];
        statbase1 = StatList::objectCraftStats[j];
    }
    else if (slotStatsItemGUI->field_27271_e == 2)
    {
        statbase = StatList::objectUseStats[i];
        statbase1 = StatList::objectUseStats[j];
    }
    if (statbase != nullptr || statbase1 != nullptr)
    {
        if (statbase == nullptr) return 1;
        if (statbase1 == nullptr) return -1;
        int k = GuiStats::getStatsFileWriter(slotStatsItemGUI->field_27275_a)->writeStat(statbase);
        int l = GuiStats::getStatsFileWriter(slotStatsItemGUI->field_27275_a)->writeStat(statbase1);
        if (k != l) return (k - l) * slotStatsItemGUI->field_27270_f;
    }
    return i - j;
}

bool SorterStatsItem::operator()(StatCrafting* a, StatCrafting* b)
{
    return func_27371_a(a, b) < 0;
}

} // namespace RevisionEngine

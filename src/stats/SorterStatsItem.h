#pragma once

#include "stats/StatCrafting.h"

namespace RevisionEngine
{

class GuiSlotStatsItem;
class GuiStats;

// Sorts item statistics rows.
struct SorterStatsItem
{
    GuiSlotStatsItem* slotStatsItemGUI;
    GuiStats* statsGUI;

    SorterStatsItem(GuiSlotStatsItem* guislotstatsitem, GuiStats* guistats);
    int func_27371_a(StatCrafting* a, StatCrafting* b);
    bool operator()(StatCrafting* a, StatCrafting* b);
};

} // namespace RevisionEngine

#pragma once

#include "stats/StatCrafting.h"

namespace RevisionEngine
{

class GuiSlotStatsBlock;
class GuiStats;

// Sorts block statistics rows.
struct SorterStatsBlock
{
    GuiSlotStatsBlock* slotStatsBlockGUI;
    GuiStats* statsGUI;

    SorterStatsBlock(GuiSlotStatsBlock* guislotstatsblock, GuiStats* guistats);
    int func_27297_a(StatCrafting* a, StatCrafting* b);
    bool operator()(StatCrafting* a, StatCrafting* b);
};

} // namespace RevisionEngine

#pragma once

#include "client/gui/components/GuiSlotStats.h"

namespace RevisionEngine
{

class GuiStats;
class Tessellator;

// Statistics list for block statistics.
class GuiSlotStatsBlock : public GuiSlotStats
{
public:
    GuiSlotStatsBlock(GuiStats* guistats);

    GuiStats* field_27274_a;

protected:
    void drawHeader(int i, int j, Tessellator* tessellator) override;
    void drawSlot(int i, int j, int k, int l, Tessellator* tessellator) override;
    std::string func_27263_a(int i) override;
};

} // namespace RevisionEngine

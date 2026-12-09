#pragma once

#include "client/gui/components/GuiSlotStats.h"

namespace RevisionEngine
{

class GuiStats;
class Tessellator;

// Statistics list for item statistics.
class GuiSlotStatsItem : public GuiSlotStats
{
public:
    GuiSlotStatsItem(GuiStats* guistats);

    GuiStats* field_27275_a;

protected:
    void drawHeader(int i, int j, Tessellator* tessellator) override;
    void drawSlot(int i, int j, int k, int l, Tessellator* tessellator) override;
    std::string func_27263_a(int i) override;
};

} // namespace RevisionEngine

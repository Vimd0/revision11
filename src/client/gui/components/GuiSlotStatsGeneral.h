#pragma once

#include "client/gui/components/GuiSlot.h"

namespace RevisionEngine
{

class GuiStats;
class Tessellator;

// Statistics list of general player statistics.
class GuiSlotStatsGeneral : public GuiSlot
{
public:
    GuiSlotStatsGeneral(GuiStats* guistats);

    GuiStats* field_27276_a;

protected:
    int getSize() override;
    void elementClicked(int i, bool flag) override;
    bool isSelected(int i) override;
    int getContentHeight() override;
    void drawBackground() override;
    void drawSlot(int i, int j, int k, int l, Tessellator* tessellator) override;
};

} // namespace RevisionEngine

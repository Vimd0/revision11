#pragma once

#include "client/gui/components/GuiSlot.h"

namespace RevisionEngine
{

class GuiSnooper;

// Scrollable list of snooper data rows.
class GuiSnooperList : public GuiSlot
{
public:
    explicit GuiSnooperList(GuiSnooper* parent);
    ~GuiSnooperList() override = default;

protected:
    int getSize() override;
    void elementClicked(int index, bool doubleClick) override;
    bool isSelected(int index) override;
    void drawBackground() override;
    void drawSlot(int index, int x, int y, int slotWidth, Tessellator* tessellator) override;
    int getScrollBarX() const override;

private:
    GuiSnooper* snooperGui;
};

} // namespace RevisionEngine

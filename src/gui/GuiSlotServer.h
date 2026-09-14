#pragma once

#include "GuiSlot.h"

namespace RevisionEngine
{

class GuiMultiplayer;
class Tessellator;

class GuiSlotServer : public GuiSlot
{
public:
    GuiSlotServer(GuiMultiplayer* guiMultiplayer);

protected:
    int getSize() override;
    void elementClicked(int index, bool doubleClick) override;
    bool isSelected(int index) override;
    int getContentHeight() override;
    void drawBackground() override;
    void drawSlot(int index, int x, int y, int slotWidth, Tessellator* tessellator) override;

private:
    GuiMultiplayer* owner;
};

} // namespace RevisionEngine


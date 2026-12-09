#pragma once

#include "client/gui/components/GuiSlot.h"

namespace RevisionEngine
{

class GuiMultiplayer;
class Tessellator;

// Server list rows for LAN, internet and scanning states.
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
    void drawInternetSlot(int index, int x, int y, Tessellator* tessellator);
    void drawLanSlot(int index, int x, int y, Tessellator* tessellator);
    void drawScanningSlot(int x, int y, Tessellator* tessellator);

    GuiMultiplayer* owner;

    friend class GuiMultiplayer;
};

} // namespace RevisionEngine


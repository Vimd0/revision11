#pragma once

#include "client/gui/components/GuiSlot.h"

#include <string>

namespace RevisionEngine
{

class GuiTexturePacks;
class Tessellator;

// Texture pack list that shows pack names and descriptions.
class GuiTexturePackSlot : public GuiSlot
{
public:
    GuiTexturePackSlot(GuiTexturePacks* parent);
    virtual ~GuiTexturePackSlot() = default;

protected:
    int getSize() override;
    void elementClicked(int index, bool doubleClick) override;
    bool isSelected(int index) override;
    int getContentHeight() override;
    void drawBackground() override;
    void drawSlot(int index, int x, int y, int slotWidth, Tessellator* tessellator) override;

private:
    GuiTexturePacks* parentTexturePackGui;
};

} // namespace RevisionEngine

#pragma once

#include "gui/GuiScreen.h"
#include "inventory/ICrafting.h"

#include <set>
#include <string>
#include <vector>

namespace RevisionEngine
{

class Container;
class FontRenderer;
class RenderEngine;
class Slot;

class GuiContainer : public GuiScreen, public ICrafting
{
public:
    int xSize;
    int ySize;
    Container* inventorySlots;
    int guiLeft;
    int guiTop;
    Slot* theSlot;
    bool dragSplitting;
    bool ignoreMouseUp;
    int dragSplittingLimit;
    bool ownsContainer;

    explicit GuiContainer(Container* container);
    ~GuiContainer() override;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void drawDefaultBackground() override;
    virtual void drawGuiContainerBackgroundLayer(float partialTicks, int mouseX, int mouseY) = 0;
    virtual void drawGuiContainerForegroundLayer(int mouseX, int mouseY);
    void keyTyped(const std::string& c, int keyCode) override;
    void updateScreen() override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    bool doesGuiPauseGame() override;
    void onGuiClosed() override;

    // ICrafting
    void updateCraftingInventorySlot(Container* container, int i, ItemStack* itemstack) override;
    void updateCraftingInventoryInfo(Container* container, int i, int j) override;

    bool isPointInRegion(int rectX, int rectY, int rectW, int rectH, int pointX, int pointY);

    int getModifiers();

protected:
    Slot* getSlotAtPosition(int x, int y);
    void renderTooltip(int mouseX, int mouseY);
    void drawHoveringText(const std::vector<std::string>& textLines, int x, int y, FontRenderer* font);

protected:
    virtual void handleMouseClick(Slot* slot, int slotId, int mouseButton, bool shift);

private:
    void drawSlot(Slot* slotIn);
    void drawItemStack(ItemStack* itemstack, int x, int y, const std::string& altText = "");
    void func_85141_a(ItemStack* itemstack, int i, int j, bool flag);
    int func_85144_a(int i);

    Slot* clickedSlot;
    bool isRightMouseClick;
    ItemStack* draggedStack;
    int draggedStackCount;
    ItemStack* returningStack;
    Slot* returningStackDestSlot;
    long long returningStackTime;
    int returningStackStartX;
    int returningStackStartY;
    int returningStackSpeed;
    std::set<Slot*> dragSplittingSlots;
    int dragSplittingButton;
    int dragSplittingRemnant;
    long lastClickTime;
    Slot* lastClickSlot;
    int lastClickButton;
    bool doubleClick;
    ItemStack* shiftClickedSlot;
    Slot* field_92033_y;
    long field_92032_z;
};

} // namespace RevisionEngine

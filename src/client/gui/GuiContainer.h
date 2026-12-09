#pragma once

#include "client/gui/GuiScreen.h"
#include "world/inventory/ICrafting.h"

#include <set>
#include <string>
#include <vector>

namespace RevisionEngine
{

class Container;
class FontRenderer;
class ItemStack;
class RenderEngine;
class Slot;

// Base screen for containers; it draws the slot grid and the player inventory.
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
    bool hasActiveTouchTransition() const;
    bool controllerSlotClick(int mouseX, int mouseY, int button, bool quick);
    bool isControllerHoldingItem() const override;

    int getModifiers();

protected:
    Slot* getSlotAtPosition(int x, int y);
    void renderTooltip(int mouseX, int mouseY);
    void drawHoveringText(const std::vector<std::string>& textLines, int x, int y, FontRenderer* font, float alpha = 1.0f);

protected:
    virtual void handleMouseClick(Slot* slot, int slotId, int mouseButton, bool shift);
    bool usesTouchUi() const { return touchUi(); }
    void releaseItemInUseBeforeDelete(ItemStack* stack);

private:
    void drawSlot(Slot* slotIn);
    void drawItemStack(ItemStack* itemstack, int x, int y, const std::string& altText = "");
    int func_85144_a(int i);

    // Touchscreen tap-to-select / tap-to-place state.
    bool touchUi() const;
    void handleTouchTap(int mouseX, int mouseY);
    void dropTouchSelection();
    void clearTouchSelection();
    void updateTouchHold();
    void updateTouchSplitFromPointer(int mouseX);
    void executeTouchMove(Slot* target);
    void executeTouchSplit(Slot* target);
    void executeTouchDoubleTap(Slot* selected);
    bool collectTouchStacks(Slot* selected);
    void quickMoveTouchStack(Slot* source);
    Slot* findTouchHotbarTarget(Slot* source, ItemStack* stack) const;
    bool sameTouchStack(ItemStack* first, ItemStack* second) const;
    int touchMergeLimit(Slot* slot, ItemStack* stack) const;
    void startTouchTransition(Slot* destination, ItemStack* sourceStack, int count, int fromX, int fromY);
    void drawTouchTransitions();
    void clearTouchTransitions();
    std::vector<std::string> tooltipLinesFor(ItemStack* itemstack) const;
    void setTouchTooltipVisible(bool visible);
    float touchTooltipAlpha() const;
    void drawTouchSelectionBackground();
    void drawTouchSelectionOutline();
    void drawTouchTooltip();
    void drawTouchSplitTooltip();
    void drawCloseButton(int mouseX, int mouseY);
    bool isCloseButtonHit(int mouseX, int mouseY) const;
    bool isCreativeCatalogSlot(Slot* slot) const;
    bool isPlayerHotbarSlot(Slot* slot) const;

    Slot* touchSelectedSlot = nullptr;
    bool touchPointerDown = false;
    bool touchClosePressed = false;
    bool touchSplitMode = false;
    int touchSplitCount = 0;
    int touchSplitBaseCount = 0;
    int touchPressX = 0;
    int touchLastX = 0;
    long long touchPressTimeMs = 0;
    long long touchLastTapTimeMs = 0;
    Slot* touchLastTapSlot = nullptr;
    struct TouchTransition
    {
        ItemStack* stack = nullptr;
        int fromX = 0;
        int fromY = 0;
        int toX = 0;
        int toY = 0;
        long long startMs = 0;
    };
    std::vector<TouchTransition> touchTransitions;
    std::vector<std::string> touchTooltipLines;
    bool touchTooltipTargetVisible = false;
    float touchTooltipFadeFrom = 0.0f;
    long long touchTooltipFadeStartMs = 0;
    long long touchTooltipFadeDurationMs = 1;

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
    int suppressedMouseButtons = 0;
    bool initialMouseGuardArmed = false;
};

} // namespace RevisionEngine

#pragma once

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class FontRenderer;
class GuiButton;
class Tessellator;

// Scrollable list that draws rows and handles mouse, touch and controller input.
class GuiSlot
{
public:
    GuiSlot(client::Minecraft* minecraft, int width, int height, int top, int bottom, int slotHeight);
    virtual ~GuiSlot() = default;

    void setAllowSelectionHighlight(bool flag);
    void setHasHeader(bool flag, int headerHeight);

    // Returns the slot index at the given screen coordinates, or -1 if none.
    int getSlotIndexFromScreenCoords(int mouseX, int mouseY);

    void registerScrollButtons(int upButtonID, int downButtonID);
    void actionPerformed(GuiButton* guibutton);
    // Controller right stick / wheel scrolling; positive moves toward the top.
    void scrollBy(float amount);

    // Main render + input method. Called by the owning screen's drawScreen().
    void drawScreen(int mouseX, int mouseY, float partialTicks);

    // Touch screens forward their down/move/up stream here.
    void touchDown(int x, int y);
    void touchDrag(int x, int y);
    bool touchUp(int x, int y);

protected:
    virtual int getSize() = 0;
    virtual void elementClicked(int index, bool doubleClick) = 0;
    virtual bool isSelected(int index) = 0;
    virtual int getContentHeight();
    virtual int getScrollBarX() const;
    virtual void drawBackground() = 0;
    virtual void drawSlot(int index, int x, int y, int slotWidth, Tessellator* tessellator) = 0;

    // Optional hooks (empty by default).
    virtual void drawHeader(int x, int y, Tessellator* tessellator);
    virtual void func_27255_a(int mouseX, int mouseY);
    virtual void func_27257_b(int mouseX, int mouseY);

    client::Minecraft* mc;
    int width;
    int height;
    int top;
    int bottom;
    int slotHeight;
    int field_35409_k;  // last mouse X passed to drawScreen
    int field_35408_l;  // last mouse Y passed to drawScreen

private:
    void bindAmountScrolled();
    void overlayBackground(int yTop, int yBottom, int alphaTop, int alphaBottom);

    int left;
    int right;
    int scrollUpButtonID;
    int scrollDownButtonID;
    float initialClickY;
    float scrollMultiplier;
    float amountScrolled;
    float scrollVelocity;
    bool scrollDragging;
    bool touchActive;
    bool touchMoved;
    bool touchFling;
    int touchStartY;
    float touchStartScrolled;
    float touchVelocity;
    int selectedElement;
    long long lastClicked;
    bool enableSelectionHighlight;
    bool hasHeader;
    int headerHeight;
};

} // namespace RevisionEngine


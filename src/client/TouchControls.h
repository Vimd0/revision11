#pragma once

#include "platform/AppPlatform.h"

#include <cstdint>
#include <string>

namespace RevisionEngine::client
{
class Minecraft;
class TouchInputHarness;
}

namespace RevisionEngine
{

struct TouchRect
{
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    bool contains(int px, int py) const
    {
        return px >= x && py >= y && px < x + width && py < y + height;
    }
};

class TouchControls
{
public:
    enum class PadButton
    {
        None,
        Forward,
        Back,
        Left,
        Right,
        Jump,
        UpLeft,
        UpRight
    };

    static constexpr int MaxSlots = 10;
    static constexpr int ItemSlotCount = 9;
    static constexpr int InventorySlot = MaxSlots - 1;

    bool enabled(const client::Minecraft& mc) const;

    void reset();
    void layout(client::Minecraft& mc, int width, int height);
    void tick(client::Minecraft& mc);

    bool pointerDown(client::Minecraft& mc, int x, int y, std::uint64_t pointerId = 0);
    void pointerMove(client::Minecraft& mc, int x, int y, std::uint64_t pointerId = 0);
    void pointerUp(client::Minecraft& mc, int x, int y, std::uint64_t pointerId = 0);

    void applyMovement(client::Minecraft& mc);

    bool isBreaking() const { return breaking; }
    bool isForceUse() const { return actionForceUse; }
    bool isPadPressed(PadButton button) const
    {
        const int index = static_cast<int>(button);
        return index >= 0 && index < 8 && padPressed[index];
    }
    bool isForwardLatched() const { return forwardLatch; }
    bool isNorthJump() const { return northJump; }
    bool isChangingFlightHeight() const { return changingFlightHeight; }
    bool isSneakActive() const { return sneakActive; }
    bool hasPointer() const { return pointerDownState || secondaryDown; }
    bool isLookPointer() const { return lookPointer; }
    bool feedbackAllowed(const client::Minecraft& mc);
    int pointerX() const { return lastX; }
    int pointerY() const { return lastY; }
    int lookPointerX() const { return lookX; }
    int lookPointerY() const { return lookY; }
    bool hasLookPosition() const { return lookPositionValid; }
    bool splitControls(const client::Minecraft& mc) const;

    int getSlotAt(int x, int y) const;
    bool isInHotbar(int x, int y) const { return hotbar.contains(x, y); }
    int heldHotbarSlot() const { return hotbarHoldSlot; }
    int hotbarSelectionSequence() const { return hotbarSelectionSequenceValue; }
    float hotbarDropProgress() const;
    bool isInDpadArea(int x, int y) const { return dpadArea.contains(x, y); }
    int visibleSlotCount() const { return MaxSlots; }
    int visibleItemSlotCount() const { return ItemSlotCount; }
    bool hasPointerPosition() const { return pointerPositionValid; }

    const TouchRect& getHotbarRect() const { return hotbar; }
    const TouchRect& getSlotRect(int slot) const;
    const TouchRect& getPadRect(PadButton button) const;
    const TouchRect& getChatRect() const { return chatButton; }
    const TouchRect& getPauseRect() const { return pauseButton; }
    const TouchRect& getDpadRect() const { return dpadArea; }
    const TouchRect& getSneakRect() const { return sneakButton; }
    const TouchRect& getJumpRect() const { return jumpButton; }
    const TouchRect& getFlyUpRect() const { return flyUpButton; }
    const TouchRect& getFlyDownRect() const { return flyDownButton; }
    bool isJumpAtCenter() const { return jumpAtCenter; }
    bool isSneakAtCenter() const { return sneakAtCenter; }
    bool isJumpHeld() const { return jumpHeld || sideJumpHeld || secondaryJumpHeld; }
    bool isJumpButtonDown() const { return sideJumpHeld || secondaryJumpHeld; }
    bool isFlyUpHeld() const { return primaryFlyUp || secondaryFlyUp; }
    bool isFlyDownHeld() const { return primaryFlyDown || secondaryFlyDown; }
    bool isSneakVisible() const { return sneakButton.width > 0 && sneakButton.height > 0; }

private:
    enum class ActionState
    {
        None,
        Deciding,
        Turning,
        Destroying
    };

    PadButton padAt(int x, int y) const;
    bool isPadArea(int x, int y) const;
    bool isControlArea(int x, int y) const;
    void beginLook(int x, int y);
    void stopLook(client::Minecraft& mc);
    void cancelWorldGesture(client::Minecraft& mc);
    bool pressHotbarSlot(client::Minecraft& mc, int x, int y);
    void applyLook(client::Minecraft& mc, int dx, int dy);
    void updateAnalog(int x, int y);
    void clearPadState();
    void endPrimaryPointer();
    void beginJumpPress(bool flying, bool sideJump);
    void cancelJumpTapEligibility(PadButton button);
    void captureGestureMovement(const client::Minecraft& mc);
    void beginWorldGesture(client::Minecraft& mc, int x, int y);
    bool secondaryPointerDown(client::Minecraft& mc, int x, int y, std::uint64_t pointerId);
    void secondaryPointerMove(client::Minecraft& mc, int x, int y);
    void secondaryPointerUp(int x, int y);
    void toggleSneak();

    // Primary pointer and world look/hold gesture.
    bool pointerDownState = false;
    bool lookPointer = false;
    bool breaking = false;
    bool pendingTap = false;
    ActionState actionState = ActionState::None;
    bool actionCanDestroy = false;
    bool actionForceUse = false;
    float actionMove = 0.0f;
    int startX = 0;
    int startY = 0;
    int lastX = 0;
    int lastY = 0;
    int lookX = 0;
    int lookY = 0;
    bool pointerPositionValid = false;
    bool lookPositionValid = false;
    bool gestureStartedMoving = false;
    bool gestureStartedForceUse = false;
    bool feedbackUnlocked = false;
    long long pointerStartMs = 0;
    long long lastFeedbackMs = 0;

    // D-pad and flight-height state.
    PadButton pad = PadButton::None;
    bool dpadPointer = false;
    float analogForward = 0.0f;
    float analogStrafe = 0.0f;
    bool jumpPulse = false;
    bool jumpHeld = false;
    int flightSwipeDirection = 0;
    bool sideJumpHeld = false;
    bool sideJumpPointer = false;
    bool sideJumpMoved = false;
    bool primaryFlyUp = false;
    bool primaryFlyDown = false;
    std::uint64_t primaryPointerId = 0;

    // Touchscreen Input state.
    bool padPressed[8] = {};
    bool forwardLatch = false;
    bool northJump = false;
    bool changingFlightHeight = false;
    bool jumpSeeded = false;
    bool jumpTapEligible = false;
    bool jumpTapStartedFlying = false;
    long long lastJumpTapMs = 0;
    bool sneakPointer = false;
    bool sneakMoved = false;
    bool sneakActive = false;
    long long lastSneakTapMs = 0;
    bool flightExitPulse = false;
    std::uint64_t secondaryPointerId = 0;
    bool secondaryDown = false;
    bool secondaryPad = false;
    PadButton secondaryPadButton = PadButton::None;
    bool secondarySneakPointer = false;
    bool secondarySneakMoved = false;
    bool secondaryJumpHeld = false;
    bool secondaryFlyUp = false;
    bool secondaryFlyDown = false;
    int secondaryX = 0;
    int secondaryY = 0;

    // Hotbar hold-to-drop state.
    int hotbarHoldSlot = -1;
    long long hotbarHoldStartMs = 0;
    bool hotbarDropped = false;
    int hotbarSelectionSequenceValue = 0;

    // Hit rectangles computed by layout().
    TouchRect hotbar;
    TouchRect slots[MaxSlots];
    TouchRect dpadArea;
    TouchRect padRects[7];
    TouchRect chatButton;
    TouchRect pauseButton;
    TouchRect sneakButton;
    TouchRect jumpButton;
    TouchRect flyUpButton;
    TouchRect flyDownButton;
    TouchRect sneakArea;
    TouchRect jumpArea;
    TouchRect flyUpArea;
    TouchRect flyDownArea;
    int padButtonSize = 0;
    bool jumpAtCenter = false;
    bool sneakAtCenter = false;

    friend class client::TouchInputHarness;
};

class TurnBuildInput
{
public:
    explicit TurnBuildInput(TouchControls& touchControls) : controls(touchControls) {}

    platform::InputMode mode(const client::Minecraft& mc) const;
    bool usesTouchscreen(const client::Minecraft& mc) const;
    bool usesDesktopInput(const client::Minecraft& mc) const;

    bool pointerDown(client::Minecraft& mc, int x, int y, std::uint64_t pointerId = 0);
    bool pointerMove(client::Minecraft& mc, int x, int y, std::uint64_t pointerId = 0);
    bool pointerUp(client::Minecraft& mc, int x, int y, std::uint64_t pointerId = 0);
    void tick(client::Minecraft& mc);
    void applyMovement(client::Minecraft& mc);

    TouchControls& touchControls() { return controls; }
    const TouchControls& touchControls() const { return controls; }

private:
    TouchControls& controls;
};

} // namespace RevisionEngine

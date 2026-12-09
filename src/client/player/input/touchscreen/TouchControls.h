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

// Axis-aligned rectangle used for touch hit testing.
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

// Draws and handles the on-screen touch controls.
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

    bool pointerDown(client::Minecraft& mc, float x, float y, std::uint64_t pointerId = 0);
    void pointerMove(client::Minecraft& mc, float x, float y, std::uint64_t pointerId = 0);
    void pointerUp(client::Minecraft& mc, float x, float y, std::uint64_t pointerId = 0);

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
    bool hasPointer() const { return anyPointerActive(); }
    bool isLookPointer() const { return lookActive; }
    bool tapPending() const { return pendingTap; }
    void applyTurnRate(client::Minecraft& mc);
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
    bool isInDpadArea(int x, int y) const { return dpadVisible && dpadArea.contains(x, y); }
    bool isDpadVisible() const { return dpadVisible; }
    int visibleSlotCount() const { return visibleSlots; }
    int visibleItemSlotCount() const { return ItemSlotCount; }
    bool hasPointerPosition() const { return pointerPositionValid; }

    const TouchRect& getHotbarRect() const { return hotbar; }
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
    bool isJumpHeld() const { return jumpHeld; }
    bool isJumpButtonDown() const { return roleActive(PointerRole::Jump); }
    bool isFlyUpHeld() const { return roleActive(PointerRole::FlyUp); }
    bool isFlyDownHeld() const { return roleActive(PointerRole::FlyDown); }
    bool isSneakVisible() const { return sneakButton.width > 0 && sneakButton.height > 0; }

private:
    enum class ActionState
    {
        None,
        Deciding,
        Turning,
        Destroying
    };

    enum class PointerRole
    {
        None,
        Look,
        Tap,
        Pad,
        Jump,
        Sneak,
        FlyUp,
        FlyDown,
        Hotbar
    };

    struct Pointer
    {
        std::uint64_t id = 0;
        bool active = false;
        PointerRole role = PointerRole::None;
        int x = 0;
        int y = 0;
        float fx = 0.0f;
        float fy = 0.0f;
        int startX = 0;
        int startY = 0;
        bool moved = false;
        float travel = 0.0f;
        bool jumpEligible = false;
        bool startedFlying = false;
        long long downMs = 0;
        int slot = -1;
        PadButton cell = PadButton::None;
    };

    bool roleActive(PointerRole role) const
    {
        for (const Pointer& pointer : pointers)
        {
            if (pointer.active && pointer.role == role)
            {
                return true;
            }
        }
        return false;
    }

    Pointer* findPointer(std::uint64_t pointerId);
    Pointer* claimPointer(std::uint64_t pointerId);
    void releasePointer(Pointer& pointer, client::Minecraft& mc, int x, int y);
    bool anyPointerActive() const;

    PadButton padAt(int x, int y) const;
    bool isPadArea(int x, int y) const;
    bool isControlArea(client::Minecraft& mc, int x, int y) const;
    void beginLook(Pointer& pointer, int x, int y);
    void stopLook(client::Minecraft& mc);
    void cancelWorldGesture(client::Minecraft& mc);
    bool pressHotbarSlot(client::Minecraft& mc, int x, int y);
    void applyLook(client::Minecraft& mc, float dx, float dy);
    void updateAnalog(int x, int y);
    void clearPadState();
    void beginJumpPress(Pointer& pointer, bool flying);
    void captureGestureMovement(const client::Minecraft& mc);
    void beginWorldGesture(client::Minecraft& mc, Pointer& pointer, int x, int y);
    void toggleSneak();
    void updateHotbarHold(client::Minecraft& mc);
    void applyLookAccumulation(client::Minecraft& mc);

    static constexpr int MaxPointers = 8;
    Pointer pointers[MaxPointers];

    bool lookActive = false;
    std::uint64_t lookPointerId = 0;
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
    float turnYawRemaining = 0.0f;
    float turnPitchRemaining = 0.0f;
    int guiScaleFactor = 2;
    int visibleSlots = MaxSlots;
    bool gestureStartedMoving = false;
    bool gestureStartedForceUse = false;
    bool feedbackUnlocked = false;
    long long pointerStartMs = 0;
    long long lastFeedbackMs = 0;

    // D-pad and flight-height state, aggregated over every pad pointer.
    float analogForward = 0.0f;
    float analogStrafe = 0.0f;
    bool jumpPulse = false;
    bool jumpHeld = false;
    int flightSwipeDirection = 0;
    std::uint64_t flightSwipePointerId = 0;
    bool flightSwipeActive = false;

    // Touchscreen Input state.
    bool padPressed[8] = {};
    bool forwardLatch = false;
    bool northJump = false;
    bool changingFlightHeight = false;
    bool jumpTapEligible = false;
    bool jumpTapStartedFlying = false;
    long long lastJumpTapMs = 0;
    bool sneakActive = false;
    long long lastSneakTapMs = 0;
    bool flightExitPulse = false;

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
    bool dpadVisible = true;

    friend class client::TouchInputHarness;
};

// Turns touch look input into block breaking and placing.
class TurnBuildInput
{
public:
    explicit TurnBuildInput(TouchControls& touchControls) : controls(touchControls) {}

    platform::InputMode mode(const client::Minecraft& mc) const;
    bool usesTouchscreen(const client::Minecraft& mc) const;
    bool usesDesktopInput(const client::Minecraft& mc) const;

    bool pointerDown(client::Minecraft& mc, float x, float y, std::uint64_t pointerId = 0);
    bool pointerMove(client::Minecraft& mc, float x, float y, std::uint64_t pointerId = 0);
    bool pointerUp(client::Minecraft& mc, float x, float y, std::uint64_t pointerId = 0);
    void tick(client::Minecraft& mc);
    void applyMovement(client::Minecraft& mc);

    TouchControls& touchControls() { return controls; }
    const TouchControls& touchControls() const { return controls; }

private:
    TouchControls& controls;
};

} // namespace RevisionEngine

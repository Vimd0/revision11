#include "client/player/input/touchscreen/TouchControls.h"

#include "client/Minecraft.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "world/entity/player/MovementInput.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/gui/Gui.h"
#include "client/gui/screens/GuiChat.h"
#include "client/gui/screens/GuiInventory.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "client/gui/ScaledResolution.h"
#include "client/renderer/entity/EntityRenderer.h"
#include "client/GameSettings.h"
#include "world/level/World.h"

#include <algorithm>
#include <chrono>
#include <cmath>

namespace RevisionEngine
{

namespace
{
long long nowMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

bool isPlayerMoving(const EntityPlayer& player)
{
    const double dx = player.posX - player.prevPosX;
    const double dy = player.posY - player.prevPosY;
    const double dz = player.posZ - player.prevPosZ;
    return dx * dx + dy * dy + dz * dz > 0.01;
}

bool canUseCarriedItemWhileMoving(const EntityPlayer& player)
{
    if (player.inventory == nullptr)
    {
        return false;
    }
    const ItemStack* selected = player.inventory->getCurrentItem();
    if (selected == nullptr)
    {
        return false;
    }
    const Item* item = selected->getItem();
    if (item == Item::bow)
    {
        return true;
    }
    const EnumAction action = selected->getItemUseAction();
    return action == EnumAction::eat || action == EnumAction::drink;
}

// Pocket ToggleFlight uses a seven tick window (about 350 ms).
constexpr long long JumpDoubleTapMillis = 400;
constexpr long long SneakDoubleTapMillis = 400;
// Pocket is 40 ticks at 20 TPS: two seconds of holding a hotbar slot drops its stack.
constexpr long long HotbarDropMillis = 2000;
constexpr long long TapMaxMillis = 250;
constexpr long long HoldStartMillis = 400;
constexpr float GestureTravelLimit = 20.0f;
constexpr float TurnDegreesPerPhysicalPixel = 0.3f;

} // namespace

bool TouchControls::enabled(const client::Minecraft& mc) const
{
    return mc.gameSettings != nullptr && platform::AppPlatform::get().usesTouchscreen(mc.gameSettings->touchscreen);
}

bool TouchControls::feedbackAllowed(const client::Minecraft& mc)
{
    // Pocket latches the movement state at touch-down: a gesture that began
    // standing keeps its ring even if the player starts walking mid-hold.
    if (!gestureStartedMoving)
    {
        feedbackUnlocked = true;
        return true;
    }
    if (feedbackUnlocked)
    {
        return true;
    }
    const EntityPlayer* player = dynamic_cast<const EntityPlayer*>(mc.thePlayer);
    if (player == nullptr)
    {
        return false;
    }
    // Starting while walking defers the ring rather than muting it.
    if (isPlayerMoving(*player) && !canUseCarriedItemWhileMoving(*player))
    {
        return false;
    }
    feedbackUnlocked = true;
    return true;
}

platform::InputMode TurnBuildInput::mode(const client::Minecraft& mc) const
{
    return platform::AppPlatform::get().inputMode(mc.gameSettings != nullptr && mc.gameSettings->touchscreen);
}

bool TurnBuildInput::usesTouchscreen(const client::Minecraft& mc) const
{
    return mode(mc) == platform::InputMode::Touchscreen;
}

bool TurnBuildInput::usesDesktopInput(const client::Minecraft& mc) const
{
    return mode(mc) == platform::InputMode::Desktop;
}

bool TurnBuildInput::pointerDown(client::Minecraft& mc, float x, float y, std::uint64_t pointerId)
{
    return usesTouchscreen(mc) && controls.pointerDown(mc, x, y, pointerId);
}

bool TurnBuildInput::pointerMove(client::Minecraft& mc, float x, float y, std::uint64_t pointerId)
{
    if (!usesTouchscreen(mc))
    {
        return false;
    }
    controls.pointerMove(mc, x, y, pointerId);
    return true;
}

bool TurnBuildInput::pointerUp(client::Minecraft& mc, float x, float y, std::uint64_t pointerId)
{
    if (!usesTouchscreen(mc))
    {
        return false;
    }
    controls.pointerUp(mc, x, y, pointerId);
    return true;
}

void TurnBuildInput::tick(client::Minecraft& mc)
{
    if (!usesTouchscreen(mc))
    {
        if (controls.hasPointer() || controls.isBreaking())
        {
            controls.reset();
        }
        mc.feedbackAlpha = std::max(0.0f, mc.feedbackAlpha - 0.04f);
        return;
    }
    controls.tick(mc);
}

void TurnBuildInput::applyMovement(client::Minecraft& mc)
{
    // TouchControls clears its MovementInput contribution when the selected
    // profile is desktop, so a mode switch cannot leave the player walking.
    controls.applyMovement(mc);
}

void TouchControls::reset()
{
    for (Pointer& pointer : pointers)
    {
        pointer = Pointer{};
    }
    lookActive = false;
    lookPointerId = 0;
    breaking = false;
    pendingTap = false;
    actionState = ActionState::None;
    actionCanDestroy = false;
    actionForceUse = false;
    actionMove = 0.0f;
    gestureStartedMoving = false;
    gestureStartedForceUse = false;
    feedbackUnlocked = false;
    hotbarHoldSlot = -1;
    hotbarDropped = false;
    clearPadState();
    lastJumpTapMs = 0;
    lastSneakTapMs = 0;
    flightExitPulse = false;
    flightSwipeActive = false;
    flightSwipePointerId = 0;
    flightSwipeDirection = 0;
    pointerPositionValid = false;
    lookPositionValid = false;
    turnYawRemaining = 0.0f;
    turnPitchRemaining = 0.0f;
}

TouchControls::Pointer* TouchControls::findPointer(std::uint64_t pointerId)
{
    for (Pointer& pointer : pointers)
    {
        if (pointer.active && pointer.id == pointerId)
        {
            return &pointer;
        }
    }
    return nullptr;
}

TouchControls::Pointer* TouchControls::claimPointer(std::uint64_t pointerId)
{
    for (Pointer& pointer : pointers)
    {
        if (!pointer.active)
        {
            pointer = Pointer{};
            pointer.id = pointerId;
            pointer.active = true;
            pointer.downMs = nowMillis();
            return &pointer;
        }
    }
    // Every slot is taken: the extra finger is ignored rather than stealing a
    // control someone else is already holding.
    return nullptr;
}

bool TouchControls::anyPointerActive() const
{
    for (const Pointer& pointer : pointers)
    {
        if (pointer.active)
        {
            return true;
        }
    }
    return false;
}

int TouchControls::activePointerCount() const
{
    int count = 0;
    for (const Pointer& pointer : pointers)
    {
        if (pointer.active)
        {
            count++;
        }
    }
    return count;
}

void TouchControls::layout(client::Minecraft& mc, int width, int height)
{
    const float sizeScale = mc.gameSettings != nullptr ? 0.5f + std::max(0.0f, std::min(1.0f, mc.gameSettings->dPadSize)) : 1.0f;

    // Pocket places the touch controls in raw screen pixels. The rest of the
    // HUD works in scaled GUI pixels, so convert its 8 px / 4 px margins.
    RevisionEngine::ScaledResolution scaled(*mc.gameSettings, mc.displayWidth, mc.displayHeight);
    const float invGuiScale = 1.0f / static_cast<float>(std::max(1, scaled.scaleFactor));
    guiScaleFactor = std::max(1, scaled.scaleFactor);
    const int dpadMargin = std::max(1, static_cast<int>(std::lround(8.0f * invGuiScale)));
    const int buttonMargin = std::max(1, static_cast<int>(std::lround(4.0f * invGuiScale)));

    padButtonSize = static_cast<int>(std::lround(static_cast<float>(width) * 0.094f * sizeScale));
    padButtonSize = std::max(20, std::min(padButtonSize, std::max(20, width / 7)));
    const int padSize = padButtonSize * 3;
    const bool leftHanded = mc.gameSettings != nullptr && mc.gameSettings->leftHanded;
    // Lefty mirrors the complete movement pad to the right edge.
    const int dpadX = leftHanded ? width - dpadMargin - padSize : dpadMargin;
    dpadArea = TouchRect{dpadX, height - dpadMargin - padSize, padSize, padSize};

    // Pocket D-pad
    padRects[0] = TouchRect{dpadArea.x + padButtonSize, dpadArea.y, padButtonSize, padButtonSize};
    padRects[1] = TouchRect{dpadArea.x + padButtonSize * 2, dpadArea.y + padButtonSize, padButtonSize, padButtonSize};
    padRects[2] = TouchRect{dpadArea.x, dpadArea.y + padButtonSize, padButtonSize, padButtonSize};
    padRects[3] = TouchRect{dpadArea.x + padButtonSize, dpadArea.y + padButtonSize * 2, padButtonSize, padButtonSize};
    padRects[4] = TouchRect{dpadArea.x + padButtonSize, dpadArea.y + padButtonSize, padButtonSize, padButtonSize};
    padRects[5] = TouchRect{dpadArea.x, dpadArea.y, padButtonSize, padButtonSize};
    padRects[6] = TouchRect{dpadArea.x + padButtonSize * 2, dpadArea.y, padButtonSize, padButtonSize};

    // Touch uses a ten-cell bar: nine item cells plus the touchscreen
    // inventory ("more items") button. The console HUD raises the bar by its
    // vertical layout shift, so the hit areas move with GuiIngame's pixels.
    int hotbarShift = 0;
    if (mc.gameSettings != nullptr && mc.gameSettings->uiTheme == 1)
    {
        const int consoleHotbarTop = height / 20 + height / 10;
        hotbarShift = std::max(0, consoleHotbarTop - 22);
    }
    const int barWidth = 2 + visibleSlots * 20;
    const int barX = width / 2 - barWidth / 2;
    const int barY = height - hotbarShift - 22;
    hotbar = TouchRect{barX, barY, barWidth, 22};
    for (int i = 0; i < MaxSlots; i++)
    {
        // Cells past the visible count keep an empty rect
        //  so they neither draw nor answer a hit test.
        slots[i] = i < visibleSlots ? TouchRect{barX + 1 + i * 20, barY, 20, 22} : TouchRect{};
    }

    // The standard handheld layout puts Sneak in the centre of the movement
    // pad and Jump in the separate right-hand cell. Swap Jump and Sneak
    // exchanges those two complete controls, including their hit areas.
    // Use Controller removes the on-screen movement pad entirely.
    const bool controllerHud = mc.isControllerActive();
    dpadVisible = !controllerHud;
    jumpAtCenter = dpadVisible && mc.gameSettings != nullptr && mc.gameSettings->swapJumpSneak;
    sneakAtCenter = dpadVisible && !jumpAtCenter;
    const bool showSneak = dpadVisible && (mc.gameSettings == nullptr || mc.gameSettings->showSneak);
    const int sideSize = padButtonSize;
    // Pocket TouchscreenInput reserves a 1.4x-wide right column for its
    // side cell, leaving the icon slightly inset from the screen edge.
    const int sideColumnInset = (sideSize * 7) / 5;
    const int sideButtonX = leftHanded ? dpadMargin + (sideColumnInset - sideSize) : width - dpadMargin - sideColumnInset;
    const TouchRect sideButton{sideButtonX, dpadArea.y + padButtonSize, sideSize, sideSize};
    const int sideBorder = std::max(4, buttonMargin * 2);
    const TouchRect sideArea{sideButton.x - sideBorder, sideButton.y - sideBorder, sideButton.width + sideBorder * 2, sideButton.height + sideBorder * 2};
    const TouchRect centerButton = padRects[4];

    jumpButton = jumpAtCenter ? centerButton : sideButton;
    sneakButton = !showSneak ? TouchRect{} : (sneakAtCenter ? centerButton : sideButton);
    jumpArea = jumpAtCenter ? centerButton : sideArea;
    sneakArea = !showSneak ? TouchRect{} : (sneakAtCenter ? centerButton : sideArea);

    if (jumpAtCenter)
    {
        flyUpButton = padRects[0];
        flyDownButton = padRects[3];
        flyUpArea = padRects[0];
        flyDownArea = padRects[3];
    }
    else
    {
        flyUpButton = TouchRect{jumpButton.x, jumpButton.y - padButtonSize, padButtonSize, padButtonSize};
        flyDownButton = TouchRect{jumpButton.x, jumpButton.y + padButtonSize, padButtonSize, padButtonSize};
        flyUpArea = TouchRect{flyUpButton.x - sideBorder, flyUpButton.y - sideBorder, flyUpButton.width + sideBorder * 2, flyUpButton.height + sideBorder * 2};
        flyDownArea = TouchRect{flyDownButton.x - sideBorder, flyDownButton.y - sideBorder, flyDownButton.width + sideBorder * 2, flyDownButton.height + sideBorder * 2};
    }

    if (!dpadVisible)
    {
        // Controller mode removes the complete touch movement cluster,
        // including the separate right-hand Jump/Sneak cell and its flight
        // pair: neither its artwork nor its hit areas may remain active.
        jumpButton = TouchRect{};
        sneakButton = TouchRect{};
        jumpArea = TouchRect{};
        sneakArea = TouchRect{};
        flyUpButton = TouchRect{};
        flyDownButton = TouchRect{};
        flyUpArea = TouchRect{};
        flyDownArea = TouchRect{};
    }

    const int cornerSize = 18;
    const bool pocketSurvival = mc.gameSettings != nullptr && mc.gameSettings->uiTheme == 2 && mc.thePlayer != nullptr && mc.thePlayer->capabilities != nullptr && !mc.thePlayer->capabilities->disableDamage && mc.theWorld != nullptr && !mc.theWorld->usesLegacyFeatureRules();
    if (pocketSurvival)
    {
        // Pocket puts hearts at the top-left and hunger at the top-right.
        const int gap = std::max(1, buttonMargin);
        const int totalWidth = cornerSize * 2 + gap;
        const int left = width / 2 - totalWidth / 2;
        chatButton = TouchRect{left, buttonMargin, cornerSize, cornerSize};
        pauseButton = TouchRect{left + cornerSize + gap, buttonMargin, cornerSize, cornerSize};
    }
    else
    {
        pauseButton = TouchRect{width - buttonMargin - cornerSize, buttonMargin, cornerSize, cornerSize};
        chatButton = TouchRect{pauseButton.x - buttonMargin - cornerSize, buttonMargin, cornerSize, cornerSize};
    }

    if (controllerHud)
    {
        chatButton = TouchRect{};
        pauseButton = TouchRect{};
    }
}

TouchControls::PadButton TouchControls::padAt(int x, int y) const
{
    if (!dpadVisible)
    {
        return PadButton::None;
    }
    if (padRects[0].contains(x, y)) return PadButton::Forward;
    if (padRects[1].contains(x, y)) return PadButton::Right;
    if (padRects[2].contains(x, y)) return PadButton::Left;
    if (padRects[3].contains(x, y)) return PadButton::Back;
    if (padRects[4].contains(x, y))
    {
        return sneakAtCenter ? PadButton::None : PadButton::Jump;
    }
    return PadButton::None;
}

float TouchControls::hotbarDropProgress() const
{
    if (hotbarHoldSlot < 0 || hotbarDropped)
    {
        return 0.0f;
    }
    const long long elapsed = nowMillis() - hotbarHoldStartMs;
    return std::max(0.0f, std::min(1.0f, static_cast<float>(elapsed) / static_cast<float>(HotbarDropMillis)));
}

int TouchControls::getSlotAt(int x, int y) const
{
    for (int i = 0; i < MaxSlots; i++)
    {
        if (slots[i].contains(x, y))
        {
            return i;
        }
    }
    return -1;
}

const TouchRect& TouchControls::getSlotRect(int slot) const
{
    static const TouchRect empty;
    if (slot < 0 || slot >= MaxSlots)
    {
        return empty;
    }
    return slots[slot];
}

void TouchControls::clearPadState()
{
    analogForward = 0.0f;
    analogStrafe = 0.0f;
    jumpPulse = false;
    jumpHeld = false;
    flightSwipeActive = false;
    flightSwipeDirection = 0;
    flightSwipePointerId = 0;
    forwardLatch = false;
    northJump = false;
    changingFlightHeight = false;
    jumpTapEligible = false;
    jumpTapStartedFlying = false;
    for (bool& pressed : padPressed)
    {
        pressed = false;
    }
}

void TouchControls::beginJumpPress(Pointer& pointer, bool flying)
{
    // A second isolated tap within the window is the only way to leave flight.
    // The tap must have started while flying so the tap that enters
    // flight cannot also count as the first half of an exit double-tap.
    jumpTapStartedFlying = flying;
    pointer.startedFlying = flying;
    const long long now = nowMillis();
    if (flying && lastJumpTapMs != 0 && now - lastJumpTapMs <= JumpDoubleTapMillis)
    {
        flightExitPulse = true;
    }
    lastJumpTapMs = 0;
    jumpHeld = true;
    jumpPulse = true;
    jumpTapEligible = true;
}

void TouchControls::captureGestureMovement(const client::Minecraft& mc)
{
    const EntityPlayer* gesturePlayer = dynamic_cast<const EntityPlayer*>(mc.thePlayer);
    gestureStartedMoving = gesturePlayer != nullptr && isPlayerMoving(*gesturePlayer);
    gestureStartedForceUse = gestureStartedMoving && gesturePlayer != nullptr && canUseCarriedItemWhileMoving(*gesturePlayer);
    feedbackUnlocked = !gestureStartedMoving || gestureStartedForceUse;
}

void TouchControls::beginWorldGesture(client::Minecraft& mc, Pointer& pointer, int x, int y)
{
    captureGestureMovement(mc);
    // Do not let the previous gesture's alpha flash at the new finger for
    // the frame before the next touch tick applies the movement gate.
    mc.feedbackAlpha = feedbackUnlocked ? 0.0f : -0.05f;
    actionState = ActionState::Deciding;
    beginLook(pointer, x, y);
}

void TouchControls::updateAnalog(int x, int y)
{
    const float centerX = static_cast<float>(dpadArea.x) + static_cast<float>(dpadArea.width) * 0.5f;
    const float centerY = static_cast<float>(dpadArea.y) + static_cast<float>(dpadArea.height) * 0.5f;
    const float dx = static_cast<float>(x) - centerX;
    const float dy = static_cast<float>(y) - centerY;

    // Pocket: the D-pad is a stick as well as four buttons.
    // It deliberately has no dead zone, so the analog direction keeps
    // tracking continuously through the center/Jump cell.
    // Screen Y grows downward, so adding PI makes upward = forward.
    const float angle = std::atan2(dy, dx) + 3.14159265358979323846f;
    analogForward = std::sin(angle);
    analogStrafe = std::cos(angle);
}

const TouchRect& TouchControls::getPadRect(PadButton button) const
{
    static const TouchRect empty;
    switch (button)
    {
        case PadButton::Forward: return padRects[0];
        case PadButton::Right: return padRects[1];
        case PadButton::Left: return padRects[2];
        case PadButton::Back: return padRects[3];
        case PadButton::Jump: return padRects[4];
        case PadButton::UpLeft: return padRects[5];
        case PadButton::UpRight: return padRects[6];
        default: return empty;
    }
}

bool TouchControls::splitControls(const client::Minecraft& mc) const
{
    // A controller on a touchscreen device defaults to split controls, so the
    // HUD and camera use the crosshair-driven scheme rather than freeform taps.
    return mc.useSplitControls();
}

bool TouchControls::isPadArea(int x, int y) const
{
    if (!dpadVisible)
    {
        return false;
    }
    // Pocket grows the movement pad by 5% + 10 px before excluding it from the
    // camera area, so a finger resting on the pad's edge never turns the camera underneath the buttons.
    const int widen = static_cast<int>(std::lround(dpadArea.width * 0.05f)) + 10;
    const TouchRect area{dpadArea.x - widen, dpadArea.y - widen, dpadArea.width + widen * 2, dpadArea.height + widen * 2};
    return area.contains(x, y);
}

bool TouchControls::isControlArea(client::Minecraft& mc, int x, int y) const
{
    // The dedicated flight cells beside Jump only exist while flying.
    const bool flying = mc.thePlayer != nullptr && mc.thePlayer->capabilities != nullptr && mc.thePlayer->capabilities->isFlying;
    const bool flightCells = !jumpAtCenter && flying && (flyUpArea.contains(x, y) || flyDownArea.contains(x, y));
    if (isPadArea(x, y) || chatButton.contains(x, y) || pauseButton.contains(x, y) || sneakArea.contains(x, y) || jumpArea.contains(x, y) || flightCells)
    {
        return true;
    }
    // The hotbar is excluded from the camera area with the same 10 px border.
    const TouchRect bar{hotbar.x - 10, hotbar.y - 10, hotbar.width + 20, hotbar.height + 20};
    return bar.contains(x, y);
}

bool TouchControls::pointerDown(client::Minecraft& mc, float fx, float fy, std::uint64_t pointerId)
{
    if (!enabled(mc) || mc.currentScreen != nullptr || mc.thePlayer == nullptr)
    {
        return false;
    }

    // Fractional GUI coordinates are kept on the pointer for the camera turn;
    // every hit test below works in whole GUI pixels.
    const int x = static_cast<int>(fx);
    const int y = static_cast<int>(fy);

    if (Pointer* existing = findPointer(pointerId))
    {
        // A repeated down for a finger that is already tracked is the same press.
        existing->x = x;
        existing->y = y;
        existing->fx = fx;
        existing->fy = fy;
        return true;
    }

    RevisionEngine::ScaledResolution scaled(*mc.gameSettings, mc.displayWidth, mc.displayHeight);
    layout(mc, scaled.getScaledWidth(), scaled.getScaledHeight());

    Pointer* pointer = claimPointer(pointerId);
    if (pointer == nullptr)
    {
        return false;
    }
    pointer->x = pointer->startX = x;
    pointer->y = pointer->startY = y;
    pointer->fx = fx;
    pointer->fy = fy;
    pointerPositionValid = true;
    lastX = x;
    lastY = y;

    const bool flying = mc.thePlayer->capabilities != nullptr && mc.thePlayer->capabilities->isFlying;

    // The Sneak control consumes its own separate area. Pressing the border
    // around the icon is swallowed too, so it cannot become a world gesture.
    if (sneakArea.contains(x, y))
    {
        lastJumpTapMs = 0;
        if (sneakButton.contains(x, y))
        {
            pointer->role = PointerRole::Sneak;
        }
        else
        {
            lastSneakTapMs = 0;
            pointer->active = false;
        }
        return true;
    }

    // The whole D-pad square is a dead zone: a press there may never turn into
    // a world click, even when it lands between two arrows.
    if (dpadVisible && dpadArea.contains(x, y))
    {
        lastSneakTapMs = 0;
        pointer->role = PointerRole::Pad;
        pointer->cell = padAt(x, y);
        if (pointer->cell == PadButton::Jump)
        {
            beginJumpPress(*pointer, flying);
            // The Jump press owns the vertical flight swipe.
            flightSwipePointerId = pointer->id;
            flightSwipeActive = true;
        }
        else
        {
            // Any other press breaks the isolation of a double-tap.
            lastJumpTapMs = 0;
        }
        return true;
    }

    // The separate Jump/Sneak cell. A press on its border is swallowed by
    // the control rather than becoming a world click.
    if (jumpArea.contains(x, y))
    {
        lastSneakTapMs = 0;
        if (jumpButton.contains(x, y))
        {
            pointer->role = PointerRole::Jump;
            beginJumpPress(*pointer, flying);
            // A side Jump seeds the same vertical swipe as the pad centre.
            flightSwipePointerId = pointer->id;
            flightSwipeActive = true;
        }
        else
        {
            pointer->active = false;
        }
        return true;
    }

    // Standard layout has a dedicated flight pair beside Jump. In the swapped
    // layout those cells belong to the pad and are gesture-only: they render,
    // but a direct press must not change flight height.
    if (!jumpAtCenter && flying && flyUpArea.contains(x, y))
    {
        lastJumpTapMs = 0;
        lastSneakTapMs = 0;
        if (flyUpButton.contains(x, y))
        {
            pointer->role = PointerRole::FlyUp;
        }
        else
        {
            pointer->active = false;
        }
        return true;
    }
    if (!jumpAtCenter && flying && flyDownArea.contains(x, y))
    {
        lastJumpTapMs = 0;
        lastSneakTapMs = 0;
        if (flyDownButton.contains(x, y))
        {
            pointer->role = PointerRole::FlyDown;
        }
        else
        {
            pointer->active = false;
        }
        return true;
    }

    // Pressing chat, pause or the hotbar is also a preceding interaction
    // that must invalidate a pending Jump double-tap.
    lastJumpTapMs = 0;
    lastSneakTapMs = 0;

    if (hotbar.contains(x, y))
    {
        // Hotbar slots are part of the HUD, not GUI screen buttons: select on press.
        // The finger stays captured so holding the same cell can drop
        // its stack; the inventory cell opens a screen and releases at once.
        const int slot = getSlotAt(x, y);
        pressHotbarSlot(mc, x, y);
        if (slot >= 0 && slot != InventorySlot)
        {
            pointer->role = PointerRole::Hotbar;
            pointer->slot = slot;
        }
        else
        {
            pointer->active = false;
        }
        return true;
    }
    if (chatButton.contains(x, y))
    {
        // Pocket opens the chat on touch-down, not on release.
        playMenuClickSound(&mc);
        mc.displayGuiScreen(new GuiChat());
        pointer->active = false;
        return true;
    }
    if (pauseButton.contains(x, y))
    {
        // Pocket opens the pause menu on touch-down, not on release.
        playMenuClickSound(&mc);
        mc.displayInGameMenu();
        pointer->active = false;
        return true;
    }

    // Only one finger drives the camera.
    if (lookActive)
    {
        pointer->role = PointerRole::Tap;
        pointer->travel = 0.0f;
        return true;
    }

    // Pocket starts every world touch in the deciding state, including the
    // split-controls scheme. Split controls only change where the world is
    // picked; they do not disable the hold gesture.
    actionCanDestroy = false;
    actionMove = 0.0f;
    gestureStartedMoving = false;
    gestureStartedForceUse = false;
    feedbackUnlocked = false;
    hotbarHoldSlot = -1;
    hotbarDropped = false;
    breaking = false;
    beginWorldGesture(mc, *pointer, x, y);
    return true;
}

void TouchControls::beginLook(Pointer& pointer, int x, int y)
{
    pointer.role = PointerRole::Look;
    lookActive = true;
    lookPointerId = pointer.id;
    pointer.x = lookX = lastX = x;
    pointer.y = lookY = lastY = y;
    pointer.startX = x;
    pointer.startY = y;
    pointer.moved = false;
    pointerStartMs = nowMillis();
    startX = x;
    startY = y;
    lookPositionValid = true;
    pointerPositionValid = true;
}

void TouchControls::pointerMove(client::Minecraft& mc, float fx, float fy, std::uint64_t pointerId)
{
    Pointer* pointer = findPointer(pointerId);
    if (pointer == nullptr || !enabled(mc))
    {
        return;
    }

    const int x = static_cast<int>(fx);
    const int y = static_cast<int>(fy);
    const int prevX = pointer->x;
    const int prevY = pointer->y;
    const float dx = fx - pointer->fx;
    const float dy = fy - pointer->fy;
    pointer->fx = fx;
    pointer->fy = fy;
    pointer->x = x;
    pointer->y = y;
    lastX = x;
    lastY = y;
    pointerPositionValid = true;

    switch (pointer->role)
    {
        case PointerRole::Hotbar:
            if (pointer->slot < 0)
            {
                return;
            }
            // The drop belongs to the cell the press began on; sliding off it
            // cancels the hold without turning the camera.
            if (getSlotAt(x, y) != pointer->slot)
            {
                pointer->slot = -1;
                if (hotbarHoldSlot >= 0)
                {
                    hotbarHoldSlot = -1;
                }
                hotbarDropped = false;
            }
            return;

        case PointerRole::Jump:
            if (!jumpButton.contains(x, y))
            {
                pointer->moved = true;
            }
            // Above the button is flight up, below it is flight down.
            if (flightSwipeActive && pointer->id == flightSwipePointerId)
            {
                flightSwipeDirection = y < jumpButton.y ? 1 : (y >= jumpButton.y + jumpButton.height ? -1 : 0);
            }
            return;

        case PointerRole::FlyUp:
        case PointerRole::FlyDown:
        {
            const TouchRect& button = pointer->role == PointerRole::FlyUp ? flyUpButton : flyDownButton;
            if (!button.contains(x, y))
            {
                pointer->moved = true;
                pointer->role = PointerRole::None;
            }
            return;
        }

        case PointerRole::Sneak:
            if (!sneakButton.contains(x, y))
            {
                pointer->moved = true;
            }
            return;

        case PointerRole::Tap:
            pointer->travel += static_cast<float>(std::abs(x - prevX) + std::abs(y - prevY));
            if (pointer->travel >= GestureTravelLimit)
            {
                pointer->moved = true;
            }
            return;

        case PointerRole::Pad:
        {
            const bool inside = dpadArea.contains(x, y);
            const bool inPadZone = inside || isPadArea(x, y);

            if (flightSwipeActive && pointer->id == flightSwipePointerId)
            {
                const int jumpTop = jumpButton.y;
                const int jumpBottom = jumpButton.y + jumpButton.height;
                flightSwipeDirection = y < jumpTop ? 1 : (y >= jumpBottom ? -1 : 0);
            }
            if (!inside && !inPadZone)
            {
                // Keep an active vertical flight gesture even if the finger
                // leaves the pad's small border. Any other exit turns the
                // finger into an ordinary camera finger instead.
                if (flightSwipeActive && pointer->id == flightSwipePointerId && flightSwipeDirection != 0)
                {
                    return;
                }
                pointer->cell = PadButton::None;
                if (pointer->id == flightSwipePointerId)
                {
                    flightSwipeActive = false;
                    flightSwipePointerId = 0;
                    flightSwipeDirection = 0;
                }
                if (lookActive)
                {
                    // Another finger already owns the camera; this one stops
                    // driving anything rather than fighting for the gesture.
                    pointer->role = PointerRole::None;
                    return;
                }
                actionState = ActionState::Deciding;
                actionCanDestroy = false;
                actionForceUse = false;
                captureGestureMovement(mc);
                actionMove = 0.0f;
                pendingTap = false;
                breaking = false;
                mc.feedbackAlpha = 0.0f;
                beginLook(*pointer, x, y);
                pointer->fx = fx;
                pointer->fy = fy;
                return;
            }

            const PadButton newPad = inside ? padAt(x, y) : PadButton::None;
            if (newPad != PadButton::Jump && jumpTapEligible)
            {
                // The press left the Jump cell, so it was not an isolated tap.
                jumpTapEligible = false;
                lastJumpTapMs = 0;
            }
            pointer->cell = newPad;
            jumpHeld = newPad == PadButton::Jump;
            return;
        }

        case PointerRole::Look:
        {
            if (!lookActive || pointer->id != lookPointerId)
            {
                return;
            }
            if (isControlArea(mc, x, y))
            {
                cancelWorldGesture(mc);
                lookActive = false;
                lookPointerId = 0;
                pointer->role = PointerRole::None;
                if (isPadArea(x, y))
                {
                    pointer->role = PointerRole::Pad;
                    pointer->cell = dpadArea.contains(x, y) ? padAt(x, y) : PadButton::None;
                    jumpHeld = pointer->cell == PadButton::Jump;
                    if (pointer->cell == PadButton::Jump)
                    {
                        jumpPulse = true;
                    }
                    applyMovement(mc);
                    return;
                }
                if (hotbar.contains(x, y))
                {
                    const int slot = getSlotAt(x, y);
                    pressHotbarSlot(mc, x, y);
                    if (slot >= 0 && slot != InventorySlot)
                    {
                        pointer->role = PointerRole::Hotbar;
                        pointer->slot = slot;
                    }
                    return;
                }
                if (sneakArea.contains(x, y))
                {
                    // The camera gesture ends at the control border. A finger
                    // that arrived from the world does not count as a Sneak tap.
                    return;
                }
                if (chatButton.contains(x, y))
                {
                    playMenuClickSound(&mc);
                    mc.displayGuiScreen(new GuiChat());
                    return;
                }
                if (pauseButton.contains(x, y))
                {
                    playMenuClickSound(&mc);
                    mc.displayInGameMenu();
                }
                return;
            }

            lookX = x;
            lookY = y;
            actionMove += std::abs(dx) + std::abs(dy);
            if (actionState == ActionState::Deciding && actionMove >= GestureTravelLimit)
            {
                actionState = ActionState::Turning;
            }
            applyLook(mc, dx, dy);
            return;
        }

        default:
            return;
    }
}

void TouchControls::applyLook(client::Minecraft& mc, float dx, float dy)
{
    if (mc.thePlayer == nullptr || (dx == 0.0f && dy == 0.0f))
    {
        return;
    }

    const float sensitivity = mc.gameSettings->mouseSensitivity;
    const float curve = 2.0f * (0.2f + sensitivity * 0.6f);
    const float sensitivityScale = curve * curve * curve;
    const float guiScale = static_cast<float>(std::max(1, guiScaleFactor));
    const float degreesPerPixel = TurnDegreesPerPhysicalPixel * sensitivityScale * guiScale;
    turnYawRemaining += degreesPerPixel * dx;
    turnPitchRemaining += degreesPerPixel * (mc.gameSettings->invertMouse ? -dy : dy);
}

void TouchControls::applyLookAccumulation(client::Minecraft& mc)
{
    if (mc.thePlayer == nullptr)
    {
        turnYawRemaining = 0.0f;
        turnPitchRemaining = 0.0f;
        return;
    }
    if (mc.gameSettings != nullptr && mc.gameSettings->smoothCamera && mc.entityRenderer != nullptr)
    {
        // The desktop Smooth Camera path only receives mouse deltas. Queue the
        // touch rotation for the renderer's existing MouseFilter instead of
        // rotating directly, otherwise the option has no effect on touch.
        mc.entityRenderer->queueTouchLook(turnYawRemaining, turnPitchRemaining);
        turnYawRemaining = 0.0f;
        turnPitchRemaining = 0.0f;
        return;
    }
    // Otherwise the owed angle stays here. applyTurnRate() spends it on the
    // rendered frames, so a swipe is not snapped into one rotation per tick.
}

void TouchControls::applyTurnRate(client::Minecraft& mc)
{
    if (mc.thePlayer == nullptr)
    {
        turnYawRemaining = 0.0f;
        turnPitchRemaining = 0.0f;
        return;
    }
    if (turnYawRemaining == 0.0f && turnPitchRemaining == 0.0f)
    {
        return;
    }

    mc.thePlayer->rotationYaw += turnYawRemaining;
    mc.thePlayer->rotationPitch = std::max(-90.0f, std::min(90.0f, mc.thePlayer->rotationPitch + turnPitchRemaining));
    turnYawRemaining = 0.0f;
    turnPitchRemaining = 0.0f;

    mc.thePlayer->prevRotationYaw = mc.thePlayer->rotationYaw;
    mc.thePlayer->prevRotationPitch = mc.thePlayer->rotationPitch;
}

void TouchControls::tick(client::Minecraft& mc)
{
    if (!enabled(mc))
    {
        if (anyPointerActive() || breaking)
        {
            reset();
        }
        mc.feedbackAlpha = -0.05f;
        return;
    }

    // Feedback rise/fade
    const long long now = nowMillis();
    float elapsed = 0.05f;
    if (lastFeedbackMs != 0 && now > lastFeedbackMs)
    {
        elapsed = static_cast<float>(now - lastFeedbackMs) / 1000.0f;
    }
    lastFeedbackMs = now;
    elapsed = std::max(0.0f, std::min(0.25f, elapsed));
    const float rise = 1.2f * elapsed;
    const float fade = 2.4f * elapsed;

    if (mc.currentScreen != nullptr)
    {
        reset();
        mc.feedbackAlpha = std::max(0.0f, mc.feedbackAlpha - fade);
        return;
    }

    // A deferred tap is consumed after getMouseOver has refreshed the target
    // for this frame, so it never acts on last frame's crosshair.
    if (pendingTap)
    {
        pendingTap = false;
        mc.touchTapWorld();
    }

    if (mc.thePlayer != nullptr && mc.thePlayer->inventory != nullptr && mc.thePlayer->inventory->currentItem >= ItemSlotCount)
    {
        mc.thePlayer->inventory->currentItem = ItemSlotCount - 1;
    }

    EntityPlayer* player = dynamic_cast<EntityPlayer*>(mc.thePlayer);
    if (hotbarHoldSlot >= 0 && player != nullptr && mc.thePlayer->inventory != nullptr)
    {
        updateHotbarHold(mc);
    }
    // Destruction permission is live, not a value captured at touch-down.
    // The player may still be sliding to a stop when the gesture begins.
    actionCanDestroy = player != nullptr && !isPlayerMoving(*player);
    actionForceUse = player != nullptr && !actionCanDestroy && canUseCarriedItemWhileMoving(*player);

    // A gesture that began while walking is deferred until the live speed is back within range.
    const bool ringAllowed = feedbackAllowed(mc);
    if (actionState == ActionState::Deciding && lookActive)
    {
        const long long held = nowMillis() - pointerStartMs;
        if (held >= HoldStartMillis)
        {
            // Pocket only turns the gesture into a destroy when the player is
            // stationary and the finger has not travelled more than 20 px.
            // Bows and food carry an explicit use-while-moving exception.
            if ((!actionCanDestroy && !actionForceUse) || actionMove >= GestureTravelLimit)
            {
                actionState = ActionState::Turning;
            }
            else
            {
                actionState = ActionState::Destroying;
                breaking = true;
                if (ringAllowed)
                {
                    mc.feedbackAlpha = 1.0f;
                }
                mc.touchBeginBreaking();
            }
        }
    }

    if (!ringAllowed)
    {
        mc.feedbackAlpha = -0.05f;
    }
    else if (lookActive)
    {
        if (actionState == ActionState::Deciding)
        {
            const float t = std::min(1.0f, static_cast<float>(now - pointerStartMs) / static_cast<float>(HoldStartMillis));
            mc.feedbackAlpha = t * t;
        }
        else if (actionState == ActionState::Destroying)
        {
            mc.feedbackAlpha = std::min(1.0f, mc.feedbackAlpha + rise);
        }
        else
        {
            mc.feedbackAlpha = std::max(0.0f, mc.feedbackAlpha - fade);
        }
    }
    else
    {
        mc.feedbackAlpha = std::max(0.0f, mc.feedbackAlpha - fade);
    }

    if (!lookActive)
    {
        breaking = false;
    }
    jumpHeld = false;
    for (const Pointer& pointer : pointers)
    {
        if (pointer.active && pointer.role == PointerRole::Pad && pointer.cell == PadButton::Jump)
        {
            jumpHeld = true;
            break;
        }
    }

    // Apply the rotation the finger accumulated since the previous tick.
    applyLookAccumulation(mc);
}

void TouchControls::releasePointer(Pointer& pointer, client::Minecraft& mc, int x, int y)
{
    switch (pointer.role)
    {
        case PointerRole::Hotbar:
            // Releasing the finger ends the hold; the slot was already selected
            // on press and any completed hold already dropped its stack.
            if (hotbarHoldSlot >= 0)
            {
                hotbarHoldSlot = -1;
            }
            pointer.slot = -1;
            return;

        case PointerRole::Sneak:
            if (!pointer.moved && sneakButton.contains(x, y))
            {
                toggleSneak();
            }
            else
            {
                lastSneakTapMs = 0;
            }
            lastJumpTapMs = 0;
            return;

        case PointerRole::Jump:
        {
            const bool tapped = !pointer.moved && jumpButton.contains(x, y);
            lastJumpTapMs = tapped && pointer.startedFlying ? pointer.downMs : 0;
            if (pointer.id == flightSwipePointerId)
            {
                flightSwipeActive = false;
                flightSwipeDirection = 0;
            }
            return;
        }

        case PointerRole::FlyUp:
        case PointerRole::FlyDown:
            return;

        case PointerRole::Tap:
        {
            const long long held = nowMillis() - pointer.downMs;
            if (!pointer.moved && pointer.travel < GestureTravelLimit && held < TapMaxMillis && !isControlArea(mc, x, y))
            {
                // Pick at the finger that actually tapped, not at the camera
                // finger that has been driving the look gesture.
                lookX = lastX = x;
                lookY = lastY = y;
                lookPositionValid = true;
                pendingTap = true;
            }
            return;
        }

        case PointerRole::Pad:
        {
            if (jumpTapEligible && pointer.cell == PadButton::Jump)
            {
                // Only a tap that began in flight can seed an exit double-tap.
                lastJumpTapMs = pointer.startedFlying ? pointer.downMs : 0;
            }
            else if (jumpTapEligible)
            {
                lastJumpTapMs = 0;
            }
            // A fast tap can press and release Jump between two movement ticks.
            // Keep its one-shot pulse until applyMovement consumes it.
            const bool pendingJump = jumpPulse;
            clearPadState();
            jumpPulse = pendingJump;
            return;
        }

        case PointerRole::Look:
        {
            lastJumpTapMs = 0;
            if (!lookActive || pointer.id != lookPointerId)
            {
                return;
            }
            const long long held = nowMillis() - pointerStartMs;
            // The tap is picked where the finger was lifted, not where the
            // last move event happened to leave it.
            lookX = lastX = x;
            lookY = lastY = y;
            lookPositionValid = true;
            // Released quickly and essentially in place.
            const bool tap = actionState == ActionState::Deciding && actionMove < GestureTravelLimit && held < TapMaxMillis && !isControlArea(mc, x, y);
            stopLook(mc);
            lookActive = false;
            lookPointerId = 0;
            actionState = ActionState::None;
            if (tap)
            {
                pendingTap = true;
            }
            return;
        }

        default:
            return;
    }
}

void TouchControls::pointerUp(client::Minecraft& mc, float fx, float fy, std::uint64_t pointerId)
{
    Pointer* pointer = findPointer(pointerId);
    if (pointer == nullptr)
    {
        return;
    }
    const int x = static_cast<int>(fx);
    const int y = static_cast<int>(fy);
    releasePointer(*pointer, mc, x, y);
    pointer->active = false;
    pointer->role = PointerRole::None;
    pointer->slot = -1;

    jumpHeld = false;
    for (const Pointer& other : pointers)
    {
        if (other.active && other.role == PointerRole::Pad && other.cell == PadButton::Jump)
        {
            jumpHeld = true;
            break;
        }
    }
}

void TouchControls::updateHotbarHold(client::Minecraft& mc)
{
    if (hotbarHoldSlot < 0)
    {
        return;
    }
    bool owned = false;
    for (const Pointer& pointer : pointers)
    {
        if (pointer.active && pointer.role == PointerRole::Hotbar && pointer.slot == hotbarHoldSlot)
        {
            owned = true;
            break;
        }
    }
    if (!owned)
    {
        bool anyHotbar = false;
        for (const Pointer& pointer : pointers)
        {
            if (pointer.active && pointer.role == PointerRole::Hotbar)
            {
                anyHotbar = true;
                break;
            }
        }
        if (anyHotbar)
        {
            hotbarHoldSlot = -1;
            return;
        }
        return;
    }
    if (hotbarDropped || nowMillis() - hotbarHoldStartMs < HotbarDropMillis)
    {
        return;
    }
    if (mc.thePlayer == nullptr || mc.thePlayer->inventory == nullptr)
    {
        return;
    }
    EntityPlayer* player = dynamic_cast<EntityPlayer*>(mc.thePlayer);
    if (player == nullptr)
    {
        return;
    }
    ItemStack* stack = mc.thePlayer->inventory->mainInventory[hotbarHoldSlot];
    if (stack != nullptr)
    {
        mc.thePlayer->inventory->mainInventory[hotbarHoldSlot] = nullptr;
        mc.thePlayer->inventory->onInventoryChanged();
        player->dropPlayerItem(stack);
    }
    hotbarDropped = true;
}

void TouchControls::stopLook(client::Minecraft& mc)
{
    if (breaking)
    {
        mc.touchStopBreaking();
    }
    breaking = false;
}

bool TouchControls::pressHotbarSlot(client::Minecraft& mc, int x, int y)
{
    const int slot = getSlotAt(x, y);
    if (slot < 0 || mc.thePlayer == nullptr || mc.thePlayer->inventory == nullptr)
    {
        return false;
    }
    if (slot == InventorySlot)
    {
        hotbarHoldSlot = -1;
        mc.displayGuiScreen(new GuiInventory(mc.thePlayer));
    }
    else
    {
        mc.thePlayer->inventory->currentItem = slot;
        ++hotbarSelectionSequenceValue;
        hotbarHoldSlot = slot;
        hotbarHoldStartMs = nowMillis();
        hotbarDropped = false;
    }
    return true;
}

void TouchControls::cancelWorldGesture(client::Minecraft& mc)
{
    stopLook(mc);
    actionState = ActionState::None;
    actionMove = 0.0f;
    pendingTap = false;
    lookPositionValid = false;
    mc.feedbackAlpha = -0.05f;
}

void TouchControls::toggleSneak()
{
    const long long now = nowMillis();
    if (lastSneakTapMs != 0 && now - lastSneakTapMs <= SneakDoubleTapMillis)
    {
        sneakActive = !sneakActive;
        lastSneakTapMs = 0;
    }
    else
    {
        lastSneakTapMs = now;
    }
}


void TouchControls::applyMovement(client::Minecraft& mc)
{
    MovementInput* input = nullptr;
    EntityPlayerSP* player = dynamic_cast<EntityPlayerSP*>(mc.thePlayer);
    if (player != nullptr)
    {
        input = player->movementInput;
    }
    if (input == nullptr)
    {
        return;
    }

    input->touchMoveForward = 0.0f;
    input->touchMoveStrafe = 0.0f;
    input->touchForwardLatched = false;
    input->touchJump = false;
    input->touchSneak = false;
    input->touchFlyUp = false;
    input->touchFlyDown = false;

    if (!enabled(mc))
    {
        // Leaving touchscreen mode must not leave a synthetic
        // sneak held down for the desktop input profile.
        sneakActive = false;
        jumpPulse = false;
        flightExitPulse = false;
        return;
    }
    if (mc.currentScreen != nullptr)
    {
        jumpPulse = false;
        flightExitPulse = false;
        return;
    }

    input->touchSneak = sneakActive;

    bool flying = player->capabilities != nullptr && player->capabilities->isFlying;

    // An isolated double-tap on Jump is the only way the touch layer leaves flight.
    // Swiping onto Jump from another button never sets this pulse.
    if (flightExitPulse)
    {
        flightExitPulse = false;
        if (flying && player->capabilities->allowFlying)
        {
            // The second tap's jump must not immediately re-enter
            // flight through the repeated-jump path.
            jumpPulse = false;
            player->capabilities->isFlying = false;
            player->flyToggleTimer = 0;
            flying = false;
        }
    }

    // Pocket clears it every update and recomputes it after the
    // pad scan, so the scan itself sees the previous update's value.
    const bool wasChangingFlightHeight = changingFlightHeight;
    changingFlightHeight = false;
    for (bool& pressed : padPressed)
    {
        pressed = false;
    }

    // Every finger on the pad contributes its own cell.
    bool anyInside = false;
    int firstX = 0;
    int firstY = 0;
    bool anyForward = false;
    bool anyBack = false;
    bool anyLeft = false;
    bool anyRight = false;
    bool anyJump = false;
    for (const Pointer& pointer : pointers)
    {
        if (!pointer.active || pointer.role != PointerRole::Pad)
        {
            continue;
        }
        if (!dpadArea.contains(pointer.x, pointer.y))
        {
            continue;
        }
        if (!anyInside)
        {
            anyInside = true;
            firstX = pointer.x;
            firstY = pointer.y;
        }
        switch (pointer.cell)
        {
            case PadButton::Forward: anyForward = true; break;
            case PadButton::Back: anyBack = true; break;
            case PadButton::Left: anyLeft = true; break;
            case PadButton::Right: anyRight = true; break;
            case PadButton::Jump: anyJump = true; break;
            default: break;
        }
    }

    const bool anyDirection = anyForward || anyBack || anyLeft || anyRight;
    const bool wasForwardLatched = forwardLatch;
    const bool jumpControl = anyJump || roleActive(PointerRole::Jump);
    jumpHeld = jumpControl;

    float forward = 0.0f;
    float strafe = 0.0f;
    bool nextForwardLatch = false;
    bool northJumpNow = false;
    // With the forward latch set, any finger inside the pad
    // feeds the analog stick. This is dynamic strafing.
    if (anyInside && wasForwardLatched && !wasChangingFlightHeight)
    {
        updateAnalog(firstX, firstY);
        forward = analogForward;
        strafe = analogStrafe;
        nextForwardLatch = true;
    }

    const bool inWater = player->isInWater() || player->handleLavaMovement();
    if (anyForward)
    {
        // Forward in water swims up with the same held jump as the Jump button.
        if (!inWater && !wasChangingFlightHeight)
        {
            // Only forward arms the analog latch.
            nextForwardLatch = true;
        }
        forward += 1.0f;
        padPressed[static_cast<int>(PadButton::Forward)] = true;
    }

    if (anyJump)
    {
        if (inWater)
        {
            jumpPulse = true;
            padPressed[static_cast<int>(PadButton::Jump)] = !wasForwardLatched;
        }
        else if (wasForwardLatched && !flying)
        {
            // Keeps a downward swipe onto Jump from cancelling the forward motion.
            northJumpNow = true;
            nextForwardLatch = true;
            forward += 2.0f;
            padPressed[static_cast<int>(PadButton::Forward)] = true;
        }
        else
        {
            // While forward is held no other button keeps its highlight.
            padPressed[static_cast<int>(PadButton::Jump)] = !wasForwardLatched;
        }
    }

    if (anyBack && !wasForwardLatched)
    {
        forward -= 1.0f;
        padPressed[static_cast<int>(PadButton::Back)] = true;
    }
    if (anyLeft && !wasForwardLatched)
    {
        strafe += 1.0f;
        padPressed[static_cast<int>(PadButton::Left)] = true;
    }
    if (anyRight && !wasForwardLatched)
    {
        strafe -= 1.0f;
        padPressed[static_cast<int>(PadButton::Right)] = true;
    }

    forwardLatch = nextForwardLatch;

    // A forward-jump only fires on the rising edge of the forward latch reaching the Jump cell.
    if (northJumpNow)
    {
        if (!northJump)
        {
            jumpPulse = true;
        }
        northJump = true;
    }
    else
    {
        northJump = false;
    }

    // Flight height only works for a press that started on centre Jump and
    // moved above or below it without lifting.
    const bool swipeFlyUp = flightSwipeActive && flightSwipeDirection > 0;
    const bool swipeFlyDown = flightSwipeActive && flightSwipeDirection < 0;
    if (flying && flightSwipeActive)
    {
        // Keep the rendered cell highlighted even when a diagonal swipe is between the mapped arrows.
        if (swipeFlyUp)
        {
            padPressed[static_cast<int>(PadButton::Forward)] = true;
        }
        else if (swipeFlyDown)
        {
            padPressed[static_cast<int>(PadButton::Back)] = true;
        }
    }
    const bool flyUp = flying && (swipeFlyUp || roleActive(PointerRole::FlyUp));
    const bool flyDown = flying && (swipeFlyDown || roleActive(PointerRole::FlyDown));
    if (flying && (flyUp || flyDown || (jumpAtCenter && jumpControl && !forwardLatch && !anyDirection)))
    {
        // Pocket drops the horizontal component while the up/down cells show
        // their flight images and dims the left/right buttons.
        forward = 0.0f;
        strafe = 0.0f;
        changingFlightHeight = true;
    }

    input->touchFlyUp = flyUp;
    input->touchFlyDown = flyDown;
    input->touchMoveForward = forward;
    input->touchMoveStrafe = strafe;
    input->touchForwardLatched = forwardLatch;

    input->touchJump = !flying && (jumpPulse || jumpControl);
    jumpPulse = false;
}

} // namespace RevisionEngine

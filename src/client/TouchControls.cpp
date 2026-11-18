#include "client/TouchControls.h"

#include "client/Minecraft.h"
#include "entity/EntityPlayer.h"
#include "entity/EntityPlayerSP.h"
#include "entity/MovementInput.h"
#include "entity/PlayerCapabilities.h"
#include "gui/Gui.h"
#include "gui/GuiChat.h"
#include "gui/GuiInventory.h"
#include "inventory/InventoryPlayer.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "renderer/ScaledResolution.h"
#include "renderer/EntityRenderer.h"
#include "util/GameSettings.h"
#include "world/World.h"

#include <algorithm>
#include <chrono>
#include <cmath>

namespace RevisionEngine
{

namespace
{
long long nowMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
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

bool TurnBuildInput::pointerDown(client::Minecraft& mc, int x, int y, std::uint64_t pointerId)
{
    return usesTouchscreen(mc) && controls.pointerDown(mc, x, y, pointerId);
}

bool TurnBuildInput::pointerMove(client::Minecraft& mc, int x, int y, std::uint64_t pointerId)
{
    if (!usesTouchscreen(mc))
    {
        return false;
    }
    controls.pointerMove(mc, x, y, pointerId);
    return true;
}

bool TurnBuildInput::pointerUp(client::Minecraft& mc, int x, int y, std::uint64_t pointerId)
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
    endPrimaryPointer();
    lookPointer = false;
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
    sneakPointer = false;
    sneakMoved = false;
    lastSneakTapMs = 0;
    flightExitPulse = false;
    secondaryPointerId = 0;
    secondaryDown = false;
    secondaryPad = false;
    secondaryPadButton = PadButton::None;
    secondarySneakPointer = false;
    secondarySneakMoved = false;
    secondaryJumpHeld = false;
    secondaryFlyUp = false;
    secondaryFlyDown = false;
    pointerPositionValid = false;
    lookPositionValid = false;
}

void TouchControls::layout(client::Minecraft& mc, int width, int height)
{
    const float sizeScale = mc.gameSettings != nullptr ? 0.5f + std::max(0.0f, std::min(1.0f, mc.gameSettings->dPadSize)) : 1.0f;

    // Pocket places the touch controls in raw screen pixels. The rest of the
    // HUD works in scaled GUI pixels, so convert its 8 px / 4 px margins.
    RevisionEngine::ScaledResolution scaled(*mc.gameSettings, mc.displayWidth, mc.displayHeight);
    const float invGuiScale = 1.0f / static_cast<float>(std::max(1, scaled.scaleFactor));
    const int dpadMargin = std::max(1, static_cast<int>(std::lround(8.0f * invGuiScale)));
    const int buttonMargin = std::max(1, static_cast<int>(std::lround(4.0f * invGuiScale)));

    // Pocket uses a 16 mm button. Clamp it so the pad still fits beside the touch hotbar on small windows.
    const float ppmm = mc.pixelCalcUi.millimetersToPixels(1.0f);
    padButtonSize = static_cast<int>(std::lround(ppmm * 16.0f * sizeScale));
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
    const int barWidth = 2 + MaxSlots * 20;
    const int barX = width / 2 - barWidth / 2;
    const int barY = height - hotbarShift - 22;
    hotbar = TouchRect{barX, barY, barWidth, 22};
    for (int i = 0; i < MaxSlots; i++)
    {
        slots[i] = TouchRect{barX + 1 + i * 20, barY, 20, 22};
    }

    // The standard handheld layout puts Sneak in the centre of the movement
    // pad and Jump in the separate right-hand cell. Swap Jump and Sneak
    // exchanges those two complete controls, including their hit areas.
    jumpAtCenter = mc.gameSettings != nullptr && mc.gameSettings->swapJumpSneak;
    sneakAtCenter = !jumpAtCenter;
    const bool showSneak = mc.gameSettings == nullptr || mc.gameSettings->showSneak;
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
        flyUpButton = TouchRect{jumpButton.x, jumpButton.y - padButtonSize,
            padButtonSize, padButtonSize};
        flyDownButton = TouchRect{jumpButton.x, jumpButton.y + padButtonSize,
            padButtonSize, padButtonSize};
        flyUpArea = TouchRect{flyUpButton.x - sideBorder, flyUpButton.y - sideBorder,
            flyUpButton.width + sideBorder * 2, flyUpButton.height + sideBorder * 2};
        flyDownArea = TouchRect{flyDownButton.x - sideBorder, flyDownButton.y - sideBorder,
            flyDownButton.width + sideBorder * 2, flyDownButton.height + sideBorder * 2};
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
}

TouchControls::PadButton TouchControls::padAt(int x, int y) const
{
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
    pad = PadButton::None;
    dpadPointer = false;
    analogForward = 0.0f;
    analogStrafe = 0.0f;
    jumpPulse = false;
    jumpHeld = false;
    flightSwipeDirection = 0;
    sideJumpHeld = false;
    sideJumpPointer = false;
    sideJumpMoved = false;
    primaryFlyUp = false;
    primaryFlyDown = false;
    forwardLatch = false;
    northJump = false;
    changingFlightHeight = false;
    jumpSeeded = false;
    jumpTapEligible = false;
    jumpTapStartedFlying = false;
    for (bool& pressed : padPressed)
    {
        pressed = false;
    }
}

void TouchControls::endPrimaryPointer()
{
    pointerDownState = false;
    primaryPointerId = 0;
}

void TouchControls::beginJumpPress(bool flying, bool sideJump)
{
    // A second isolated tap within the window is the only way to leave flight.
    // The tap must have started while flying so the tap that enters
    // flight cannot also count as the first half of an exit double-tap.
    jumpTapStartedFlying = flying;
    const long long now = nowMillis();
    if (flying && lastJumpTapMs != 0 && now - lastJumpTapMs <= JumpDoubleTapMillis)
    {
        flightExitPulse = true;
    }
    lastJumpTapMs = 0;

    if (sideJump)
    {
        sideJumpPointer = true;
        sideJumpMoved = false;
        sideJumpHeld = true;
    }
    jumpHeld = true;
    jumpPulse = true;
    jumpSeeded = true;
    jumpTapEligible = true;
}

void TouchControls::cancelJumpTapEligibility(PadButton button)
{
    if (button == PadButton::Jump || !jumpTapEligible)
    {
        return;
    }
    // The press left the Jump cell, so it was not an isolated tap.
    jumpTapEligible = false;
    lastJumpTapMs = 0;
}

void TouchControls::captureGestureMovement(const client::Minecraft& mc)
{
    const EntityPlayer* gesturePlayer = dynamic_cast<const EntityPlayer*>(mc.thePlayer);
    gestureStartedMoving = gesturePlayer != nullptr && isPlayerMoving(*gesturePlayer);
    gestureStartedForceUse = gestureStartedMoving && gesturePlayer != nullptr && canUseCarriedItemWhileMoving(*gesturePlayer);
    feedbackUnlocked = !gestureStartedMoving || gestureStartedForceUse;
}

void TouchControls::beginWorldGesture(client::Minecraft& mc, int x, int y)
{
    captureGestureMovement(mc);
    // Do not let the previous gesture's alpha flash at the new finger for
    // the frame before the next touch tick applies the movement gate.
    mc.feedbackAlpha = feedbackUnlocked ? 0.0f : -0.05f;
    actionState = ActionState::Deciding;
    beginLook(x, y);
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
    return mc.gameSettings != nullptr && mc.gameSettings->splitControls;
}

bool TouchControls::isPadArea(int x, int y) const
{
    // Pocket grows the movement pad by 5% + 10 px before excluding it from the
    // camera area, so a finger resting on the pad's edge never turns the camera underneath the buttons.
    const int widen = static_cast<int>(std::lround(dpadArea.width * 0.05f)) + 10;
    const TouchRect area{dpadArea.x - widen, dpadArea.y - widen, dpadArea.width + widen * 2, dpadArea.height + widen * 2};
    return area.contains(x, y);
}

bool TouchControls::isControlArea(int x, int y) const
{
    if (isPadArea(x, y) || chatButton.contains(x, y) || pauseButton.contains(x, y) || sneakArea.contains(x, y) || jumpArea.contains(x, y) || flyUpArea.contains(x, y) || flyDownArea.contains(x, y))
    {
        return true;
    }
    // The hotbar is excluded from the camera area with the same 10 px border.
    const TouchRect bar{hotbar.x - 10, hotbar.y - 10, hotbar.width + 20, hotbar.height + 20};
    return bar.contains(x, y);
}

bool TouchControls::pointerDown(client::Minecraft& mc, int x, int y, std::uint64_t pointerId)
{
    if (!enabled(mc) || mc.currentScreen != nullptr || mc.thePlayer == nullptr)
    {
        return false;
    }

    if (secondaryDown && pointerId == secondaryPointerId)
    {
        return true;
    }
    if (pointerDownState)
    {
        if (pointerId == primaryPointerId)
        {
            return true;
        }
        return secondaryPointerDown(mc, x, y, pointerId);
    }

    RevisionEngine::ScaledResolution scaled(*mc.gameSettings, mc.displayWidth, mc.displayHeight);
    layout(mc, scaled.getScaledWidth(), scaled.getScaledHeight());
    pointerDownState = true;
    primaryPointerId = pointerId;
    startX = lastX = x;
    startY = lastY = y;
    pointerPositionValid = true;
    pendingTap = false;
    actionState = ActionState::None;
    actionCanDestroy = false;
    actionMove = 0.0f;
    gestureStartedMoving = false;
    gestureStartedForceUse = false;
    feedbackUnlocked = false;
    hotbarHoldSlot = -1;
    hotbarDropped = false;
    breaking = false;
    pointerStartMs = nowMillis();
    clearPadState();
    lookPointer = false;

    const bool flying = mc.thePlayer->capabilities != nullptr && mc.thePlayer->capabilities->isFlying;

    // The Sneak control consumes its own separate area. Pressing the border
    // around the icon is swallowed too, so it cannot become a world gesture.
    if (sneakArea.contains(x, y))
    {
        lastJumpTapMs = 0;
        if (sneakButton.contains(x, y))
        {
            sneakPointer = true;
            sneakMoved = false;
        }
        else
        {
            lastSneakTapMs = 0;
            pointerDownState = false;
        }
        return true;
    }

    // The whole D-pad square is a dead zone: a press there may never turn into
    // a world click, even when it lands between two arrows.
    if (dpadArea.contains(x, y))
    {
        lastSneakTapMs = 0;
        dpadPointer = true;
        pad = padAt(x, y);
        if (pad == PadButton::Jump)
        {
            beginJumpPress(flying, false);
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
            beginJumpPress(flying, true);
        }
        else
        {
            pointerDownState = false;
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
            primaryFlyUp = true;
        }
        else
        {
            pointerDownState = false;
        }
        return true;
    }
    if (!jumpAtCenter && flying && flyDownArea.contains(x, y))
    {
        lastJumpTapMs = 0;
        lastSneakTapMs = 0;
        if (flyDownButton.contains(x, y))
        {
            primaryFlyDown = true;
        }
        else
        {
            pointerDownState = false;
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
        pointerDownState = slot >= 0 && slot != InventorySlot;
        return true;
    }
    if (chatButton.contains(x, y))
    {
        // Pocket opens the chat on touch-down, not on release.
        playMenuClickSound(&mc);
        mc.displayGuiScreen(new GuiChat());
        pointerDownState = false;
        return true;
    }
    if (pauseButton.contains(x, y))
    {
        // Pocket opens the pause menu on touch-down, not on release.
        playMenuClickSound(&mc);
        mc.displayInGameMenu();
        pointerDownState = false;
        return true;
    }

    // Pocket starts every world touch in the deciding state, including the
    // split-controls scheme. Split controls only change where the world is
    // picked; they do not disable the hold gesture.
    beginWorldGesture(mc, x, y);
    return true;
}

void TouchControls::beginLook(int x, int y)
{
    lookPointer = true;
    lastX = lookX = x;
    lastY = lookY = y;
    lookPositionValid = true;
}

void TouchControls::pointerMove(client::Minecraft& mc, int x, int y, std::uint64_t pointerId)
{
    if (secondaryDown && pointerId == secondaryPointerId)
    {
        secondaryPointerMove(mc, x, y);
        return;
    }
    if (!pointerDownState || !enabled(mc))
    {
        return;
    }
    if (pointerId != primaryPointerId)
    {
        return;
    }

    if (hotbarHoldSlot >= 0)
    {
        lastX = x;
        lastY = y;
        // Drop gesture belongs to the cell where the press began;
        // sliding off it cancels the hold without turning the camera.
        if (getSlotAt(x, y) != hotbarHoldSlot)
        {
            hotbarHoldSlot = -1;
        }
        return;
    }

    if (sideJumpPointer)
    {
        lastX = x;
        lastY = y;
        if (!jumpButton.contains(x, y))
        {
            sideJumpMoved = true;
            sideJumpHeld = false;
            jumpHeld = false;
        }
        return;
    }

    if (primaryFlyUp || primaryFlyDown)
    {
        lastX = x;
        lastY = y;
        if (!flyUpButton.contains(x, y))
        {
            primaryFlyUp = false;
        }
        if (!flyDownButton.contains(x, y))
        {
            primaryFlyDown = false;
        }
        return;
    }

    if (sneakPointer)
    {
        lastX = x;
        lastY = y;
        if (!sneakButton.contains(x, y))
        {
            sneakMoved = true;
        }
        return;
    }

    if (dpadPointer)
    {
        lastX = x;
        lastY = y;
        const bool inside = dpadArea.contains(x, y);
        const bool inPadZone = inside || isPadArea(x, y);

        if (jumpAtCenter && jumpSeeded)
        {
            const int jumpTop = jumpButton.y;
            const int jumpBottom = jumpButton.y + jumpButton.height;
            flightSwipeDirection = y < jumpTop ? 1 : (y >= jumpBottom ? -1 : 0);
        }
        if (!inside && !inPadZone)
        {
            // Keep an active vertical flight gesture even if the finger leaves
            // the pad's small border. A non-seeded swipe that exits still becomes the ordinary camera gesture.
            if (jumpAtCenter && jumpSeeded && flightSwipeDirection != 0)
            {
                return;
            }
            // Pocket's move area ends at the pad's small border. Once the
            // finger leaves it the pointer becomes an ordinary camera finger:
            // release the pad and continue turning from here without a jump.
            clearPadState();
            dpadPointer = false;
            actionState = ActionState::Deciding;
            actionCanDestroy = false;
            actionForceUse = false;
            // The camera gesture begins here, so capture the movement state
            // for the feedback ring at this point rather than at the pad press.
            captureGestureMovement(mc);
            pointerStartMs = nowMillis();
            startX = x;
            startY = y;
            actionMove = 0.0f;
            mc.feedbackAlpha = 0.0f;
            beginLook(x, y);
            return;
        }
        const PadButton newPad = inside ? padAt(x, y) : PadButton::None;

        cancelJumpTapEligibility(newPad);
        pad = newPad;
        jumpHeld = newPad == PadButton::Jump;
        return;
    }

    if (!lookPointer)
    {
        // A gesture that entered a control area has stopped looking for the
        // rest of the touch. Track the raw position for the UI and nothing else.
        lastX = x;
        lastY = y;
        return;
    }

    if (isControlArea(x, y))
    {
        lastX = x;
        lastY = y;
        cancelWorldGesture(mc);
        if (isPadArea(x, y))
        {
            dpadPointer = true;
            pad = dpadArea.contains(x, y) ? padAt(x, y) : PadButton::None;
            jumpHeld = pad == PadButton::Jump;
            if (pad == PadButton::Jump)
            {
                jumpPulse = true;
            }
            applyMovement(mc);
            return;
        }
        if (hotbar.contains(x, y))
        {
            pressHotbarSlot(mc, x, y);
            return;
        }
        if (sneakArea.contains(x, y))
        {
            // The camera gesture ends at the control border. A finger that
            // arrived from the world does not count as a Sneak tap.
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

    const int dx = x - lastX;
    const int dy = y - lastY;
    lastX = lookX = x;
    lastY = lookY = y;
    // Use net displacement from the press, not the sum of per-frame steps.
    const float fromStartX = static_cast<float>(x - startX);
    const float fromStartY = static_cast<float>(y - startY);
    actionMove = std::max(actionMove, std::sqrt(fromStartX * fromStartX + fromStartY * fromStartY));
    if (actionState == ActionState::Deciding && actionMove > 20.0f)
    {
        actionState = ActionState::Turning;
    }
    applyLook(mc, dx, dy);
}

void TouchControls::applyLook(client::Minecraft& mc, int dx, int dy)
{
    if (mc.thePlayer == nullptr || (dx == 0 && dy == 0))
    {
        return;
    }

    const float sensitivity = mc.gameSettings->mouseSensitivity;
    const float scale = 0.18f + sensitivity * 0.42f;
    // Convert screen-space pointer motion into head rotation here.
    const float yawDelta = static_cast<float>(dx) * scale;
    const float pitchDelta = static_cast<float>(dy) * scale;
    if (mc.gameSettings != nullptr && mc.gameSettings->smoothCamera &&
        mc.entityRenderer != nullptr)
    {
        // The desktop Smooth Camera path only receives mouse deltas. Queue the
        // touch delta for the renderer's existing MouseFilter instead of
        // rotating directly, otherwise the option has no effect on touch.
        mc.entityRenderer->queueTouchLook(yawDelta, pitchDelta);
        return;
    }
    mc.thePlayer->rotationYaw += yawDelta;
    mc.thePlayer->rotationPitch += pitchDelta;
    mc.thePlayer->rotationPitch = std::max(-90.0f, std::min(90.0f, mc.thePlayer->rotationPitch));
}

void TouchControls::tick(client::Minecraft& mc)
{
    if (!enabled(mc))
    {
        if (pointerDownState || secondaryDown || breaking || pad != PadButton::None)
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

    if (mc.thePlayer != nullptr && mc.thePlayer->inventory != nullptr &&
        mc.thePlayer->inventory->currentItem >= ItemSlotCount)
    {
        mc.thePlayer->inventory->currentItem = ItemSlotCount - 1;
    }

    EntityPlayer* player = dynamic_cast<EntityPlayer*>(mc.thePlayer);
    if (pointerDownState && hotbarHoldSlot >= 0 && player != nullptr &&
        mc.thePlayer->inventory != nullptr)
    {
        if (getSlotAt(lastX, lastY) != hotbarHoldSlot)
        {
            hotbarHoldSlot = -1;
        }
        else if (!hotbarDropped && now - hotbarHoldStartMs >= HotbarDropMillis)
        {
            // Pocket drops the whole slot after 40 ticks (2 s).
            // Creative mode drops too; EntityPlayer gives those items the creative despawn time.
            ItemStack* stack = mc.thePlayer->inventory->mainInventory[hotbarHoldSlot];
            if (stack != nullptr)
            {
                mc.thePlayer->inventory->mainInventory[hotbarHoldSlot] = nullptr;
                mc.thePlayer->inventory->onInventoryChanged();
                player->dropPlayerItem(stack);
            }
            hotbarDropped = true;
        }
    }
    // Destruction permission is live, not a value captured at touch-down.
    // The player may still be sliding to a stop when the gesture begins.
    actionCanDestroy = player != nullptr && !isPlayerMoving(*player);
    actionForceUse = player != nullptr && !actionCanDestroy && canUseCarriedItemWhileMoving(*player);

    // A gesture that began while walking is deferred until the live speed is back within range.
    const bool ringAllowed = feedbackAllowed(mc);
    if (actionState == ActionState::Deciding && pointerDownState && lookPointer)
    {
        const long long held = nowMillis() - pointerStartMs;
        if (held >= 400)
        {
            // Pocket only turns the gesture into a destroy when the player is
            // stationary and the finger has not travelled more than 20 px.
            // Bows and food carry an explicit use-while-moving exception.
            if ((!actionCanDestroy && !actionForceUse) || actionMove > 20.0f)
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
    else if (pointerDownState && lookPointer)
    {
        if (actionState == ActionState::Deciding)
        {
            const float t = std::min(1.0f, static_cast<float>(now - pointerStartMs) / 400.0f);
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

    if (!pointerDownState)
    {
        breaking = false;
    }
}

void TouchControls::pointerUp(client::Minecraft& mc, int x, int y, std::uint64_t pointerId)
{
    if (secondaryDown && pointerId == secondaryPointerId)
    {
        secondaryPointerUp(x, y);
        return;
    }
    if (!pointerDownState)
    {
        return;
    }
    if (pointerId != primaryPointerId)
    {
        return;
    }

    if (hotbarHoldSlot >= 0)
    {
        // Releasing the finger ends the hold; the slot was already selected
        // on press and any completed hold already dropped its stack.
        hotbarHoldSlot = -1;
        pointerDownState = false;
        return;
    }

    if (sneakPointer)
    {
        if (!sneakMoved && sneakButton.contains(x, y))
        {
            toggleSneak();
        }
        else
        {
            lastSneakTapMs = 0;
        }
        sneakPointer = false;
        lastJumpTapMs = 0;
        endPrimaryPointer();
        return;
    }

    if (sideJumpPointer)
    {
        const bool tapped = !sideJumpMoved && jumpButton.contains(x, y);
        lastJumpTapMs = tapped && jumpTapStartedFlying ? pointerStartMs : 0;
        const bool pendingJump = jumpPulse;
        sideJumpPointer = false;
        sideJumpHeld = false;
        jumpHeld = false;
        jumpPulse = pendingJump;
        endPrimaryPointer();
        return;
    }

    if (primaryFlyUp || primaryFlyDown)
    {
        primaryFlyUp = false;
        primaryFlyDown = false;
        endPrimaryPointer();
        return;
    }

    if (dpadPointer || pad != PadButton::None)
    {
        // Only a press that began and ended on Jump counts towards the
        // isolated double-tap used to leave flight.
        if (jumpTapEligible && pad == PadButton::Jump)
        {
            // Only a tap that began in flight can seed an exit double-tap.
            lastJumpTapMs = jumpTapStartedFlying ? pointerStartMs : 0;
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
        endPrimaryPointer();
        return;
    }

    lastJumpTapMs = 0;
    if (lookPointer)
    {
        const long long held = nowMillis() - pointerStartMs;
        // Released quickly and essentially in place.
        const bool tap = actionState == ActionState::Deciding && actionMove <= 20.0f && held < 250 && !isControlArea(x, y);
        stopLook(mc);
        if (tap)
        {
            pendingTap = true;
        }
        actionState = ActionState::None;
    }
    endPrimaryPointer();
}

void TouchControls::stopLook(client::Minecraft& mc)
{
    if (breaking)
    {
        mc.touchStopBreaking();
    }
    breaking = false;
    lookPointer = false;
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

bool TouchControls::secondaryPointerDown(client::Minecraft& mc, int x, int y,
    std::uint64_t pointerId)
{
    if (!enabled(mc) || mc.currentScreen != nullptr || mc.thePlayer == nullptr)
    {
        return false;
    }
    secondaryPointerId = pointerId;
    secondaryDown = true;
    secondaryPad = false;
    secondaryPadButton = PadButton::None;
    secondarySneakPointer = false;
    secondarySneakMoved = false;
    secondaryJumpHeld = false;
    secondaryFlyUp = false;
    secondaryFlyDown = false;
    secondaryX = x;
    secondaryY = y;

    const bool flying = mc.thePlayer->capabilities != nullptr && mc.thePlayer->capabilities->isFlying;

    if (sneakArea.contains(x, y))
    {
        if (sneakButton.contains(x, y))
        {
            secondarySneakPointer = true;
        }
        return true;
    }
    if (dpadArea.contains(x, y))
    {
        secondaryPad = true;
        secondaryPadButton = padAt(x, y);
        const bool centerSneak = sneakAtCenter && sneakButton.contains(x, y);
        if (centerSneak)
        {
            secondarySneakPointer = true;
        }
        else if (secondaryPadButton == PadButton::Jump)
        {
            secondaryJumpHeld = true;
            jumpPulse = true;
        }
        return true;
    }
    if (jumpArea.contains(x, y))
    {
        if (jumpButton.contains(x, y))
        {
            secondaryJumpHeld = true;
            jumpPulse = true;
        }
        return true;
    }
    if (!jumpAtCenter && flying && flyUpArea.contains(x, y))
    {
        secondaryFlyUp = flyUpButton.contains(x, y);
        return true;
    }
    if (!jumpAtCenter && flying && flyDownArea.contains(x, y))
    {
        secondaryFlyDown = flyDownButton.contains(x, y);
        return true;
    }
    // A second world finger has no look gesture of its own; consume it so the
    // primary gesture is not stolen by a stray touch.
    return true;
}

void TouchControls::secondaryPointerMove(client::Minecraft& mc, int x, int y)
{
    if (!secondaryDown || !enabled(mc))
    {
        return;
    }
    secondaryX = x;
    secondaryY = y;
    if (secondarySneakPointer)
    {
        if (!sneakButton.contains(x, y))
        {
            secondarySneakMoved = true;
        }
        return;
    }
    if (secondaryPad)
    {
        if (!dpadArea.contains(x, y))
        {
            secondaryPadButton = PadButton::None;
        }
        else
        {
            const PadButton next = padAt(x, y);
            if (next == PadButton::Jump)
            {
                secondaryJumpHeld = true;
            }
            else if (next != PadButton::None)
            {
                secondaryJumpHeld = false;
            }
            secondaryPadButton = next;
        }
        return;
    }
    if (secondaryJumpHeld && !jumpButton.contains(x, y))
    {
        secondaryJumpHeld = false;
    }
    if (secondaryFlyUp && !flyUpButton.contains(x, y))
    {
        secondaryFlyUp = false;
    }
    if (secondaryFlyDown && !flyDownButton.contains(x, y))
    {
        secondaryFlyDown = false;
    }
}

void TouchControls::secondaryPointerUp(int x, int y)
{
    if (!secondaryDown)
    {
        return;
    }
    if (secondarySneakPointer && !secondarySneakMoved && sneakButton.contains(x, y))
    {
        toggleSneak();
    }
    const bool pendingJump = jumpPulse;
    secondaryDown = false;
    secondaryPointerId = 0;
    secondaryPad = false;
    secondaryPadButton = PadButton::None;
    secondarySneakPointer = false;
    secondarySneakMoved = false;
    secondaryJumpHeld = false;
    secondaryFlyUp = false;
    secondaryFlyDown = false;
    jumpPulse = pendingJump;
    if (!pointerDownState)
    {
        jumpHeld = false;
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

    // A second finger may own the movement pad while the first is holding a
    // side Jump button. Prefer the primary pointer when both are on the pad;
    // otherwise the second pointer drives movement, so the
    // left-hand controls stay responsive during vertical flight.
    const bool primaryPad = pointerDownState && dpadPointer;
    const bool secondaryPadActive = secondaryDown && secondaryPad;
    const bool active = primaryPad || secondaryPadActive;
    bool usePrimaryPad = primaryPad;
    // When Jump occupies the center, a second finger on a direction must
    // still drive the pad. The primary Jump press stays held so it can seed flight,
    // but it no longer masks the left-hand forward/back input.
    const bool secondaryDirectionOverridesJump = primaryPad && secondaryPadActive && pad == PadButton::Jump && secondaryPadButton != PadButton::None && secondaryPadButton != PadButton::Jump;
    if (secondaryDirectionOverridesJump)
    {
        usePrimaryPad = false;
    }
    const int activeX = usePrimaryPad ? lastX : secondaryX;
    const int activeY = usePrimaryPad ? lastY : secondaryY;
    const bool inside = active && dpadArea.contains(activeX, activeY);
    PadButton cell = PadButton::None;
    if (inside)
    {
        cell = usePrimaryPad ? pad : secondaryPadButton;
    }
    const bool wasForwardLatched = forwardLatch;
    const bool jumpControl = cell == PadButton::Jump || (primaryPad && pad == PadButton::Jump) || sideJumpHeld || secondaryJumpHeld;
    jumpHeld = jumpControl;

    float forward = 0.0f;
    float strafe = 0.0f;
    bool nextForwardLatch = false;
    bool northJumpNow = false;
    // With the forward latch set, any finger inside the pad
    // feeds the analog stick. This is dynamic strafing.
    if (inside && wasForwardLatched && !wasChangingFlightHeight)
    {
        updateAnalog(activeX, activeY);
        forward = analogForward;
        strafe = analogStrafe;
        nextForwardLatch = true;
    }

    const bool inWater = player->isInWater() || player->handleLavaMovement();
    switch (cell)
    {
        case PadButton::Forward:
            if (inWater)
            {
                jumpPulse = true;
            }
            else if (!wasChangingFlightHeight)
            {
                // Only the forward cell arms the analog latch.
                nextForwardLatch = true;
            }
            forward += 1.0f;
            padPressed[static_cast<int>(PadButton::Forward)] = true;
            break;

        case PadButton::Jump:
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
            break;

        case PadButton::Back:
            if (!wasForwardLatched)
            {
                forward -= 1.0f;
                padPressed[static_cast<int>(PadButton::Back)] = true;
            }
            break;

        case PadButton::Left:
            if (!wasForwardLatched)
            {
                strafe += 1.0f;
                padPressed[static_cast<int>(PadButton::Left)] = true;
            }
            break;

        case PadButton::Right:
            if (!wasForwardLatched)
            {
                strafe -= 1.0f;
                padPressed[static_cast<int>(PadButton::Right)] = true;
            }
            break;

        default:
            break;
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

    // Flight height only works for a press that started on Jump and moved above or below it without lifting.
    const bool swipeFlyUp = jumpAtCenter && jumpSeeded && flightSwipeDirection > 0;
    const bool swipeFlyDown = jumpAtCenter && jumpSeeded && flightSwipeDirection < 0;
    if (flying && jumpAtCenter && jumpSeeded)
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
    const bool flyUp = flying && (jumpAtCenter ? swipeFlyUp : primaryFlyUp || secondaryFlyUp);
    const bool flyDown = flying && (jumpAtCenter ? swipeFlyDown : primaryFlyDown || secondaryFlyDown);
    if (flying && (flyUp || flyDown || (jumpAtCenter && jumpControl && !forwardLatch && !secondaryDirectionOverridesJump)))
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

    // The touch Jump button never feeds the shared jump action while flying.
    input->touchJump = !flying && (jumpPulse || (jumpControl && inWater));
    jumpPulse = false;
}

} // namespace RevisionEngine

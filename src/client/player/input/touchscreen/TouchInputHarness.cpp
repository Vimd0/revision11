#include "client/player/input/touchscreen/TouchInputHarness.h"

#include "client/Minecraft.h"
#include "client/player/input/touchscreen/TouchControls.h"
#include "world/level/block/Block.h"
#include "client/Session.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "world/entity/EnumCreatureType.h"
#include "world/entity/player/FoodStats.h"
#include "world/entity/player/MovementInputFromOptions.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/gamemode/PlayerControllerSP.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "world/inventory/InventoryBasic.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/inventory/Container.h"
#include "world/inventory/ContainerPlayer.h"
#include "world/inventory/Slot.h"
#include "world/item/ItemStack.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiChest.h"
#include "client/gui/screens/GuiContainerCreative.h"
#include "client/gui/screens/GuiInventory.h"
#include "client/gui/GuiScreen.h"
#include "world/item/Item.h"
#include "world/item/ItemPotion.h"
#include "network/DataStream.h"
#include "network/packet/Packet102WindowClick.h"
#include "platform/AppPlatform.h"
#include "platform/Window.h"
#include "client/gui/ScaledResolution.h"
#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "stats/StatBase.h"
#include "stats/StatFileWriter.h"
#include "client/GameSettings.h"
#include "util/MovingObjectPosition.h"
#include "world/phys/Vec3D.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/EnumWorldType.h"
#include "world/level/storage/NoSaveHandler.h"
#include "world/level/World.h"
#include "world/level/WorldSettings.h"

#include <SDL2/SDL.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>
#include <thread>

namespace RevisionEngine::client
{

namespace
{

class RecordingScreen : public RevisionEngine::GuiScreen
{
public:
    int actions = 0;

    void actionPerformed(RevisionEngine::GuiButton* button) override
    {
        if (button != nullptr && button->id == 42)
        {
            ++actions;
        }
    }
};

class CountingInventory : public RevisionEngine::InventoryBasic
{
public:
    CountingInventory() : InventoryBasic("Counting Chest", 9)
    {
    }

    void openChest() override
    {
        ++opens;
    }

    void closeChest() override
    {
        ++closes;
    }

    int opens = 0;
    int closes = 0;
};

} // namespace

class Harness
{
public:
    Harness(Minecraft& minecraft, RevisionEngine::platform::Window& gameWindow, RevisionEngine::util::GameSettings& settings) : mc(minecraft), window(gameWindow), gameSettings(settings)
    {
    }

    // Only failures are reported: the passing checks are counted silently so a
    // run does not print several hundred lines.
    void check(bool condition, const char* description)
    {
        if (condition)
        {
            ++passed;
            return;
        }
        std::fprintf(stderr, "FAIL  %s\n", description);
        ++failed;
    }

    void checkNear(int actual, int expected, const char* description)
    {
        char buffer[256];
        std::snprintf(buffer, sizeof(buffer), "%s (expected %d, got %d)", description, expected, actual);
        check(actual == expected, buffer);
    }

    void pump()
    {
        window.pollEvents();
        mc.pollMouseAndKeyboard();
    }

    void tickTouch()
    {
        mc.tickTouchControls();
        mc.touchControls.applyTurnRate(mc);
    }

    void resetTouch()
    {
        mc.touchControls.reset();
        mc.feedbackAlpha = -0.05f;
    }

    void layoutTouch()
    {
        mc.touchControls.layout(mc, guiWidth(), guiHeight());
    }

    void pushFinger(Uint32 type, SDL_FingerID fingerId, int rawX, int rawY)
    {
        SDL_Event event{};
        event.type = type;
        event.tfinger.touchId = 1;
        event.tfinger.fingerId = fingerId;
        event.tfinger.x = static_cast<float>(rawX) / static_cast<float>(window.getWidth());
        event.tfinger.y = static_cast<float>(rawY) / static_cast<float>(window.getHeight());
        event.tfinger.dx = 0.0f;
        event.tfinger.dy = 0.0f;
        event.tfinger.pressure = 1.0f;
        SDL_PushEvent(&event);
    }

    void pushMouse(Uint32 type, int rawX, int rawY)
    {
        SDL_Event event{};
        event.type = type;
        event.button.button = SDL_BUTTON_LEFT;
        event.button.state = type == SDL_MOUSEBUTTONDOWN ? SDL_PRESSED : SDL_RELEASED;
        event.button.clicks = 1;
        event.button.x = rawX;
        event.button.y = rawY;
        event.button.which = 0;
        SDL_PushEvent(&event);
    }

    void pushMouseMotion(int rawX, int rawY, int relativeX, int relativeY)
    {
        SDL_Event event{};
        event.type = SDL_MOUSEMOTION;
        event.motion.x = rawX;
        event.motion.y = rawY;
        event.motion.xrel = relativeX;
        event.motion.yrel = relativeY;
        event.motion.which = 0;
        event.motion.state = SDL_BUTTON_LMASK;
        SDL_PushEvent(&event);
    }

    void pushTap(int rawX, int rawY)
    {
        const SDL_FingerID id = nextFinger++;
        pushFinger(SDL_FINGERDOWN, id, rawX, rawY);
        pushFinger(SDL_FINGERUP, id, rawX, rawY);
        pump();
    }

    int toGuiX(int rawX) const
    {
        RevisionEngine::ScaledResolution scaled(gameSettings, mc.displayWidth, mc.displayHeight);
        return rawX * scaled.getScaledWidth() / std::max(1, mc.displayWidth);
    }

    int toGuiY(int rawY) const
    {
        RevisionEngine::ScaledResolution scaled(gameSettings, mc.displayWidth, mc.displayHeight);
        return rawY * scaled.getScaledHeight() / std::max(1, mc.displayHeight);
    }

    int guiWidth() const
    {
        return toGuiX(mc.displayWidth);
    }
    int guiHeight() const
    {
        return toGuiY(mc.displayHeight);
    }
    int rawX(int guiX) const
    {
        return guiX * mc.displayWidth / std::max(1, guiWidth());
    }
    int rawY(int guiY) const
    {
        return guiY * mc.displayHeight / std::max(1, guiHeight());
    }

    int passed = 0;
    int failed = 0;
    SDL_FingerID nextFinger = 100;

private:
    Minecraft& mc;
    RevisionEngine::platform::Window& window;
    RevisionEngine::util::GameSettings& gameSettings;
};

int TouchInputHarness::run()
{
    RevisionEngine::Block::initializeBlocks();
    RevisionEngine::Item::initializeItems();
    RevisionEngine::BiomeGenBase::initializeBiomes();
    RevisionEngine::EnumCreatureType::initializeTypes();

    Minecraft* mc = new Minecraft();
    mc->window->initHeadless(854, 480, "Revision11 Touch Harness");
    mc->width = 854;
    mc->height = 480;
    mc->displayWidth = 854;
    mc->displayHeight = 480;

    RevisionEngine::util::GameSettings* settings = new RevisionEngine::util::GameSettings();
    settings->mc = mc;
    settings->touchscreen = true;
    settings->splitControls = false;
    settings->autoJump = false;
    settings->guiScale = 0;
    settings->dPadSize = 0.5f;
    settings->pixelDensity = 1.0f;
    settings->flightStyle = 0;
    mc->gameSettings = settings;
    mc->updatePixelCalc();

    RevisionEngine::WorldSettings* worldSettings = new RevisionEngine::WorldSettings(0LL, 0, false, false, RevisionEngine::EnumWorldType::FLAT);
    RevisionEngine::World* world = new RevisionEngine::World(new RevisionEngine::NoSaveHandler(), "TouchHarness", worldSettings);
    RevisionEngine::Session* session = new RevisionEngine::Session("TouchHarness", "");
    RevisionEngine::EntityPlayerSP* player = new RevisionEngine::EntityPlayerSP(mc, world, session, 0);
    player->movementInput = new RevisionEngine::MovementInputFromOptions(settings);
    player->capabilities->allowFlying = true;
    player->capabilities->isFlying = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
    player->onGround = false;
    player->motionY = 0.0f;

    mc->theWorld = world;
    mc->thePlayer = player;
    mc->renderViewEntity = player;
    mc->playerController = new RevisionEngine::PlayerControllerSP(mc);

    const std::filesystem::path statsRoot = std::filesystem::temp_directory_path() / "revision11-touch-harness-stats";
    std::error_code directoryError;
    std::filesystem::create_directories(statsRoot, directoryError);
    RevisionEngine::StatFileWriter* stats = new RevisionEngine::StatFileWriter(session, statsRoot.string());
    if (RevisionEngine::AchievementList::openInventory != nullptr)
    {
        stats->readStat(RevisionEngine::AchievementList::openInventory, 1);
    }
    mc->statFileWriter = stats;

    Harness harness(*mc, *mc->window, *settings);

    // AppPlatform selects the input profile, and Touchscreen Mode on a
    // desktop build remains a supported override rather than a separate ad-hoc path.
    harness.check(mc->turnBuild.usesTouchscreen(*mc), "platform selects touch input for Touchscreen Mode");
    settings->touchscreen = false;
    harness.check(mc->turnBuild.usesDesktopInput(*mc), "platform selects desktop input when Touchscreen Mode is off");
    settings->touchscreen = true;
    harness.check(mc->turnBuild.usesTouchscreen(*mc), "platform can return to touch input without recreating the world");

    // Finger press at a non-origin coordinate reaches TouchControls intact.
    mc->currentScreen = nullptr;
    harness.resetTouch();
    harness.pushFinger(SDL_FINGERDOWN, 7, 300, 260);
    harness.pump();
    const int expectedX = harness.toGuiX(300);
    const int expectedY = harness.toGuiY(260);
    harness.check(mc->touchControls.hasPointer(), "finger down reaches TouchControls");
    harness.check(mc->touchControls.isLookPointer(), "world finger press starts look tracking");
    harness.checkNear(mc->touchControls.lookPointerX(), expectedX, "finger X is not stale/origin");
    harness.checkNear(mc->touchControls.lookPointerY(), expectedY, "finger Y is not stale/origin");
    harness.check(expectedX > 0 && expectedY > 0, "harness uses a non-origin coordinate");

    // Motion tracks the finger and drives both look axes with the corrected
    // screen-space signs. Test the axes independently so a swapped or
    // half-inverted mapping cannot pass on drag magnitude alone.
    const float yawBefore = player->rotationYaw;
    harness.pushFinger(SDL_FINGERMOTION, 7, 340, 260);
    harness.pump();
    harness.tickTouch();
    harness.checkNear(mc->touchControls.pointerX(), harness.toGuiX(340), "drag X follows finger");
    harness.checkNear(mc->touchControls.pointerY(), harness.toGuiY(260), "horizontal drag keeps Y");
    harness.check(player->rotationYaw > yawBefore + 0.5f, "horizontal drag applies the corrected yaw sign");

    const float pitchBefore = player->rotationPitch;
    harness.pushFinger(SDL_FINGERMOTION, 7, 340, 300);
    harness.pump();
    harness.tickTouch();
    harness.checkNear(mc->touchControls.pointerY(), harness.toGuiY(300), "vertical drag keeps X");
    harness.check(player->rotationPitch > pitchBefore + 0.5f, "vertical drag applies the corrected pitch sign");

    // Other pointer IDs must not steal the active gesture.
    harness.pushFinger(SDL_FINGERMOTION, 8, 500, 400);
    harness.pump();
    harness.checkNear(mc->touchControls.pointerX(), harness.toGuiX(340), "foreign pointer ID ignored");
    harness.pushFinger(SDL_FINGERUP, 8, 500, 400);
    harness.pump();
    harness.check(mc->touchControls.hasPointer(), "foreign pointer up ignored");
    harness.pushFinger(SDL_FINGERUP, 7, 340, 300);
    harness.pump();
    harness.check(!mc->touchControls.hasPointer(), "active pointer release ends gesture");

    {
        const auto measureDrag = [&](float sensitivity)
        {
            settings->mouseSensitivity = sensitivity;
            harness.resetTouch();
            player->rotationPitch = 0.0f;
            const float yaw = player->rotationYaw;
            const SDL_FingerID id = harness.nextFinger++;
            harness.pushFinger(SDL_FINGERDOWN, id, harness.rawX(240), harness.rawY(60));
            harness.pump();
            // 20 GUI px is the minimum travel that classifies a drag as a turn.
            harness.pushFinger(SDL_FINGERMOTION, id, harness.rawX(260), harness.rawY(60));
            harness.pump();
            harness.tickTouch();
            const float delta = player->rotationYaw - yaw;
            harness.pushFinger(SDL_FINGERUP, id, harness.rawX(260), harness.rawY(60));
            harness.pump();
            return delta;
        };
        const float savedSensitivity = settings->mouseSensitivity;
        const float low = measureDrag(0.5f);
        const float high = measureDrag(1.0f);
        settings->mouseSensitivity = savedSensitivity;
        harness.resetTouch();
        harness.check(low > 5.0f && low < 20.0f, "a 20 px drag is a modest correction, not an accelerated snap");
        // (2 * (0.2 + 1.0 * 0.6))^3 / (2 * (0.2 + 0.5 * 0.6))^3 = 4.096
        harness.check(low > 0.0f && std::fabs(high / low - 4.096f) < 0.05f, "Sensitivity scales the turn linearly through the reference curve");
    }

    // The gesture no longer holds the camera still until the 20 px destroy
    // threshold: a drag under that threshold still turns, and one that crosses
    // it does not jump the accumulated travel in a single frame.
    {
        const auto measureSteppedDrag = [&](int steps, int stepPixels)
        {
            harness.resetTouch();
            player->rotationPitch = 0.0f;
            const float yaw = player->rotationYaw;
            const SDL_FingerID id = harness.nextFinger++;
            const int dragStartX = harness.rawX(240);
            const int dragStartY = harness.rawY(60);
            harness.pushFinger(SDL_FINGERDOWN, id, dragStartX, dragStartY);
            harness.pump();
            for (int i = 1; i <= steps; ++i)
            {
                harness.pushFinger(SDL_FINGERMOTION, id, dragStartX + i * stepPixels, dragStartY);
                harness.pump();
            }
            harness.tickTouch();
            const float delta = player->rotationYaw - yaw;
            harness.pushFinger(SDL_FINGERUP, id, dragStartX + steps * stepPixels, dragStartY);
            harness.pump();
            return delta;
        };
        const float stepped = measureSteppedDrag(20, 1);
        const float single = measureSteppedDrag(1, 20);
        harness.check(stepped > 0.0f && std::fabs(stepped - single) < 0.05f, "sub-pixel finger steps accumulate without losing turn precision");
    }

    // Held-left mouse motion also travels through the queued pointer path.
    harness.resetTouch();
    harness.pushMouse(SDL_MOUSEBUTTONDOWN, 300, 260);
    harness.pushMouseMotion(340, 280, 40, 20);
    harness.pump();
    harness.checkNear(mc->touchControls.pointerX(), harness.toGuiX(340), "mouse motion follows into TouchControls");
    harness.checkNear(mc->touchControls.pointerY(), harness.toGuiY(280), "mouse motion Y follows into TouchControls");
    harness.pushMouse(SDL_MOUSEBUTTONUP, 340, 280);
    harness.pump();

    // A complete press/release between ticks is retained as a tap.
    harness.resetTouch();
    const SDL_FingerID quickId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, quickId, 420, 300);
    harness.pushFinger(SDL_FINGERUP, quickId, 420, 300);
    harness.pump();
    harness.check(!mc->touchControls.hasPointer(), "single-tick tap released synchronously");
    harness.check(mc->touchControls.pendingTap, "single-tick tap is retained for the tick");
    harness.tickTouch();
    harness.check(!mc->touchControls.pendingTap, "single-tick tap is consumed by the touch tick");

    // Hold gesture: feedback alpha, break state and held item use follow the pointer.
    harness.resetTouch();
    RevisionEngine::ItemStack* heldItem = player->inventory->getCurrentItem();
    player->inventory->mainInventory[player->inventory->currentItem] = new RevisionEngine::ItemStack(RevisionEngine::Item::appleRed, 2);
    player->getFoodStats()->setFoodLevel(10);
    harness.pushFinger(SDL_FINGERDOWN, 21, 300, 260);
    harness.pump();
    const int ringX = harness.toGuiX(300);
    const int ringY = harness.toGuiY(260);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    harness.tickTouch();
    harness.check(mc->feedbackAlpha > 0.0f, "feedback alpha becomes active during hold");
    harness.checkNear(mc->touchControls.lookPointerX(), ringX, "feedback ring X follows pointer");
    harness.checkNear(mc->touchControls.lookPointerY(), ringY, "feedback ring Y follows pointer");
    std::this_thread::sleep_for(std::chrono::milliseconds(350));
    harness.tickTouch();
    harness.check(mc->touchControls.hasPointer(), "hold keeps pointer active");
    harness.check(mc->touchControls.isBreaking(), "stationary hold becomes a break gesture");
    harness.check(player->isUsingItem(), "stationary hold starts the held item use action");
    harness.pushFinger(SDL_FINGERUP, 21, 300, 260);
    harness.pump();
    harness.check(!mc->touchControls.hasPointer(), "release ends pointer state");
    harness.check(!player->isUsingItem(), "release stops the held item use action");
    player->inventory->mainInventory[player->inventory->currentItem] = heldItem;

    // Pocket steps the alpha by 0.04 per rendered frame, so a full ring clears
    // in about 0.42 s at 60 fps; advance real time between ticks.
    for (int i = 0; i < 30; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        harness.tickTouch();
        if (i == 1)
        {
            harness.check(mc->feedbackAlpha > 0.3f && mc->feedbackAlpha < 1.0f, "feedback alpha fades progressively instead of snapping");
        }
    }
    harness.check(mc->feedbackAlpha <= 0.001f, "feedback alpha clears within the reference fade window");

    // Split controls keep the same hold-to-use/break gesture, but the
    // feedback ring itself is render-gated to the unified (non-split)
    // scheme; only the gesture state is exercised headlessly here.
    settings->splitControls = true;
    harness.resetTouch();
    player->inventory->mainInventory[player->inventory->currentItem] = new RevisionEngine::ItemStack(RevisionEngine::Item::appleRed, 2);
    player->getFoodStats()->setFoodLevel(10);
    player->motionX = 0.0;
    player->motionY = 0.0;
    player->motionZ = 0.0;
    const SDL_FingerID splitId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, splitId, 300, 260);
    harness.pump();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    harness.tickTouch();
    harness.check(mc->feedbackAlpha > 0.0f, "split controls still raise the gesture alpha (ring is render-gated)");
    std::this_thread::sleep_for(std::chrono::milliseconds(350));
    harness.tickTouch();
    harness.check(mc->touchControls.isBreaking(), "split controls enter the hold-to-break gesture");
    harness.check(player->isUsingItem(), "split controls hold uses the held item globally");
    harness.pushFinger(SDL_FINGERUP, splitId, 300, 260);
    harness.pump();
    harness.check(!player->isUsingItem(), "split controls release stops the held item action");
    player->inventory->mainInventory[player->inventory->currentItem] = heldItem;
    settings->splitControls = false;

    // Bow hold-to-use: the draw must begin after the hold delay and stay
    // active across ticks. The render-side crosshair shares this same
    // isUsingItem state; clear the arrow before release so the harness does
    // not spawn a projectile into the headless world.
    harness.resetTouch();
    const int bowSlot = player->inventory->currentItem;
    RevisionEngine::ItemStack* savedBowSlot = player->inventory->mainInventory[bowSlot];
    RevisionEngine::ItemStack* savedArrowSlot = player->inventory->mainInventory[1];
    player->inventory->mainInventory[1] = new RevisionEngine::ItemStack(RevisionEngine::Item::arrow, 1);
    player->inventory->mainInventory[bowSlot] = new RevisionEngine::ItemStack(RevisionEngine::Item::bow, 1);
    player->motionX = 0.0;
    player->motionY = 0.0;
    player->motionZ = 0.0;
    // Pocket allows a bow draw to begin while the player is moving.
    player->prevPosX = player->posX - 0.2;
    const SDL_FingerID bowId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, bowId, 300, 260);
    harness.pump();
    std::this_thread::sleep_for(std::chrono::milliseconds(450));
    harness.tickTouch();
    harness.check(mc->touchControls.isForceUse(), "bow hold uses the use-while-moving exception");
    harness.check(player->isUsingItem() && player->getItemInUse() == player->inventory->getCurrentItem(), "bow hold starts the bow item-use action");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    harness.tickTouch();
    harness.check(player->isUsingItem(), "bow hold keeps the item-use action active");
    player->inventory->mainInventory[1] = nullptr;
    harness.pushFinger(SDL_FINGERUP, bowId, 300, 260);
    harness.pump();
    harness.check(!player->isUsingItem(), "bow release stops the item-use action");
    player->inventory->mainInventory[bowSlot] = savedBowSlot;
    player->inventory->mainInventory[1] = savedArrowSlot;
    player->prevPosX = player->posX;

    // Sword hold-to-use follows the same hold path.
    harness.resetTouch();
    const int swordSlot = player->inventory->currentItem;
    RevisionEngine::ItemStack* savedSwordSlot = player->inventory->mainInventory[swordSlot];
    player->inventory->mainInventory[swordSlot] = new RevisionEngine::ItemStack(RevisionEngine::Item::swordStone, 1);
    player->motionX = 0.0;
    player->motionY = 0.0;
    player->motionZ = 0.0;
    const SDL_FingerID swordId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, swordId, 300, 260);
    harness.pump();
    std::this_thread::sleep_for(std::chrono::milliseconds(450));
    harness.tickTouch();
    harness.check(player->isUsingItem() && player->isBlocking(), "sword hold starts the block item-use action");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    harness.tickTouch();
    harness.check(player->isUsingItem(), "sword hold keeps the block action active");
    harness.pushFinger(SDL_FINGERUP, swordId, 300, 260);
    harness.pump();
    harness.check(!player->isUsingItem(), "sword release stops the block action");
    player->inventory->mainInventory[swordSlot] = savedSwordSlot;

    // A water bottle (or drinkable potion) follows food's use-while-moving
    // exception. It must be able to start drinking while the player walks.
    harness.resetTouch();
    const int drinkSlot = player->inventory->currentItem;
    RevisionEngine::ItemStack* savedDrinkSlot = player->inventory->mainInventory[drinkSlot];
    RevisionEngine::ItemStack* waterBottle = new RevisionEngine::ItemStack(RevisionEngine::Item::potion->shiftedIndex, 1, 0);
    player->inventory->mainInventory[drinkSlot] = waterBottle;
    player->motionX = 0.0;
    player->motionY = 0.0;
    player->motionZ = 0.0;
    player->prevPosX = player->posX - 0.2;
    const SDL_FingerID drinkId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, drinkId, 300, 260);
    harness.pump();
    std::this_thread::sleep_for(std::chrono::milliseconds(450));
    harness.tickTouch();
    harness.check(mc->touchControls.isForceUse(), "water bottle hold uses the use-while-moving exception");
    harness.check(player->isUsingItem() && player->getItemInUse() == waterBottle, "water bottle starts drinking while walking");
    harness.pushFinger(SDL_FINGERUP, drinkId, 300, 260);
    harness.pump();
    harness.check(!player->isUsingItem(), "water bottle release stops drinking");
    player->inventory->mainInventory[drinkSlot] = savedDrinkSlot;
    delete waterBottle;
    player->prevPosX = player->posX;

    // Pocket gates the feedback ring on movement: a touch that begins while
    // walking is deferred until the live speed is back in range, then the
    // ring stays for the rest of the gesture even if movement resumes.
    // A gesture that begins standing keeps its ring throughout.
    harness.resetTouch();
    const int ringSlot = player->inventory->currentItem;
    RevisionEngine::ItemStack* ringSaved = player->inventory->mainInventory[ringSlot];
    player->inventory->mainInventory[ringSlot] = new RevisionEngine::ItemStack(RevisionEngine::Item::swordStone, 1);
    player->motionX = 0.0;
    player->motionY = 0.0;
    player->motionZ = 0.0;
    player->prevPosX = player->posX - 0.2;
    player->prevPosY = player->posY;
    player->prevPosZ = player->posZ;
    const SDL_FingerID movingRingId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, movingRingId, 300, 260);
    harness.pump();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    harness.tickTouch();
    harness.check(mc->feedbackAlpha <= 0.0f, "ring is suppressed while a moving-started gesture is over speed");
    player->prevPosX = player->posX;
    player->prevPosY = player->posY;
    player->prevPosZ = player->posZ;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    harness.tickTouch();
    harness.check(mc->feedbackAlpha > 0.0f, "ring appears once a moving-started gesture is back within speed");
    player->prevPosX = player->posX - 0.2;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    harness.tickTouch();
    harness.check(mc->feedbackAlpha > 0.0f, "ring keeps rendering if movement resumes after it appears");
    harness.pushFinger(SDL_FINGERUP, movingRingId, 300, 260);
    harness.pump();

    harness.resetTouch();
    player->prevPosX = player->posX;
    player->prevPosY = player->posY;
    player->prevPosZ = player->posZ;
    const SDL_FingerID standingRingId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, standingRingId, 300, 260);
    harness.pump();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    harness.tickTouch();
    harness.check(mc->feedbackAlpha > 0.0f, "ring is permitted when the gesture starts before movement");
    player->prevPosX = player->posX - 0.2;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    harness.tickTouch();
    harness.check(mc->feedbackAlpha > 0.0f, "ring stays after movement begins mid-gesture");
    harness.pushFinger(SDL_FINGERUP, standingRingId, 300, 260);
    harness.pump();
    player->prevPosX = player->posX;
    player->inventory->mainInventory[ringSlot] = ringSaved;

    // GUI buttons receive finger events while a screen is open.
    RecordingScreen screen;
    screen.mc = mc;
    screen.width = harness.guiWidth();
    screen.height = harness.guiHeight();
    screen.controlList.push_back(new RevisionEngine::GuiButton(42, 20, 20, 120, 30, "tap"));
    mc->currentScreen = &screen;
    harness.resetTouch();
    const int guiRawX = 80;
    const int guiRawY = 60;
    harness.pushTap(guiRawX, guiRawY);
    harness.check(screen.actions == 1, "GUI finger tap fires the button once");
    screen.actions = 0;
    harness.pushMouse(SDL_MOUSEBUTTONDOWN, guiRawX, guiRawY);
    harness.pushMouse(SDL_MOUSEBUTTONUP, guiRawX, guiRawY);
    harness.pump();
    harness.check(screen.actions == 1, "touch-mode quick mouse click fires exactly once");
    settings->touchscreen = false;
    screen.actions = 0;
    screen.mouseClicked(30, 30, 0);
    harness.check(screen.actions == 1, "desktop press activates the button immediately");
    settings->touchscreen = true;
    mc->refreshTouchscreenInput(true);
    screen.mouseMovedOrUp(30, 30, 0);
    harness.check(screen.actions == 1, "enabling touchscreen mid-press ignores the matching release");
    mc->currentScreen = nullptr;
    screen.mc = nullptr;

    // Touch-mode world mouse click uses the queued pointer path too.
    harness.resetTouch();
    harness.pushMouse(SDL_MOUSEBUTTONDOWN, 420, 300);
    harness.pushMouse(SDL_MOUSEBUTTONUP, 420, 300);
    harness.pump();
    harness.check(!mc->touchControls.hasPointer(), "touch-mode mouse click releases synchronously");
    harness.check(mc->touchControls.pendingTap, "touch-mode mouse click is retained as a tap");
    harness.tickTouch();
    harness.check(!mc->touchControls.pendingTap, "touch-mode mouse click is consumed once");

    //  Fly entry: the toggle tap must not add vertical velocity, but a later held Jump must still ascend.
    harness.resetTouch();
    player->capabilities->isFlying = false;
    player->capabilities->allowFlying = true;
    player->flyToggleTimer = 0;
    player->motionY = 0.0f;
    player->onGround = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
    settings->keyBindJump->pressed = false;
    harness.tickTouch();
    harness.layoutTouch();
    const RevisionEngine::TouchRect& jumpRect = mc->touchControls.getJumpRect();
    const int jumpRawX = harness.rawX(jumpRect.x + jumpRect.width / 2);
    const int jumpRawY = harness.rawY(jumpRect.y + jumpRect.height / 2);

    auto tapJump = [&]()
    {
        const SDL_FingerID id = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, id, jumpRawX, jumpRawY);
        harness.pushFinger(SDL_FINGERUP, id, jumpRawX, jumpRawY);
        harness.pump();
        mc->touchControls.applyMovement(*mc);
    };

    tapJump();
    player->onLivingUpdate();
    harness.check(player->flyToggleTimer > 0 && !player->capabilities->isFlying, "first Jump tap arms the flight toggle window");

    // Release tick: clear the held jump flag and consume it before the second tap.
    mc->touchControls.applyMovement(*mc);
    player->onLivingUpdate();
    player->motionY = 0.0f;
    player->onGround = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);

    const float motionBeforeToggle = static_cast<float>(player->motionY);
    tapJump();
    player->onLivingUpdate();
    harness.check(player->capabilities->isFlying, "second Jump tap enables flight");
    harness.check(player->motionY <= motionBeforeToggle + 0.001f, "flight-entry toggle does not add vertical velocity");

    settings->keyBindJump->pressed = true;
    mc->touchControls.applyMovement(*mc);
    const float motionBeforeAscent = static_cast<float>(player->motionY);
    const double yBeforeAscent = player->posY;
    player->onLivingUpdate();
    harness.check(player->motionY > static_cast<double>(motionBeforeAscent) + 0.01 && player->posY > yBeforeAscent, "a later held Jump still ascends in flight");
    settings->keyBindJump->pressed = false;

    // The dedicated Sneak button is a double-tap toggle. A single tap
    // leaves the state alone, the second tap inside the window flips it,
    // and its hit area is the same size as Jump on the opposite side.
    harness.resetTouch();
    harness.layoutTouch();
    const RevisionEngine::TouchRect& sneakRect = mc->touchControls.getSneakRect();
    harness.check(sneakRect.width == jumpRect.width && sneakRect.height == jumpRect.height, "sneak control matches the Jump button area");
    harness.check(sneakRect.x + sneakRect.width <= jumpRect.x, "standard layout puts Sneak on the left and Jump on the right");
    const int sneakRawX = harness.rawX(sneakRect.x + sneakRect.width / 2);
    const int sneakRawY = harness.rawY(sneakRect.y + sneakRect.height / 2);
    auto tapSneak = [&]()
    {
        const SDL_FingerID id = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, id, sneakRawX, sneakRawY);
        harness.pushFinger(SDL_FINGERUP, id, sneakRawX, sneakRawY);
        harness.pump();
    };
    player->capabilities->isFlying = false;
    harness.check(!mc->touchControls.isSneakActive(), "sneak toggle starts off");
    tapSneak();
    harness.check(!mc->touchControls.isSneakActive(), "a single Sneak tap does not toggle the state");
    tapSneak();
    harness.check(mc->touchControls.isSneakActive(), "a second Sneak tap inside the window enables sneaking");
    settings->keyBindForward->pressed = true;
    mc->touchControls.applyMovement(*mc);
    player->movementInput->touchMoveForward = 1.0f;
    player->movementInput->updatePlayerMoveState(player);
    harness.check(player->isSneaking(), "enabled touch Sneak reaches the player input");
    harness.check(player->movementInput->moveForward <= 0.31f, "enabled touch Sneak normalizes stacked input before crouch speed");
    tapSneak();
    tapSneak();
    harness.check(!mc->touchControls.isSneakActive(), "a second double-tap disables the Sneak toggle");
    mc->touchControls.applyMovement(*mc);
    player->movementInput->touchMoveForward = 1.0f;
    player->movementInput->updatePlayerMoveState(player);
    harness.check(!player->isSneaking(), "disabled touch Sneak clears the player input");
    harness.check(player->movementInput->moveForward >= 1.99f, "disabled touch Sneak restores the stacked movement input");
    settings->keyBindForward->pressed = false;
    player->movementInput->touchMoveForward = 0.0f;

    // Layout switches. The default keeps Sneak in the D-pad center and
    // Jump on the right; swapping moves the complete controls and the
    // flight pair follows Jump. Hiding Sneak removes its hit rectangle.
    settings->swapJumpSneak = false;
    settings->showSneak = true;
    harness.layoutTouch();
    harness.check(!mc->touchControls.isJumpAtCenter() && mc->touchControls.isSneakAtCenter(), "default layout has Jump right and Sneak in the D-pad centre");
    {
        const RevisionEngine::TouchRect& standardJump = mc->touchControls.getJumpRect();
        const RevisionEngine::TouchRect& standardSneak = mc->touchControls.getSneakRect();
        const RevisionEngine::TouchRect& standardUp = mc->touchControls.getFlyUpRect();
        const RevisionEngine::TouchRect& standardDown = mc->touchControls.getFlyDownRect();
        harness.check(standardJump.x > standardSneak.x + standardSneak.width, "standard layout keeps Sneak left of Jump");
        harness.check(standardUp.x == standardJump.x && standardUp.y + standardUp.height <= standardJump.y && standardDown.y >= standardJump.y + standardJump.height, "flight buttons sit above and below the standard side Jump");
    }

    // Lefty mirrors the movement pad and its side control without
    // changing the pad's internal arrow orientation.
    settings->leftHanded = true;
    harness.layoutTouch();
    {
        const int guiWidth = harness.guiWidth();
        const RevisionEngine::TouchRect& leftyPad = mc->touchControls.getDpadRect();
        const RevisionEngine::TouchRect& leftyJump = mc->touchControls.getJumpRect();
        const RevisionEngine::TouchRect& leftySneak = mc->touchControls.getSneakRect();
        const RevisionEngine::TouchRect& leftyUp = mc->touchControls.getFlyUpRect();
        const RevisionEngine::TouchRect& leftyDown = mc->touchControls.getFlyDownRect();
        harness.check(leftyPad.x > guiWidth / 2, "Lefty moves the D-pad to the right side");
        harness.check(leftyJump.x < guiWidth / 2 && leftyJump.x + leftyJump.width <= leftyPad.x, "Lefty moves the side Jump to the left without overlapping the pad");
        harness.check(leftySneak.x > leftyJump.x + leftyJump.width && leftySneak.x >= leftyPad.x, "Lefty keeps the centre Sneak inside the mirrored D-pad");
        harness.check(leftyUp.x == leftyJump.x && leftyUp.y < leftyJump.y && leftyDown.x == leftyJump.x && leftyDown.y > leftyJump.y, "Lefty keeps the flight pair attached to the side Jump");
    }
    settings->leftHanded = false;
    harness.layoutTouch();

    settings->swapJumpSneak = true;
    harness.layoutTouch();
    {
        const RevisionEngine::TouchRect& swappedJump = mc->touchControls.getJumpRect();
        const RevisionEngine::TouchRect& swappedSneak = mc->touchControls.getSneakRect();
        const RevisionEngine::TouchRect& swappedUp = mc->touchControls.getFlyUpRect();
        const RevisionEngine::TouchRect& swappedDown = mc->touchControls.getFlyDownRect();
        harness.check(mc->touchControls.isJumpAtCenter() && !mc->touchControls.isSneakAtCenter(), "Swap Jump and Sneak puts Jump in the D-pad centre");
        harness.check(swappedSneak.x > swappedJump.x + swappedJump.width, "swapped layout keeps Sneak right of Jump");
        harness.check(swappedUp.x == swappedJump.x && swappedUp.y < swappedJump.y && swappedDown.x == swappedJump.x && swappedDown.y > swappedJump.y, "flight buttons follow Jump when the layout is swapped");
    }

    settings->showSneak = false;
    harness.layoutTouch();
    harness.check(!mc->touchControls.isSneakVisible() && mc->touchControls.getSneakRect().width == 0 && mc->touchControls.getSneakRect().height == 0, "Show Sneak Button removes the whole Sneak hit area");
    settings->showSneak = true;
    settings->swapJumpSneak = false;
    harness.layoutTouch();

    // Holding the side Jump with one finger must not block a second
    // finger from operating the left movement pad.
    harness.resetTouch();
    settings->autoJump = false;
    player->capabilities->isFlying = false;
    player->onGround = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
    const RevisionEngine::TouchRect& multiJump = mc->touchControls.getJumpRect();
    const RevisionEngine::TouchRect& multiForward = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::Forward);
    const int multiJumpX = harness.rawX(multiJump.x + multiJump.width / 2);
    const int multiJumpY = harness.rawY(multiJump.y + multiJump.height / 2);
    const int multiForwardX = harness.rawX(multiForward.x + multiForward.width / 2);
    const int multiForwardY = harness.rawY(multiForward.y + multiForward.height / 2);
    const SDL_FingerID jumpFinger = harness.nextFinger++;
    const SDL_FingerID forwardFinger = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, jumpFinger, multiJumpX, multiJumpY);
    harness.pump();
    harness.pushFinger(SDL_FINGERDOWN, forwardFinger, multiForwardX, multiForwardY);
    harness.pump();
    mc->touchControls.applyMovement(*mc);
    harness.check(player->movementInput->touchMoveForward > 0.5f && player->movementInput->touchJump, "second finger moves forward while the side Jump is held");
    player->capabilities->isFlying = true;
    mc->touchControls.applyMovement(*mc);
    harness.check(player->movementInput->touchMoveForward > 0.5f, "flight does not suppress forward while the side Jump is held");
    player->capabilities->isFlying = false;
    harness.pushFinger(SDL_FINGERUP, forwardFinger, multiForwardX, multiForwardY);
    harness.pump();
    harness.pushFinger(SDL_FINGERUP, jumpFinger, multiJumpX, multiJumpY);
    harness.pump();

    // In swapped mode Jump is the center cell; a second finger on a
    // direction must still move the player while Jump stays held.
    settings->swapJumpSneak = true;
    harness.layoutTouch();
    const RevisionEngine::TouchRect& centreJump = mc->touchControls.getJumpRect();
    const RevisionEngine::TouchRect& topForward = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::Forward);
    const int centreJumpX = harness.rawX(centreJump.x + centreJump.width / 2);
    const int centreJumpY = harness.rawY(centreJump.y + centreJump.height / 2);
    const int topForwardX = harness.rawX(topForward.x + topForward.width / 2);
    const int topForwardY = harness.rawY(topForward.y + topForward.height / 2);
    const SDL_FingerID centreJumpFinger = harness.nextFinger++;
    const SDL_FingerID topForwardFinger = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, centreJumpFinger, centreJumpX, centreJumpY);
    harness.pump();
    harness.pushFinger(SDL_FINGERDOWN, topForwardFinger, topForwardX, topForwardY);
    harness.pump();
    player->capabilities->isFlying = true;
    mc->touchControls.applyMovement(*mc);
    harness.check(player->movementInput->touchMoveForward > 0.5f, "swapped centre Jump leaves forward responsive while held");
    player->capabilities->isFlying = false;
    harness.pushFinger(SDL_FINGERUP, topForwardFinger, topForwardX, topForwardY);
    harness.pump();
    harness.pushFinger(SDL_FINGERUP, centreJumpFinger, centreJumpX, centreJumpY);
    harness.pump();
    settings->swapJumpSneak = false;
    harness.layoutTouch();

    // Two pad fingers combine into a diagonal.
    harness.resetTouch();
    settings->autoJump = false;
    player->capabilities->isFlying = false;
    player->onGround = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
    {
        const RevisionEngine::TouchRect& comboForward = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::Forward);
        const RevisionEngine::TouchRect& comboLeft = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::Left);
        const SDL_FingerID forwardPadFinger = harness.nextFinger++;
        const SDL_FingerID leftPadFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, forwardPadFinger, harness.rawX(comboForward.x + comboForward.width / 2), harness.rawY(comboForward.y + comboForward.height / 2));
        harness.pump();
        harness.pushFinger(SDL_FINGERDOWN, leftPadFinger, harness.rawX(comboLeft.x + comboLeft.width / 2), harness.rawY(comboLeft.y + comboLeft.height / 2));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchMoveForward > 0.5f && player->movementInput->touchMoveStrafe > 0.5f, "two pad fingers combine into a diagonal movement");
        harness.check(mc->touchControls.isPadPressed(RevisionEngine::TouchControls::PadButton::Forward) && mc->touchControls.isPadPressed(RevisionEngine::TouchControls::PadButton::Left), "both pad cells keep their pressed state");
        harness.pushFinger(SDL_FINGERUP, leftPadFinger, harness.rawX(comboLeft.x + comboLeft.width / 2), harness.rawY(comboLeft.y + comboLeft.height / 2));
        harness.pump();
        harness.pushFinger(SDL_FINGERUP, forwardPadFinger, harness.rawX(comboForward.x + comboForward.width / 2), harness.rawY(comboForward.y + comboForward.height / 2));
        harness.pump();
    }

    // Swimming forward must match a held Jump.
    harness.resetTouch();
    settings->autoJump = false;
    settings->keyBindForward->pressed = false;
    settings->keyBindJump->pressed = false;
    settings->keyBindSneak->pressed = false;
    player->capabilities->isFlying = false;
    world->setBlockWithNotify(0, 10, 0, RevisionEngine::Block::waterStill->blockID);
    world->setBlockWithNotify(0, 11, 0, RevisionEngine::Block::waterStill->blockID);
    auto placeInWater = [&]()
    {
        player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
        player->motionX = 0.0;
        player->motionY = 0.0;
        player->motionZ = 0.0;
        player->onGround = false;
        player->onEntityUpdate();
    };
    placeInWater();
    harness.check(player->isInWater(), "harness puts the player in water");
    player->movementInput->touchMoveForward = 1.0f;
    player->movementInput->touchJump = false;
    player->movementInput->updatePlayerMoveState(player);
    harness.check(player->movementInput->jump, "touch forward in water feeds the held swim jump");
    placeInWater();
    player->movementInput->touchMoveForward = 1.0f;
    player->movementInput->touchJump = false;
    player->movementInput->updatePlayerMoveState(player);
    const double forwardSwimBase = player->motionY;
    player->onLivingUpdate();
    const double forwardSwimRise = player->motionY - forwardSwimBase;
    placeInWater();
    player->movementInput->touchMoveForward = 0.0f;
    player->movementInput->touchJump = true;
    player->movementInput->updatePlayerMoveState(player);
    const double heldJumpBase = player->motionY;
    player->onLivingUpdate();
    const double heldJumpRise = player->motionY - heldJumpBase;
    harness.check(forwardSwimRise > 0.0 && std::abs(forwardSwimRise - heldJumpRise) < 0.001, "touch forward in water swims up exactly like the held Jump control");
    world->setBlockWithNotify(0, 10, 0, 0);
    world->setBlockWithNotify(0, 11, 0, 0);
    player->movementInput->touchJump = false;
    player->movementInput->touchMoveForward = 1.0f;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
    player->motionY = 0.0;
    player->onGround = true;
    player->onEntityUpdate();
    player->movementInput->updatePlayerMoveState(player);
    harness.check(!player->movementInput->jump, "touch forward on dry land does not inject a jump");
    player->movementInput->touchMoveForward = 0.0f;

    // In swapped mode the up/down cells render as part of the pad, but
    // they are gesture-only: a direct press must not change flight height.
    // Holding center Jump and swiping up/down is what operates them.
    settings->swapJumpSneak = true;
    settings->showSneak = true;
    harness.layoutTouch();
    harness.resetTouch();
    player->capabilities->allowFlying = true;
    player->capabilities->isFlying = true;
    player->onGround = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
    {
        const RevisionEngine::TouchRect& flightJump = mc->touchControls.getJumpRect();
        const RevisionEngine::TouchRect& flightUp = mc->touchControls.getFlyUpRect();
        const RevisionEngine::TouchRect& flightDown = mc->touchControls.getFlyDownRect();
        const RevisionEngine::TouchRect& flightLeft = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::Left);
        const RevisionEngine::TouchRect& flightUpLeft = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::UpLeft);
        const RevisionEngine::TouchRect& flightDpad = mc->touchControls.getDpadRect();
        auto rawCentreX = [&](const RevisionEngine::TouchRect& rect)
        {
            return harness.rawX(rect.x + rect.width / 2);
        };
        auto rawCentreY = [&](const RevisionEngine::TouchRect& rect)
        {
            return harness.rawY(rect.y + rect.height / 2);
        };

        harness.check(flightUp.width > 0 && flightDown.width > 0, "swapped layout keeps the flight controls rendered");

        const SDL_FingerID directUpFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, directUpFinger, rawCentreX(flightUp), rawCentreY(flightUp));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(!player->movementInput->touchFlyUp, "swapped layout ignores a direct press on flight up");
        harness.pushFinger(SDL_FINGERUP, directUpFinger, rawCentreX(flightUp), rawCentreY(flightUp));
        harness.pump();

        const SDL_FingerID directDownFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, directDownFinger, rawCentreX(flightDown), rawCentreY(flightDown));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(!player->movementInput->touchFlyDown, "swapped layout ignores a direct press on flight down");
        harness.pushFinger(SDL_FINGERUP, directDownFinger, rawCentreX(flightDown), rawCentreY(flightDown));
        harness.pump();

        const SDL_FingerID upSwipeFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, upSwipeFinger, rawCentreX(flightJump), rawCentreY(flightJump));
        harness.pump();
        harness.pushFinger(SDL_FINGERMOTION, upSwipeFinger, rawCentreX(flightUp), rawCentreY(flightUp));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyUp && !player->movementInput->touchFlyDown, "holding Jump and swiping up operates the swapped flight up button");
        const double motionBeforeSwipeUp = player->motionY;
        player->onLivingUpdate();
        harness.check(player->motionY > motionBeforeSwipeUp + 0.01, "the swapped flight-up swipe changes vertical velocity");
        player->motionY = 0.0;
        player->onGround = false;
        player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
        mc->touchControls.applyMovement(*mc);
        harness.pushFinger(SDL_FINGERUP, upSwipeFinger, rawCentreX(flightUp), rawCentreY(flightUp));
        harness.pump();

        const SDL_FingerID downSwipeFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, downSwipeFinger, rawCentreX(flightJump), rawCentreY(flightJump));
        harness.pump();
        harness.pushFinger(SDL_FINGERMOTION, downSwipeFinger, rawCentreX(flightDown), rawCentreY(flightDown));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyDown && !player->movementInput->touchFlyUp, "holding Jump and swiping down operates the swapped flight down button");
        const double motionBeforeSwipeDown = player->motionY;
        player->onLivingUpdate();
        harness.check(player->motionY < motionBeforeSwipeDown - 0.01, "the swapped flight-down swipe changes vertical velocity");
        player->motionY = 0.0;
        player->onGround = false;
        player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
        mc->touchControls.applyMovement(*mc);
        harness.pushFinger(SDL_FINGERUP, downSwipeFinger, rawCentreX(flightDown), rawCentreY(flightDown));
        harness.pump();

        // A real thumb often crosses a corner or an adjacent direction on the
        // way to the vertical cell. Those cells are not the fly buttons, but
        // they must not cancel the Jump-seeded gesture.
        const SDL_FingerID diagonalUpFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, diagonalUpFinger, rawCentreX(flightJump), rawCentreY(flightJump));
        harness.pump();
        harness.pushFinger(SDL_FINGERMOTION, diagonalUpFinger, rawCentreX(flightUpLeft), rawCentreY(flightUpLeft));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyUp, "a diagonal swipe through the top corner still flies up");
        harness.pushFinger(SDL_FINGERMOTION, diagonalUpFinger, rawCentreX(flightUp), rawCentreY(flightUp));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyUp, "the diagonal flight gesture survives reaching the up cell");
        harness.pushFinger(SDL_FINGERUP, diagonalUpFinger, rawCentreX(flightUp), rawCentreY(flightUp));
        harness.pump();

        const SDL_FingerID curvedDownFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, curvedDownFinger, rawCentreX(flightJump), rawCentreY(flightJump));
        harness.pump();
        harness.pushFinger(SDL_FINGERMOTION, curvedDownFinger, rawCentreX(flightLeft), rawCentreY(flightLeft));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(!player->movementInput->touchFlyDown, "a horizontal side cell does not start the flight-down gesture");
        harness.pushFinger(SDL_FINGERMOTION, curvedDownFinger, rawCentreX(flightDown), rawCentreY(flightDown));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyDown, "a curved swipe through the side cell still flies down");
        harness.pushFinger(SDL_FINGERUP, curvedDownFinger, rawCentreX(flightDown), rawCentreY(flightDown));
        harness.pump();

        // Overshooting the small pad border must not turn an active vertical
        // flight gesture into a camera drag.
        const SDL_FingerID overshootFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, overshootFinger, rawCentreX(flightJump), rawCentreY(flightJump));
        harness.pump();
        const int overshootGuiX = flightJump.x + flightJump.width / 2;
        const int overshootGuiY = flightDpad.y - 80;
        harness.pushFinger(SDL_FINGERMOTION, overshootFinger, harness.rawX(overshootGuiX), harness.rawY(overshootGuiY));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyUp, "an active flight-up swipe survives leaving the pad border");
        harness.pushFinger(SDL_FINGERUP, overshootFinger, harness.rawX(overshootGuiX), harness.rawY(overshootGuiY));
        harness.pump();
    }

    settings->swapJumpSneak = false;
    settings->showSneak = true;
    harness.layoutTouch();
    harness.resetTouch();
    player->capabilities->allowFlying = true;
    player->capabilities->isFlying = true;
    player->onGround = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);
    {
        const RevisionEngine::TouchRect& sideJump = mc->touchControls.getJumpRect();
        const RevisionEngine::TouchRect& sideUp = mc->touchControls.getFlyUpRect();
        const RevisionEngine::TouchRect& sideDown = mc->touchControls.getFlyDownRect();
        const SDL_FingerID sideFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, sideFinger, harness.rawX(sideJump.x + sideJump.width / 2), harness.rawY(sideJump.y + sideJump.height / 2));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(!player->movementInput->touchFlyUp && !player->movementInput->touchFlyDown, "a stationary side Jump does not change flight height");
        harness.pushFinger(SDL_FINGERMOTION, sideFinger, harness.rawX(sideUp.x + sideUp.width / 2), harness.rawY(sideUp.y + sideUp.height / 2));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyUp && !player->movementInput->touchFlyDown, "holding side Jump and swiping up engages flight up in one gesture");
        harness.pushFinger(SDL_FINGERMOTION, sideFinger, harness.rawX(sideDown.x + sideDown.width / 2), harness.rawY(sideDown.y + sideDown.height / 2));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchFlyDown && !player->movementInput->touchFlyUp, "the same finger swiping past Jump engages flight down");
        harness.pushFinger(SDL_FINGERUP, sideFinger, harness.rawX(sideDown.x + sideDown.width / 2), harness.rawY(sideDown.y + sideDown.height / 2));
        harness.pump();
    }

    player->capabilities->isFlying = false;
    settings->swapJumpSneak = false;
    harness.layoutTouch();

    // Auto-jump probes the block ahead after movement and arms the next
    // tick instead of relying on the collision flag from before the move.
    harness.resetTouch();
    settings->autoJump = true;
    player->capabilities->isFlying = false;
    player->motionY = 0.0f;
    player->fallDistance = 0.0f;
    player->onGround = true;
    for (int x = -2; x <= 2; x++)
    {
        for (int z = -2; z <= 4; z++)
        {
            world->setBlockWithNotify(x, 9, z, RevisionEngine::Block::stone->blockID);
        }
    }
    world->setBlockWithNotify(0, 10, 1, RevisionEngine::Block::stone->blockID);
    player->setLocationAndAngles(0.5, 10.0, 0.2, 0.0f, 0.0f);
    player->movementInput->touchMoveForward = 1.0f;
    const double autoJumpStartY = player->posY;
    double autoJumpPeakY = autoJumpStartY;
    for (int i = 0; i < 24; i++)
    {
        player->onLivingUpdate();
        autoJumpPeakY = std::max(autoJumpPeakY, player->posY);
    }
    harness.check(autoJumpPeakY > autoJumpStartY + 0.05 && player->posZ > 1.2, "auto-jump lifts the player over a one-block step");
    player->movementInput->touchMoveForward = 0.0f;
    world->setBlockWithNotify(0, 10, 1, 0);
    for (int x = -2; x <= 2; x++)
    {
        for (int z = -2; z <= 4; z++)
        {
            world->setBlockWithNotify(x, 9, z, 0);
        }
    }
    settings->autoJump = false;
    player->setLocationAndAngles(0.5, 10.0, 0.5, 0.0f, 0.0f);

    // Bucket actions use the exact clicked block and face. Collecting a
    // water source replaces the held bucket in place; placing it on the
    // top face of a solid block targets the block above, not the player's center screen ray.
    {
        const int bucketSlot = player->inventory->currentItem;
        RevisionEngine::ItemStack* savedBucketSlot = player->inventory->mainInventory[bucketSlot];
        RevisionEngine::ItemStack* bucket = new RevisionEngine::ItemStack(RevisionEngine::Item::bucketEmpty, 1);
        player->inventory->mainInventory[bucketSlot] = bucket;
        world->setBlockWithNotify(2, 10, 2, RevisionEngine::Block::waterStill->blockID);
        harness.check(bucket->useItem(player, world, 2, 10, 2, 1), "empty bucket uses the exact water source block");
        harness.check(world->getBlockId(2, 10, 2) == 0, "bucket collection removes the targeted source block");
        harness.check(bucket->itemID == RevisionEngine::Item::bucketWater->shiftedIndex, "bucket collection fills the held bucket in place");

        world->setBlockWithNotify(2, 10, 3, RevisionEngine::Block::stone->blockID);
        harness.check(bucket->useItem(player, world, 2, 10, 3, 1), "full bucket uses the exact clicked face");
        harness.check(world->getBlockId(2, 11, 3) == RevisionEngine::Block::waterMoving->blockID, "full bucket places liquid above the clicked top face");
        harness.check(bucket->itemID == RevisionEngine::Item::bucketEmpty->shiftedIndex, "bucket placement empties the held bucket in place");

        // A full bucket may replace an existing liquid cell.
        world->setBlockWithNotify(2, 10, 2, RevisionEngine::Block::waterStill->blockID);
        world->setBlockWithNotify(2, 11, 2, RevisionEngine::Block::waterStill->blockID);
        RevisionEngine::ItemStack* fullBucket = new RevisionEngine::ItemStack(RevisionEngine::Item::bucketWater, 1);
        player->inventory->mainInventory[bucketSlot] = fullBucket;
        harness.check(fullBucket->useItem(player, world, 2, 10, 2, 1), "full bucket fills an existing liquid cell");
        harness.check(world->getBlockId(2, 11, 2) == RevisionEngine::Block::waterMoving->blockID && fullBucket->itemID == RevisionEngine::Item::bucketEmpty->shiftedIndex, "filling a liquid cell replaces the liquid and empties the bucket");
        delete fullBucket;

        world->setBlockWithNotify(2, 11, 3, 0);
        world->setBlockWithNotify(2, 10, 3, 0);
        world->setBlockWithNotify(2, 10, 2, 0);
        world->setBlockWithNotify(2, 11, 2, 0);
        player->inventory->mainInventory[bucketSlot] = savedBucketSlot;
        delete bucket;
    }

    // Bucket/bottle picking must include the liquid block itself.
    // Without the liquid flag, the ray passes through the source and the bucket
    // never receives the block the finger tapped.
    {
        world->setBlockWithNotify(5, 40, 5, RevisionEngine::Block::waterStill->blockID);
        RevisionEngine::util::MovingObjectPosition* liquidHit = world->rayTraceBlocksForPlayer(RevisionEngine::util::Vec3D::createVector(5.5, 42.0, 5.5), RevisionEngine::util::Vec3D::createVector(5.5, 38.5, 5.5), true);
        RevisionEngine::util::MovingObjectPosition* solidHit = world->rayTraceBlocksForPlayer(RevisionEngine::util::Vec3D::createVector(5.5, 42.0, 5.5),RevisionEngine::util::Vec3D::createVector(5.5, 38.5, 5.5), false);
        harness.check(liquidHit != nullptr && liquidHit->typeOfHit == RevisionEngine::util::MovingObjectType::Tile && world->getBlockId(liquidHit->blockX, liquidHit->blockY, liquidHit->blockZ) == RevisionEngine::Block::waterStill->blockID, "liquid-inclusive player pick targets the water source block");
        harness.check(solidHit == nullptr, "normal player pick still ignores liquid blocks");
        delete liquidHit;
        delete solidHit;

        harness.check(RevisionEngine::Item::bucketEmpty->isLiquidClipItem(), "empty bucket picks liquids");
        harness.check(!RevisionEngine::Item::bucketWater->isLiquidClipItem() && !RevisionEngine::Item::bucketLava->isLiquidClipItem(), "full buckets pick through liquids");

        // A full bucket must not target the source. Its pick passes through
        // the water to the solid floor, so the pour replaces the pool cell
        // instead of adding a source above it.
        world->setBlockWithNotify(5, 39, 5, RevisionEngine::Block::stone->blockID);
        RevisionEngine::util::MovingObjectPosition* poolFloorHit = world->rayTraceBlocksForPlayer(RevisionEngine::util::Vec3D::createVector(5.5, 42.0, 5.5), RevisionEngine::util::Vec3D::createVector(5.5, 38.5, 5.5), false);
        harness.check(poolFloorHit != nullptr && poolFloorHit->typeOfHit == RevisionEngine::util::MovingObjectType::Tile && poolFloorHit->blockY == 39, "full bucket pick passes through the source to the floor");
        delete poolFloorHit;

        const int poolSlot = player->inventory->currentItem;
        RevisionEngine::ItemStack* savedPoolSlot = player->inventory->mainInventory[poolSlot];
        RevisionEngine::ItemStack* poolBucket = new RevisionEngine::ItemStack(RevisionEngine::Item::bucketWater, 1);
        player->inventory->mainInventory[poolSlot] = poolBucket;
        harness.check(poolBucket->useItem(player, world, 5, 39, 5, 1), "full bucket pours against the floor under the source");
        harness.check(world->getBlockId(5, 40, 5) == RevisionEngine::Block::waterMoving->blockID && world->getBlockId(5, 41, 5) == 0 && poolBucket->itemID == RevisionEngine::Item::bucketEmpty->shiftedIndex, "pour fills the pool cell without stacking a source above it");
        delete poolBucket;
        player->inventory->mainInventory[poolSlot] = savedPoolSlot;
        world->setBlockWithNotify(5, 39, 5, 0);
        world->setBlockWithNotify(5, 40, 5, 0);
    }

    // The empty glass bottle uses the same target-block path. It must fill
    // from the clicked water source without deleting the water block.
    {
        const int bottleSlot = player->inventory->currentItem;
        RevisionEngine::ItemStack* savedBottleSlot = player->inventory->mainInventory[bottleSlot];
        RevisionEngine::ItemStack* bottle = new RevisionEngine::ItemStack(RevisionEngine::Item::glassBottle, 1);
        player->inventory->mainInventory[bottleSlot] = bottle;
        world->setBlockWithNotify(2, 10, 2, RevisionEngine::Block::waterStill->blockID);
        harness.check(bottle->useItem(player, world, 2, 10, 2, 1), "empty bottle uses the exact water source block");
        harness.check(world->getBlockId(2, 10, 2) == RevisionEngine::Block::waterStill->blockID, "bottle collection leaves the water source in place");
        harness.check(bottle->itemID == RevisionEngine::Item::potion->shiftedIndex && bottle->getItemDamage() == 0, "bottle collection fills the held bottle in place");
        world->setBlockWithNotify(2, 10, 2, 0);
        player->inventory->mainInventory[bottleSlot] = savedBottleSlot;
        delete bottle;
    }

    // Pocket pointer routing: the camera area excludes the controls (plus their border),
    // and a finger that leaves the pad becomes an ordinary camera finger.
    harness.resetTouch();
    harness.layoutTouch();
    const int guiWidth = harness.guiWidth();
    const int guiHeight = harness.guiHeight();
    auto rawX = [&](int gui)
    {
        return harness.rawX(gui);
    };
    auto rawY = [&](int gui)
    {
        return harness.rawY(gui);
    };

    // The console HUD raises the hotbar above the Java anchor; its touch hit
    // areas must move with the drawn bar.
    const int savedUiTheme = mc->gameSettings->uiTheme;
    mc->gameSettings->uiTheme = 1;
    harness.layoutTouch();
    {
        const RevisionEngine::TouchRect& consoleBar = mc->touchControls.getHotbarRect();
        const int consoleTop = guiHeight - guiHeight / 20 - guiHeight / 10;
        harness.check(consoleBar.y == consoleTop, "console theme raises the touch hotbar hit area with the HUD bar");
        harness.check(mc->touchControls.getSlotAt(consoleBar.x + 10, consoleBar.y + 4) == 0, "slots on the raised console hotbar stay clickable");
    }
    mc->gameSettings->uiTheme = savedUiTheme;
    harness.layoutTouch();

    const RevisionEngine::TouchRect& bar = mc->touchControls.getHotbarRect();
    harness.check(bar.width == 202 && mc->touchControls.visibleItemSlotCount() == 9, "touch hotbar gains a tenth slot for nine items plus inventory");
    harness.check(mc->touchControls.getSlotAt(bar.x + bar.width - 10, bar.y + 4) == RevisionEngine::TouchControls::InventorySlot, "the tenth touch hotbar cell is the inventory button");
    {
        const int savedTheme = mc->gameSettings->uiTheme;
        const bool savedDisableDamage = player->capabilities->disableDamage;
        mc->gameSettings->uiTheme = 2;
        player->capabilities->disableDamage = false;
        harness.layoutTouch();
        const RevisionEngine::TouchRect& pocketChat = mc->touchControls.getChatRect();
        const RevisionEngine::TouchRect& pocketPause = mc->touchControls.getPauseRect();
        const int pairCenter = (pocketChat.x + pocketPause.x + pocketPause.width) / 2;
        harness.check(std::abs(pairCenter - guiWidth / 2) <= 1, "Pocket survival centers the chat and pause touch controls");
        mc->gameSettings->uiTheme = savedTheme;
        player->capabilities->disableDamage = savedDisableDamage;
        harness.layoutTouch();
    }
    const int worldGuiX = guiWidth / 2;
    const int worldGuiY = guiHeight / 2;

    const SDL_FingerID uiDragId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, uiDragId, rawX(worldGuiX), rawY(worldGuiY));
    harness.pump();
    const float yawBeforeWorldDrag = player->rotationYaw;
    harness.pushFinger(SDL_FINGERMOTION, uiDragId, rawX(worldGuiX + 20), rawY(worldGuiY));
    harness.pump();
    // The reference model accumulates the touch delta and applies it on the
    // game tick, so the turn only becomes visible after one tick.
    harness.tickTouch();
    const float yawAfterWorldDrag = player->rotationYaw;
    harness.check(yawAfterWorldDrag > yawBeforeWorldDrag + 0.1f, "world drag turns the camera");
    const int heldSlotBeforeHotbarDrag = player->inventory->currentItem;
    harness.pushFinger(SDL_FINGERMOTION, uiDragId, rawX(bar.x + bar.width / 2), rawY(bar.y + bar.height / 2));
    harness.pump();
    harness.check(std::fabs(player->rotationYaw - yawAfterWorldDrag) < 0.001f, "camera does not turn while the finger is over the hotbar");
    harness.check(!mc->touchControls.isLookPointer(), "dragging into the hotbar stops the world gesture");
    harness.check(mc->feedbackAlpha <= 0.0f, "the ring stops when the drag enters the controls");
    harness.check(player->inventory->currentItem == 5, "dragging onto the hotbar selects its slot");
    harness.pushFinger(SDL_FINGERMOTION, uiDragId, rawX(worldGuiX + 80), rawY(worldGuiY));
    harness.pump();
    harness.check(std::fabs(player->rotationYaw - yawAfterWorldDrag) < 0.001f, "the world gesture stays stopped after leaving the controls");
    harness.pushFinger(SDL_FINGERUP, uiDragId, rawX(worldGuiX + 80), rawY(worldGuiY));
    harness.pump();
    player->inventory->currentItem = heldSlotBeforeHotbarDrag;
    {
        const int slotX = bar.x + 1 + 5 * 20 + 10;
        const int slotY = bar.y + bar.height / 2;
        const int sequenceBefore = mc->touchControls.hotbarSelectionSequence();
        mc->touchControls.pressHotbarSlot(*mc, slotX, slotY);
        mc->touchControls.pressHotbarSlot(*mc, slotX, slotY);
        harness.check(mc->touchControls.hotbarSelectionSequence() == sequenceBefore + 2, "re-selecting the active touch hotbar slot restarts selection");
        mc->touchControls.reset();
        player->inventory->currentItem = heldSlotBeforeHotbarDrag;
    }

    const RevisionEngine::TouchRect& padArea = mc->touchControls.getDpadRect();
    const RevisionEngine::TouchRect& forwardPad = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::Forward);

    // A world drag that reaches the pad stops the camera gesture
    // and hands the finger to the movement buttons.
    harness.resetTouch();
    player->prevPosX = player->posX;
    player->prevPosY = player->posY;
    player->prevPosZ = player->posZ;
    const SDL_FingerID worldPadId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, worldPadId, rawX(worldGuiX), rawY(worldGuiY));
    harness.pump();
    harness.pushFinger(SDL_FINGERMOTION, worldPadId, rawX(forwardPad.x + forwardPad.width / 2), rawY(forwardPad.y + forwardPad.height / 2));
    harness.pump();
    mc->touchControls.applyMovement(*mc);
    harness.check(!mc->touchControls.isLookPointer(), "dragging from the world into the pad ends camera look");
    harness.check(mc->touchControls.isPadPressed(RevisionEngine::TouchControls::PadButton::Forward), "dragging into the pad presses its movement button");
    harness.check(!mc->touchControls.hasLookPosition(), "entering the pad clears the world feedback position");
    harness.pushFinger(SDL_FINGERUP, worldPadId, rawX(forwardPad.x + forwardPad.width / 2), rawY(forwardPad.y + forwardPad.height / 2));
    harness.pump();

    const SDL_FingerID padDragId = harness.nextFinger++;
    harness.pushFinger(SDL_FINGERDOWN, padDragId, rawX(forwardPad.x + forwardPad.width / 2), rawY(forwardPad.y + forwardPad.height / 2));
    harness.pump();
    mc->touchControls.applyMovement(*mc);
    harness.check(mc->touchControls.isPadPressed(RevisionEngine::TouchControls::PadButton::Forward), "pad press starts a movement button");
    const int padOutX = padArea.x + padArea.width + 30;
    const int padOutY = padArea.y + padArea.height / 3;
    harness.pushFinger(SDL_FINGERMOTION, padDragId, rawX(padOutX), rawY(padOutY));
    harness.pump();
    harness.check(mc->touchControls.isLookPointer(), "swiping out of the pad becomes camera look");
    mc->touchControls.applyMovement(*mc);
    harness.check(!mc->touchControls.isPadPressed(RevisionEngine::TouchControls::PadButton::Forward), "pad releases when the finger leaves it");
    const float yawBeforePadTurn = player->rotationYaw;
    harness.pushFinger(SDL_FINGERMOTION, padDragId, rawX(padOutX + 40), rawY(padOutY));
    harness.pump();
    harness.tickTouch();
    harness.check(player->rotationYaw > yawBeforePadTurn + 0.1f, "camera turns after swiping out of the pad");
    harness.pushFinger(SDL_FINGERUP, padDragId, rawX(padOutX + 40), rawY(padOutY));
    harness.pump();

    // A look thumb and a HUD finger are independent gestures. The hotbar tap
    // must land while the camera keep turning, which is what the old
    // primary/secondary pointer split swallowed.
    harness.resetTouch();
    harness.layoutTouch();
    {
        const SDL_FingerID lookFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, lookFinger, harness.rawX(guiWidth / 2), harness.rawY(guiHeight / 2));
        harness.pump();
        harness.pushFinger(SDL_FINGERMOTION, lookFinger, harness.rawX(guiWidth / 2 + 40), harness.rawY(guiHeight / 2));
        harness.pump();
        const float lookYaw = player->rotationYaw;
        const int slotX = bar.x + 1 + 3 * 20 + 10;
        const int slotY = bar.y + bar.height / 2;
        const SDL_FingerID hudFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, hudFinger, harness.rawX(slotX), harness.rawY(slotY));
        harness.pump();
        harness.check(player->inventory->currentItem == 3, "a HUD finger selects a hotbar slot while another finger looks");
        harness.check(mc->touchControls.isLookPointer(), "the look finger keeps the camera gesture");
        harness.pushFinger(SDL_FINGERMOTION, lookFinger, harness.rawX(guiWidth / 2 + 80), harness.rawY(guiHeight / 2));
        harness.pump();
        harness.tickTouch();
        harness.check(player->rotationYaw > lookYaw + 0.5f, "the camera keeps turning after the HUD tap");
        harness.pushFinger(SDL_FINGERUP, hudFinger, harness.rawX(slotX), harness.rawY(slotY));
        harness.pump();
        harness.check(mc->touchControls.isLookPointer(), "releasing the HUD finger leaves the look finger active");
        harness.pushFinger(SDL_FINGERUP, lookFinger, harness.rawX(guiWidth / 2 + 80), harness.rawY(guiHeight / 2));
        harness.pump();
        harness.check(!mc->touchControls.hasPointer(), "the world gesture ends when both fingers are up");
        player->inventory->currentItem = heldSlotBeforeHotbarDrag;
    }

    // A second world finger must not steal or restart the camera gesture.
    harness.resetTouch();
    {
        const SDL_FingerID firstLook = harness.nextFinger++;
        const SDL_FingerID secondLook = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, firstLook, harness.rawX(guiWidth / 2), harness.rawY(guiHeight / 2));
        harness.pump();
        harness.pushFinger(SDL_FINGERDOWN, secondLook, harness.rawX(guiWidth / 2 + 60), harness.rawY(guiHeight / 2 + 60));
        harness.pump();
        const float yawBeforeSteal = player->rotationYaw;
        harness.pushFinger(SDL_FINGERMOTION, secondLook, harness.rawX(guiWidth / 2 + 140), harness.rawY(guiHeight / 2 + 60));
        harness.pump();
        harness.check(std::fabs(player->rotationYaw - yawBeforeSteal) < 0.001f, "a second world finger does not turn the camera");
        harness.checkNear(mc->touchControls.lookPointerX(), harness.toGuiX(harness.rawX(guiWidth / 2)), "the first world finger keeps the look gesture");
        harness.pushFinger(SDL_FINGERUP, secondLook, harness.rawX(guiWidth / 2 + 140), harness.rawY(guiHeight / 2 + 60));
        harness.pump();
        harness.checkNear(mc->touchControls.lookPointerX(), harness.toGuiX(harness.rawX(guiWidth / 2)), "releasing the extra finger keeps the original look owner");
        harness.pushFinger(SDL_FINGERUP, firstLook, harness.rawX(guiWidth / 2), harness.rawY(guiHeight / 2));
        harness.pump();
    }

    // Preset-settable switches must accept an exact value,
    // not only the cycling used by their menu buttons.
    // The movement pad and the camera are independent: a world finger that
    // starts a look gesture must not reset the pad another finger is holding.
    harness.resetTouch();
    harness.layoutTouch();
    {
        const RevisionEngine::TouchRect& forwardRect = mc->touchControls.getPadRect(RevisionEngine::TouchControls::PadButton::Forward);
        const int padX = harness.rawX(forwardRect.x + forwardRect.width / 2);
        const int padY = harness.rawY(forwardRect.y + forwardRect.height / 2);
        const SDL_FingerID padFinger = harness.nextFinger++;
        const SDL_FingerID lookFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, padFinger, padX, padY);
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchMoveForward > 0.5f, "pad forward is held before the camera finger arrives");
        harness.pushFinger(SDL_FINGERDOWN, lookFinger, harness.rawX(guiWidth / 2), harness.rawY(guiHeight / 2));
        harness.pump();
        mc->touchControls.applyMovement(*mc);
        harness.check(player->movementInput->touchMoveForward > 0.5f, "a second world finger does not clear the held pad");
        harness.pushFinger(SDL_FINGERMOTION, lookFinger, harness.rawX(guiWidth / 2 + 40), harness.rawY(guiHeight / 2));
        harness.pump();
        harness.tickTouch();
        harness.check(mc->touchControls.isLookPointer() && mc->touchControls.isPadPressed(RevisionEngine::TouchControls::PadButton::Forward), "pad and camera stay active together");
        harness.pushFinger(SDL_FINGERUP, lookFinger, harness.rawX(guiWidth / 2 + 40), harness.rawY(guiHeight / 2));
        harness.pump();
        harness.pushFinger(SDL_FINGERUP, padFinger, padX, padY);
        harness.pump();
    }

    // A second world finger cannot turn, but its short stationary press is
    // still a Pocket tap and must be registered on the first attempt.
    harness.resetTouch();
    {
        const SDL_FingerID cameraFinger = harness.nextFinger++;
        const SDL_FingerID tapFinger = harness.nextFinger++;
        harness.pushFinger(SDL_FINGERDOWN, cameraFinger, harness.rawX(guiWidth / 2), harness.rawY(guiHeight / 2));
        harness.pump();
        harness.pushFinger(SDL_FINGERDOWN, tapFinger, harness.rawX(guiWidth / 2 + 50), harness.rawY(guiHeight / 2 + 30));
        harness.pump();
        harness.pushFinger(SDL_FINGERUP, tapFinger, harness.rawX(guiWidth / 2 + 50), harness.rawY(guiHeight / 2 + 30));
        harness.pump();
        harness.check(mc->touchControls.pendingTap, "a second-finger tap is retained while the camera finger stays down");
        harness.tickTouch();
        harness.check(!mc->touchControls.pendingTap, "the second-finger tap is consumed on the next tick");
        harness.pushFinger(SDL_FINGERUP, cameraFinger, harness.rawX(guiWidth / 2), harness.rawY(guiHeight / 2));
        harness.pump();
    }

    settings->splitControls = true;
    settings->autoJump = true;
    settings->swapJumpSneak = true;
    settings->showSneak = false;
    settings->setOptionOrdinalValue(RevisionEngine::util::EnumOptions::SplitControls, 0);
    settings->setOptionOrdinalValue(RevisionEngine::util::EnumOptions::AutoJump, 0);
    settings->setOptionOrdinalValue(RevisionEngine::util::EnumOptions::SwapJumpSneak, 0);
    settings->setOptionOrdinalValue(RevisionEngine::util::EnumOptions::ShowSneak, 1);
    harness.check(!settings->splitControls, "presets can set Split Controls to an exact value");
    harness.check(!settings->autoJump, "presets can set Auto Jump to an exact value");
    harness.check(!settings->swapJumpSneak, "presets can set Swap Jump and Sneak to an exact value");
    harness.check(settings->showSneak, "presets can set Show Sneak to an exact value");

    // Touch-native platforms lock the desktop colour-pipeline options: the
    // value is ignored by every setter, which is what keeps a preset from
    // handing the touch renderer a configuration its menus cannot undo.
    {
        RevisionEngine::platform::AppPlatform::get().setTouchscreenOverride(true);
        settings->mipmapping = false;
        settings->brightness = 0.5f;
        settings->gammaSetting = 0.0f;
        settings->pixelDensity = 1.0f;
        settings->setOptionValue(RevisionEngine::util::EnumOptions::Mipmapping, 1);
        settings->setOptionOrdinalValue(RevisionEngine::util::EnumOptions::Mipmapping, 1);
        harness.check(!settings->mipmapping, "touch-native Mipmapping ignores buttons and presets");
        settings->setOptionFloatValue(RevisionEngine::util::EnumOptions::Brightness, 0.9f);
        harness.check(settings->brightness == 0.5f, "touch-native Brightness ignores sliders and presets");
        settings->setOptionFloatValue(RevisionEngine::util::EnumOptions::Gamma, 0.75f);
        harness.check(settings->gammaSetting == 0.75f, "touch-native Gamma stays adjustable");
        settings->gammaSetting = 0.0f;
        settings->setOptionFloatValue(RevisionEngine::util::EnumOptions::PixelDensity, 0.25f);
        harness.check(settings->pixelDensity == 1.0f, "touch-native Pixel Density ignores sliders and presets");
        RevisionEngine::platform::AppPlatform::get().clearTouchscreenOverride();
    }

    RevisionEngine::DataOutputBuffer clickOut;
    RevisionEngine::Packet102WindowClick splitPacket(0, 27, -9, false, nullptr, 0);
    splitPacket.writePacketData(clickOut);
    RevisionEngine::DataInputBuffer clickIn(clickOut.getData());
    RevisionEngine::Packet102WindowClick splitPacketIn;
    splitPacketIn.readPacketData(clickIn);
    harness.check(splitPacketIn.mouseClick == -9, "touch split click stays signed over the network packet");

    // Touch container interactions: tap-to-select/tap-to-place, occupied slots swap,
    // incompatible slots cancel, hold-to-split with a swipe, and the explicit close button.
    settings->touchscreen = true;
    mc->currentScreen = nullptr;
    player->inventory->setItemStack(nullptr);
    player->inventory->mainInventory[20] = new RevisionEngine::ItemStack(RevisionEngine::Item::arrow, 10);
    player->inventory->mainInventory[21] = new RevisionEngine::ItemStack(RevisionEngine::Item::bow, 1);
    player->inventory->mainInventory[22] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 4);
    player->inventory->mainInventory[23] = nullptr;
    player->inventory->mainInventory[24] = new RevisionEngine::ItemStack(RevisionEngine::Item::arrow, 3);
    player->inventory->mainInventory[25] = nullptr;
    player->inventory->mainInventory[26] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 10);
    player->inventory->mainInventory[27] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 10);
    player->inventory->mainInventory[28] = nullptr;

    RevisionEngine::GuiInventory* containerGui = new RevisionEngine::GuiInventory(player, true);
    containerGui->setWorldAndResolution(mc, harness.guiWidth(), harness.guiHeight());
    auto slotX = [&](int slotNumber)
    {
        RevisionEngine::Slot* slot = containerGui->inventorySlots->getSlot(slotNumber);
        return containerGui->guiLeft + slot->xDisplayPosition + 8;
    };
    auto slotY = [&](int slotNumber)
    {
        RevisionEngine::Slot* slot = containerGui->inventorySlots->getSlot(slotNumber);
        return containerGui->guiTop + slot->yDisplayPosition + 8;
    };
    auto tapSlot = [&](int slotNumber)
    {
        const int x = slotX(slotNumber);
        const int y = slotY(slotNumber);
        containerGui->mouseClicked(x, y, 0);
        containerGui->mouseMovedOrUp(x, y, 0);
    };

    tapSlot(20);
    tapSlot(21);
    harness.check(player->inventory->mainInventory[20] != nullptr && player->inventory->mainInventory[20]->itemID == RevisionEngine::Item::bow->shiftedIndex && player->inventory->mainInventory[20]->stackSize == 1, "touch tap moves the selected stack into an occupied slot");
    harness.check(player->inventory->mainInventory[21] != nullptr && player->inventory->mainInventory[21]->itemID == RevisionEngine::Item::arrow->shiftedIndex && player->inventory->mainInventory[21]->stackSize == 10, "touch tap swaps the occupied slot's stack back");

    tapSlot(22);
    std::this_thread::sleep_for(std::chrono::milliseconds(320));
    tapSlot(22);
    tapSlot(23);
    harness.check(player->inventory->mainInventory[22] != nullptr && player->inventory->mainInventory[22]->stackSize == 4 && player->inventory->mainInventory[23] == nullptr, "a later single tap on the selected item cancels the selection");

    tapSlot(24);
    tapSlot(5);
    tapSlot(25);
    harness.check(player->inventory->mainInventory[24] != nullptr && player->inventory->mainInventory[24]->stackSize == 3 && player->inventory->mainInventory[25] == nullptr && player->inventory->getItemStack() == nullptr, "an incompatible slot stops the selection entirely");

    // Dragging across slots must not move the item; that gesture now only
    // selects and the destination tap is what commits the move.
    containerGui->mouseClicked(slotX(26), slotY(26), 0);
    containerGui->mouseClickMove(slotX(25), slotY(25), 0, 0);
    containerGui->mouseMovedOrUp(slotX(25), slotY(25), 0);
    harness.check(player->inventory->mainInventory[26] != nullptr && player->inventory->mainInventory[26]->stackSize == 10 && player->inventory->mainInventory[25] == nullptr, "touch drag does not move the selected item");
    std::this_thread::sleep_for(std::chrono::milliseconds(320));
    tapSlot(26);

    const int splitX = slotX(27);
    const int splitY = slotY(27);
    containerGui->mouseClicked(splitX, splitY, 0);
    std::this_thread::sleep_for(std::chrono::milliseconds(450));
    containerGui->mouseClickMove(splitX, splitY, 0, 0);
    containerGui->mouseClickMove(splitX + 16, splitY, 0, 0);
    containerGui->mouseMovedOrUp(splitX + 16, splitY, 0);
    containerGui->mouseClicked(slotX(28), slotY(28), 0);
    containerGui->mouseMovedOrUp(slotX(28), slotY(28), 0);
    harness.check(player->inventory->mainInventory[27] != nullptr && player->inventory->mainInventory[27]->stackSize == 3, "hold-to-split leaves the unsplit remainder in the source slot");
    harness.check(player->inventory->mainInventory[28] != nullptr && player->inventory->mainInventory[28]->stackSize == 7, "swiping right while holding increases the split amount");

    // Same-item destinations merge up to the stack limit
    // and leave the overflow in the source slot.
    player->inventory->mainInventory[29] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 32);
    player->inventory->mainInventory[30] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 48);
    tapSlot(29);
    tapSlot(30);
    harness.check(player->inventory->mainInventory[30] != nullptr && player->inventory->mainInventory[30]->stackSize == 64 && player->inventory->mainInventory[29] != nullptr && player->inventory->mainInventory[29]->stackSize == 16, "same-item tap move transfers the maximum and leaves the overflow in the source");
    harness.check(containerGui->hasActiveTouchTransition(), "a successful tap move starts the touch transition animation");

    // A double tap below the stack limit gathers
    // matching inventory stacks into the selected slot.
    player->inventory->mainInventory[31] = new RevisionEngine::ItemStack(RevisionEngine::Item::redstone, 4);
    player->inventory->mainInventory[32] = new RevisionEngine::ItemStack(RevisionEngine::Item::redstone, 10);
    player->inventory->mainInventory[33] = new RevisionEngine::ItemStack(RevisionEngine::Item::redstone, 10);
    tapSlot(31);
    tapSlot(31);
    harness.check(player->inventory->mainInventory[31] != nullptr && player->inventory->mainInventory[31]->stackSize == 24 && player->inventory->mainInventory[32] == nullptr && player->inventory->mainInventory[33] == nullptr, "double tap gathers matching stacks into the selected stack");
    harness.check(containerGui->hasActiveTouchTransition(), "a double-tap gather starts the touch transition animation");

    player->inventory->mainInventory[31] = new RevisionEngine::ItemStack(RevisionEngine::Item::redstone, 60);
    player->inventory->mainInventory[32] = new RevisionEngine::ItemStack(RevisionEngine::Item::redstone, 10);
    tapSlot(31);
    tapSlot(31);
    harness.check(player->inventory->mainInventory[31] != nullptr && player->inventory->mainInventory[31]->stackSize == 64 && player->inventory->mainInventory[32] != nullptr && player->inventory->mainInventory[32]->stackSize == 6, "double tap fills only to the stack limit and leaves the donor excess behind");

    // With no matching stack, a double tap quick-moves
    // into the player's first available hotbar slot.
    for (int hotbar = 0; hotbar < 9; hotbar++)
    {
        player->inventory->mainInventory[hotbar] = nullptr;
    }
    player->inventory->mainInventory[34] = new RevisionEngine::ItemStack(RevisionEngine::Item::diamond, 1);
    tapSlot(34);
    tapSlot(34);
    harness.check(player->inventory->mainInventory[34] == nullptr && player->inventory->mainInventory[0] != nullptr && player->inventory->mainInventory[0]->itemID == RevisionEngine::Item::diamond->shiftedIndex && player->inventory->mainInventory[0]->stackSize == 1, "double tap without a matching stack prefers the player's hotbar");

    // A crafting result is not a normal source slot: SlotCrafting rejects
    // every incoming stack, but its output must still merge into a matching destination stack.
    player->inventory->mainInventory[5] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 60);
    containerGui->inventorySlots->getSlot(1)->putStack(new RevisionEngine::ItemStack(RevisionEngine::Block::planks, 1));
    containerGui->inventorySlots->getSlot(3)->putStack(new RevisionEngine::ItemStack(RevisionEngine::Block::planks, 1));
    RevisionEngine::ItemStack* craftResult = containerGui->inventorySlots->getSlot(0)->getStack();
    harness.check(craftResult != nullptr && craftResult->itemID == RevisionEngine::Item::stick->shiftedIndex && craftResult->stackSize == 4, "two vertical planks produce four sticks in the result slot");
    tapSlot(0);
    tapSlot(41);
    harness.check(player->inventory->mainInventory[5] != nullptr && player->inventory->mainInventory[5]->itemID == RevisionEngine::Item::stick->shiftedIndex && player->inventory->mainInventory[5]->stackSize == 64 && containerGui->inventorySlots->getSlot(0)->getStack() == nullptr && containerGui->inventorySlots->getSlot(1)->getStack() == nullptr && containerGui->inventorySlots->getSlot(3)->getStack() == nullptr, "crafting result merges onto a matching stack and consumes the grid");

    // Tapping outside the container while a stack is selected drops it
    // from the inventory instead of merely cancelling the selection.
    player->inventory->mainInventory[4] = new RevisionEngine::ItemStack(RevisionEngine::Item::diamond, 2);
    tapSlot(40);
    containerGui->mouseClicked(containerGui->guiLeft - 20, containerGui->guiTop - 20, 0);
    harness.check(player->inventory->mainInventory[4] == nullptr, "tapping outside the container drops the selected stack");

    mc->currentScreen = containerGui;
    containerGui->mouseClicked(containerGui->guiLeft + containerGui->xSize - 9, containerGui->guiTop + 8, 0);
    // Touch closes on release, so the press alone only arms the button.
    containerGui->mouseMovedOrUp(containerGui->guiLeft + containerGui->xSize - 9, containerGui->guiTop + 8, 0);
    harness.check(mc->currentScreen == nullptr, "the container close button closes the screen");
    if (mc->currentScreen == containerGui)
    {
        mc->currentScreen = nullptr;
    }
    delete containerGui;

    {
        // External container storage wins over the player inventory; if
        // every storage slot is full, the empty hotbar is the fallback.
        RevisionEngine::InventoryBasic chest("Chest", 9);
        RevisionEngine::GuiChest* chestGui = new RevisionEngine::GuiChest(player->inventory, &chest);
        chestGui->setWorldAndResolution(mc, harness.guiWidth(), harness.guiHeight());
        auto chestSlotX = [&](int slotNumber)
        {
            RevisionEngine::Slot* slot = chestGui->inventorySlots->getSlot(slotNumber);
            return chestGui->guiLeft + slot->xDisplayPosition + 8;
        };
        auto chestSlotY = [&](int slotNumber)
        {
            RevisionEngine::Slot* slot = chestGui->inventorySlots->getSlot(slotNumber);
            return chestGui->guiTop + slot->yDisplayPosition + 8;
        };
        auto chestTapSlot = [&](int slotNumber)
        {
            const int x = chestSlotX(slotNumber);
            const int y = chestSlotY(slotNumber);
            chestGui->mouseClicked(x, y, 0);
            chestGui->mouseMovedOrUp(x, y, 0);
        };

        player->inventory->mainInventory[35] = new RevisionEngine::ItemStack(RevisionEngine::Item::paper, 3);
        chestTapSlot(35);
        chestTapSlot(35);
        harness.check(chest.getStackInSlot(0) != nullptr && chest.getStackInSlot(0)->itemID == RevisionEngine::Item::paper->shiftedIndex && chest.getStackInSlot(0)->stackSize == 3 && player->inventory->mainInventory[35] == nullptr, "double tap quick-moves into external container storage first");
        harness.check(chestGui->hasActiveTouchTransition(), "container quick-move starts the touch transition animation");

        for (int i = 0; i < 9; i++)
        {
            chest.setInventorySlotContents(i, new RevisionEngine::ItemStack(RevisionEngine::Block::dirt, 64));
        }
        player->inventory->mainInventory[34] = new RevisionEngine::ItemStack(RevisionEngine::Item::paper, 3);
        chestTapSlot(34);
        chestTapSlot(34);
        harness.check(player->inventory->mainInventory[34] == nullptr && player->inventory->mainInventory[1] != nullptr && player->inventory->mainInventory[1]->itemID == RevisionEngine::Item::paper->shiftedIndex && player->inventory->mainInventory[1]->stackSize == 3, "a full external container falls back to an empty hotbar slot");

        delete chestGui;
        player->craftingInventory = player->inventorySlots;
    }

    // Closing a chest balances openChest/closeChest exactly once,
    // even when the screen is deleted after the close button has run.
    {
        CountingInventory countingChest;
        RevisionEngine::GuiChest* countingGui = new RevisionEngine::GuiChest(player->inventory, &countingChest);
        countingGui->setWorldAndResolution(mc, harness.guiWidth(), harness.guiHeight());
        harness.check(countingChest.opens == 1, "chest screen opens the chest state once");
        mc->currentScreen = countingGui;
        countingGui->mouseClicked(countingGui->guiLeft + countingGui->xSize - 9, countingGui->guiTop + 8, 0);
        countingGui->mouseMovedOrUp(countingGui->guiLeft + countingGui->xSize - 9, countingGui->guiTop + 8, 0);
        harness.check(mc->currentScreen == nullptr && countingChest.closes == 1, "chest close button closes the screen and chest state exactly once");
        if (mc->currentScreen == countingGui)
        {
            mc->currentScreen = nullptr;
        }
        delete countingGui;
    }

    {
        // A screen destroyed without an onGuiClosed callback (for example by
        // world teardown) must still release the chest's open state.
        CountingInventory countingChest;
        RevisionEngine::GuiChest* abandonedGui = new RevisionEngine::GuiChest(player->inventory, &countingChest);
        abandonedGui->setWorldAndResolution(mc, harness.guiWidth(), harness.guiHeight());
        harness.check(countingChest.opens == 1, "chest screen opens the chest state before teardown");
        delete abandonedGui;
        harness.check(countingChest.closes == 1, "destroying an unclosed chest screen still releases the chest state");
    }

    // Creative touch moves treat the catalog as an infinite source:
    // dropping a catalog item on the hotbar replaces that slot, dropping a
    // hotbar stack on the catalog does nothing, and a double tap on a hotbar
    // slot deletes that stack.
    {
        RevisionEngine::PlayerController* savedController = mc->playerController;
        RevisionEngine::PlayerControllerCreative* creativeController = new RevisionEngine::PlayerControllerCreative(mc);
        mc->playerController = creativeController;
        player->inventory->mainInventory[6] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 12);

        RevisionEngine::GuiContainerCreative* creativeGui = new RevisionEngine::GuiContainerCreative(player);
        creativeGui->setWorldAndResolution(mc, harness.guiWidth(), harness.guiHeight());
        mc->currentScreen = creativeGui;
        auto creativeSlotX = [&](int slotNumber)
        {
            RevisionEngine::Slot* slot = creativeGui->inventorySlots->getSlot(slotNumber);
            return creativeGui->guiLeft + slot->xDisplayPosition + 8;
        };
        auto creativeSlotY = [&](int slotNumber)
        {
            RevisionEngine::Slot* slot = creativeGui->inventorySlots->getSlot(slotNumber);
            return creativeGui->guiTop + slot->yDisplayPosition + 8;
        };
        auto tapCreativeSlot = [&](int slotNumber)
        {
            const int x = creativeSlotX(slotNumber);
            const int y = creativeSlotY(slotNumber);
            creativeGui->mouseClicked(x, y, 0);
            creativeGui->mouseMovedOrUp(x, y, 0);
        };

        RevisionEngine::ItemStack* catalogCobble = creativeGui->inventorySlots->getSlot(0)->getStack();
        harness.check(catalogCobble != nullptr && catalogCobble->itemID == RevisionEngine::Block::cobblestone->blockID, "creative catalog exposes cobblestone as an infinite source");

        tapCreativeSlot(0);
        tapCreativeSlot(78);
        harness.check(player->inventory->mainInventory[6] != nullptr && player->inventory->mainInventory[6]->itemID == RevisionEngine::Block::cobblestone->blockID && player->inventory->mainInventory[6]->stackSize == 1, "creative catalog tap replaces the destination hotbar slot");

        tapCreativeSlot(78);
        tapCreativeSlot(1);
        harness.check(player->inventory->mainInventory[6] != nullptr && player->inventory->mainInventory[6]->itemID == RevisionEngine::Block::cobblestone->blockID, "dragging a hotbar stack onto the creative catalog leaves the hotbar slot untouched");
        harness.check(creativeGui->inventorySlots->getSlot(1)->getStack() != nullptr, "the creative catalog remains populated after a hotbar drag");

        // A double tap on the hotbar slot is the delete gesture.
        tapCreativeSlot(78);
        tapCreativeSlot(78);
        harness.check(player->inventory->mainInventory[6] == nullptr, "double tapping a creative hotbar slot deletes that stack");

        // Deleting the very stack the player is using (itemInUse) must clear
        // that reference first: it used to keep pointing at the freed stack,
        // which crashed the next tick on Android.
        player->inventory->mainInventory[6] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 2);
        player->itemInUse = player->inventory->mainInventory[6];
        tapCreativeSlot(78);
        tapCreativeSlot(78);
        harness.check(player->inventory->mainInventory[6] == nullptr, "deleting the stack in use clears the hotbar slot");
        harness.check(player->itemInUse == nullptr, "deleting the stack in use clears itemInUse");

        mc->currentScreen = nullptr;
        delete creativeGui;
        mc->playerController = savedController;
        delete creativeController;
        player->craftingInventory = player->inventorySlots;
    }

    // The hotbar delete gesture belongs to the creative menu only.
    {
        harness.check(mc->playerController != nullptr && !mc->playerController->isInCreativeMode(), "the survival controller is active for the survival double-tap check");
        player->inventory->mainInventory[7] = new RevisionEngine::ItemStack(RevisionEngine::Item::stick, 3);
        RevisionEngine::GuiInventory* survivalGui = new RevisionEngine::GuiInventory(player);
        survivalGui->setWorldAndResolution(mc, harness.guiWidth(), harness.guiHeight());
        mc->currentScreen = survivalGui;
        RevisionEngine::Slot* hotbarSlot = nullptr;
        for (RevisionEngine::Slot* slot : survivalGui->inventorySlots->inventorySlots)
        {
            if (slot != nullptr && slot->inventory == player->inventory && slot->getSlotIndex() == 7)
            {
                hotbarSlot = slot;
                break;
            }
        }
        harness.check(hotbarSlot != nullptr, "the survival inventory exposes the hotbar slot");
        if (hotbarSlot != nullptr)
        {
            const int x = survivalGui->guiLeft + hotbarSlot->xDisplayPosition + 8;
            const int y = survivalGui->guiTop + hotbarSlot->yDisplayPosition + 8;
            survivalGui->mouseClicked(x, y, 0);
            survivalGui->mouseMovedOrUp(x, y, 0);
            survivalGui->mouseClicked(x, y, 0);
            survivalGui->mouseMovedOrUp(x, y, 0);
            harness.check(player->inventory->hasItem(RevisionEngine::Item::stick->shiftedIndex), "double tapping the hotbar outside the creative menu keeps the stack");
        }
        mc->currentScreen = nullptr;
        delete survivalGui;
        player->craftingInventory = player->inventorySlots;
    }

    std::printf("Touch harness: %d passed, %d failed\n", harness.passed, harness.failed);
    mc->window->destroy();
    if (harness.failed == 0)
    {
        std::printf("TOUCH_INPUT_HARNESS_PASS\n");
    }
    else
    {
        std::printf("TOUCH_INPUT_HARNESS_FAIL\n");
    }

    // The harness process terminates immediately; the deliberately leaked game
    // objects avoid running shutdown paths that assume a fully initialized renderer.
    return harness.failed == 0 ? 0 : 1;
}

} // namespace RevisionEngine::client

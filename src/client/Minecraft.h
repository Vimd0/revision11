#pragma once

#include "client/player/input/touchscreen/TouchControls.h"
#include "client/PixelCalc.h"
#include "client/Timer.h"

#include <array>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace RevisionEngine::platform
{
class Window;
}

namespace RevisionEngine
{
class ICommandSender;
class ServerCommandManager;
class LanServerManager;
class EffectRenderer;
class EntityCamera;
class EntityLiving;
class EntityPlayer;
class EntityRenderer;
class FontRenderer;
class GuiChat;
class GuiAchievement;
class GuiButton;
class GuiGameOver;
class GuiIngame;
class GuiIngameMenu;
class GuiMainMenu;
class GuiParticle;
class GuiScreen;
class IProgressUpdate;
class ISaveFormat;
class ISaveHandler;
class LoadingScreenRenderer;
class MouseHelper;
class OpenGlCapsChecker;
class PlayerController;
class RenderEngine;
class RenderGlobal;
class Session;
class ServerConfigurationManager;
class SoundManager;
class StatFileWriter;
class TexturePackList;
class World;
class WorldSettings;
}

namespace RevisionEngine::util
{
class GameSettings;
class MovingObjectPosition;
}

namespace RevisionEngine::client
{

class TouchInputHarness;
class Harness;

class Minecraft
{
public:
    Minecraft();
    ~Minecraft();

    Minecraft(const Minecraft&) = delete;
    Minecraft& operator=(const Minecraft&) = delete;

    static Minecraft* theMinecraft;

    static const char* const VERSION;

    static bool isGuiEnabled();
    static bool isFancyGraphicsEnabled();
    static bool isAmbientOcclusionEnabled();
    static bool isDebugInfoEnabled();

    bool init(int width, int height, const std::string& title);
    void stop();

    bool tick();
    void render(float partialTicks);

    bool running() const { return running_; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    float getRenderPartialTicks() const { return timer.renderPartialTicks; }

    void swapBuffers() const;
   
    void applyScreenBrightness() const;
    void markFrameRepainted() const { frameRepainted = true; }
    bool isWindowFocused() const;
    void getMousePosition(int& x, int& y) const;
    bool isMouseButtonDown(int button) const;
    int getMouseDWheel() const;

    bool hasController() const;
    bool isControllerActive() const;
    bool controllerInputActive() const;
    bool touchscreenUi() const;
    bool isControllerPointerActive() const { return isControllerActive() && currentScreen != nullptr; }
    float getControllerPointerX() const { return controllerPointerX; }
    float getControllerPointerY() const { return controllerPointerY; }

    bool useSplitControls() const;
    void drawControllerPointer(int mouseX, int mouseY);
    bool isControllerPointerClick() const { return controllerPointerClick; }

    std::string dataDir;

    bool isMultiplayerWorld();
    std::string shareToLAN(const std::string& gameMode, bool allowCommands);
    bool isIntegratedServerRunning() const;
    void toggleFullscreen();
    bool isFullScreen() const;

    void setVsyncEnabled(bool enabled);
    void resize(int w, int h);
    void onGraphicsContextRestored();
    void requestCameraScreenshot(RevisionEngine::EntityCamera* camera);

    void shutdown();

    void changeWorld1(RevisionEngine::World* world);

    bool lineIsCommand(const std::string& s);
    void runCommand(const std::string& line, RevisionEngine::ICommandSender* sender = nullptr);
    void broadcastChatMessage(const std::string& message);

    void requestClientDisconnect(const std::string& screenTitleKey, const std::string& detailKey, const std::vector<std::string>& detailArgs);
    void processPendingDisconnects();

    // Java 1.5.2 GuiScreen.isCtrlKeyDown / isShiftKeyDown equivalents.
    bool isCtrlKeyDown();
    bool isShiftKeyDown();


    RevisionEngine::EntityPlayer* findPlayerByName(const std::string& username);

    RevisionEngine::LanServerManager* getLanServer() const
    {
        return mcLanServer.get();
    }

    RevisionEngine::ServerConfigurationManager* getConfigurationManager() const
    {
        return serverConfigManager.get();
    }

    void setEnableProfiling(bool enable);
    bool isProfilingEnabled() const { return enableProfiling; }
    int getTickCounter() const { return ticksRan; }

    RevisionEngine::ServerCommandManager* getCommandManager() const
    {
        return commandManager.get();
    }

    std::string debugInfoRenders();
    std::string func_6262_n();
    std::string func_21002_o();
    std::string debugInfoEntities();

    RevisionEngine::ISaveFormat* getSaveLoader();

    void startWorld(const std::string& folderName, const std::string& worldName, RevisionEngine::WorldSettings* worldsettings);
    void changeWorld2(RevisionEngine::World* world, const std::string& message);
    void changeWorld(RevisionEngine::World* world, const std::string& message, RevisionEngine::EntityPlayer* entityplayer);
    void preloadWorld(const std::string& message);
    void respawn(bool flag, int dimension, bool copyInventory);
    void usePortal(int dimension);
    bool hideQuitButton;

    // Touch build/hold feedback
    float feedbackAlpha = -0.05f;
    TouchControls touchControls;
    TurnBuildInput turnBuild;

    std::string debug;
    util::GameSettings* gameSettings;
    RevisionEngine::TexturePackList* texturePackList;
    RevisionEngine::RenderEngine* renderEngine;
    RevisionEngine::FontRenderer* fontRenderer;
    RevisionEngine::FontRenderer* standardGalacticFontRenderer;
    RevisionEngine::RenderGlobal* renderGlobal;
    RevisionEngine::EntityRenderer* entityRenderer = nullptr;
    RevisionEngine::EffectRenderer* effectRenderer;
    RevisionEngine::World* theWorld;
    RevisionEngine::EntityPlayer* thePlayer;
    RevisionEngine::EntityLiving* renderViewEntity;
    RevisionEngine::PlayerController* playerController;
    RevisionEngine::StatFileWriter* statFileWriter;
    RevisionEngine::Session* session;
    RevisionEngine::MouseHelper* mouseHelper;
    util::MovingObjectPosition* objectMouseOver;

    int displayWidth;
    int displayHeight;
    bool inGameHasFocus;
    bool skipRenderWorld;
    bool isGamePaused;

    RevisionEngine::PixelCalc pixelCalc;
    RevisionEngine::PixelCalc pixelCalcUi;

    RevisionEngine::GuiScreen* currentScreen;
    RevisionEngine::GuiParticle* guiParticles;
    RevisionEngine::LoadingScreenRenderer* loadingScreen;
    RevisionEngine::OpenGlCapsChecker* glCapabilities;
    RevisionEngine::GuiIngame* ingameGUI;
    RevisionEngine::GuiAchievement* guiAchievement;
    RevisionEngine::SoundManager* sndManager;

    void installResource(const std::string& name, const std::filesystem::path& file);
    void onSoundOptionsChanged();
    void onRenderOptionsChanged();
    void updatePixelCalc();
    void refreshTextures();
    void displayInGameMenu();
    void displayGuiScreen(RevisionEngine::GuiScreen* screen);
    void setIngameFocus();
    void refreshTouchscreenInput(bool enteringTouchscreen = false);
    void touchBeginBreaking();
    void touchContinueHold();
    void touchStopBreaking();
    void touchTapWorld();
    void touchUseHeldItem();
    bool touchSwordAtBlock() const;
    void touchTapBlock();

private:
    enum CreativeClickState
    {
        CREATIVE_CLICK_INVALID = 0,
        CREATIVE_CLICK_INIT,
        CREATIVE_CLICK_MOVING,
        CREATIVE_CLICK_STOPPED,
        CREATIVE_CLICK_DISABLED,
        CREATIVE_CLICK_OLD_REPEAT
    };

    void releasePendingWorlds();

    void loadScreen();
    void scaledTessellator(int i, int j, int k, int l, int i1, int j1);
    void checkGLError(const char* label);
    void runTick();
    void setIngameNotInFocus();
    bool clickMouse(int i);
    void sendClickBlockToController(int i, bool flag);
    void clickMiddleMouseButton();
    void creativeModeHandleMouseClick(int button, bool buttonPressed);
    void pollMouseAndKeyboard();
    void pollController();
    void initControllerPointer();
    void controllerClickPointer();
    void releaseControllerBindings();
    void scaledToWindow(int gx, int gy, int& wx, int& wy) const;
    void tickTouchControls();
    void handleKeyboardInput(int lwjglKeyCode, const std::string& typedText);
    void forceReload();
    void screenshotListener();
    void capturePanorama(float partialTicks);
    void updateDebugProfilerName(int i);
    void displayDebugInfo(std::int64_t l);
    void updateApplicationIcon();

    util::Timer timer{20.0f};
    bool isTakingScreenshot;
    RevisionEngine::EntityCamera* pictureCamera = nullptr;
    RevisionEngine::EntityLiving* pictureCameraPreviousView = nullptr;
    bool pictureCameraPreviousHideGUI = false;
    bool panoramaRequested;
    int ticksRan;
    int leftClickCounter;
    int rightClickDelayTimer;
    int attackRepeatTimer;
    bool useKeyWasDown;
    bool touchUseHeld = false;
    int creativeClickRepeatState;
    float creativeRepeatX;
    float creativeRepeatY;
    float creativeRepeatZ;
    float creativeRepeatDX;
    float creativeRepeatDY;
    float creativeRepeatDZ;
    float creativeRepeatTolerance;
    int joinPlayerCounter;
    std::int64_t systemTime;
    std::array<std::int64_t, 512> frameTimes;
    std::array<std::int64_t, 512> tickTimes;
    int numRecordedFrameTimes;
    std::int64_t prevFrameTime;
    std::int64_t lastTickNanos;
    std::string debugProfilerName;
    bool enableProfiling;
    int fpsCounter;
    std::int64_t debugUpdateTime;
    std::array<bool, 512> prevKeys;
    std::array<bool, 8> prevMouseButtons;
    float controllerPointerX = 0.0f;
    float controllerPointerY = 0.0f;
    bool controllerPointerInitialized = false;
    bool controllerPointerClick = false;
    bool controllerBindingsHeld = false;
    bool controllerAttackHeld = false;
    bool controllerUseHeld = false;
    int controllerPreviewAnimDirection = 0;
    int controllerScrollDirection = 0;
    std::int64_t controllerScrollNextMs = 0;
    bool controllerSneakLatched = false;
    bool controllerScreenCursorHidden = false;
    std::int64_t controllerLastInputMs = 0;
    bool controllerScreenshotRequested = false;
    std::array<std::int64_t, 256> keyRepeatPressMs{};
    std::array<std::int64_t, 256> keyRepeatLastEmitMs{};
    std::array<std::string, 256> keyRepeatChar{};

    mutable bool frameRepainted = false;
    mutable unsigned int brightnessTexture = 0;
    mutable unsigned int brightnessProgram = 0;
    mutable int brightnessExponentLocation = -1;
    mutable int brightnessTextureWidth = 0;
    mutable int brightnessTextureHeight = 0;
    mutable int brightnessShaderState = 0;

    bool running_;
    int width;
    int height;
    std::unique_ptr<platform::Window> window;
    std::unique_ptr<RevisionEngine::ServerCommandManager> commandManager;
    std::unique_ptr<RevisionEngine::ServerConfigurationManager> serverConfigManager;
    RevisionEngine::ISaveFormat* saveLoader;
    RevisionEngine::ISaveHandler* saveHandler;
    std::unique_ptr<RevisionEngine::LanServerManager> mcLanServer;

    std::vector<RevisionEngine::World*> pendingWorldDelete;

    bool pendingDisconnect = false;
    std::string pendingScreenTitleKey;
    std::string pendingDetailKey;
    std::vector<std::string> pendingDetailArgs;

    int applicationIconIsDay = -1;

    friend class TouchInputHarness;
    friend class Harness;
};

} // namespace RevisionEngine::client


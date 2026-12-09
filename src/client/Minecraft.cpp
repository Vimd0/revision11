#include "client/Minecraft.h"

#include "util/WorldPreloadState.h"

#include "world/entity/item/EntityCamera.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/level/block/BlockGrass.h"
#include "client/particle/EffectRenderer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "client/renderer/entity/EntityRenderer.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/GuiScreen.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/GuiContainer.h"
#include "client/gui/screens/GuiChat.h"
#include "client/gui/screens/GuiSleepMP.h"
#include "client/gui/screens/GuiDisconnected.h"
#include "client/gui/screens/GuiMultiplayer.h"
#include "client/gui/screens/crafting/GuiCrafting.h"
#include "client/gui/screens/GuiAchievement.h"
#include "client/gui/screens/GuiIngame.h"
#include "client/gui/screens/GuiIngameMenu.h"
#include "client/gui/screens/GuiContainerCreative.h"
#include "client/gui/screens/GuiInventory.h"
#include "client/gui/screens/GuiGameOver.h"
#include "client/gui/screens/GuiMainMenu.h"
#include "client/gui/screens/GuiIntro.h"
#include "client/gui/screens/GuiParticle.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemMap.h"
#include "world/item/ItemSword.h"
#include "client/renderer/ItemRenderer.h"
#include "world/item/ItemStack.h"
#include "client/gui/LoadingScreenRenderer.h"
#include "client/model/ModelRenderer.h"
#include "client/MouseHelper.h"
#include "world/entity/player/MovementInputFromOptions.h"
#include "world/level/storage/NoSaveHandler.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/OpenGlCapsChecker.h"
#include "platform/AppPlatform.h"
#include "platform/GL.h"
#include "client/gamemode/PlayerController.h"
#include "client/gamemode/PlayerControllerSP.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderGlobal.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/gui/ScaledResolution.h"
#include "world/level/storage/SaveConverterMcRegion.h"
#include "client/ScreenShotHelper.h"
#include "client/Session.h"
#include "client/sound/SoundManager.h"
#include "locale/StatCollector.h"
#include "stats/StatFileWriter.h"
#include "stats/StatList.h"
#include "stats/StatStringFormatKeyInv.h"
#include "stats/Achievement.h"
#include "stats/AchievementList.h"
#include "locale/StringTranslate.h"
#include "client/renderer/Tessellator.h"
#include "client/skins/TexturePackList.h"
#include "world/level/World.h"
#include "world/level/WorldSettings.h"
#include "client/renderer/WorldRenderer.h"
#include "server/LanServerManager.h"
#include "server/ServerConfigurationManager.h"
#include "world/level/storage/SaveHandler.h"
#include "network/command/CommandBase.h"
#include "network/command/ServerCommandManager.h"
#include "network/NetServerHandler.h"
#include "world/level/storage/ISaveFormat.h"
#include "world/level/storage/ISaveHandler.h"
#include "client/particle/EffectRenderer.h"
#include "world/level/IChunkProvider.h"
#include "world/level/chunk/ChunkProviderLoadOrGenerate.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/level/EnumWorldSize.h"
#include "world/level/WorldInfo.h"
#include "world/entity/player/EntityOtherPlayerMP.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/EntityCreature.h"
#include "world/entity/EntityList.h"
#include "world/level/dimension/WorldProvider.h"
#include "world/level/dimension/Teleporter.h"
#include "client/renderer/ptexture/TextureLavaFX.h"
#include "client/renderer/ptexture/TextureWaterFX.h"
#include "client/renderer/ptexture/TexturePortalFX.h"
#include "client/renderer/ptexture/TextureCompassFX.h"
#include "client/renderer/ptexture/TextureWatchFX.h"
#include "client/renderer/ptexture/TextureWaterFlowFX.h"
#include "client/renderer/ptexture/TextureLavaFlowFX.h"
#include "client/renderer/ptexture/TextureFlamesFX.h"

#include "platform/GL.h"
#include "platform/Window.h"
#include "platform/AppPlatform.h"
#include "world/level/ColorizerFoliage.h"
#include "world/level/ColorizerGrass.h"
#include "world/level/ColorizerWater.h"
#include "client/GameSettings.h"
#include "client/KeyBinding.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Profiler.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shlobj.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#include <unistd.h>
#else
#include <unistd.h>
#endif

namespace RevisionEngine::client
{

namespace
{

std::filesystem::path defaultAppDataDir()
{
    return RevisionEngine::platform::appDataDir();
}

std::int64_t nowNanos()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

std::int64_t nowMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

int lwjglKeyFromSdlScancode(int scancode)
{
    switch (scancode)
{
    case 4: return 30;   // A
    case 5: return 48;   // B
    case 6: return 46;   // C
    case 7: return 32;   // D
    case 8: return 18;   // E
    case 9: return 33;   // F
    case 10: return 34;  // G
    case 11: return 35;  // H
    case 12: return 23;  // I
    case 13: return 36;  // J
    case 14: return 37;  // K
    case 15: return 38;  // L
    case 16: return 50;  // M
    case 17: return 49;  // N
    case 18: return 24;  // O
    case 19: return 25;  // P
    case 20: return 16;  // Q
    case 21: return 19;  // R
    case 22: return 31;  // S
    case 23: return 20;  // T
    case 24: return 22;  // U
    case 25: return 47;  // V
    case 26: return 17;  // W
    case 27: return 45;  // X
    case 28: return 21;  // Y
    case 29: return 44;  // Z
    case 30: return 2;   // 1
    case 31: return 3;   // 2
    case 32: return 4;   // 3
    case 33: return 5;   // 4
    case 34: return 6;   // 5
    case 35: return 7;   // 6
    case 36: return 8;   // 7
    case 37: return 9;   // 8
    case 38: return 10;  // 9
    case 39: return 11;  // 0
    case 40: return 28;  // ENTER
    case 41: return 1;   // ESCAPE
    case 42: return 14;  // BACKSPACE
    case 43: return 15;  // TAB
    case 44: return 57;  // SPACE
    case 45: return 12;  // MINUS
    case 46: return 13;  // EQUALS
    case 47: return 26;  // LBRACKET
    case 48: return 27;  // RBRACKET
    case 49: return 43;  // BACKSLASH
    case 51: return 39;  // SEMICOLON
    case 52: return 40;  // APOSTROPHE
    case 53: return 41;  // GRAVE
    case 54: return 51;  // COMMA
    case 55: return 52;  // PERIOD
    case 56: return 53;  // SLASH
    case 58: return 59;  // F1
    case 59: return 60;  // F2
    case 60: return 61;  // F3
    case 61: return 62;  // F4
    case 62: return 63;  // F5
    case 63: return 64;  // F6
    case 64: return 65;  // F7
    case 65: return 66;  // F8
    case 66: return 67;  // F9
    case 67: return 68;  // F10
    case 68: return 87;  // F11
    case 69: return 88;  // F12
    case 70: return 183; // PRINTSCREEN
    case 71: return 70;  // SCROLLLOCK
    case 72: return 69;  // PAUSE
    case 73: return 210; // INSERT
    case 74: return 199; // HOME
    case 75: return 201; // PAGEUP
    case 76: return 211; // DELETE
    case 77: return 207; // END
    case 78: return 209; // PAGEDOWN
    case 79: return 205; // RIGHT
    case 80: return 203; // LEFT
    case 81: return 208; // DOWN
    case 82: return 200; // UP
    case 224: return 29; // LCTRL
    case 225: return 42; // LSHIFT
    case 226: return 56; // LALT
    case 227: return 219; // LWIN
    case 228: return 157; // RCTRL
    case 229: return 54; // RSHIFT
    case 230: return 184; // RALT
    default: return -1;
    }
}

int sdlScancodeFromLwjglKey(int lwjglKeyCode)
{
    for (int scancode = 0; scancode < 256; scancode++)
    {
        if (lwjglKeyFromSdlScancode(scancode) == lwjglKeyCode)
        {
            return scancode;
        }
    }
    return -1;
}

} // namespace

Minecraft* Minecraft::theMinecraft = nullptr;
const char* const Minecraft::VERSION = "v1.0.0";

Minecraft::Minecraft() : running_(false), width(0), height(0), turnBuild(touchControls), gameSettings(nullptr), texturePackList(nullptr), renderEngine(nullptr), fontRenderer(nullptr), theWorld(nullptr), thePlayer(nullptr), renderViewEntity(nullptr), renderGlobal(nullptr), effectRenderer(nullptr), playerController(nullptr), statFileWriter(nullptr), session(nullptr), mouseHelper(nullptr), objectMouseOver(nullptr), displayWidth(0), displayHeight(0), inGameHasFocus(false), skipRenderWorld(false), currentScreen(nullptr), guiParticles(nullptr), loadingScreen(nullptr), glCapabilities(nullptr), ingameGUI(nullptr), guiAchievement(nullptr), sndManager(nullptr), hideQuitButton(false), isGamePaused(false), isTakingScreenshot(false), panoramaRequested(false), leftClickCounter(0), rightClickDelayTimer(0), attackRepeatTimer(0), useKeyWasDown(false), creativeClickRepeatState(0), creativeRepeatX(0.0f), creativeRepeatY(0.0f), creativeRepeatZ(0.0f), creativeRepeatDX(0.0f), creativeRepeatDY(0.0f), creativeRepeatDZ(0.0f), creativeRepeatTolerance(0.0f), frameTimes{}, tickTimes{}, numRecordedFrameTimes(0), prevFrameTime(-1), lastTickNanos(0), debugProfilerName("root"), enableProfiling(false), debug(""), fpsCounter(0), debugUpdateTime(0), saveLoader(nullptr), saveHandler(nullptr), prevKeys{}, prevMouseButtons{}, window(std::make_unique<platform::Window>())
{
    theMinecraft = this;
    commandManager = std::make_unique<ServerCommandManager>();
    ServerCommandManager::setInstance(commandManager.get());
    CommandBase::setPlayerResolver([this](const std::string& username)
        {
            return findPlayerByName(username);
        });
    // Java ServerCommandManager.notifyAdmins: relay feedback to every other
    // commands-allowed player as a gray italic [sender: message] line, and
    // log it for the host console. flags&1 (CommandGameMode) suppresses the
    // sender's own echo, handled in CommandBase.
    CommandBase::setAdminNotifier([this](ICommandSender* isender, const std::string& message, int flags)
        {
            (void)flags;
            const std::string senderName = isender != nullptr ? isender->getCommandSenderName() : "";
            // EnumChatFormatting.GRAY + ITALIC = §7§o.
            const std::string formatted = std::string("\247\067\247o[") + senderName + ": " + message + "]";
            if (mcLanServer != nullptr && mcLanServer->isRunning())
            {
                mcLanServer->forEachOtherHandler(nullptr, [this, &isender, &formatted](NetServerHandler* handler)
                    {
                        if (handler != nullptr && handler != dynamic_cast<NetServerHandler*>(isender) &&
                            handler->getPlayerEntity() != nullptr &&
                            (serverConfigManager == nullptr || serverConfigManager->areCommandsAllowed(handler->getPlayerEntity()->username)))
                        {
                            handler->sendChatToPlayer(formatted);
                        }
                    });
                if (isender != dynamic_cast<ICommandSender*>(mcLanServer->getHostPlayer()) && mcLanServer->getHostPlayer() != nullptr &&
                    (serverConfigManager == nullptr || serverConfigManager->areCommandsAllowed(mcLanServer->getHostPlayer()->username)))
                {
                    mcLanServer->printToHostChat(formatted);
                }
            }
            else if (thePlayer != nullptr && isender != dynamic_cast<ICommandSender*>(thePlayer))
            {
                thePlayer->addChatMessage(formatted);
            }
        });
}

Minecraft::~Minecraft()
{
    theMinecraft = nullptr;
    stop();
    CommandBase::setPlayerResolver({});
    CommandBase::setAdminNotifier({});
    ServerCommandManager::setInstance(nullptr);
    commandManager.reset();
}

bool Minecraft::isGuiEnabled()
{
    return theMinecraft == nullptr || !theMinecraft->gameSettings->hideGUI;
}

bool Minecraft::isFancyGraphicsEnabled()
{
    return theMinecraft != nullptr && theMinecraft->gameSettings->fancyGraphics;
}

bool Minecraft::isAmbientOcclusionEnabled()
{
    return theMinecraft != nullptr && theMinecraft->gameSettings->ambientOcclusion != 0;
}

bool Minecraft::isDebugInfoEnabled()
{
    return theMinecraft != nullptr && theMinecraft->gameSettings->showDebugInfo;
}

bool Minecraft::init(int initWidth, int initHeight, const std::string& title)
{
    width = initWidth;
    height = initHeight;

    if (!window->init(width, height, title))
    {
        std::fprintf(stderr, "Minecraft: failed to create window\n");
        return false;
    }
    displayWidth = width;
    displayHeight = height;

    const char* glVersion = glGetString(7938);
    const char* glslVersion = glGetString(35724);
    REV11_LOG_DEBUG("OpenGL: %s\n", glVersion != nullptr ? glVersion : "unknown");
    REV11_LOG_DEBUG("GLSL: %s\n", glslVersion != nullptr ? glslVersion : "unknown");
    try
    {
        // TexturePackList, RenderEngine, FontRenderer, language + colorizers.
        RevisionEngine::OpenGlHelper::initializeTextures();
        const std::filesystem::path appDir = defaultAppDataDir();
        dataDir = appDir.string();
        gameSettings = new util::GameSettings(this, appDir);
        updatePixelCalc();
        texturePackList = new RevisionEngine::TexturePackList(this, appDir);
        renderEngine = new RevisionEngine::RenderEngine(texturePackList, gameSettings);
        loadScreen();
        fontRenderer = new RevisionEngine::FontRenderer(gameSettings, "/font/default.png", renderEngine, false);
        standardGalacticFontRenderer = new RevisionEngine::FontRenderer(gameSettings, "/font/alternate.png", renderEngine, false);
        if (!gameSettings->language.empty())
        {
            RevisionEngine::StringTranslate::getInstance()->func_44023_a(gameSettings->language);
            fontRenderer->func_44032_a(RevisionEngine::StringTranslate::getInstance()->func_46110_d());
            fontRenderer->func_46123_b(RevisionEngine::StringTranslate::func_46109_d(gameSettings->language));
        }
        util::ColorizerWater::setWaterBiomeColorizer(renderEngine->getTextureContents("/misc/watercolor.png"));
        util::ColorizerGrass::setGrassBiomeColorizer(renderEngine->getTextureContents("/misc/grasscolor.png"));
        util::ColorizerFoliage::getFoilageBiomeColorizer(renderEngine->getTextureContents("/misc/foliagecolor.png"));
        loadScreen();
        // Java startGame: after GameSettings load, fullscreen is honored and
        // vsync is applied before the first frame.
        if (gameSettings->isFullScreen() && !window->isFullscreen())
        {
            toggleFullscreen();
        }
        gameSettings->toggleVsync();
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "Minecraft: failed to set up the render foundation: %s\n", e.what());
        delete fontRenderer;
        delete standardGalacticFontRenderer;
        delete renderEngine;
        delete texturePackList;
        delete gameSettings;
        fontRenderer = nullptr;
        standardGalacticFontRenderer = nullptr;
        renderEngine = nullptr;
        texturePackList = nullptr;
        gameSettings = nullptr;
        window->destroy();
        return false;
    }

    // render stack assumes (textures, depth/alpha tests, face culling).
    const std::filesystem::path savesDir = defaultAppDataDir() / "saves";
    saveLoader = new RevisionEngine::SaveConverterMcRegion(savesDir);
    checkGLError("Pre startup");
    glEnable(3553);
    glShadeModel(7425);
    glClearDepth(1.0);
    glEnable(2929);
    glDepthFunc(515);
    glEnable(3008);
    glAlphaFunc(516, 0.1f);
    glCullFace(1029);
    glMatrixMode(5889);
    glLoadIdentity();
    glMatrixMode(5888);
    glLoadIdentity();
    checkGLError("Startup");
    glCapabilities = new RevisionEngine::OpenGlCapsChecker();
    // already handled above): EntityRenderer + RenderManager.itemRenderer,
    // Session/StatFileWriter, MouseHelper, RenderGlobal. The world is NOT
    // created here — the player starts at the main menu and creates a world
    // through the GuiSelectWorld flow (or startTestWorld for testing).
    entityRenderer = new RevisionEngine::EntityRenderer(this);
    RevisionEngine::RenderManager::getInstance()->itemRenderer = new RevisionEngine::ItemRenderer(this);
    loadingScreen = new RevisionEngine::LoadingScreenRenderer(this);
    guiParticles = new RevisionEngine::GuiParticle(this);
    ingameGUI = new RevisionEngine::GuiIngame(this);
    guiAchievement = new RevisionEngine::GuiAchievement(this);
    // Session before startGame() runs. There is no account system, so the name
    // is whatever `username` says in options.txt ("Steve" by default). It is
    // used for the in-game name, the stats file (via StatFileWriter), the chat
    // tag and the multiplayer handshake, so the session must exist before the player is created.
    session = new RevisionEngine::Session(gameSettings->username, "");
    statFileWriter = new RevisionEngine::StatFileWriter(session, defaultAppDataDir().string());
    // new StatStringFormatKeyInv(this))`. Func_27374_a() has already run (via
    // StatList::initStats at Item init), so openInventory is populated.
    RevisionEngine::AchievementList::openInventory->setStatStringFormatter(new RevisionEngine::StatStringFormatKeyInv(this));
    mouseHelper = new RevisionEngine::MouseHelper(window.get());
    renderGlobal = new RevisionEngine::RenderGlobal(this, renderEngine);
    effectRenderer = new RevisionEngine::EffectRenderer(nullptr, renderEngine);
    playerController = new RevisionEngine::PlayerControllerSP(this);

    sndManager = new RevisionEngine::SoundManager();
    sndManager->loadSoundSettings(gameSettings);
    REV11_LOG_DEBUG("SoundManager: initialized %d sounds loaded\n", sndManager->getTotalSoundCount());

    // Dynamic texture effects
    renderEngine->registerTextureFX(new RevisionEngine::TextureLavaFX());
    renderEngine->registerTextureFX(new RevisionEngine::TextureWaterFX());
    renderEngine->registerTextureFX(new RevisionEngine::TexturePortalFX());
    renderEngine->registerTextureFX(new RevisionEngine::TextureCompassFX(this));
    renderEngine->registerTextureFX(new RevisionEngine::TextureWatchFX(this));
    renderEngine->registerTextureFX(new RevisionEngine::TextureWaterFlowFX());
    renderEngine->registerTextureFX(new RevisionEngine::TextureLavaFlowFX());
    renderEngine->registerTextureFX(new RevisionEngine::TextureFlamesFX(0));
    renderEngine->registerTextureFX(new RevisionEngine::TextureFlamesFX(1));

    checkGLError("Post startup");

    // Android can hand a fresh launch in a preserved process a brand-new EGL
    // context. The entity models live in RenderManager's statics, so their
    // compiled display lists outlive the context they were made in: without
    // this the player and every mob came back distorted or invisible after
    // leaving with "Quit Game" and reopening the application.
    RevisionEngine::ModelRenderer::invalidateDisplayLists();

    running_ = true;

    // Start intro sequence.
    displayGuiScreen(new RevisionEngine::GuiIntro());
    return true;
}

void Minecraft::scaledTessellator(int i, int j, int k, int l, int i1, int j1)
{
    const float f = 0.00390625f;
    const float f1 = 0.00390625f;
    RevisionEngine::Tessellator& tessellator = RevisionEngine::Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(i + 0.0, j + j1, 0.0, static_cast<float>(k) * f, static_cast<float>(l + j1) * f1);
    tessellator.addVertexWithUV(i + i1, j + j1, 0.0, static_cast<float>(k + i1) * f, static_cast<float>(l + j1) * f1);
    tessellator.addVertexWithUV(i + i1, j + 0.0, 0.0, static_cast<float>(k + i1) * f, static_cast<float>(l) * f1);
    tessellator.addVertexWithUV(i + 0.0, j + 0.0, 0.0, static_cast<float>(k) * f, static_cast<float>(l) * f1);
    tessellator.draw();
}

void Minecraft::loadScreen()
{
    RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(16640);
    glMatrixMode(5889);
    glLoadIdentity();
    glOrtho(0.0, scaledresolution.scaledWidthD, scaledresolution.scaledHeightD, 0.0, 1000.0, 3000.0);
    glMatrixMode(5888);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -2000.0f);
    glViewport(0, 0, displayWidth, displayHeight);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glDisable(2896);
    glDisable(2912);
    window->swapBuffers();
}

void Minecraft::checkGLError(const char* label)
{
    const GLBuint error = glGetError();
    if (error != 0)
    {
        std::fprintf(stderr, "########## GL ERROR ##########\n");
        std::fprintf(stderr, "@ %s\n", label);
        std::fprintf(stderr, "%u: unknown error\n", error);
    }
}

void Minecraft::displayInGameMenu()
{
    // guards with currentScreen != null to avoid stacking screens.
    if (currentScreen != nullptr)
    {
        return;
    }
    displayGuiScreen(new RevisionEngine::GuiIngameMenu());
}

void Minecraft::shutdown()
{
    running_ = false;
}

void Minecraft::changeWorld1(RevisionEngine::World* world)
{
    // In Java this simply delegates to changeWorld2(world, "").
    // We keep the multiplayer disconnect here since it must happen
    // BEFORE saveWorldIndirectly sends its final packets.
    if (world == nullptr && theWorld != nullptr && theWorld->multiplayerWorld)
    {
        theWorld->sendQuittingDisconnectingPacket();
    }
    changeWorld2(world, "");
}

bool Minecraft::lineIsCommand(const std::string& s)
{
    // A chat line is a command when it starts with '/'.
    const auto first = s.find_first_not_of(" \t\r\n");
    return first != std::string::npos && s[first] == '/';
}

void Minecraft::runCommand(const std::string& line, RevisionEngine::ICommandSender* sender)
{
    if (commandManager == nullptr || theMinecraft == nullptr)
    {
        return;
    }
    RevisionEngine::ICommandSender* resolved = sender;
    if (resolved == nullptr && thePlayer != nullptr)
    {
        resolved = dynamic_cast<RevisionEngine::ICommandSender*>(thePlayer);
    }
    if (resolved != nullptr)
    {
        commandManager->executeCommand(resolved, line);
    }
}

bool Minecraft::isCtrlKeyDown()
{
    // Java Keyboard.areKeyDown / GuiScreen.isCtrlKeyDown: either ctrl key.
    return window->isKeyPressed(224) || window->isKeyPressed(228) || window->isKeyPressed(29) || window->isKeyPressed(157);
}

bool Minecraft::isShiftKeyDown()
{
    return window->isKeyPressed(225) || window->isKeyPressed(229) || window->isKeyPressed(42) || window->isKeyPressed(54);
}

void Minecraft::broadcastChatMessage(const std::string& message)
{
    if (ingameGUI != nullptr)
    {
        ingameGUI->addChatMessage(message);
    }
    if (mcLanServer != nullptr && mcLanServer->isRunning())
    {
        mcLanServer->broadcastChat(message);
    }
}

RevisionEngine::EntityPlayer* Minecraft::findPlayerByName(const std::string& username)
{
    if (thePlayer != nullptr && thePlayer->username == username)
    {
        return thePlayer;
    }
    if (mcLanServer != nullptr && mcLanServer->isRunning())
    {
        RevisionEngine::EntityPlayer* found = nullptr;
        RevisionEngine::EntityOtherPlayerMP* otherPlayer = nullptr;
        mcLanServer->forEachHandler([&found, &otherPlayer, &username](RevisionEngine::NetServerHandler* handler)
            {
                if (found == nullptr && handler->isInWorld() && handler->getUsername() == username)
                {
                    otherPlayer = handler->getPlayerEntity();
                    found = otherPlayer;
                }
            });
        if (found != nullptr)
        {
            return found;
        }
    }
    return nullptr;
}

std::string Minecraft::debugInfoRenders()
{
    return renderGlobal != nullptr ? renderGlobal->getDebugInfoRenders() : "";
}

std::string Minecraft::func_6262_n()
{
    return renderGlobal != nullptr ? renderGlobal->getDebugInfoEntities() : "";
}

std::string Minecraft::func_21002_o()
{
    return theWorld != nullptr ? theWorld->func_21119_g() : "";
}

std::string Minecraft::debugInfoEntities()
{
    std::string s = "P: ";
    s += effectRenderer != nullptr ? effectRenderer->getStatistics() : "0";
    s += ". T: ";
    s += theWorld != nullptr ? theWorld->getDebugLoadedEntities() : "0";
    return s;
}

RevisionEngine::ISaveFormat* Minecraft::getSaveLoader()
{
    return saveLoader;
}

void Minecraft::startWorld(const std::string& folderName, const std::string& worldName, RevisionEngine::WorldSettings* worldsettings)
{
    changeWorld1(nullptr);
    // Milestone logging: if entry stalls on a device, the last [world] line
    // says whether it stopped in world construction or in preloading.
    RevisionEngine::platform::logMessage("[world] startWorld folder='%s' name='%s' new=%d oldFormat=%d\n",
        folderName.c_str(), worldName.c_str(), worldsettings != nullptr ? 1 : 0,
        saveLoader != nullptr && saveLoader->isOldMapFormat(folderName) ? 1 : 0);

    if (saveLoader != nullptr && saveLoader->isOldMapFormat(folderName))
    {
        // The McRegion converter is not ported. Bailing out here used to leave
        // the loading screen without a world at all, which looked like the game
        // hanging. Load the world directly instead: unknown chunk data is
        // skipped and regenerated by the chunk loader.
        std::fprintf(stderr, "World %s is in an old map format; loading it without conversion\n", folderName.c_str());
    }
    {
        if (loadingScreen != nullptr)
        {
            loadingScreen->printText(RevisionEngine::StatCollector::translateToLocal("menu.switchingLevel"));
            loadingScreen->displayLoadingString("");
        }
        RevisionEngine::ISaveHandler* isavehandler = saveLoader->getSaveLoader(folderName, false);
        saveHandler = isavehandler;
        RevisionEngine::World* world = nullptr;
        if (worldsettings != nullptr)
        {
            // New world with settings (GuiCreateWorld)
            world = new RevisionEngine::World(isavehandler, worldName, worldsettings);
        }
        else
        {
            // Loading existing world (GuiSelectWorld)
            world = new RevisionEngine::World(isavehandler, worldName, new RevisionEngine::WorldSettings(0LL, 0, false, false, RevisionEngine::EnumWorldType::DEFAULT));
        }
        if (world->isNewWorld)
        {
            changeWorld2(world, RevisionEngine::StatCollector::translateToLocal("menu.generatingLevel"));
        }
        else
        {
            changeWorld2(world, RevisionEngine::StatCollector::translateToLocal("menu.loadingLevel"));
        }
    }
}

void Minecraft::changeWorld2(RevisionEngine::World* world, const std::string& message)
{
    changeWorld(world, message, nullptr);
}

void Minecraft::changeWorld(RevisionEngine::World* world, const std::string& message, RevisionEngine::EntityPlayer* entityplayer)
{
    if (statFileWriter != nullptr)
    {
        statFileWriter->func_27175_b();
        statFileWriter->syncStats();
    }
    renderViewEntity = nullptr;
    if (loadingScreen != nullptr)
    {
        loadingScreen->printText(message);
        loadingScreen->displayLoadingString("");
    }
    if (theWorld != nullptr)
    {
        theWorld->saveWorldIndirectly(loadingScreen);
    }
    if (sndManager != nullptr)
    {
        sndManager->playStreaming("", 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    // Console 2D panorama: latch the day/night variant when leaving a world.
    if (theWorld != nullptr)
    {
        GuiScreen::setPanoramaNight(!theWorld->isDaytime());
    }
    // Save the old world pointer so we can free it after the assignment.
    RevisionEngine::World* oldWorld = theWorld;
    theWorld = world;
    if (world != nullptr)
    {
        GuiScreen::setPanoramaNight(!world->isDaytime());

        if (!world->multiplayerWorld && world->getWorldInfo() != nullptr)
        {
            const bool wantCreative = world->getWorldInfo()->getGameType() == 1;
            const bool haveCreative = dynamic_cast<RevisionEngine::PlayerControllerCreative*>(playerController) != nullptr;
            if (wantCreative && !haveCreative)
            {
                delete playerController;
                playerController = new RevisionEngine::PlayerControllerCreative(this);
            }
            else if (!wantCreative && haveCreative)
            {
                delete playerController;
                playerController = new RevisionEngine::PlayerControllerSP(this);
            }
        }

        if (playerController != nullptr)
        {
            playerController->onWorldChange(world);
        }
        if (!isMultiplayerWorld())
        {
            if (entityplayer == nullptr)
            {
                // deferred: thePlayer = world->func_4085_a(EntityPlayerSP.class)
            }
        }
        else if (thePlayer != nullptr)
        {
            thePlayer->preparePlayerToSpawn();
            if (world != nullptr)
            {
                world->spawnEntityInWorld(thePlayer);
            }
        }
        if (!world->multiplayerWorld)
        {
            preloadWorld(message);
        }
        if (thePlayer == nullptr)
        {
            RevisionEngine::EntityPlayerSP* player = static_cast<RevisionEngine::EntityPlayerSP*>(playerController->createPlayer(world));
            thePlayer = player;
            thePlayer->preparePlayerToSpawn();
            playerController->flipPlayer(thePlayer);
        }
        {
            RevisionEngine::EntityPlayerSP* esp = static_cast<RevisionEngine::EntityPlayerSP*>(thePlayer);
            delete esp->movementInput;
            esp->movementInput = new RevisionEngine::MovementInputFromOptions(gameSettings);
        }
        if (renderGlobal != nullptr)
        {
            renderGlobal->changeWorld(world);
        }
        if (effectRenderer != nullptr)
        {
            effectRenderer->clearEffects(world);
        }
        world->spawnPlayerWithLoadedChunks(thePlayer);
        RevisionEngine::platform::logMessage("[world] player spawned\n");
        playerController->func_6473_b(thePlayer);
        // Console worlds start with a map in the first main inventory.
        if (world->isNewWorld && thePlayer != nullptr && world->getWorldInfo() != nullptr && world->getWorldInfo()->getWorldSize() == RevisionEngine::EnumWorldSize::CONSOLE)
        {
            RevisionEngine::ItemStack* mapStack = new RevisionEngine::ItemStack(RevisionEngine::Item::map);
            RevisionEngine::Item::map->onCreated(mapStack, world, thePlayer);
            thePlayer->inventory->setInventorySlotContents(9, mapStack);
        }
        if (world->isNewWorld)
        {
            world->saveWorldIndirectly(loadingScreen);
        }
        renderViewEntity = thePlayer;
        RevisionEngine::platform::logMessage("[world] world ready dimension=%d\n", world->getWorldInfo() != nullptr ? world->getWorldInfo()->getDimension() : 0);
        if (oldWorld != nullptr && oldWorld != world && !oldWorld->multiplayerWorld)
        {
            pendingWorldDelete.push_back(oldWorld);
        }
    }
    else
    {
        // Quitting to title — Java relies on GC for cleanup; we must
        // explicitly free the World, Player, and SaveHandler objects.
        if (saveLoader != nullptr)
        {
            saveLoader->flushCache();
        }
        // Stop hosting BEFORE freeing the world: remote clients reference it.
        if (mcLanServer != nullptr)
        {
            mcLanServer->terminate();
            mcLanServer.reset();
        }
        // Detach RenderGlobal from the old World BEFORE freeing it: worldObj
        // still points at oldWorld until changeWorld runs, and its
        // removeWorldAccess must not touch a freed worldAccesses container.
        if (renderGlobal != nullptr)
        {
            renderGlobal->changeWorld(nullptr);
        }
        delete oldWorld;
        if (renderViewEntity != thePlayer)
        {
            delete renderViewEntity;
        }
        renderViewEntity = nullptr;
        delete thePlayer;
        thePlayer = nullptr;
        delete saveHandler;
        saveHandler = nullptr;
    }
    systemTime = 0L;
}

void Minecraft::releasePendingWorlds()
{
    for (RevisionEngine::World* world : pendingWorldDelete)
    {
        if (world != nullptr && world != theWorld)
        {
            delete world;
        }
    }
    pendingWorldDelete.clear();
}

void Minecraft::preloadWorld(const std::string& message)
{
    if (loadingScreen == nullptr)
    {
        return;
    }
    RevisionEngine::util::worldPreloadActive.store(true);
    loadingScreen->printText(message);
    loadingScreen->displayLoadingString(RevisionEngine::StatCollector::translateToLocal("menu.generatingTerrain"));
    // Java uses the character literal '\200', which is octal for 128 blocks
    // (17x17 chunk pre-generation around spawn).
    int radius = 128;
    if (playerController != nullptr && playerController->func_35643_e())
    {
        radius = 64; // '@' for creative mode
    }
    int totalChunks = 0;
    int chunksPerAxis = (radius * 2) / 16 + 1;
    int totalChunkCount = chunksPerAxis * chunksPerAxis;
    RevisionEngine::ChunkCoordinates spawn = theWorld->getSpawnPoint();
    if (thePlayer != nullptr)
    {
        spawn.posX = static_cast<int>(thePlayer->posX);
        spawn.posZ = static_cast<int>(thePlayer->posZ);
    }
    RevisionEngine::platform::logMessage("[world] preload begin spawn=%d,%d chunk=%d,%d radius=%d chunks=%d\n",
        spawn.posX, spawn.posZ, spawn.posX >> 4, spawn.posZ >> 4, radius, totalChunkCount);
    for (int x = -radius; x <= radius; x += 16)
    {
        for (int z = -radius; z <= radius; z += 16)
        {
            if (loadingScreen != nullptr)
            {
                loadingScreen->setLoadingProgress((totalChunks++ * 100) / totalChunkCount);
            }
            // A finite map has nothing to preload outside its border; asking
            // for those columns only built throw-away continuation chunks.
            if (theWorld->isFiniteWorld() && !theWorld->isWithinWorldBounds(spawn.posX + x, spawn.posZ + z))
            {
                continue;
            }
            theWorld->getBlockId(spawn.posX + x, 64, spawn.posZ + z);
            if ((totalChunks & 63) == 0)
            {
                REV11_LOG_DEBUG("[world] preload %d/%d at %d,%d\n", totalChunks, totalChunkCount, spawn.posX + x, spawn.posZ + z);
            }
            if (playerController != nullptr && playerController->func_35643_e())
            {
                continue;
            }
            while (theWorld->updatingLighting())
{
            }
        }
    }
    if (playerController == nullptr || !playerController->func_35643_e())
    {
        if (loadingScreen != nullptr)
        {
            loadingScreen->displayLoadingString(RevisionEngine::StatCollector::translateToLocal("menu.simulating"));
        }
        theWorld->dropOldChunks();
    }
    RevisionEngine::util::worldPreloadActive.store(false);
    RevisionEngine::platform::logMessage("[world] preload done %d chunks\n", totalChunkCount);
}

void Minecraft::respawn(bool flag, int dimension, bool copyInventory)
{
    // Called from EntityPlayerSP.respawnPlayer() with (false, 0, false).
    if (!theWorld->multiplayerWorld && !theWorld->worldProvider->canRespawnHere())
    {
        usePortal(0);
    }
    RevisionEngine::ChunkCoordinates* bedSpawn = nullptr;
    RevisionEngine::ChunkCoordinates spawnCoords;
    bool useBedSpawn = false;
    if (thePlayer != nullptr && !flag)
    {
        bedSpawn = thePlayer->getPlayerSpawnCoordinate();
        if (bedSpawn != nullptr)
        {
            RevisionEngine::ChunkCoordinates* verified = RevisionEngine::EntityPlayer::verifyRespawnCoordinates(theWorld, bedSpawn);
            if (verified != nullptr)
            {
                spawnCoords = *verified;
                useBedSpawn = true;
                delete verified;
            }
            else
            {
                thePlayer->addChatMessage("tile.bed.notValid");
            }
        }
    }
    if (!useBedSpawn)
    {
        spawnCoords = theWorld->getSpawnPoint();
    }
    // ChunkProviderLoadOrGenerate.setCurrentChunkOver (respawn path).
    {
        RevisionEngine::ChunkProviderLoadOrGenerate* cp = dynamic_cast<RevisionEngine::ChunkProviderLoadOrGenerate*>(theWorld->chunkProvider);
        if (cp != nullptr)
        {
            cp->setCurrentChunkOver(spawnCoords.posX >> 4, spawnCoords.posZ >> 4);
        }
    }
    theWorld->setSpawnLocation();
    theWorld->updateEntityList();
    int oldEntityId = 0;
    if (thePlayer != nullptr)
    {
        oldEntityId = thePlayer->entityId;
        theWorld->setEntityDead(thePlayer);
    }
    RevisionEngine::EntityPlayerSP* oldPlayer = dynamic_cast<RevisionEngine::EntityPlayerSP*>(thePlayer);
    renderViewEntity = nullptr;
    thePlayer = dynamic_cast<RevisionEngine::EntityPlayerSP*>(playerController->createPlayer(theWorld));
    if (oldPlayer != nullptr && thePlayer != nullptr)
    {
        // keepInventory survive respawning
        thePlayer->copyPlayer(oldPlayer, copyInventory);
    }
    thePlayer->dimension = dimension;
    renderViewEntity = thePlayer;
    thePlayer->preparePlayerToSpawn();
    if (useBedSpawn)
    {
        thePlayer->setPlayerSpawnCoordinate(bedSpawn);
        thePlayer->setLocationAndAngles(static_cast<float>(spawnCoords.posX) + 0.5f, static_cast<float>(spawnCoords.posY) + 0.1f, static_cast<float>(spawnCoords.posZ) + 0.5f, 0.0f, 0.0f);
    }
    playerController->flipPlayer(thePlayer);
    theWorld->spawnPlayerWithLoadedChunks(thePlayer);
    dynamic_cast<RevisionEngine::EntityPlayerSP*>(thePlayer)->movementInput = new RevisionEngine::MovementInputFromOptions(gameSettings);
    thePlayer->entityId = oldEntityId;
    thePlayer->func_6420_o();
    playerController->func_6473_b(thePlayer);
    preloadWorld(RevisionEngine::StatCollector::translateToLocal("menu.respawning"));
    if (dynamic_cast<RevisionEngine::GuiGameOver*>(currentScreen) != nullptr)
    {
        displayGuiScreen(nullptr);
    }
}

void Minecraft::usePortal(int dimension)
{
    if (thePlayer == nullptr || theWorld == nullptr)
    {
        return;
    }
    if (thePlayer->dimension == dimension)
    {
        return;
    }
    if (theWorld->multiplayerWorld)
    {
        return; // only single-player portals
    }
    int j = thePlayer->dimension;
    thePlayer->dimension = dimension;
    theWorld->setEntityDead(thePlayer);
    thePlayer->isDead = false;
    double d = thePlayer->posX;
    double d1 = thePlayer->posZ;
    double d2 = 1.0;
    const RevisionEngine::EnumWorldSize worldSize = theWorld->getWorldInfo()->getWorldSize();
    if (j > -1 && thePlayer->dimension == -1)
    {
        // Console level scales (3 overworld blocks per Nether block);
        // Have Pocket use matching 1:1 maps, so no displacement is needed.
        if (worldSize == RevisionEngine::EnumWorldSize::CONSOLE)
        {
            d2 = 1.0 / static_cast<double>(RevisionEngine::CONSOLE_HELL_SCALE);
        }
        // EnumWorldSize::INFINITE collides with the Windows INFINITE macro;
        // after CONSOLE and POCKET are handled, the remaining size is infinite.
        else if (worldSize != RevisionEngine::EnumWorldSize::POCKET)
        {
            d2 = 0.125;
        }
    }
    else if (j == -1 && thePlayer->dimension > -1)
    {
        if (worldSize == RevisionEngine::EnumWorldSize::CONSOLE)
        {
            d2 = static_cast<double>(RevisionEngine::CONSOLE_HELL_SCALE);
        }
        else if (worldSize != RevisionEngine::EnumWorldSize::POCKET)
        {
            d2 = 8.0;
        }
    }
    d *= d2;
    d1 *= d2;
    RevisionEngine::World* oldWorld = theWorld;
    if (thePlayer->dimension == -1)
    {
        // Nether
        thePlayer->setLocationAndAngles(d, thePlayer->posY, d1, thePlayer->rotationYaw, thePlayer->rotationPitch);
        if (thePlayer->isEntityAlive())
        {
            theWorld->updateEntityWithOptionalForce(thePlayer, false);
        }
        RevisionEngine::World* world = new RevisionEngine::World(oldWorld, RevisionEngine::WorldProvider::getProviderForDimension(thePlayer->dimension));
        changeWorld(world, "Entering the Nether", thePlayer);
    }
    else if (thePlayer->dimension == 0)
    {
        // Overworld
        if (thePlayer->isEntityAlive())
        {
            thePlayer->setLocationAndAngles(d, thePlayer->posY, d1, thePlayer->rotationYaw, thePlayer->rotationPitch);
            theWorld->updateEntityWithOptionalForce(thePlayer, false);
        }
        RevisionEngine::World* world1 = new RevisionEngine::World(oldWorld, RevisionEngine::WorldProvider::getProviderForDimension(thePlayer->dimension));
        changeWorld(world1, j == -1 ? "Leaving the Nether" : "Leaving the End", thePlayer);
    }
    else
    {
        // End
        RevisionEngine::World* world2 = new RevisionEngine::World(oldWorld, RevisionEngine::WorldProvider::getProviderForDimension(thePlayer->dimension));
        RevisionEngine::ChunkCoordinates* chunkcoordinates = world2->getEntrancePortalLocation();
        d = static_cast<double>(chunkcoordinates->posX);
        thePlayer->posY = static_cast<double>(chunkcoordinates->posY);
        d1 = static_cast<double>(chunkcoordinates->posZ);
        thePlayer->setLocationAndAngles(d, thePlayer->posY, d1, 90.0f, 0.0f);
        if (thePlayer->isEntityAlive())
        {
            world2->updateEntityWithOptionalForce(thePlayer, false);
        }
        changeWorld(world2, "Entering the End", thePlayer);
        delete chunkcoordinates;
    }
    thePlayer->worldObj = theWorld;
    if (thePlayer->isEntityAlive() && j < 1)
    {
        // A portal can sit close enough to a finite map's edge that the
        // scaled return coordinate falls outside it. Keep the arrival inside
        // the destination map before the portal search and final placement.
        if (theWorld != nullptr && theWorld->isFiniteWorld())
        {
            const double margin = 8.0;
            const double minXZ = static_cast<double>(theWorld->getWorldMinBlock()) + margin;
            const double maxXZ = static_cast<double>(theWorld->getWorldMaxBlock()) - margin;
            d = std::max(minXZ, std::min(maxXZ, d));
            d1 = std::max(minXZ, std::min(maxXZ, d1));
        }
        thePlayer->setLocationAndAngles(d, thePlayer->posY, d1, thePlayer->rotationYaw, thePlayer->rotationPitch);
        theWorld->updateEntityWithOptionalForce(thePlayer, false);
        RevisionEngine::Teleporter teleporter;
        teleporter.placeInPortal(theWorld, thePlayer);
    }
    // Java relies on GC here; the replaced world is never eagerly freed.
}

void Minecraft::displayGuiScreen(RevisionEngine::GuiScreen* screen)
{
    if (touchUseHeld)
    {
        touchStopBreaking();
    }
    touchControls.reset();
    RevisionEngine::GuiScreen* oldScreen = currentScreen;
    if (oldScreen != nullptr)
    {
        oldScreen->onGuiClosed();
    }
    // auto-show conditions before falling through to the null path.
    if (screen == nullptr && theWorld == nullptr)
    {
        screen = new RevisionEngine::GuiMainMenu();
    }
    else if (screen == nullptr && thePlayer != nullptr &&
               thePlayer->getEntityHealth() <= 0)
    {
        screen = new RevisionEngine::GuiGameOver();
    }
    // clears the chat history.
    if (dynamic_cast<RevisionEngine::GuiMainMenu*>(screen) != nullptr)
    {
        gameSettings->showDebugInfo = false;
        if (ingameGUI != nullptr)
        {
            ingameGUI->clearChatMessages();
        }
    }
    if (screen != nullptr)
    {
        setIngameNotInFocus();
        currentScreen = screen;
        currentScreen->allowUserInput = false;
        RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
        currentScreen->setWorldAndResolution(this, scaledresolution.getScaledWidth(), scaledresolution.getScaledHeight());
        if (dynamic_cast<RevisionEngine::GuiContainer*>(screen) != nullptr)
        {
            bool mouseButtonHeld = false;
            for (int button = 0; button < 3; button++)
            {
                mouseButtonHeld |= isMouseButtonDown(button);
            }
            if (!mouseButtonHeld)
            {
                window->centerMouse();
            }
        }
    }
    else
    {
        currentScreen = nullptr;
        setIngameFocus();
    }
}

void Minecraft::stop()
{
    if (!running_)
    {
        return;
    }
    running_ = false;
    if (mouseHelper != nullptr)
    {
        mouseHelper->ungrabMouseCursor();
    }
    if (mcLanServer != nullptr)
    {
        mcLanServer->terminate();
        mcLanServer.reset();
    }
    releasePendingWorlds();
    delete renderGlobal;
    delete theWorld;
    delete thePlayer;
    delete effectRenderer;
    delete playerController;
    if (renderViewEntity != thePlayer)
    {
        delete renderViewEntity;
    }
    delete entityRenderer;
    delete mouseHelper;
    delete statFileWriter;
    delete session;
    delete saveHandler;
    delete saveLoader;
    delete guiParticles;
    delete guiAchievement;
    delete sndManager;
    delete loadingScreen;
    delete glCapabilities;
    delete ingameGUI;
    delete currentScreen;
    currentScreen = nullptr;
    renderGlobal = nullptr;
    theWorld = nullptr;
    thePlayer = nullptr;
    effectRenderer = nullptr;
    playerController = nullptr;
    renderViewEntity = nullptr;
    entityRenderer = nullptr;
    mouseHelper = nullptr;
    statFileWriter = nullptr;
    session = nullptr;
    saveHandler = nullptr;
    saveLoader = nullptr;
    delete objectMouseOver;
    objectMouseOver = nullptr;
    guiParticles = nullptr;
    guiAchievement = nullptr;
    sndManager = nullptr;
    loadingScreen = nullptr;
    delete fontRenderer;
    delete standardGalacticFontRenderer;
    delete renderEngine;
    delete texturePackList;
    delete gameSettings;
    fontRenderer = nullptr;
    standardGalacticFontRenderer = nullptr;
    renderEngine = nullptr;
    texturePackList = nullptr;
    gameSettings = nullptr;
    window->destroy();
}

void Minecraft::setIngameFocus()
{
    if (!isWindowFocused())
    {
        return;
    }
    if (inGameHasFocus)
    {
        return;
    }
    inGameHasFocus = true;
    if (mouseHelper != nullptr)
    {
        if (turnBuild.usesTouchscreen(*this))
        {
            mouseHelper->ungrabMouseCursor();
        }
        else
        {
            mouseHelper->grabMouseCursor();
        }
    }
    displayGuiScreen(nullptr);
    leftClickCounter = 10000;
}

void Minecraft::refreshTouchscreenInput(bool enteringTouchscreen)
{
    if (enteringTouchscreen && currentScreen != nullptr)
    {
        currentScreen->suppressNextTouchRelease();
    }
    if (touchUseHeld)
    {
        touchStopBreaking();
    }
    touchControls.reset();
    if (entityRenderer != nullptr)
    {
        entityRenderer->resetSmoothCamera();
    }
    if (mouseHelper == nullptr)
    {
        return;
    }
    if (turnBuild.usesTouchscreen(*this))
    {
        mouseHelper->ungrabMouseCursor();
    }
    else if (inGameHasFocus)
    {
        mouseHelper->grabMouseCursor();
    }
}

void Minecraft::setIngameNotInFocus()
{
    if (!inGameHasFocus)
    {
        return;
    }
    util::KeyBinding::unPressAllKeys();
    inGameHasFocus = false;
    if (mouseHelper != nullptr)
    {
        mouseHelper->ungrabMouseCursor();
    }
}

void Minecraft::toggleFullscreen()
{
    // Remember the windowed size so leaving fullscreen restores it.
    if (!window->isFullscreen())
    {
        window->setWindowedSize(displayWidth, displayHeight);
    }
    window->toggleFullscreen();
    displayWidth = window->getWidth();
    displayHeight = window->getHeight();
    gameSettings->toggleVsync();
    if (displayWidth <= 0)
    {
        displayWidth = 1;
    }
    if (displayHeight <= 0)
    {
        displayHeight = 1;
    }
    updatePixelCalc();
    if (currentScreen != nullptr)
    {
        resize(displayWidth, displayHeight);
    }
}

bool Minecraft::isFullScreen() const
{
    return window->isFullscreen();
}

void Minecraft::setVsyncEnabled(bool enabled)
{
    SDL_GL_SetSwapInterval(enabled ? 1 : 0);
}

void Minecraft::resize(int w, int h)
{
    if (w <= 0)
    {
        w = 1;
    }
    if (h <= 0)
    {
        h = 1;
    }
    displayWidth = w;
    displayHeight = h;
    if (currentScreen != nullptr)
    {
        RevisionEngine::ScaledResolution scaledresolution(*gameSettings, w, h);
        currentScreen->setWorldAndResolution(this, scaledresolution.getScaledWidth(), scaledresolution.getScaledHeight());
    }
    updatePixelCalc();
}

void Minecraft::onGraphicsContextRestored()
{
    // Android can hand the app back a new EGL context after it sat in the
    // background. Entity models kept their compiled display lists, which then
    // pointed at names the new context does not own: the player and the mobs
    // came back distorted or invisible. Everything the renderer cached in GL
    // state has to be rebuilt before the next frame.
    RevisionEngine::ModelRenderer::invalidateDisplayLists();
    if (renderEngine != nullptr)
    {
        // Re-uploads every cached texture from the pack's pixel data, so the
        // terrain, HUD and mob skins belong to the new context too.
        renderEngine->refreshTextures();
    }
    if (renderGlobal != nullptr)
    {
        renderGlobal->loadRenderers();
    }
}

void Minecraft::requestCameraScreenshot(RevisionEngine::EntityCamera* camera)
{
    if (camera == nullptr || theWorld == nullptr)
    {
        return;
    }
    // glReadPixels needs a finished frame, so we wait until
    // the next render to take the photo.
    if (pictureCamera == nullptr)
    {
        pictureCameraPreviousView = renderViewEntity;
        pictureCameraPreviousHideGUI = gameSettings != nullptr && gameSettings->hideGUI;
        if (gameSettings != nullptr)
        {
            gameSettings->hideGUI = true;
        }
    }
    pictureCamera = camera;
    renderViewEntity = camera;
}

void Minecraft::updatePixelCalc()
{
    // Pocket Edition Minecraft::transformResolution: keep pixelCalc in raw
    // screen pixels and pixelCalcUi in scaled GUI pixels so touch UI can be
    // laid out in physical millimetres.
    const float pixelsPerMillimeter = gameSettings->getPixelsPerMillimeter();
    pixelCalc.setPixelsPerMillimeter(pixelsPerMillimeter);
    RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
    pixelCalcUi.setPixelsPerMillimeter(pixelsPerMillimeter / static_cast<float>(scaledresolution.scaleFactor));
}

namespace
{
constexpr float ControllerDeadzone = 0.22f;
constexpr float ControllerLookScale = 9.0f;
constexpr float ControllerPointerStep = 4.0f;
constexpr float ControllerTriggerThreshold = 0.4f;
constexpr float ControllerScreenScrollStep = 0.4f;
constexpr float ControllerPreviewTurnSpeed = 2.5f;
constexpr std::int64_t ControllerInputIdleMs = 2000;
constexpr std::int64_t ControllerScrollRepeatDelayMs = 250;
constexpr std::int64_t ControllerScrollRepeatMs = 50;

float controllerAxisValue(const platform::Window* window, int axis, float deadzone = ControllerDeadzone)
{
    if (window == nullptr)
    {
        return 0.0f;
    }
    const float raw = window->getControllerAxis(axis);
    const float magnitude = std::fabs(raw);
    if (magnitude <= deadzone)
    {
        return 0.0f;
    }
    // Rescale the remaining travel back to 0..1 so slow tilts stay usable.
    const float shaped = (magnitude - deadzone) / (1.0f - deadzone);
    return raw < 0.0f ? -shaped : shaped;
}
} // namespace

bool Minecraft::hasController() const
{
    return window != nullptr && window->hasController();
}

bool Minecraft::isControllerActive() const
{
    return gameSettings != nullptr && gameSettings->useController &&
        window != nullptr && window->hasController();
}

bool Minecraft::controllerInputActive() const
{
    if (!isControllerActive() || controllerLastInputMs == 0)
    {
        return false;
    }
    return nowMillis() - controllerLastInputMs < ControllerInputIdleMs;
}

bool Minecraft::touchscreenUi() const
{
    return turnBuild.usesTouchscreen(*this) && !controllerInputActive();
}

bool Minecraft::useSplitControls() const
{
    if (gameSettings == nullptr)
    {
        return false;
    }
    return gameSettings->splitControls || (gameSettings->touchscreen && isControllerActive());
}

void Minecraft::drawControllerPointer(int mouseX, int mouseY)
{
    if (!isControllerActive() || currentScreen == nullptr || renderEngine == nullptr)
    {
        return;
    }
    const bool carrying = currentScreen->isControllerHoldingItem();
    const char* texturePath = carrying ? "/font/glyph_27.png" : "/font/glyph_2B.png";
    const int cellU = carrying ? 5 : 9;
    const int cellV = carrying ? 2 : 0;
    const float u0 = static_cast<float>(cellU) / 16.0f;
    const float u1 = static_cast<float>(cellU + 1) / 16.0f;
    const float v0 = static_cast<float>(cellV) / 16.0f;
    const float v1 = static_cast<float>(cellV + 1) / 16.0f;
    constexpr float size = 16.0f;
    const float x0 = static_cast<float>(mouseX) - size * 0.5f;
    const float y0 = static_cast<float>(mouseY) - size * 0.5f;
    const float x1 = x0 + size;
    const float y1 = y0 + size;

    renderEngine->bindTexture(renderEngine->getTexture(texturePath));
    glDisable(2896);
    glDisable(2929);
    glEnable(3042);
    glBlendFunc(770, 771);
    RevisionEngine::Tessellator& tessellator = RevisionEngine::Tessellator::instance;
    glColor4f(0.25f, 0.25f, 0.25f, 1.0f);
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(x0 + 1.0f, y1 + 1.0f, 0.0, u0, v1);
    tessellator.addVertexWithUV(x1 + 1.0f, y1 + 1.0f, 0.0, u1, v1);
    tessellator.addVertexWithUV(x1 + 1.0f, y0 + 1.0f, 0.0, u1, v0);
    tessellator.addVertexWithUV(x0 + 1.0f, y0 + 1.0f, 0.0, u0, v0);
    tessellator.draw();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    tessellator.startDrawingQuads();
    tessellator.addVertexWithUV(x0, y1, 0.0, u0, v1);
    tessellator.addVertexWithUV(x1, y1, 0.0, u1, v1);
    tessellator.addVertexWithUV(x1, y0, 0.0, u1, v0);
    tessellator.addVertexWithUV(x0, y0, 0.0, u0, v0);
    tessellator.draw();
    glDisable(3042);
    glEnable(2929);
}

void Minecraft::releaseControllerBindings()
{
    if (gameSettings != nullptr)
    {
        util::KeyBinding* bindings[] = {
            gameSettings->keyBindForward, gameSettings->keyBindBack,
            gameSettings->keyBindLeft, gameSettings->keyBindRight,
            gameSettings->keyBindJump, gameSettings->keyBindSneak,
            gameSettings->keyBindAttack, gameSettings->keyBindUseItem};
        for (util::KeyBinding* binding : bindings)
        {
            if (binding != nullptr)
            {
                binding->pressed = false;
            }
        }
    }
    controllerBindingsHeld = false;
    controllerAttackHeld = false;
    controllerUseHeld = false;
}

void Minecraft::scaledToWindow(int gx, int gy, int& wx, int& wy) const
{
    RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
    wx = gx * displayWidth / std::max(1, scaledresolution.getScaledWidth());
    wy = gy * displayHeight / std::max(1, scaledresolution.getScaledHeight());
}

void Minecraft::initControllerPointer()
{
    if (gameSettings == nullptr)
    {
        return;
    }
    RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
    int wx = 0;
    int wy = 0;
    scaledToWindow(scaledresolution.getScaledWidth() / 2, scaledresolution.getScaledHeight() / 2, wx, wy);
    controllerPointerX = static_cast<float>(wx);
    controllerPointerY = static_cast<float>(wy);
    controllerPointerInitialized = true;
}

void Minecraft::controllerClickPointer()
{
    if (currentScreen == nullptr || gameSettings == nullptr)
    {
        return;
    }
    RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
    const int px = static_cast<int>(controllerPointerX) * scaledresolution.getScaledWidth() / std::max(1, displayWidth);
    const int py = static_cast<int>(controllerPointerY) * scaledresolution.getScaledHeight() / std::max(1, displayHeight);
    RevisionEngine::GuiScreen* screen = currentScreen;
    controllerPointerClick = true;
    screen->mouseClicked(px, py, 0);
    // A button press may have opened another screen (or closed this one); the
    // release must not be delivered to a screen that no longer owns it.
    if (currentScreen == screen)
    {
        screen->mouseMovedOrUp(px, py, 0);
    }
    controllerPointerClick = false;
}

void Minecraft::pollController()
{
    if (gameSettings == nullptr || window == nullptr)
    {
        return;
    }

    EntityPlayerSP* localPlayer = dynamic_cast<EntityPlayerSP*>(thePlayer);
    MovementInput* movementInput = localPlayer != nullptr ? localPlayer->movementInput : nullptr;

    if (!isControllerActive())
    {
        if (controllerBindingsHeld)
        {
            releaseControllerBindings();
        }
        if (movementInput != nullptr)
        {
            movementInput->controllerMoveForward = 0.0f;
            movementInput->controllerMoveStrafe = 0.0f;
        }
        controllerSneakLatched = false;
        controllerScrollDirection = 0;
        std::vector<int> discard;
        window->consumeControllerButtonPresses(discard);
        if (controllerScreenCursorHidden)
        {
            controllerScreenCursorHidden = false;
            window->setCursorVisible(true);
        }
        return;
    }

    std::vector<int> presses;
    window->consumeControllerButtonPresses(presses);

    // Track real activity, not just a connected pad: any press, any held button
    // or any stick pushed past its dead zone counts, so the interface switches
    // to controller mode on the first input and back again after a pause.
    bool anyControllerInput = !presses.empty();
    for (int button = 0; button < SDL_CONTROLLER_BUTTON_MAX && !anyControllerInput; button++)
    {
        anyControllerInput = window->isControllerButtonDown(button);
    }
    for (int axis = 0; axis < SDL_CONTROLLER_AXIS_MAX && !anyControllerInput; axis++)
    {
        anyControllerInput = std::fabs(window->getControllerAxis(axis)) > ControllerDeadzone;
    }
    if (anyControllerInput)
    {
        controllerLastInputMs = nowMillis();
    }

    if (currentScreen != nullptr)
    {
        if (controllerBindingsHeld)
        {
            releaseControllerBindings();
        }
        controllerSneakLatched = gameSettings->keyBindSneak != nullptr && gameSettings->keyBindSneak->pressed;
        if (movementInput != nullptr)
        {
            movementInput->controllerMoveForward = 0.0f;
            movementInput->controllerMoveStrafe = 0.0f;
        }

        // The virtual pointer replaces the OS cursor while a screen is open.
        if (!controllerScreenCursorHidden)
        {
            controllerScreenCursorHidden = true;
            window->setCursorVisible(false);
        }

        // Created once, then kept: the pointer persists across screen changes
        // and never jumps to a button the player did not choose.
        if (!controllerPointerInitialized)
        {
            initControllerPointer();
        }

        RevisionEngine::GuiContainer* container = dynamic_cast<RevisionEngine::GuiContainer*>(currentScreen);
        RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
        const float scaleX = static_cast<float>(displayWidth) / static_cast<float>(std::max(1, scaledresolution.getScaledWidth()));
        const float scaleY = static_cast<float>(displayHeight) / static_cast<float>(std::max(1, scaledresolution.getScaledHeight()));
        const float lx = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_LEFTX);
        const float ly = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_LEFTY);
        // The pointer is always live; menus move it with the stick instead of
        // relying on a pre-highlighted button.
        if (lx != 0.0f || ly != 0.0f)
        {
            // Container screens use the same pointer velocity as every other GUI.
            controllerPointerX += lx * ControllerPointerStep * scaleX;
            controllerPointerY += ly * ControllerPointerStep * scaleY;
        }
        controllerPointerX = std::max(0.0f, std::min(static_cast<float>(std::max(0, displayWidth - 1)), controllerPointerX));
        controllerPointerY = std::max(0.0f, std::min(static_cast<float>(std::max(0, displayHeight - 1)), controllerPointerY));

        const float screenRx = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_RIGHTX);
        const float screenRy = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_RIGHTY);
        const float previewRx = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_RIGHTX, currentScreen->previewRotateDeadzone() > 0.0f ? currentScreen->previewRotateDeadzone() : ControllerDeadzone);
        const float previewRy = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_RIGHTY, currentScreen->previewAnimateDeadzone() > 0.0f ? currentScreen->previewAnimateDeadzone() : ControllerDeadzone);
        if (previewRx != 0.0f)
        {
            currentScreen->rotatePreview(previewRx * ControllerPreviewTurnSpeed);
        }
        if (screenRx != 0.0f || screenRy != 0.0f)
        {
            // Lists scroll vertically, the achievements map pans on both axes.
            currentScreen->panScreen(screenRx, -screenRy);
        }
        const int previewDir = previewRy < 0.0f ? 1 : (previewRy > 0.0f ? -1 : 0);
        if (previewDir == 0)
        {
            controllerPreviewAnimDirection = 0;
        }
        else if (previewDir != controllerPreviewAnimDirection)
        {
            currentScreen->animatePreview(previewDir);
            controllerPreviewAnimDirection = previewDir;
        }

        const auto nudgePointer = [&](float dx, float dy)
        {
            controllerPointerX = std::max(0.0f, std::min(static_cast<float>(std::max(0, displayWidth - 1)), controllerPointerX + dx * ControllerPointerStep * scaleX));
            controllerPointerY = std::max(0.0f, std::min(static_cast<float>(std::max(0, displayHeight - 1)), controllerPointerY + dy * ControllerPointerStep * scaleY));
        };

        const int pointerGuiX = static_cast<int>(controllerPointerX) * scaledresolution.getScaledWidth() / std::max(1, displayWidth);
        const int pointerGuiY = static_cast<int>(controllerPointerY) * scaledresolution.getScaledHeight() / std::max(1, displayHeight);

        for (int button : presses)
        {
            switch (button)
            {
                case SDL_CONTROLLER_BUTTON_DPAD_UP:
                    nudgePointer(0.0f, -1.0f);
                    break;
                case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
                    nudgePointer(0.0f, 1.0f);
                    break;
                case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
                    nudgePointer(-1.0f, 0.0f);
                    break;
                case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
                    nudgePointer(1.0f, 0.0f);
                    break;
                case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
                    // LB/RB cycle whichever option the screen exposes: the
                    // skin selector on the profile screen.
                    currentScreen->shoulderButton(-1);
                    break;
                case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
                    currentScreen->shoulderButton(1);
                    break;
                case SDL_CONTROLLER_BUTTON_A:
                    controllerClickPointer();
                    break;
                case SDL_CONTROLLER_BUTTON_X:
                    // Split the stack under the pointer, the controller form of
                    // the touch hold-to-split action.
                    if (container != nullptr)
                    {
                        container->controllerSlotClick(pointerGuiX, pointerGuiY, 1, false);
                    }
                    break;
                case SDL_CONTROLLER_BUTTON_Y:
                    // Quick move the stack into the first available slot.
                    if (container != nullptr)
                    {
                        container->controllerSlotClick(pointerGuiX, pointerGuiY, 0, true);
                    }
                    break;
                case SDL_CONTROLLER_BUTTON_B:
                case SDL_CONTROLLER_BUTTON_START:
                    if (currentScreen != nullptr)
                    {
                        currentScreen->keyTyped("", 1);
                    }
                    break;
                default:
                    break;
            }
        }
        return;
    }

    if (controllerScreenCursorHidden)
    {
        controllerScreenCursorHidden = false;
        window->setCursorVisible(true);
    }
    // Right stick looks, left stick walks.
    const float rx = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_RIGHTX);
    const float ry = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_RIGHTY);
    if (rx != 0.0f || ry != 0.0f)
    {
        window->addMouseDelta(static_cast<int>(std::lround(rx * ControllerLookScale)), static_cast<int>(std::lround(-ry * ControllerLookScale)));
    }

    const float lx = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_LEFTX);
    const float ly = controllerAxisValue(window.get(), SDL_CONTROLLER_AXIS_LEFTY);
    if (movementInput != nullptr)
    {
        movementInput->controllerMoveForward = -ly;
        movementInput->controllerMoveStrafe = -lx;
    }

    const bool jumpHeld = window->isControllerButtonDown(SDL_CONTROLLER_BUTTON_A);
    if (gameSettings->keyBindJump != nullptr) gameSettings->keyBindJump->pressed = jumpHeld;

    const bool attackHeld = window->getControllerAxis(SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > ControllerTriggerThreshold;
    const bool useHeld = window->getControllerAxis(SDL_CONTROLLER_AXIS_TRIGGERLEFT) > ControllerTriggerThreshold;
    if (gameSettings->keyBindAttack != nullptr)
    {
        gameSettings->keyBindAttack->pressed = attackHeld;
        if (attackHeld && !controllerAttackHeld)
        {
            gameSettings->keyBindAttack->pressTime++;
        }
    }
    if (gameSettings->keyBindUseItem != nullptr)
    {
        // The trigger is a held use key in every input mode.
        gameSettings->keyBindUseItem->pressed = useHeld;
        if (useHeld && !controllerUseHeld)
        {
            gameSettings->keyBindUseItem->pressTime++;
        }
        if (gameSettings->touchscreen && turnBuild.usesTouchscreen(*this) &&
            !useHeld && controllerUseHeld && thePlayer != nullptr && thePlayer->isUsingItem() &&
            playerController != nullptr)
        {
            // Touch mode has no physical key release for the tick loop to see,
            // so the trigger release must end a bow draw / block / use itself.
            playerController->onStoppedUsingItem(thePlayer);
        }
    }
    controllerAttackHeld = attackHeld;
    controllerUseHeld = useHeld;

    const bool flying = thePlayer != nullptr && thePlayer->capabilities != nullptr && thePlayer->capabilities->isFlying;
    const bool sneakButton = window->isControllerButtonDown(SDL_CONTROLLER_BUTTON_RIGHTSTICK);
    if (gameSettings->keyBindSneak != nullptr)
    {
        gameSettings->keyBindSneak->pressed = flying ? sneakButton : controllerSneakLatched;
    }
    controllerBindingsHeld = true;

    // Hold LB/RB to keep cycling the hotbar.
    int scrollDirection = 0;
    if (window->isControllerButtonDown(SDL_CONTROLLER_BUTTON_LEFTSHOULDER))
    {
        scrollDirection = 1;
    }
    else if (window->isControllerButtonDown(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER))
    {
        scrollDirection = -1;
    }
    if (scrollDirection == 0)
    {
        controllerScrollDirection = 0;
    }
    else
    {
        const std::int64_t scrollNow = nowMillis();
        const bool firstStep = scrollDirection != controllerScrollDirection;
        controllerScrollDirection = scrollDirection;
        if (firstStep || scrollNow >= controllerScrollNextMs)
        {
            if (thePlayer != nullptr && thePlayer->inventory != nullptr)
            {
                thePlayer->inventory->changeCurrentItem(scrollDirection);
            }
            controllerScrollNextMs = scrollNow +
                (firstStep ? ControllerScrollRepeatDelayMs : ControllerScrollRepeatMs);
        }
    }

    for (int button : presses)
    {
        switch (button)
        {
            case SDL_CONTROLLER_BUTTON_RIGHTSTICK:
                if (!flying)
                {
                    controllerSneakLatched = !controllerSneakLatched;
                    if (gameSettings->keyBindSneak != nullptr)
                    {
                        gameSettings->keyBindSneak->pressed = controllerSneakLatched;
                    }
                }
                break;
            case SDL_CONTROLLER_BUTTON_B:
                if (gameSettings->keyBindDrop != nullptr)
                {
                    gameSettings->keyBindDrop->pressTime++;
                }
                break;
            case SDL_CONTROLLER_BUTTON_X:
                // Creative opens its item-selection inventory; the other game
                // modes keep the ordinary inventory shortcut.
                if (thePlayer != nullptr && playerController != nullptr && playerController->isInCreativeMode())
                {
                    displayGuiScreen(new RevisionEngine::GuiContainerCreative(thePlayer));
                }
                else if (gameSettings->keyBindInventory != nullptr)
                {
                    gameSettings->keyBindInventory->pressTime++;
                }
                break;
            case SDL_CONTROLLER_BUTTON_Y:
                if (gameSettings->keyBindInventory != nullptr)
                {
                    gameSettings->keyBindInventory->pressTime++;
                }
                break;
            case SDL_CONTROLLER_BUTTON_BACK:
                if (gameSettings->keyBindChat != nullptr)
                {
                    gameSettings->keyBindChat->pressTime++;
                }
                break;
            case SDL_CONTROLLER_BUTTON_START:
                displayInGameMenu();
                break;
            case SDL_CONTROLLER_BUTTON_LEFTSTICK:
                // F5's perspective cycle.
                gameSettings->thirdPersonView = (gameSettings->thirdPersonView + 1) % 3;
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
                clickMiddleMouseButton();
                break;
            case SDL_CONTROLLER_BUTTON_DPAD_UP:
                // Up on the bottom-left D-pad is the pad's F2.
                controllerScreenshotRequested = true;
                break;
            // LB/RB are handled above as held inputs so holding them keeps
            // cycling the hotbar instead of stepping once per press.
            default:
                break;
        }
    }
}

void Minecraft::pollMouseAndKeyboard()
{
    pollController();

    const bool touchMode = turnBuild.usesTouchscreen(*this);

    // Pointer events are queued by the platform layer, so a complete tap
    // survives even when down and up occur between two game ticks.
    // Native finger events and left-button mouse events share this path in touch
    // mode, so a quick click cannot disappear between state samples.
    std::vector<RevisionEngine::platform::PointerEvent> pointerEvents;
    window->consumePointerEvents(pointerEvents);
    for (const RevisionEngine::platform::PointerEvent& event : pointerEvents)
    {
        RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
        const float tx = event.fx * static_cast<float>(scaledresolution.getScaledWidth()) / static_cast<float>(std::max(1, displayWidth));
        const float ty = event.fy * static_cast<float>(scaledresolution.getScaledHeight()) / static_cast<float>(std::max(1, displayHeight));
        const int screenX = static_cast<int>(tx);
        const int screenY = static_cast<int>(ty);

        if (currentScreen != nullptr)
        {
            // A finger must work on every screen. A queued mouse click is
            // used for screens only in touch mode; otherwise the ordinary
            // state-based mouse path below handles it.
            if (!event.fromTouch && !touchMode)
            {
                continue;
            }
            if (!event.fromTouch && isControllerActive())
            {
                // Controller screens use the virtual pointer path below.
                continue;
            }
            if (event.type == RevisionEngine::platform::PointerEvent::Type::Down)
            {
                currentScreen->mouseClicked(screenX, screenY, 0);
            }
            else if (event.type == RevisionEngine::platform::PointerEvent::Type::Move)
            {
                // Screens need the move stream for touch drag-scrolling and
                // slot dragging; the desktop path polls button state instead.
                currentScreen->mouseClickMove(screenX, screenY, 0, 0);
            }
            else if (event.type == RevisionEngine::platform::PointerEvent::Type::Up)
            {
                currentScreen->mouseMovedOrUp(screenX, screenY, 0);
            }
            continue;
        }
        if (!touchMode)
        {
            continue;
        }
        switch (event.type)
        {
            case RevisionEngine::platform::PointerEvent::Type::Down:
                turnBuild.pointerDown(*this, tx, ty, event.pointerId);
                break;
            case RevisionEngine::platform::PointerEvent::Type::Move:
                turnBuild.pointerMove(*this, tx, ty, event.pointerId);
                break;
            case RevisionEngine::platform::PointerEvent::Type::Up:
                turnBuild.pointerUp(*this, tx, ty, event.pointerId);
                break;
        }
    }

    bool screenOpen = currentScreen != nullptr;
    float touchX = 0.0f;
    float touchY = 0.0f;
    if (touchMode)
    {
        int rawX = 0;
        int rawY = 0;
        window->getMousePosition(rawX, rawY);
        RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
        touchX = static_cast<float>(rawX) * static_cast<float>(scaledresolution.getScaledWidth()) / static_cast<float>(std::max(1, displayWidth));
        touchY = static_cast<float>(rawY) * static_cast<float>(scaledresolution.getScaledHeight()) / static_cast<float>(std::max(1, displayHeight));
    }
    // Controller screens have their own virtual pointer and click dispatch;
    // real mouse buttons must not also fire at the parked OS cursor.
    const bool controllerScreenActive = screenOpen && isControllerActive();
    for (int button = 1; button < 8; button++)
    {
        if (controllerScreenActive)
        {
            continue;
        }
        const bool pressed = window->isMouseButtonDown(button);
        const bool wasPressed = prevMouseButtons[button];
        if (pressed == wasPressed)
        {
            continue;
        }
        int lwjglButton;
        switch (button)
        {
            case 1: lwjglButton = 0; break; // SDL left  -> LWJGL 0 (attack)
            case 2: lwjglButton = 2; break; // SDL middle-> LWJGL 2 (pick)
            case 3: lwjglButton = 1; break; // SDL right -> LWJGL 1 (use)
            default: lwjglButton = button; break; // X1/X2 (unbound)
        }
        const int lwjglKeyCode = lwjglButton - 100;
        // In touch mode the queued pointer path above owns the left button.
        // Do not process the same physical click a second time from state.
        if (touchMode && lwjglButton == 0)
        {
            continue;
        }
        // Touch mode uses absolute pointer coordinates only. The left button
        // is a finger down/up/move gesture and never reaches the desktop attack/use bindings.
        if (!screenOpen && touchMode)
        {
            if (lwjglButton == 0)
            {
                if (pressed)
                {
                    turnBuild.pointerDown(*this, touchX, touchY);
                }
                else
                {
                    turnBuild.pointerUp(*this, touchX, touchY);
                }
            }
            continue;
        }
        // Guard keybind state: when a screen is open, Java's handleInput()
        // already consumed the events so the guarded block never runs.
        if (!screenOpen)
        {
            util::KeyBinding::setKeyBindState(lwjglKeyCode, pressed);
            if (pressed)
            {
                util::KeyBinding::onTick(lwjglKeyCode);
            }
        }
        // Always forward mouse events to the screen.
        if (screenOpen)
        {
            RevisionEngine::ScaledResolution scaledresolution(*gameSettings, displayWidth, displayHeight);
            int rawMx, rawMy;
            window->getMousePosition(rawMx, rawMy);
            int mx = rawMx * scaledresolution.getScaledWidth() / displayWidth;
            int my = rawMy * scaledresolution.getScaledHeight() / displayHeight;
            if (pressed)
            {
                if (currentScreen != nullptr)
                {
                    currentScreen->mouseClicked(mx, my, lwjglButton);
                }
            }
            else
            {
                if (currentScreen != nullptr)
                {
                    currentScreen->mouseMovedOrUp(mx, my, lwjglButton);
                }
            }
        }
    }
    // Touch input arrives entirely through the queued pointer events above.

    screenOpen = currentScreen != nullptr;
    const int wheel = window->getMouseDWheel();
    if (!screenOpen)
    {
        if (wheel != 0 && thePlayer != nullptr)
        {
            thePlayer->inventory->changeCurrentItem(wheel);
            if (gameSettings->noclip)
            {
                const int i1 = wheel > 0 ? 1 : -1;
                gameSettings->noclipRate += static_cast<float>(i1) * 0.25f;
            }
        }
    }
    else if (wheel != 0)
    {
        currentScreen->handleMouseInput();
    }

    const std::int64_t repeatNowMs = nowMillis();
    const std::int64_t kKeyRepeatDelayMs = 250;
    const std::int64_t kKeyRepeatIntervalMs = 33;
    std::vector<std::string> pendingText;
    // Always drain SDL's text queue.
    window->consumeTextInput(pendingText);
    if (!screenOpen)
    {
        pendingText.clear();
    }
    std::vector<int> pendingKeyPresses;
    window->consumeKeyPresses(pendingKeyPresses);
    std::array<bool, 512> queuedKeyHandled{};
    for (int scancode : pendingKeyPresses)
    {
        if (scancode < 0 || scancode >= static_cast<int>(queuedKeyHandled.size()))
        {
            continue;
        }
        const int lwjglKeyCode = lwjglKeyFromSdlScancode(scancode);
        if (lwjglKeyCode < 0)
        {
            continue;
        }
        queuedKeyHandled[static_cast<std::size_t>(scancode)] = true;
        if (!screenOpen)
        {
            util::KeyBinding::setKeyBindState(lwjglKeyCode, true);
            util::KeyBinding::onTick(lwjglKeyCode);
            util::KeyBinding::setKeyBindState(lwjglKeyCode, false);
            handleKeyboardInput(lwjglKeyCode, "");
        }
        else
        {
            // Text that arrived with the same tap is left for the IME loop at
            // the end of this function, which handles it without a key code.
            handleKeyboardInput(lwjglKeyCode, "");
        }
        keyRepeatPressMs[scancode] = repeatNowMs;
        keyRepeatLastEmitMs[scancode] = repeatNowMs;
        keyRepeatChar[scancode].clear();
    }
    std::size_t textIdx = 0;
    for (int scancode = 0; scancode < 256; scancode++)
    {
        const bool pressed = window->isKeyPressed(scancode);
        const bool wasPressed = prevKeys[scancode];
        if (pressed == wasPressed)
        {
            continue;
        }
        const int lwjglKeyCode = lwjglKeyFromSdlScancode(scancode);
        if (lwjglKeyCode < 0)
        {
            continue;
        }
        // Guard keybind state.
        if (!screenOpen)
        {
            util::KeyBinding::setKeyBindState(lwjglKeyCode, pressed);
            if (pressed && !queuedKeyHandled[static_cast<std::size_t>(scancode)])
            {
                util::KeyBinding::onTick(lwjglKeyCode);
            }
        }
        if (!pressed)
        {
            // Release: disarm any armed repeat state for this key.
            keyRepeatPressMs[scancode] = 0;
            keyRepeatChar[scancode].clear();
            continue;
        }
        // Always forward keyboard events to the screen / handle game keys
        const bool alreadyHandled = queuedKeyHandled[static_cast<std::size_t>(scancode)];
        std::string typedText;
        if (!alreadyHandled && screenOpen && textIdx < pendingText.size())
        {
            typedText = pendingText[textIdx++];
        }
        if (!alreadyHandled)
        {
            handleKeyboardInput(lwjglKeyCode, typedText);
        }
        keyRepeatPressMs[scancode] = repeatNowMs;
        keyRepeatLastEmitMs[scancode] = repeatNowMs;
        keyRepeatChar[scancode] = typedText;
    }
    // Held-key repeat pass (screens only): re-fire keyTyped on a delay.
    if (screenOpen)
    {
        for (int scancode = 0; scancode < 256; scancode++)
        {
            const std::int64_t pressMs = keyRepeatPressMs[scancode];
            if (pressMs == 0 || !window->isKeyPressed(scancode))
            {
                continue;
            }
            if (repeatNowMs - pressMs < kKeyRepeatDelayMs ||
                repeatNowMs - keyRepeatLastEmitMs[scancode] < kKeyRepeatIntervalMs)
            {
                continue;
            }
            keyRepeatLastEmitMs[scancode] = repeatNowMs;
            const int lwjglKeyCode = lwjglKeyFromSdlScancode(scancode);
            if (lwjglKeyCode < 0)
            {
                continue;
            }
            // Non-repeatable keys: Enter/Esc confirm or close screens; their
            // repeats must not re-fire (Java relies on OS key repeat only).
            if (lwjglKeyCode == 28 || lwjglKeyCode == 1)
            {
                continue;
            }
            handleKeyboardInput(lwjglKeyCode, keyRepeatChar[scancode]);
        }
    }
    if (!screenOpen)
    {
        for (int scancode = 0; scancode < 256; scancode++)
        {
            const std::int64_t pressMs = keyRepeatPressMs[scancode];
            if (pressMs == 0 || !window->isKeyPressed(scancode))
            {
                continue;
            }
            if (repeatNowMs - pressMs < kKeyRepeatDelayMs ||
                repeatNowMs - keyRepeatLastEmitMs[scancode] < kKeyRepeatIntervalMs)
            {
                continue;
            }
            keyRepeatLastEmitMs[scancode] = repeatNowMs;
            const int lwjglKeyCode = lwjglKeyFromSdlScancode(scancode);
            if (lwjglKeyCode < 0)
            {
                continue;
            }
            if (lwjglKeyCode == gameSettings->keyBindAttack->keyCode ||
                lwjglKeyCode == gameSettings->keyBindUseItem->keyCode)
            {
                continue;
            }
            util::KeyBinding::onTick(lwjglKeyCode);
        }
    }
    if (screenOpen)
    {
        while (textIdx < pendingText.size() && currentScreen != nullptr)
        {
            currentScreen->keyTyped(pendingText[textIdx++], 0);
        }
    }

    prevKeys = window->getKeySnapshot();
    prevMouseButtons = window->getButtonSnapshot();
}

void Minecraft::handleKeyboardInput(int lwjglKeyCode, const std::string& typedText)
{
    if (lwjglKeyCode == 87)
    {
        toggleFullscreen();
        return;
    }
    if (currentScreen != nullptr)
    {
        currentScreen->keyTyped(typedText, lwjglKeyCode);
        return;
    }
    if (lwjglKeyCode == 1)
    {
        displayInGameMenu();
    }
    // Debug camera
    if (gameSettings->debugCamEnable && entityRenderer != nullptr)
    {
        if (lwjglKeyCode == 203 || lwjglKeyCode == 205)
        {
            entityRenderer->rotateDebugCam(lwjglKeyCode == 203 ? -90.0f : 90.0f, 0.0f);
        }
        else if (lwjglKeyCode == 200 || lwjglKeyCode == 208)
        {
            entityRenderer->rotateDebugCam(0.0f, lwjglKeyCode == 200 ? -90.0f : 90.0f);
        }
    }
    // Panorama request
    if (lwjglKeyCode == 25 && gameSettings->debugCamEnable)
    {
        panoramaRequested = true;
    }
    // Debug camera
    if (lwjglKeyCode == 47)
    {
        gameSettings->debugCamEnable = !gameSettings->debugCamEnable;
        if (gameSettings->debugCamEnable && entityRenderer != nullptr && thePlayer != nullptr)
        {
            entityRenderer->syncDebugCam(thePlayer->rotationYaw, thePlayer->rotationPitch);
        }
    }
    const bool f3Down = window->isKeyPressed(sdlScancodeFromLwjglKey(61));
    const bool shiftDown = window->isKeyPressed(sdlScancodeFromLwjglKey(42)) || window->isKeyPressed(sdlScancodeFromLwjglKey(54));
    if (lwjglKeyCode == 31 && f3Down)
    {
        forceReload();
    }
    if (lwjglKeyCode == 20 && f3Down)
    {
        renderEngine->refreshTextures();
    }
    if (lwjglKeyCode == 33 && f3Down)
    {
        gameSettings->setOptionValue(util::EnumOptions::RenderDistance, shiftDown ? -1 : 1);
    }
    if (lwjglKeyCode == 30 && f3Down)
    {
        renderGlobal->loadRenderers();
    }
    if (lwjglKeyCode == 59)
    {
        gameSettings->hideGUI = !gameSettings->hideGUI;
    }
    if (lwjglKeyCode == 61)
    {
        gameSettings->showDebugInfo = !gameSettings->showDebugInfo;
        gameSettings->debugOverlay = gameSettings->showDebugInfo;
    }
    if (lwjglKeyCode == 63)
    {
        gameSettings->thirdPersonView++;
        if (gameSettings->thirdPersonView > 2)
        {
            gameSettings->thirdPersonView = 0;
        }
    }
    if (lwjglKeyCode >= 2 && lwjglKeyCode <= 10 && thePlayer != nullptr)
    {
        thePlayer->inventory->currentItem = lwjglKeyCode - 2;
    }
    // navigate the profiler bracket shown in the F3 panel.
    if (gameSettings->showDebugInfo)
    {
        if (lwjglKeyCode == 11)
        {
            updateDebugProfilerName(0);
        }
        for (int i = 0; i < 9; i++)
        {
            if (lwjglKeyCode == 2 + i)
            {
                updateDebugProfilerName(i + 1);
            }
        }
    }
}

void Minecraft::requestClientDisconnect(const std::string& screenTitleKey, const std::string& detailKey, const std::vector<std::string>& detailArgs)
{
    if (pendingDisconnect)
    {
        return;
    }
    pendingDisconnect = true;
    pendingScreenTitleKey = screenTitleKey;
    pendingDetailKey = detailKey;
    pendingDetailArgs = detailArgs;
}

void Minecraft::processPendingDisconnects()
{
    if (!pendingDisconnect)
    {
        return;
    }
    pendingDisconnect = false;
    // Runs from the TOP of runTick, outside any world tick or GUI call
    // stack: safe to free the world and swap screens here.
    changeWorld1(nullptr);
    displayGuiScreen(new RevisionEngine::GuiDisconnected(new RevisionEngine::GuiMultiplayer(new RevisionEngine::GuiMainMenu()), pendingScreenTitleKey, pendingDetailKey, pendingDetailArgs));
}

void Minecraft::runTick()
{
    // The previous frame's tick stack is fully unwound here, so dimensions
    // replaced by a portal can finally be freed (see changeWorld).
    releasePendingWorlds();
    processPendingDisconnects();
    if (rightClickDelayTimer > 0)
    {
        rightClickDelayTimer--;
    }
    if (ticksRan == 6000)
    {
        // Java startThreadCheckHasPaid() - the hasPaidCheckThread is not ported.
    }
    util::Profiler::startSection("stats");
    statFileWriter->func_27178_d();
    util::Profiler::endStartSection("gui");
    if (!isGamePaused && ingameGUI != nullptr)
    {
        ingameGUI->updateTick();
    }
    util::Profiler::endStartSection("pick");
    entityRenderer->getMouseOver(1.0f);
    tickTouchControls();
    util::Profiler::endStartSection("centerChunkSource");
    if (thePlayer != nullptr)
    {
        // Center the chunk provider on the player's current chunk.
        RevisionEngine::ChunkProviderLoadOrGenerate* cp = dynamic_cast<RevisionEngine::ChunkProviderLoadOrGenerate*>(theWorld->chunkProvider);
        if (cp != nullptr)
        {
            cp->setCurrentChunkOver(thePlayer->chunkCoordX, thePlayer->chunkCoordZ);
        }
    }
    util::Profiler::endStartSection("gameMode");
    if (!isGamePaused && theWorld != nullptr)
    {
        playerController->updateController();
    }
    else if (theWorld == nullptr)
    {
        // Console plays background music outside of a world too.
        if (sndManager != nullptr)
        {
            sndManager->playRandomMusicIfReady(0);
        }
    }
    renderEngine->bindTexture(renderEngine->getTexture("/terrain.png"));
    util::Profiler::endStartSection("textures");
    if (!isGamePaused)
    {
        renderEngine->updateDynamicTextures();
    }
    // the currentScreen input blocks (1322-1334).
    isGamePaused = currentScreen != nullptr && currentScreen->doesGuiPauseGame() && !isMultiplayerWorld() && !isIntegratedServerRunning();
    // has died, displayGuiScreen(null) triggers the GuiGameOver path.
    if (currentScreen == nullptr && thePlayer != nullptr)
    {
        if (thePlayer->getEntityHealth() <= 0)
        {
            displayGuiScreen(nullptr);
        }
        else if (thePlayer->isPlayerSleeping() && theWorld != nullptr)
        {
            // All input modes get the in-bed screen. Touch keeps its buttons;
            // desktop has no controls and opens chat from the key binding.
            displayGuiScreen(new RevisionEngine::GuiSleepMP());
        }
    }
    else if (currentScreen != nullptr)
    {
        currentScreen->updateScreen();
        if (dynamic_cast<RevisionEngine::GuiSleepMP*>(currentScreen) != nullptr &&
            thePlayer != nullptr && !thePlayer->isPlayerSleeping())
        {
            displayGuiScreen(nullptr);
        }
    }
    if (leftClickCounter > 0)
    {
        leftClickCounter--;
    }
    util::Profiler::endStartSection("keyboard");
    if (thePlayer != nullptr && thePlayer->inPortal)
    {
        while (gameSettings->keyBindCrafting->isPressed())
        {
        }
        while (gameSettings->keyBindInventory->isPressed())
        {
        }
    }
    for (; currentScreen == nullptr && gameSettings->keyBindCrafting->isPressed(); displayGuiScreen(new RevisionEngine::GuiInventory(thePlayer)))
    {
    }
    for (; currentScreen == nullptr && gameSettings->keyBindInventory->isPressed(); displayGuiScreen(new RevisionEngine::GuiInventory(thePlayer, true)))
    {
    }
    if (thePlayer != nullptr)
    {
        for (; gameSettings->keyBindDrop->isPressed(); thePlayer->dropCurrentItem())
        {
        }
    }
    for (; currentScreen == nullptr && gameSettings->keyBindChat->isPressed(); displayGuiScreen(new RevisionEngine::GuiChat()))
    {
    }
    // Java: after the chat loop, an independent check opens chat pre-filled
    // with "/" (key.command, LWJGL slash = 53).
    if (currentScreen == nullptr && gameSettings->keyBindCommand->isPressed())
    {
        displayGuiScreen(new RevisionEngine::GuiChat(std::string("/")));
    }
    // Smooth Camera is a rebindable toggle (Controls screen; C by default)
    // rather than the old hard-coded F9. isPressed() is a one-shot edge, so
    // holding the key cannot flap the option.
    if (currentScreen == nullptr && gameSettings->keyBindSmoothCamera->isPressed())
    {
        gameSettings->smoothCamera = !gameSettings->smoothCamera;
        if (gameSettings->smoothCamera)
        {
            entityRenderer->resetSmoothCamera();
        }
    }
    if (thePlayer != nullptr && thePlayer->usesConsoleInteractions())
    {
        // Attack always works (even while using an item) and swings/attacks on a
        // quarter-second auto-repeat while held (ticksPerSecond / 4);
        // use is gated on "using an item", and creative mode routes placement
        // through LocalPlayer::creativeModeHandleMouseClick so blocks repeat as the player sweeps the crosshair.
        // This is heavily remnescent of beta 1.6.6's input handling.
        const bool attackDown = gameSettings->keyBindAttack->pressed;
        const bool useDown = gameSettings->keyBindUseItem->pressed;
        while (gameSettings->keyBindAttack->isPressed());
        while (gameSettings->keyBindUseItem->isPressed());
        for (; gameSettings->keyBindPickBlock->isPressed();)
        {
            clickMiddleMouseButton();
        }
        if (attackDown)
        {
            if (attackRepeatTimer <= 0)
            {
                clickMouse(0);
                attackRepeatTimer = 5;
            }
            attackRepeatTimer--;
        }
        else
        {
            attackRepeatTimer = 0;
        }
        if (thePlayer->isUsingItem())
        {
            // As in the non-console branch, a touch hold owns the item-use
            // lifetime and must not be cancelled because no physical use key is held down.
            if (turnBuild.usesDesktopInput(*this) && !useDown)
            {
                playerController->onStoppedUsingItem(thePlayer);
            }
        }
        else if (playerController->isInCreativeMode())
        {
            creativeModeHandleMouseClick(1, useDown);
            if (creativeClickRepeatState == CREATIVE_CLICK_OLD_REPEAT && useDown && rightClickDelayTimer == 0)
            {
                clickMouse(1);
            }
        }
        else if (useDown)
        {
            if (!useKeyWasDown)
            {
                clickMouse(1);
            }
            else if (rightClickDelayTimer == 0 && !thePlayer->isRiding() && !thePlayer->isSprinting() && !thePlayer->isPlayerSleeping())
            {
                clickMouse(1);
            }
        }
        useKeyWasDown = useDown;
    }
    else
    {
        if (thePlayer != nullptr && thePlayer->isUsingItem())
        {
            // The touch hold owns its own item-use lifetime; the keyboard
            // release path must not cancel a bow draw or sword block on the
            // next tick just because the use key is not physically held.
            if (turnBuild.usesDesktopInput(*this) && !gameSettings->keyBindUseItem->pressed)
            {
                playerController->onStoppedUsingItem(thePlayer);
            }
            while (gameSettings->keyBindAttack->isPressed());
            while (gameSettings->keyBindUseItem->isPressed());
            while (gameSettings->keyBindPickBlock->isPressed());
        }
        else
        {
            if (thePlayer != nullptr)
            {
                for (; gameSettings->keyBindAttack->isPressed(); clickMouse(0))
                {
                }
                for (; gameSettings->keyBindUseItem->isPressed(); clickMouse(1))
                {
                }
                for (; gameSettings->keyBindPickBlock->isPressed(); clickMiddleMouseButton())
                {
                }
            }
        }
        if (thePlayer != nullptr && gameSettings->keyBindUseItem->pressed && rightClickDelayTimer == 0 && !thePlayer->isUsingItem())
        {
            clickMouse(1);
        }
    }
    // Pocket does nothing while an item is in use. The touch hold may overlap a block,
    // but a bow draw or sword block must not also damage that block.
    ItemStack* touchHeldItem = thePlayer != nullptr && thePlayer->inventory != nullptr ? thePlayer->inventory->getCurrentItem() : nullptr;
    const bool touchHoldingBow = touchHeldItem != nullptr && touchHeldItem->getItem() == Item::bow;
    const bool touchAttack = turnBuild.usesTouchscreen(*this) && touchControls.isBreaking() && !touchHoldingBow && !touchControls.isForceUse() && (thePlayer == nullptr || !thePlayer->isUsingItem());
    sendClickBlockToController(0, currentScreen == nullptr && (touchAttack || gameSettings->keyBindAttack->pressed) && inGameHasFocus);
    if (theWorld != nullptr)
    {
        if (thePlayer != nullptr)
        {
            joinPlayerCounter++;
            if (joinPlayerCounter == 30)
            {
                joinPlayerCounter = 0;
                theWorld->joinEntityInSurroundings(thePlayer);
            }
        }
        theWorld->difficultySetting = theWorld->multiplayerWorld ? 1 : gameSettings->difficulty;
        util::Profiler::endStartSection("gameRenderer");
        if (!isGamePaused)
        {
            entityRenderer->updateRenderer();
        }
        turnBuild.applyMovement(*this);
        util::Profiler::endStartSection("levelRenderer");
        if (!isGamePaused)
        {
            renderGlobal->updateClouds();
        }
        util::Profiler::endStartSection("level");
        if (!isGamePaused)
        {
            if (theWorld->lightningFlash > 0)
            {
                theWorld->lightningFlash--;
            }
            // Touching its void returns the player to the overworld spawn.
            if (thePlayer != nullptr && theWorld->worldProvider != nullptr && theWorld->worldProvider->worldType == 1 && theWorld->getWorldInfo()->func_46133_t() == RevisionEngine::EnumWorldType::BETA && thePlayer->posY < 0.0 && thePlayer->getEntityHealth() > 0)
            {
                respawn(false, 0, true);
                return;
            }
            theWorld->updateEntities();
        }
        if (!isGamePaused || isMultiplayerWorld() || isIntegratedServerRunning())
        {
            theWorld->setAllowedMobSpawns(theWorld->difficultySetting > 0, true);
            theWorld->tick();
        }
        if (mcLanServer != nullptr)
        {
            mcLanServer->tick();
        }
        util::Profiler::endStartSection("animateTick");
        if (!isGamePaused && theWorld != nullptr && theWorld->isTickingEnabled())
        {
            theWorld->randomDisplayUpdates(util::MathHelper::floor_double(thePlayer->posX), util::MathHelper::floor_double(thePlayer->posY), util::MathHelper::floor_double(thePlayer->posZ));
        }
        util::Profiler::endStartSection("particles");
        if (!isGamePaused && effectRenderer != nullptr)
        {
            effectRenderer->updateEffects();
        }
    }
    util::Profiler::endSection();
    systemTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

void Minecraft::tickTouchControls()
{
    turnBuild.tick(*this);
    if (touchUseHeld)
    {
        if (!turnBuild.usesTouchscreen(*this) || currentScreen != nullptr || !touchControls.isBreaking())
        {
            touchStopBreaking();
        }
        else
        {
            touchContinueHold();
        }
    }
}

void Minecraft::sendClickBlockToController(int i, bool flag)
{
    if (!flag)
    {
        leftClickCounter = 0;
    }
    if (i == 0 && leftClickCounter > 0)
    {
        return;
    }
    if (flag && objectMouseOver != nullptr && objectMouseOver->typeOfHit == util::MovingObjectType::Tile && i == 0)
    {
        const int j = objectMouseOver->blockX;
        const int k = objectMouseOver->blockY;
        const int l = objectMouseOver->blockZ;
        // Buckets and bottles may select a source block for interaction,
        // but water and lava must never enter the block-damage stream.
        if (theWorld != nullptr && theWorld->isLiquidBlock(j, k, l))
        {
            playerController->resetBlockRemoving();
            return;
        }
        playerController->onPlayerDamageBlock(j, k, l, objectMouseOver->sideHit);
        if (thePlayer->canPlayerEdit(j, k, l) && effectRenderer != nullptr)
        {
            effectRenderer->addBlockHitEffects(j, k, l, objectMouseOver->sideHit);
            thePlayer->swingItem();
        }
    }
    else
    {
        playerController->resetBlockRemoving();
    }
}

void Minecraft::touchBeginBreaking()
{
    if (thePlayer == nullptr || playerController == nullptr || currentScreen != nullptr)
    {
        return;
    }
    leftClickCounter = 0;
    touchUseHeld = true;
    if (!playerController->isInCreativeMode() && theWorld != nullptr && objectMouseOver != nullptr &&
        objectMouseOver->typeOfHit == util::MovingObjectType::Tile)
    {
        int fireX = objectMouseOver->blockX;
        int fireY = objectMouseOver->blockY;
        int fireZ = objectMouseOver->blockZ;
        if (theWorld->getBlockId(fireX, fireY, fireZ) != Block::fire->blockID)
        {
            switch (objectMouseOver->sideHit)
            {
                case 0: fireY--; break;
                case 1: fireY++; break;
                case 2: fireZ--; break;
                case 3: fireZ++; break;
                case 4: fireX--; break;
                case 5: fireX++; break;
                default: break;
            }
        }
        if (theWorld->getBlockId(fireX, fireY, fireZ) == Block::fire->blockID &&
            thePlayer->canPlayerEdit(fireX, fireY, fireZ))
        {
            theWorld->playAuxSFXAtEntity(thePlayer, 1004, fireX, fireY, fireZ, 0);
            theWorld->setBlockWithNotify(fireX, fireY, fireZ, 0);
            thePlayer->swingItem();
        }
    }
    if (!touchSwordAtBlock())
    {
        touchUseHeldItem();
    }
    if (objectMouseOver != nullptr && objectMouseOver->typeOfHit == util::MovingObjectType::Tile &&
        !thePlayer->isUsingItem())
    {
        sendClickBlockToController(0, true);
    }
}

void Minecraft::touchContinueHold()
{
    if (!touchUseHeld || thePlayer == nullptr || playerController == nullptr)
    {
        return;
    }
    if (currentScreen != nullptr)
    {
        touchStopBreaking();
        return;
    }
    // Long-use items (food, bow, potions) own their countdown through itemInUse
    // Instant-use items repeat at the normal use delay. Keep this on the
    // item-use path even when the crosshair is over a block; otherwise
    // food and other usable items would fall back to placement logic.
    if (thePlayer->isUsingItem())
    {
        return;
    }
    // Holding a sword over a block is the destroy gesture; repeating the item
    // use here would raise the guard after the use delay and stop the mining.
    if (touchSwordAtBlock())
    {
        return;
    }
    if (rightClickDelayTimer == 0)
    {
        // Entity interaction uses the same cooldown as a desktop right click.
        // Re-issuing it every tick made held touches consume or attack far faster than the mouse path.
        if (objectMouseOver != nullptr && objectMouseOver->typeOfHit == util::MovingObjectType::Entity &&
            objectMouseOver->entityHit != nullptr)
        {
            rightClickDelayTimer = (gameSettings->interactionStyle == 1) ? 5 : 4;
            playerController->interactWithEntity(thePlayer, objectMouseOver->entityHit);
            return;
        }
        touchUseHeldItem();
    }
}

void Minecraft::touchStopBreaking()
{
    touchUseHeld = false;
    if (playerController == nullptr)
    {
        return;
    }
    sendClickBlockToController(0, false);
    if (thePlayer != nullptr && thePlayer->isUsingItem())
    {
        playerController->onStoppedUsingItem(thePlayer);
    }
}

void Minecraft::touchTapWorld()
{
    if (thePlayer == nullptr || currentScreen != nullptr || objectMouseOver == nullptr)
    {
        return;
    }
    // Pocket use/place on a block, attack an entity, and do nothing in empty air.
    if (objectMouseOver->typeOfHit == util::MovingObjectType::Entity)
    {
        leftClickCounter = 0;
        clickMouse(0);
    }
    else if (objectMouseOver->typeOfHit == util::MovingObjectType::Tile)
    {
        touchTapBlock();
    }
}

void Minecraft::touchUseHeldItem()
{
    if (thePlayer == nullptr || playerController == nullptr || theWorld == nullptr ||
        currentScreen != nullptr)
    {
        return;
    }
    ItemStack* itemstack = thePlayer->inventory->getCurrentItem();
    if (itemstack == nullptr)
    {
        return;
    }
    rightClickDelayTimer = (gameSettings->interactionStyle == 1) ? 5 : 4;
    if (playerController->sendUseItem(thePlayer, theWorld, itemstack))
    {
        if (entityRenderer != nullptr && entityRenderer->itemRenderer != nullptr)
        {
            entityRenderer->itemRenderer->func_9450_c();
        }
    }
}

bool Minecraft::touchSwordAtBlock() const
{
    if (objectMouseOver == nullptr || objectMouseOver->typeOfHit != util::MovingObjectType::Tile)
    {
        return false;
    }
    if (thePlayer == nullptr || thePlayer->inventory == nullptr)
    {
        return false;
    }
    ItemStack* held = thePlayer->inventory->getCurrentItem();
    if (held == nullptr || held->getItem() == nullptr)
    {
        return false;
    }
    return dynamic_cast<RevisionEngine::ItemSword*>(held->getItem()) != nullptr;
}

void Minecraft::touchTapBlock()
{
    if (thePlayer == nullptr || playerController == nullptr || theWorld == nullptr ||
        currentScreen != nullptr || objectMouseOver == nullptr ||
        objectMouseOver->typeOfHit != util::MovingObjectType::Tile)
    {
        return;
    }

    // A quick tap is the build/place path. It intentionally has no sendUseItem
    // fallback: tapping a block with food or another usable item must not eat,
    // throw, or otherwise use the item. Placement therefore only happens when
    // the held stack's own onItemUse/onItemRightClick logic places a block or placeable item.
    ItemStack* itemstack = thePlayer->inventory->getCurrentItem();
    const int stackSize = itemstack == nullptr ? 0 : itemstack->stackSize;
    rightClickDelayTimer = (gameSettings->interactionStyle == 1) ? 5 : 4;
    if (playerController->onPlayerRightClick(thePlayer, theWorld, itemstack, objectMouseOver->blockX, objectMouseOver->blockY, objectMouseOver->blockZ, objectMouseOver->sideHit))
    {
        thePlayer->swingItem();
        if (itemstack == nullptr)
        {
            return;
        }
        if (itemstack->stackSize == 0)
        {
            thePlayer->inventory->mainInventory[thePlayer->inventory->currentItem] = nullptr;
        }
        else if (itemstack->stackSize != stackSize || playerController->isInCreativeMode())
        {
            if (entityRenderer != nullptr && entityRenderer->itemRenderer != nullptr)
            {
                entityRenderer->itemRenderer->func_9449_b();
            }
        }
    }
}

bool Minecraft::clickMouse(int i)
{
    if (i == 0 && leftClickCounter > 0)
    {
        return false;
    }
    if (i == 0)
    {
        thePlayer->swingItem();
    }
    if (i == 1)
    {
        rightClickDelayTimer = (gameSettings->interactionStyle == 1) ? 5 : 4;
    }
    bool flag = true;
    RevisionEngine::ItemStack* itemstack = thePlayer->inventory->getCurrentItem();
    if (objectMouseOver == nullptr)
    {
        if (i == 0 && playerController->func_35641_g())
        {
            leftClickCounter = 10;
        }
    }
    else if (objectMouseOver->typeOfHit == util::MovingObjectType::Entity)
    {
        if (i == 0)
        {
            playerController->attackEntity(thePlayer, objectMouseOver->entityHit);
        }
        if (i == 1)
        {
            playerController->interactWithEntity(thePlayer, objectMouseOver->entityHit);
        }
    }
    else if (objectMouseOver->typeOfHit == util::MovingObjectType::Tile)
    {
        const int j = objectMouseOver->blockX;
        const int k = objectMouseOver->blockY;
        const int l = objectMouseOver->blockZ;
        const int i1 = objectMouseOver->sideHit;
        if (i == 0)
        {
            // A liquid is a valid item-use target for a bucket or bottle, but it is not breakable.
            if (theWorld == nullptr || !theWorld->isLiquidBlock(j, k, l))
            {
                playerController->clickBlock(j, k, l, objectMouseOver->sideHit);
            }
        }
        else
        {
            RevisionEngine::ItemStack* itemstack2 = itemstack;
            const int j1 = itemstack2 == nullptr ? 0 : itemstack2->stackSize;
            if (playerController->onPlayerRightClick(thePlayer, theWorld, itemstack2, j, k, l, i1))
            {
                flag = false;
                thePlayer->swingItem();
            }
            if (itemstack2 == nullptr)
            {
                return false;
            }
            if (itemstack2->stackSize == 0)
            {
                thePlayer->inventory->mainInventory[thePlayer->inventory->currentItem] = nullptr;
            }
            else if (itemstack2->stackSize != j1 || playerController->isInCreativeMode())
            {
                if (entityRenderer != nullptr && entityRenderer->itemRenderer != nullptr)
                {
                    entityRenderer->itemRenderer->func_9449_b();
                }
            }
        }
    }
    if (flag && i == 1)
    {
        RevisionEngine::ItemStack* itemstack1 = thePlayer->inventory->getCurrentItem();
        if (itemstack1 != nullptr && playerController->sendUseItem(thePlayer, theWorld, itemstack1))
        {
            if (entityRenderer != nullptr && entityRenderer->itemRenderer != nullptr)
            {
                entityRenderer->itemRenderer->func_9450_c();
            }
        }
    }
    return i == 1 && !flag;
}

void Minecraft::creativeModeHandleMouseClick(int button, bool buttonPressed)
{
    // While the use button is held in creative mode, auto-repeat placement only when the
    // player has swept a whole unit from the last click position, snapping the pick to the
    // ideal position so repeated placements stay on a regular grid.
    if (buttonPressed)
    {
        if (creativeClickRepeatState == CREATIVE_CLICK_OLD_REPEAT)
        {
            return;
        }
        if (creativeClickRepeatState != CREATIVE_CLICK_INVALID)
        {
            if (creativeClickRepeatState == CREATIVE_CLICK_DISABLED)
            {
                return;
            }
            if (thePlayer->isSprinting())
            {
                creativeClickRepeatState = CREATIVE_CLICK_DISABLED;
                return;
            }
            float dX = static_cast<float>(thePlayer->posX) - creativeRepeatX;
            float dY = static_cast<float>(thePlayer->posY) - creativeRepeatY;
            float dZ = static_cast<float>(thePlayer->posZ) - creativeRepeatZ;
            bool newClick = false;
            const float ddx = dX - creativeRepeatDX;
            const float ddy = dY - creativeRepeatDY;
            const float ddz = dZ - creativeRepeatDZ;
            if (creativeClickRepeatState == CREATIVE_CLICK_MOVING)
            {
                const float deltaChange = RevisionEngine::util::MathHelper::sqrt_float(ddx * ddx + ddy * ddy + ddz * ddz);
                if (deltaChange < 0.01f)
                {
                    creativeClickRepeatState = CREATIVE_CLICK_STOPPED;
                    creativeRepeatTolerance = 0.0f;
                }
            }
            else if (creativeClickRepeatState == CREATIVE_CLICK_STOPPED)
            {
                const float deltaChange = RevisionEngine::util::MathHelper::sqrt_float(ddx * ddx + ddy * ddy + ddz * ddz);
                if (deltaChange >= 0.01f)
                {
                    creativeClickRepeatState = CREATIVE_CLICK_MOVING;
                    creativeRepeatTolerance = 0.0f;
                }
                else
                {
                    creativeRepeatTolerance += 0.1f;
                    if (creativeRepeatTolerance > 0.7f)
                    {
                        creativeRepeatTolerance = 0.0f;
                        creativeClickRepeatState = CREATIVE_CLICK_INIT;
                    }
                }
            }
            creativeRepeatDX = dX;
            creativeRepeatDY = dY;
            creativeRepeatDZ = dZ;
            if (std::fabs(dX) >= 1.0f)
            {
                dX = (dX < 0.0f) ? std::ceil(dX) : std::floor(dX);
                newClick = true;
            }
            else if (std::fabs(dY) >= 1.0f)
            {
                dY = (dY < 0.0f) ? std::ceil(dY) : std::floor(dY);
                newClick = true;
            }
            else if (std::fabs(dZ) >= 1.0f)
            {
                dZ = (dZ < 0.0f) ? std::ceil(dZ) : std::floor(dZ);
                newClick = true;
            }
            if (!newClick && creativeRepeatTolerance > 0.0f)
            {
                const float target = 1.0f - creativeRepeatTolerance;
                if (std::fabs(dX) >= target)
                {
                    newClick = true;
                }
                if (std::fabs(dY) >= target)
                {
                    newClick = true;
                }
                if (std::fabs(dZ) >= target)
                {
                    newClick = true;
                }
            }
            if (newClick)
            {
                creativeRepeatX += dX;
                creativeRepeatY += dY;
                creativeRepeatZ += dZ;
                // Re-pick from the ideal click position rather than the current one.
                const double oldX = thePlayer->posX;
                const double oldY = thePlayer->posY;
                const double oldZ = thePlayer->posZ;
                thePlayer->posX = creativeRepeatX;
                thePlayer->posY = creativeRepeatY;
                thePlayer->posZ = creativeRepeatZ;
                entityRenderer->getMouseOver(1.0f);
                thePlayer->posX = oldX;
                thePlayer->posY = oldY;
                thePlayer->posZ = oldZ;
                clickMouse(button);
                if (creativeClickRepeatState == CREATIVE_CLICK_STOPPED)
                {
                    creativeClickRepeatState = CREATIVE_CLICK_INIT;
                    creativeRepeatTolerance = 0.0f;
                }
                else
                {
                    creativeClickRepeatState = CREATIVE_CLICK_MOVING;
                    creativeRepeatTolerance = 0.0f;
                }
            }
        }
        else
        {
            creativeRepeatX = static_cast<float>(thePlayer->posX);
            creativeRepeatY = static_cast<float>(thePlayer->posY);
            creativeRepeatZ = static_cast<float>(thePlayer->posZ);
            const bool itemPlaced = clickMouse(button);
            if (thePlayer->isSprinting() || thePlayer->isRiding() || thePlayer->isPlayerSleeping())
            {
                creativeClickRepeatState = CREATIVE_CLICK_DISABLED;
            }
            else if (itemPlaced)
            {
                creativeClickRepeatState = CREATIVE_CLICK_INIT;
                creativeRepeatTolerance = 0.0f;
            }
            else
            {
                creativeClickRepeatState = CREATIVE_CLICK_OLD_REPEAT;
            }
        }
    }
    else
    {
        creativeClickRepeatState = CREATIVE_CLICK_INVALID;
    }
}

void Minecraft::clickMiddleMouseButton()
{
    if (objectMouseOver == nullptr)
    {
        return;
    }
    // Picking a mob yields its monster placer with the mob's spawn-egg id
    if (objectMouseOver->typeOfHit == util::MovingObjectType::Entity)
    {
        Entity* hit = objectMouseOver->entityHit;
        if (hit == nullptr || Item::field_44019_bC == nullptr)
        {
            return;
        }
        // EntityCreature covers both hostile mobs and animals; anything else
        // (items, projectiles, paintings) has no placer to give.
        if (dynamic_cast<EntityCreature*>(hit) == nullptr)
        {
            return;
        }
        const int mobId = EntityList::getEntityID(hit);
        if (mobId < 0)
        {
            return;
        }
        // ItemStack(Item*) keys off shiftedIndex (256 + item id), unlike block
        // stacks which key off the raw blockID.
        thePlayer->inventory->setCurrentItem(Item::field_44019_bC->shiftedIndex, mobId, true, playerController->isInCreativeMode());
        return;
    }
    int i = theWorld->getBlockId(objectMouseOver->blockX, objectMouseOver->blockY, objectMouseOver->blockZ);
    if (i == RevisionEngine::Block::grass->blockID)
    {
        i = RevisionEngine::Block::dirt->blockID;
    }
    if (i == RevisionEngine::Block::stairDouble->blockID)
    {
        i = RevisionEngine::Block::stairSingle->blockID;
    }
    if (i == RevisionEngine::Block::bedrock->blockID)
    {
        i = RevisionEngine::Block::stone->blockID;
    }
    int j = 0;
    bool flag = false;
    if (RevisionEngine::Item::itemsList[i] != nullptr && RevisionEngine::Item::itemsList[i]->getHasSubtypes())
    {
        j = theWorld->getBlockMetadata(objectMouseOver->blockX, objectMouseOver->blockY, objectMouseOver->blockZ);
        flag = true;
    }
    thePlayer->inventory->setCurrentItem(i, j, flag, playerController->isInCreativeMode());
}

void Minecraft::forceReload()
{
    renderEngine->refreshTextures();
}

bool Minecraft::isMultiplayerWorld()
{
    return theWorld != nullptr && theWorld->multiplayerWorld;
}

std::string Minecraft::shareToLAN(const std::string& gameMode, bool allowCommands)
{
    if (isIntegratedServerRunning())
    {
        return "127.0.0.1:" + std::to_string(static_cast<int>(mcLanServer->getPort()));
    }

    std::string motd = "Minecraft World";
    if (theWorld != nullptr && theWorld->getWorldInfo() != nullptr)
    {
        motd = theWorld->getWorldInfo()->getWorldName();
    }

    RevisionEngine::LanServerContext context;
    context.world = theWorld;
    context.hostPlayer = thePlayer;
    if (gameMode == "creative")
    {
        context.serverMode = 1;
    }
    else
    {
        context.serverMode = 0;
    }
    context.chatHook = [this](const std::string& line)
    {
        if (ingameGUI != nullptr)
        {
            ingameGUI->addChatMessage(line);
        }
    };
    context.allowCommands = allowCommands;

    std::unique_ptr<RevisionEngine::LanServerManager> manager = std::make_unique<RevisionEngine::LanServerManager>();
    const std::string address = manager->start(motd, context);
    if (address.empty())
    {
        return "";
    }
    mcLanServer = std::move(manager);

    // Java: Minecraft.startIntegratedServer creates the config manager in the
    // world save folder and activates its ban lists while the server runs.
    if (serverConfigManager == nullptr)
    {
        serverConfigManager =
            std::make_unique<RevisionEngine::ServerConfigurationManager>(std::filesystem::path(dataDir));
    }
    serverConfigManager->setBanListsActive(true);
    if (saveHandler != nullptr)
    {
        serverConfigManager->setPlayersDirectory(
            static_cast<RevisionEngine::SaveHandler*>(saveHandler)->getPlayersDirectory());
    }
    mcLanServer->setConfigurationManager(serverConfigManager.get());

    return address;
}

bool Minecraft::isIntegratedServerRunning() const
{
    return mcLanServer != nullptr && mcLanServer->isRunning();
}

void Minecraft::setEnableProfiling(bool enable)
{
    enableProfiling = enable;
}

bool Minecraft::isWindowFocused() const
{
    return window->hasFocus();
}

namespace
{
const char* const kBrightnessVertexShader =
    "#version 120\n"
    "void main()\n"
    "{\n"
    "    gl_TexCoord[0] = gl_MultiTexCoord0;\n"
    "    gl_Position = ftransform();\n"
    "}\n";

const char* const kBrightnessFragmentShader =
    "#version 120\n"
    "uniform sampler2D screenTex;\n"
    "uniform float gammaExponent;\n"
    "void main()\n"
    "{\n"
    "    vec4 texel = texture2D(screenTex, gl_TexCoord[0].xy);\n"
    "    gl_FragColor = vec4(pow(clamp(texel.rgb, 0.0, 1.0), vec3(gammaExponent)), 1.0);\n"
    "}\n";

// Builds the gamma pass once. Returns false, after reporting the compiler log,
// when the driver cannot provide GLSL; brightness is then left at the frame's
// own values rather than replaced by a different (additive) transfer.
bool buildBrightnessProgram(unsigned int& program, int& exponentLocation)
{
    const GLBuint shaders[2] = {glCreateShader(0x8B31), glCreateShader(0x8B30)}; // vertex, fragment
    const char* const sources[2] = {kBrightnessVertexShader, kBrightnessFragmentShader};
    char log[1024] = {0};

    for (int i = 0; i < 2; i++)
    {
        glShaderSource(shaders[i], 1, &sources[i], nullptr);
        glCompileShader(shaders[i]);
        int compiled = 0;
        glGetShaderiv(shaders[i], 0x8B81, &compiled); // GL_COMPILE_STATUS
        if (compiled == 0)
        {
            glGetShaderInfoLog(shaders[i], sizeof(log), nullptr, log);
            std::fprintf(stderr, "Minecraft: brightness %s shader failed: %s\n", i == 0 ? "vertex" : "fragment", log);
            return false;
        }
    }

    program = glCreateProgram();
    glAttachShader(program, shaders[0]);
    glAttachShader(program, shaders[1]);
    glLinkProgram(program);
    int linked = 0;
    glGetProgramiv(program, 0x8B82, &linked); // GL_LINK_STATUS
    if (linked == 0)
    {
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Minecraft: brightness program failed: %s\n", log);
        return false;
    }
    exponentLocation = glGetUniformLocation(program, "gammaExponent");
    return exponentLocation >= 0;
}
} // namespace

void Minecraft::applyScreenBrightness() const
{
    if (gameSettings == nullptr || displayWidth <= 0 || displayHeight <= 0)
    {
        return;
    }
    // Only correct pixels that were painted for this frame.
    if (!frameRepainted)
    {
        return;
    }
    frameRepainted = false;
    // Console "Gamma" is an integer 0-100% with a 50% midpoint.
    const float exponent = 1.25f / (1.5f * gameSettings->brightness + 0.5f);
    if (exponent > 0.9995f && exponent < 1.0005f)
    {
        return;
    }

    if (brightnessShaderState == 0)
    {
        brightnessShaderState =
            (renderEngine != nullptr && buildBrightnessProgram(brightnessProgram, brightnessExponentLocation)) ? 1 : 2;
    }
    if (brightnessShaderState != 1 || renderEngine == nullptr)
    {
        return;
    }

    // The pass samples the frame it has just drawn, one texel per pixel, so the
    // copy texture follows the window size.
    if (brightnessTexture == 0 || brightnessTextureWidth != displayWidth || brightnessTextureHeight != displayHeight)
    {
        if (brightnessTexture != 0)
        {
            renderEngine->deleteTexture(static_cast<int>(brightnessTexture));
        }
        brightnessTexture =
            static_cast<unsigned int>(renderEngine->allocateAndSetupTexture(ImageData::create(displayWidth, displayHeight)));
        renderEngine->bindTexture(static_cast<int>(brightnessTexture));
        renderEngine->setBoundTextureFilter(true);
        brightnessTextureWidth = displayWidth;
        brightnessTextureHeight = displayHeight;
    }

    glMatrixMode(5889); // GL_PROJECTION
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(displayWidth), static_cast<double>(displayHeight), 0.0, 1000.0, 3000.0);
    glMatrixMode(5890); // GL_TEXTURE
    glPushMatrix();
    glLoadIdentity();
    glMatrixMode(5888); // GL_MODELVIEW
    glPushMatrix();
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -2000.0f);
    glDisable(2929); // depth test
    glDisable(2896); // lighting
    glDisable(2884); // cull face
    glDisable(3008); // alpha test
    glDisable(2912); // fog
    glDisable(3042); // blend: the pass replaces the frame rather than mixing
    glEnable(3553);  // texture
    // Only RGB is written. The HUD, text and screens composite with per-pixel
    // alpha, and replacing the frame's alpha channel made every translucent
    // layer read as black.
    glColorMask(true, true, true, false);

    glActiveTexture(33984); // GL_TEXTURE0
    glBindTexture(3553, brightnessTexture);
    renderEngine->resetBoundTexture();
    glCopyTexSubImage2D(3553, 0, 0, 0, 0, 0, displayWidth, displayHeight);

    glUseProgram(brightnessProgram);
    glUniform1f(brightnessExponentLocation, exponent);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(7); // GL_QUADS
    // Texture v grows upwards from the copied frame's bottom row, so v = 1 is
    // the top of the screen.
    glTexCoord2f(0.0f, 1.0f);
    glVertex2f(0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f);
    glVertex2f(static_cast<GLBfloat>(displayWidth), 0.0f);
    glTexCoord2f(1.0f, 0.0f);
    glVertex2f(static_cast<GLBfloat>(displayWidth), static_cast<GLBfloat>(displayHeight));
    glTexCoord2f(0.0f, 0.0f);
    glVertex2f(0.0f, static_cast<GLBfloat>(displayHeight));
    glEnd();
    glUseProgram(0);

    glBlendFunc(770, 771);
    glColorMask(true, true, true, true);
    glPopMatrix();
    glMatrixMode(5890);
    glPopMatrix();
    glMatrixMode(5889);
    glPopMatrix();
    glMatrixMode(5888);

    // The pass turns alpha test, blend, culling and depth off so it covers the
    // whole window. A normal frame leaves them the other way round, and the
    // next frame's world pass runs before anything re-enables alpha test, so
    // without this cutout textures (leaves, glass, tall grass) would draw their
    // transparent texels as black whenever the brightness is off 50%.
    glEnable(2884);
    glEnable(2929);
    glEnable(3008);
    glDisable(3042);
}

void Minecraft::swapBuffers() const
{
    applyScreenBrightness();
    window->swapBuffers();
}

void Minecraft::getMousePosition(int& x, int& y) const
{
    // While the controller drives a screen, every reader (hover states, slot
    // selection, the cursor glyph) sees the virtual pointer instead of the parked OS cursor.
    if (isControllerPointerActive())
    {
        x = static_cast<int>(controllerPointerX);
        y = static_cast<int>(controllerPointerY);
        return;
    }
    window->getMousePosition(x, y);
}

bool Minecraft::isMouseButtonDown(int button) const
{
    // LWJGL Mouse.isButtonDown uses 0=left, 1=right, 2=middle.
    // SDL uses 1=left, 2=middle, 3=right.
    int sdlButton;
    switch (button)
    {
        case 0: sdlButton = 1; break;
        case 1: sdlButton = 3; break;
        case 2: sdlButton = 2; break;
        default: sdlButton = button; break;
    }
    return window->isMouseButtonDown(sdlButton);
}

int Minecraft::getMouseDWheel() const
{
    return window->getMouseDWheel();
}

void Minecraft::updateApplicationIcon()
{
    // Must match IDI_ICON_DAY / IDI_ICON_NIGHT in
    // platform/windows/Revision11.rc.
    constexpr int iconDay = 101;
    constexpr int iconNight = 102;

    // Off-world (title screen, main menu) keeps the default day icon instead
    // of flickering to night on the way in and out of a world.
    const int isDay = theWorld == nullptr ? 1 : (theWorld->isDaytime() ? 1 : 0);
    if (isDay == applicationIconIsDay)
    {
        return;
    }
    // Only record the new state once the icons are actually on the window, so a
    // failed swap is retried on a later tick instead of latching wrong.
    if (window->setIconFromResource(isDay != 0 ? iconDay : iconNight))
    {
        applicationIconIsDay = isDay;
    }
}

bool Minecraft::tick()
{
    window->pollEvents();
    if (window->shouldClose())
    {
        return false;
    }
    if (window->consumeGraphicsReset())
    {
        onGraphicsContextRestored();
    }
    if (window->hasFocus() != inGameHasFocus)
    {
        if (window->hasFocus())
        {
            if (thePlayer != nullptr && currentScreen == nullptr)
            {
                setIngameFocus();
            }
        }
        else
        {
            setIngameNotInFocus();
        }
    }
    if (window->getWidth() != displayWidth || window->getHeight() != displayHeight)
    {
        resize(window->getWidth(), window->getHeight());
    }
    updateApplicationIcon();
    // per-frame loop; the tick loop below is its "tick" child.
    util::Profiler::startSection("root");
    isGamePaused = currentScreen != nullptr && currentScreen->doesGuiPauseGame() && !isMultiplayerWorld() && !isIntegratedServerRunning();
    if (isGamePaused && theWorld != nullptr)
    {
        const float f = timer.renderPartialTicks;
        timer.updateTimer();
        timer.renderPartialTicks = f;
    }
    else
    {
        timer.updateTimer();
    }
    // profiled as "tick", and the elapsed nanos stored for the F3 overlay.
    const long long l = nowNanos();
    util::Profiler::startSection("tick");
    pollMouseAndKeyboard();
    for (int i = 0; i < timer.elapsedTicks; i++)
    {
        ticksRan++;
        runTick();
    }
    util::Profiler::endSection();
    lastTickNanos = nowNanos() - l;
    if (skipRenderWorld)
    {
        // Java schedules a render-skip tick through timer.skipRenderWorld
    }
    util::Profiler::endSection();

    return true;
}

void Minecraft::installResource(const std::string& name, const std::filesystem::path& file)
{
    const size_t slashPos = name.find('/');
    if (slashPos == std::string::npos) return;

    std::string category = name.substr(0, slashPos);
    std::string soundName = name.substr(slashPos + 1);

    // These are never used.
    if (sndManager == nullptr) return;

    if (category == "sound" || category == "newsound")
    {
        sndManager->addSound(soundName, file);
    }
    else if (category == "streaming")
    {
        sndManager->addStreaming(soundName, file);
    }
    else if (category == "music" || category == "newmusic")
    {
        sndManager->addMusic(soundName, file);
    }
}

void Minecraft::onSoundOptionsChanged()
{
    if (sndManager != nullptr)
    {
        sndManager->onSoundOptionsChanged();
    }
}

void Minecraft::onRenderOptionsChanged()
{
    if (renderGlobal != nullptr)
    {
        renderGlobal->loadRenderers();
    }
}

void Minecraft::refreshTextures()
{
    if (renderEngine != nullptr)
    {
        renderEngine->refreshTextures();
    }
}

void Minecraft::updateDebugProfilerName(int i)
{
    std::vector<util::ProfilerResult> list = util::Profiler::getProfilingData(debugProfilerName);
    if (list.empty())
    {
        return;
    }
    util::ProfilerResult profilerresult = list.front();
    list.erase(list.begin());
    if (i == 0)
    {
        if (!profilerresult.name.empty())
        {
            const std::size_t j = debugProfilerName.rfind('.');
            if (j != std::string::npos)
            {
                debugProfilerName = debugProfilerName.substr(0, j);
            }
        }
    }
    else
    {
        if (--i < static_cast<int>(list.size()) && list[static_cast<std::size_t>(i)].name != "unspecified")
        {
            if (!debugProfilerName.empty())
            {
                debugProfilerName += ".";
            }
            debugProfilerName += list[static_cast<std::size_t>(i)].name;
        }
    }
}

void Minecraft::displayDebugInfo(std::int64_t l)
{
    std::vector<util::ProfilerResult> list = util::Profiler::getProfilingData(debugProfilerName);
    if (list.empty())
    {
        return;
    }
    util::ProfilerResult profilerresult = list.front();
    list.erase(list.begin());
    const long long l1 = 0xfe502aL; // 120 millis in nanos -> the red bar cap
    if (prevFrameTime == -1LL)
    {
        prevFrameTime = nowNanos();
    }
    const long long l2 = nowNanos();
    tickTimes[numRecordedFrameTimes & (static_cast<int>(frameTimes.size()) - 1)] = l;
    frameTimes[numRecordedFrameTimes & (static_cast<int>(frameTimes.size()) - 1)] = l2 - prevFrameTime;
    numRecordedFrameTimes++;
    prevFrameTime = l2;

    glClear(256);
    glMatrixMode(5889);
    glEnable(2903);
    glLoadIdentity();
    glOrtho(0.0, displayWidth, displayHeight, 0.0, 1000.0, 3000.0);
    glMatrixMode(5888);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -2000.0f);
    glLineWidth(1.0f);
    glDisable(3553);
    RevisionEngine::Tessellator& tessellator = RevisionEngine::Tessellator::instance;
    const int i = static_cast<int>(l1 / 0x30d40L); // 120 millis in nanos / 1 millis
    tessellator.startDrawing(7);
    tessellator.setColorOpaque_I(0x20000000);
    tessellator.addVertex(0.0, displayHeight - i, 0.0);
    tessellator.addVertex(0.0, displayHeight, 0.0);
    tessellator.addVertex((double)frameTimes.size(), displayHeight, 0.0);
    tessellator.addVertex((double)frameTimes.size(), displayHeight - i, 0.0);
    tessellator.setColorOpaque_I(0x20200000);
    tessellator.addVertex(0.0, displayHeight - i * 2, 0.0);
    tessellator.addVertex(0.0, displayHeight - i, 0.0);
    tessellator.addVertex((double)frameTimes.size(), displayHeight - i, 0.0);
    tessellator.addVertex((double)frameTimes.size(), displayHeight - i * 2, 0.0);
    tessellator.draw();
    long long l3 = 0L;
    for (std::size_t j = 0; j < frameTimes.size(); j++)
    {
        l3 += frameTimes[j];
    }
    const int k = static_cast<int>(l3 / 0x30d40L / static_cast<long long>(frameTimes.size()));
    tessellator.startDrawing(7);
    tessellator.setColorOpaque_I(0x20400000);
    tessellator.addVertex(0.0, displayHeight - k, 0.0);
    tessellator.addVertex(0.0, displayHeight, 0.0);
    tessellator.addVertex((double)frameTimes.size(), displayHeight, 0.0);
    tessellator.addVertex((double)frameTimes.size(), displayHeight - k, 0.0);
    tessellator.draw();
    tessellator.startDrawing(1);
    for (int i1 = 0; i1 < static_cast<int>(frameTimes.size()); i1++)
    {
        const int k1 = ((i1 - numRecordedFrameTimes & (static_cast<int>(frameTimes.size()) - 1)) * 255) / static_cast<int>(frameTimes.size());
        int j2 = (k1 * k1) / 255;
        j2 = (j2 * j2) / 255;
        int i3 = (j2 * j2) / 255;
        i3 = (i3 * i3) / 255;
        if (frameTimes[static_cast<std::size_t>(i1)] > l1)
        {
            tessellator.setColorOpaque_I(0xff000000 + j2 * 0x10000);
        }
        else
        {
            tessellator.setColorOpaque_I(0xff000000 + j2 * 256);
        }
        const long long l4 = frameTimes[static_cast<std::size_t>(i1)] / 0x30d40L;
        const long long l5 = tickTimes[static_cast<std::size_t>(i1)] / 0x30d40L;
        tessellator.addVertex((double)i1 + 0.5, (double)((long long)displayHeight - l4) + 0.5, 0.0);
        tessellator.addVertex((double)i1 + 0.5, (double)displayHeight + 0.5, 0.0);
        tessellator.setColorOpaque_I(0xff000000 + j2 * 0x10000 + j2 * 256 + j2 * 1);
        tessellator.addVertex((double)i1 + 0.5, (double)((long long)displayHeight - l4) + 0.5, 0.0);
        tessellator.addVertex((double)i1 + 0.5, (double)((long long)displayHeight - (l4 - l5)) + 0.5, 0.0);
    }
    tessellator.draw();

    const int j1 = 160;
    const int i2 = displayWidth - j1 - 10;
    const int k2 = displayHeight - j1 * 2;
    glEnable(3042);
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_I(0, 200);
    tessellator.addVertex((double)i2 - (double)j1 * 1.1, (double)k2 - (double)j1 * 0.6 - 16.0, 0.0);
    tessellator.addVertex((double)i2 - (double)j1 * 1.1, (double)(k2 + j1 * 2), 0.0);
    tessellator.addVertex((double)i2 + (double)j1 * 1.1, (double)(k2 + j1 * 2), 0.0);
    tessellator.addVertex((double)i2 + (double)j1 * 1.1, (double)k2 - (double)j1 * 0.6 - 16.0, 0.0);
    tessellator.draw();
    glDisable(3042);

    double d = 0.0;
    for (std::size_t j3 = 0; j3 < list.size(); j3++)
    {
        util::ProfilerResult profilerresult1 = list[j3];
        const int i4 = util::MathHelper::floor_double(profilerresult1.sectionPercentage / 4.0) + 1;
        tessellator.startDrawing(6);
        tessellator.setColorOpaque_I(profilerresult1.getDisplayColor());
        tessellator.addVertex(i2, k2, 0.0);
        for (int k4 = i4; k4 >= 0; k4--)
        {
            const float f = static_cast<float>(((d + (profilerresult1.sectionPercentage * static_cast<double>(k4)) / static_cast<double>(i4)) * 3.1415927410125732 * 2.0) / 100.0);
            const float f2 = util::MathHelper::sin(f) * static_cast<float>(j1);
            const float f4 = util::MathHelper::cos(f) * static_cast<float>(j1) * 0.5f;
            tessellator.addVertex(static_cast<double>(i2) + static_cast<double>(f2), static_cast<double>(k2) - static_cast<double>(f4), 0.0);
        }
        tessellator.draw();
        tessellator.startDrawing(5);
        tessellator.setColorOpaque_I((profilerresult1.getDisplayColor() & 0xfefefe) >> 1);
        for (int i5 = i4; i5 >= 0; i5--)
        {
            const float f1 = static_cast<float>(((d + (profilerresult1.sectionPercentage * static_cast<double>(i5)) / static_cast<double>(i4)) * 3.1415927410125732 * 2.0) / 100.0);
            const float f3 = util::MathHelper::sin(f1) * static_cast<float>(j1);
            const float f5 = util::MathHelper::cos(f1) * static_cast<float>(j1) * 0.5f;
            tessellator.addVertex(static_cast<double>(i2) + static_cast<double>(f3), static_cast<double>(k2) - static_cast<double>(f5), 0.0);
            tessellator.addVertex(static_cast<double>(i2) + static_cast<double>(f3), (static_cast<double>(k2) - static_cast<double>(f5)) + 10.0, 0.0);
        }
        tessellator.draw();
        d += profilerresult1.sectionPercentage;
    }

    glEnable(3553);
    char label[256];
    std::string s;
    if (profilerresult.name != "unspecified")
    {
        s += "[0] ";
    }
    if (profilerresult.name.empty())
    {
        s += "ROOT ";
    }
    else
    {
        s += profilerresult.name + " ";
    }
    const int j4 = 0xffffff;
    fontRenderer->drawStringWithShadow(s, i2 - j1, k2 - j1 / 2 - 16, j4);
    std::snprintf(label, sizeof(label), "%.2f", profilerresult.globalPercentage);
    s = label;
    fontRenderer->drawStringWithShadow(s + "%", (i2 + j1) - fontRenderer->getStringWidth(s + "%"), k2 - j1 / 2 - 16, j4);
    for (std::size_t k3 = 0; k3 < list.size(); k3++)
    {
        util::ProfilerResult profilerresult2 = list[k3];
        std::string s1;
        if (profilerresult2.name != "unspecified")
        {
            s1 = "[" + std::to_string(k3 + 1) + "] ";
        }
        else
        {
            s1 = "[?] ";
        }
        s1 += profilerresult2.name;
        fontRenderer->drawStringWithShadow(s1, i2 - j1, k2 + j1 / 2 + static_cast<int>(k3) * 8 + 20, profilerresult2.getDisplayColor());
        std::snprintf(label, sizeof(label), "%.2f", profilerresult2.sectionPercentage);
        s1 = label;
        fontRenderer->drawStringWithShadow(s1 + "%", (i2 + j1) - 50 - fontRenderer->getStringWidth(s1 + "%"), k2 + j1 / 2 + static_cast<int>(k3) * 8 + 20, profilerresult2.getDisplayColor());
        std::snprintf(label, sizeof(label), "%.2f", profilerresult2.globalPercentage);
        s1 = label;
        fontRenderer->drawStringWithShadow(s1 + "%", (i2 + j1) - fontRenderer->getStringWidth(s1 + "%"), k2 + j1 / 2 + static_cast<int>(k3) * 8 + 20, profilerresult2.getDisplayColor());
    }
}

void Minecraft::render(float partialTicks)
{
    if (gameSettings->showDebugInfo)
    {
        if (!util::Profiler::profilingEnabled)
        {
            util::Profiler::clearProfiling();
        }
        util::Profiler::profilingEnabled = true;
    }
    else
    {
        util::Profiler::profilingEnabled = false;
        prevFrameTime = nowNanos();
    }

    // around the frame; the F3 pie/piano browses these.
    util::Profiler::startSection("root");

    // Fancy Grass is a sub-option of Fancy Graphics: when the global setting is
    // off the side overlay is suppressed regardless of the fancyGrass toggle.
    RevisionEngine::RenderBlocks::fancyGrass = gameSettings->fancyGraphics && gameSettings->fancyGrass;

    // from the player entity every frame, under Profiler "sound".
    util::Profiler::startSection("sound");
    if (sndManager != nullptr)
    {
        sndManager->func_338_a(thePlayer, timer.renderPartialTicks);
    }
    util::Profiler::endSection();
    if (playerController != nullptr)
    {
        playerController->setPartialTime(timer.renderPartialTicks);
    }
    if (panoramaRequested)
    {
        panoramaRequested = false;
        capturePanorama(partialTicks);
    }
    if (!skipRenderWorld)
    {
        util::Profiler::startSection("render");
        util::Profiler::startSection("gameRenderer");
        entityRenderer->renderFrame(partialTicks);
        util::Profiler::endSection();
        util::Profiler::endSection();
    }
    if (gameSettings->showDebugInfo)
    {
        displayDebugInfo(lastTickNanos);
    }
    if (guiAchievement)
    {
        guiAchievement->updateAchievementWindow();
    }
    applyScreenBrightness();
    screenshotListener();

    fpsCounter++;
    while (nowMillis() >= debugUpdateTime + 1000L)
    {
        debug = std::to_string(fpsCounter) + " fps, " + std::to_string(RevisionEngine::WorldRenderer::chunksUpdated) + " chunk updates";
        RevisionEngine::WorldRenderer::chunksUpdated = 0;
        debugUpdateTime += 1000L;
        fpsCounter = 0;
    }

    window->swapBuffers();
    util::Profiler::endSection(); // root
}

void Minecraft::capturePanorama(float partialTicks)
{
    // Creates an clean strip panorama of our current world position.
    // The strip is an equirectangular band: 360 x 63.22 degrees with
    // the horizon at row 48 (the 90-degree art's rows 128..465).

    if (!gameSettings->debugCamEnable || entityRenderer == nullptr || renderEngine == nullptr ||
        theWorld == nullptr || thePlayer == nullptr || renderViewEntity == nullptr || window == nullptr)
    {
        return;
    }

    constexpr int kStripWidth = 820;
    constexpr int kStripHeight = 144;
    constexpr int kFaceCount = 4;
    constexpr int kSupersample = 3;
    constexpr double kPi = 3.14159265358979323846;
    constexpr double kRadPerDeg = kPi / 180.0;
    // 360 degrees over 820 px horizontally and the same scale vertically, so
    // 144 rows cover 63.22 degrees.
    constexpr double kPixelsPerDegree = kStripWidth / 360.0;
    // Horizon row: 21.07 degrees of sky above, 42.14 degrees of ground below.
    constexpr double kHorizonRow = 48.0;
    // Height/width of a 90-degree-wide face. 110 degrees of vertical FOV is
    // needed because at its left/right border a face only reaches -45.3
    // degrees of elevation, just inside the band's -42.1 degree bottom edge.
    constexpr double kFaceHeightPerWidth = 1.4297;

    const int oldDisplayWidth = displayWidth;
    const int oldDisplayHeight = displayHeight;
    const int oldWindowWidth = window->getWidth();
    const int oldWindowHeight = window->getHeight();
    const bool wasFullscreen = window->isFullscreen();

    // Resize the application (windowed) so one face can be rendered at 512 px
    // wide, about twice the strip's angular resolution.
    if (!wasFullscreen)
    {
        window->setSize(512, static_cast<int>(std::lround(512.0 * kFaceHeightPerWidth)));
    }
    int drawableWidth = 0;
    int drawableHeight = 0;
    window->getDrawableSize(drawableWidth, drawableHeight);

    int faceWidth = drawableWidth < 512 ? drawableWidth : 512;
    int faceHeight = static_cast<int>(std::lround(faceWidth * kFaceHeightPerWidth));
    if (faceHeight > drawableHeight)
    {
        faceHeight = drawableHeight;
        faceWidth = static_cast<int>(std::lround(faceHeight / kFaceHeightPerWidth));
    }
    if (faceWidth < 128 || faceHeight < 128)
    {
        if (!wasFullscreen)
        {
            window->setSize(oldWindowWidth, oldWindowHeight);
        }
        if (ingameGUI != nullptr)
        {
            ingameGUI->addChatMessage("Panorama failed: window too small");
        }
        return;
    }

    // gluPerspective takes a vertical FOV; with tan(vfov/2) = height/width the
    // horizontal FOV comes out at exactly 90 degrees.
    const double faceFov = 2.0 * std::atan(static_cast<double>(faceHeight) / faceWidth) * 180.0 / kPi;
    const double tanHalfV = static_cast<double>(faceHeight) / faceWidth;

    const int oldThirdPersonView = gameSettings->thirdPersonView;
    const bool oldAnaglyph = gameSettings->anaglyph;
    float oldYaw = 0.0f;
    float oldPitch = 0.0f;
    entityRenderer->getDebugCamAngles(oldYaw, oldPitch);

    gameSettings->thirdPersonView = 0;
    gameSettings->anaglyph = false;
    entityRenderer->panoramaCapture = true;
    entityRenderer->setPanoramaFovOverride(static_cast<float>(faceFov));
    displayWidth = faceWidth;
    displayHeight = faceHeight;
    entityRenderer->renderWidth = faceWidth;
    entityRenderer->renderHeight = faceHeight;

    const std::size_t faceBytes = static_cast<std::size_t>(faceWidth) * faceHeight * 3;
    std::vector<unsigned char> faces(faceBytes * kFaceCount);
    std::vector<unsigned char> readBuffer(faceBytes);

    glPixelStorei(0x0D05, 1); // GL_PACK_ALIGNMENT
    for (int face = 0; face < kFaceCount; face++)
    {
        // Same position, same tick and the same partial time for every face:
        // only yaw changes, so all four come from one instant.
        entityRenderer->syncDebugCam(oldYaw + 90.0f * static_cast<float>(face), 0.0f);
        entityRenderer->renderWorld(partialTicks, 0LL);
        glReadPixels(0, 0, faceWidth, faceHeight, 0x1907, 0x1401, readBuffer.data());
        // glReadPixels rows run bottom-up; flip once so the resampler can index
        // each face like a top-down image.
        unsigned char* facePixels = faces.data() + faceBytes * static_cast<std::size_t>(face);
        for (int y = 0; y < faceHeight; y++)
        {
            std::memcpy(facePixels + static_cast<std::size_t>(y) * faceWidth * 3, readBuffer.data() + static_cast<std::size_t>(faceHeight - 1 - y) * faceWidth * 3, static_cast<std::size_t>(faceWidth) * 3);
        }
    }

    // Restore camera, projection and application dimensions before the normal
    // frame draws on top of this one.
    entityRenderer->setPanoramaFovOverride(0.0f);
    entityRenderer->panoramaCapture = false;
    entityRenderer->syncDebugCam(oldYaw, oldPitch);
    gameSettings->thirdPersonView = oldThirdPersonView;
    gameSettings->anaglyph = oldAnaglyph;
    displayWidth = oldDisplayWidth;
    displayHeight = oldDisplayHeight;
    entityRenderer->renderWidth = oldDisplayWidth;
    entityRenderer->renderHeight = oldDisplayHeight;
    if (!wasFullscreen)
    {
        window->setSize(oldWindowWidth, oldWindowHeight);
    }
    glViewport(0, 0, oldDisplayWidth, oldDisplayHeight);

    // Resample onto the equirectangular band. Each sample is a direction:
    // azimuth is linear in x and elevation linear in y, so the four cube faces
    // collapse into one constant angular scale with no edge magnification. The
    // nearest face centre is within +-45 degrees, so exactly one face supplies
    // the sample. A 3x3 box filter per output pixel handles the joins.
    struct ColumnSample
    {
        int face;
        int x0;
        int x1;
        double fx;
        double invCosDelta;
    };
    std::vector<ColumnSample> columns(static_cast<std::size_t>(kStripWidth) * kSupersample);
    for (int x = 0; x < kStripWidth; x++)
    {
        for (int s = 0; s < kSupersample; s++)
        {
            const double relative = (static_cast<double>(x) + (s + 0.5) / kSupersample) * (360.0 / kStripWidth);
            const int faceIndex = static_cast<int>(std::llround(relative / 90.0));
            const double delta = relative - 90.0 * faceIndex;
            const double tanDelta = std::tan(delta * kRadPerDeg);
            double px = faceWidth * 0.5 * (1.0 + tanDelta);
            if (px < 0.0)
            {
                px = 0.0;
            }
            if (px > faceWidth - 1.0)
            {
                px = faceWidth - 1.0;
            }
            const int x0 = static_cast<int>(px);
            ColumnSample& column = columns[static_cast<std::size_t>(x) * kSupersample + s];
            column.face = ((faceIndex % kFaceCount) + kFaceCount) % kFaceCount;
            column.x0 = x0;
            column.x1 = x0 + 1 < faceWidth ? x0 + 1 : faceWidth - 1;
            column.fx = px - x0;
            column.invCosDelta = 1.0 / std::cos(delta * kRadPerDeg);
        }
    }

    std::vector<double> rowTan(static_cast<std::size_t>(kStripHeight) * kSupersample);
    for (int y = 0; y < kStripHeight; y++)
    {
        for (int s = 0; s < kSupersample; s++)
        {
            const double elevation = (kHorizonRow - (static_cast<double>(y) + (s + 0.5) / kSupersample)) / kPixelsPerDegree;
            rowTan[static_cast<std::size_t>(y) * kSupersample + s] = std::tan(elevation * kRadPerDeg);
        }
    }

    std::vector<unsigned char> strip(static_cast<std::size_t>(kStripWidth) * kStripHeight * 3);
    constexpr int kSampleCount = kSupersample * kSupersample;
    for (int y = 0; y < kStripHeight; y++)
    {
        for (int x = 0; x < kStripWidth; x++)
        {
            int r = 0;
            int g = 0;
            int b = 0;
            for (int sy = 0; sy < kSupersample; sy++)
            {
                const double tanPhi = rowTan[static_cast<std::size_t>(y) * kSupersample + sy];
                for (int sx = 0; sx < kSupersample; sx++)
                {
                    const ColumnSample& column = columns[static_cast<std::size_t>(x) * kSupersample + sx];
                    const unsigned char* facePixels = faces.data() + faceBytes * static_cast<std::size_t>(column.face);
                    // Perspective projection inside the face: y_ndc = tan(phi) / cos(delta).
                    const double ndcY = tanPhi * column.invCosDelta;
                    double py = faceHeight * 0.5 * (1.0 - ndcY / tanHalfV);
                    if (py < 0.0)
                    {
                        py = 0.0;
                    }
                    if (py > faceHeight - 1.0)
                    {
                        py = faceHeight - 1.0;
                    }
                    const int y0 = static_cast<int>(py);
                    const int y1 = y0 + 1 < faceHeight ? y0 + 1 : faceHeight - 1;
                    const double fy = py - y0;
                    const unsigned char* row0 = facePixels + static_cast<std::size_t>(y0) * faceWidth * 3;
                    const unsigned char* row1 = facePixels + static_cast<std::size_t>(y1) * faceWidth * 3;
                    for (int c = 0; c < 3; c++)
                    {
                        const double top = row0[static_cast<std::size_t>(column.x0) * 3 + c] * (1.0 - column.fx) +
                                           row0[static_cast<std::size_t>(column.x1) * 3 + c] * column.fx;
                        const double bottom = row1[static_cast<std::size_t>(column.x0) * 3 + c] * (1.0 - column.fx) +
                                              row1[static_cast<std::size_t>(column.x1) * 3 + c] * column.fx;
                        const int value = static_cast<int>(top + (bottom - top) * fy + 0.5);
                        if (c == 0)
                        {
                            r += value;
                        }
                        else if (c == 1)
                        {
                            g += value;
                        }
                        else
                        {
                            b += value;
                        }
                    }
                }
            }
            unsigned char* out = strip.data() + (static_cast<std::size_t>(y) * kStripWidth + x) * 3;
            out[0] = static_cast<unsigned char>(r / kSampleCount);
            out[1] = static_cast<unsigned char>(g / kSampleCount);
            out[2] = static_cast<unsigned char>(b / kSampleCount);
        }
    }

    const std::string result = RevisionEngine::ScreenShotHelper::savePanorama(dataDir, strip.data(), kStripWidth, kStripHeight);
    if (ingameGUI != nullptr)
    {
        ingameGUI->addChatMessage(result + " (360x63 deg equirect)");
    }
}

void Minecraft::screenshotListener()
{
    if (pictureCamera != nullptr && pictureCamera->isDead)
    {
        // The tripod was removed between the shot and this frame; drop the
        // request instead of rendering from a dead entity.
        renderViewEntity = pictureCameraPreviousView != nullptr ? pictureCameraPreviousView : thePlayer;
        pictureCamera = nullptr;
        pictureCameraPreviousView = nullptr;
        if (gameSettings != nullptr)
        {
            gameSettings->hideGUI = pictureCameraPreviousHideGUI;
        }
    }
    if (pictureCamera != nullptr)
    {
        // The tripod's photo goes to the standard screenshots folder:
        // ScreenShotHelper always writes <dataDir>/screenshots.
        const std::string result = RevisionEngine::ScreenShotHelper::saveScreenshot(dataDir, displayWidth, displayHeight);
        if (ingameGUI != nullptr)
        {
            ingameGUI->addChatMessage(result);
        }
        renderViewEntity = pictureCameraPreviousView != nullptr ? pictureCameraPreviousView : thePlayer;
        pictureCamera = nullptr;
        pictureCameraPreviousView = nullptr;
        if (gameSettings != nullptr)
        {
            gameSettings->hideGUI = pictureCameraPreviousHideGUI;
        }
    }
    if (controllerScreenshotRequested)
    {
        // D-pad Up already had its edge consumed by pollController; capture the
        // finished frame it was pressed on, exactly like F2 below.
        controllerScreenshotRequested = false;
        const std::string result = RevisionEngine::ScreenShotHelper::saveScreenshot(dataDir, displayWidth, displayHeight);
        if (ingameGUI != nullptr)
        {
            ingameGUI->addChatMessage(result);
        }
    }
    const bool f2Down = window->isKeyPressed(sdlScancodeFromLwjglKey(60));
    if (f2Down)
    {
        if (!isTakingScreenshot)
        {
            isTakingScreenshot = true;
            std::string result = RevisionEngine::ScreenShotHelper::saveScreenshot(dataDir, displayWidth, displayHeight);
            if (ingameGUI != nullptr)
            {
                ingameGUI->addChatMessage(result);
            }
        }
    }
    else
    {
        isTakingScreenshot = false;
    }
}

} // namespace RevisionEngine::client


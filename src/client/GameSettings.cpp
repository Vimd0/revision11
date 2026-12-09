#include "client/GameSettings.h"
#include "platform/AppPlatform.h"
#include "util/EnvironmentMode.h"

#include "client/Minecraft.h"
#include "locale/StringTranslate.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/gui/screens/GuiIngame.h"
#include "client/renderer/entity/EntityRenderer.h"
#include "client/KeyNames.h"
#include "util/MathHelper.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>

namespace RevisionEngine::util
{

const char* const GameSettings::RENDER_DISTANCES[4] = {"options.renderDistance.far", "options.renderDistance.normal", "options.renderDistance.short", "options.renderDistance.tiny"};
const char* const GameSettings::DIFFICULTIES[4] = {"options.difficulty.peaceful", "options.difficulty.easy", "options.difficulty.normal", "options.difficulty.hard"};
const char* const GameSettings::GUISCALES[4] = {"options.guiScale.auto", "options.guiScale.small", "options.guiScale.normal", "options.guiScale.large"};
const char* const GameSettings::PARTICLES[3] = {"options.particles.all", "options.particles.decreased", "options.particles.minimal"};
const char* const GameSettings::LIMIT_FRAMERATES[3] = {"performance.max", "performance.balanced", "performance.powersaver"};
const char* const GameSettings::CHAT_VISIBILITIES[3] = {"options.chat.visibility.full", "options.chat.visibility.system", "options.chat.visibility.hidden"};
const char* const GameSettings::AMBIENT_OCCLUSIONS[3] = {"options.ao.off", "options.ao.min", "options.ao.max"};
const char* const GameSettings::SKINS[10] = {"options.skin.auto", "options.skin.default", "options.skin.tennis", "options.skin.tuxedo", "options.skin.athlete", "options.skin.scottish", "options.skin.prisoner", "options.skin.cyclist", "options.skin.boxer", "options.skin.custom"};
const char* const GameSettings::LOGOS[3] = {"options.logo.java", "options.logo.revision11", "options.logo.3d"};
const char* const GameSettings::BACKGROUND_TYPES[3] = {"options.backgroundType.java", "options.backgroundType.console", "options.backgroundType.beta"};
const char* const GameSettings::INTERACTION_STYLES[2] = {"options.interaction.java", "options.interaction.console"};
const char* const GameSettings::FLIGHT_STYLES[2] = {"options.flight.java", "options.flight.console"};
const char* const GameSettings::THIRD_PERSON_CAMERAS[2] = {"options.frontThirdPerson.java", "options.frontThirdPerson.console"};
const char* const GameSettings::THIRD_PERSON_VIEWS[3] = {"options.thirdPerson.off", "options.thirdPerson.behind", "options.thirdPerson.front"};
const char* const GameSettings::UI_THEMES[3] = {"options.uiTheme.java", "options.uiTheme.console", "options.uiTheme.pocket"};
const char* const GameSettings::TERRAIN_STYLES[3] = {"options.terrain.default", "options.terrain.beta", "options.terrain.pocket"};

namespace
{

std::vector<std::string> split(const std::string& s, char delim)
{
    std::vector<std::string> parts;
    std::size_t start = 0;
    for (std::size_t i = 0; i <= s.size(); i++)
    {
        if (i == s.size() || s[i] == delim)
        {
            parts.push_back(s.substr(start, i - start));
            start = i + 1;
        }
    }
    return parts;
}

std::string javaFloat(float value)
{
    char buf[64];
    const auto result = std::to_chars(buf, buf + sizeof(buf), value, std::chars_format::general);
    std::string s(buf, result.ptr);
    if (s.find_first_of(".eE") == std::string::npos)
    {
        s += ".0";
    }
    return s;
}

} // namespace

GameSettings::GameSettings(client::Minecraft* minecraft, const std::filesystem::path& appDir) : mc(minecraft)
{
    initDefaults();
    optionsFile = appDir / "options.txt";
    loadOptions();
}

GameSettings::GameSettings() : mc(nullptr)
{
    initDefaults();
}

GameSettings::~GameSettings()
{
    for (KeyBinding* binding : keyBindings)
    {
        delete binding;
    }
    KeyBinding::clearAllBindings();
}

void GameSettings::initDefaults()
{
    musicVolume = 1.0f;
    soundVolume = 1.0f;
    mouseSensitivity = 0.5f;
    invertMouse = false;
    renderDistance = 0;
    viewBobbing = true;
    anaglyph = false;
    advancedOpengl = platform::AppPlatform::get().isTouchscreen(); // Improves performance on GLES devices.
    limitFramerate = 0;
    fancyGraphics = true;
    ambientOcclusion = 2;
    clouds = true;
    skin = "Default";
    keyBindForward = new KeyBinding("key.forward", 17);
    keyBindLeft = new KeyBinding("key.left", 30);
    keyBindBack = new KeyBinding("key.back", 31);
    keyBindRight = new KeyBinding("key.right", 32);
    keyBindJump = new KeyBinding("key.jump", 57);
    keyBindCrafting = new KeyBinding("key.crafting", 18);
    keyBindInventory = new KeyBinding("key.inventory", 23);
    keyBindDrop = new KeyBinding("key.drop", 16);
    keyBindChat = new KeyBinding("key.chat", 20);
    keyBindCommand = new KeyBinding("key.command", 53);
    keyBindSneak = new KeyBinding("key.sneak", 42);
    keyBindAttack = new KeyBinding("key.attack", -100);
    keyBindUseItem = new KeyBinding("key.use", -99);
    keyBindPlayerList = new KeyBinding("key.playerlist", 15);
    keyBindPickBlock = new KeyBinding("key.pickItem", -98);
    keyBindSmoothCamera = new KeyBinding("key.smoothCamera", 46);
    keyBindings = { keyBindAttack, keyBindUseItem, keyBindForward, keyBindLeft, keyBindBack, keyBindRight, keyBindJump, keyBindSneak, keyBindDrop, keyBindCrafting, keyBindInventory, keyBindChat, keyBindPlayerList, keyBindPickBlock, keyBindCommand, keyBindSmoothCamera };
    difficulty = 2;
    hideGUI = false;
    thirdPersonView = 0;
    showDebugInfo = false;
    lastServer = "";
    noclip = false;
    smoothCamera = false;
    debugCamEnable = false;
    noclipRate = 1.0f;
    debugCamRate = 1.0f;
    fovSetting = 0.0f;
    gammaSetting = 0.0f;
    guiScale = 0;
    particles = 0;
    language = "en_US";
    username = "Steve";
    heldItemTooltips = true;
    hints = true;
    gamertag = true;
    chatVisibility = 0;
    chatColours = true;
    chatLinks = true;
    chatLinksPrompt = true;
    chatOpacity = 1.0f;
    chatScale = 1.0f;
    chatWidth = 1.0f;
    chatHeightUnfocused = 0.44366196f;
    chatHeightFocused = 1.0f;
    snooperEnabled = true;
    touchscreen = platform::AppPlatform::get().isTouchscreen();
    splitControls = false;
    autoJump = platform::AppPlatform::get().isTouchscreen(); // Touch-native platforms enable Auto Jump by default; desktop does not.
    swapJumpSneak = false;
    showSneak = true;
    leftHanded = false;
    dPadSize = 0.3f;
    extraMapIcons = true;
    showFootprint = true;
    vibration = true;
    useController = false;
    serverTextures = true;
    fullScreen = platform::AppPlatform::get().isTouchscreen(); // Touch-native platforms are always fullscreen; the option is locked on.
    enableVsync = true;
    showCape = true;
    playerSkin = 0;
    logo = 1;
    interactionStyle = 0;
    flightStyle = 0;
    debugOverlay = false;
    thirdPersonCamera = 0;
    animatedCharacter = true;
    itemSwapAnimation = true;
    musicDelay = false;
    dynamicHand = true;
    entityShading = true;
    entityShadows = true;
    vignette = true;
    items3D = true;
    villagerHood = true;
    hurtSound = true;
    backgroundType = 1;
    animatedTextures = true;
    dynamicTextures = true;
    customMusic = true;
    blockOutline = 0;
    fancyGrass = true;
    biomeColors = 0;
    mipmapping = false;
    renderPipeline = 0;
    terrainStyle = 0;
    monsterAttackAnimation = true;
    uiTheme = 0;
    clickSound = 0;
    buttonHighlight = true;
    interfaceOpacity = 1.0f;
    brightness = 0.5f; // Console default: starts at 50/100.
    pixelDensity = 1.0f;
}

std::string GameSettings::getKeyBindingDescription(int index) const
{
    RevisionEngine::StringTranslate* stringtranslate = RevisionEngine::StringTranslate::getInstance();
    return stringtranslate->translateKey(keyBindings[static_cast<std::size_t>(index)]->keyDescription);
}

std::string GameSettings::getOptionDisplayString(int index) const
{
    return getKeyDisplayString(keyBindings[static_cast<std::size_t>(index)]->keyCode);
}

std::string GameSettings::getKeyDisplayString(int keyCode)
{
    if (keyCode < 0)
    {
        return "Mouse " + std::to_string(keyCode + 101);
    }
    return keyName(keyCode);
}

void GameSettings::setKeyBinding(int index, int keyCode)
{
    keyBindings[static_cast<std::size_t>(index)]->keyCode = keyCode;
    saveOptions();
}

bool GameSettings::isGLESPlatform()
{
#if defined(__ANDROID__)
    return true;
#else
    return false;
#endif
}

bool GameSettings::isOptionLocked(EnumOptions option) const
{
    if (!platform::AppPlatform::get().isTouchscreen())
    {
        return false;
    }
    return option == EnumOptions::Brightness || option == EnumOptions::PixelDensity || option == EnumOptions::Mipmapping;
}

void GameSettings::setOptionFloatValue(EnumOptions option, float value)
{
    // The legacy pipelines have no gamma stage: they sample the light
    // table verbatim, so the slider is disabled rather than misleading.
    if (option == EnumOptions::Gamma && renderPipeline != 0)
    {
        return;
    }
    // Locked options ignore every caller, including the advanced presets.
    if (isOptionLocked(option))
    {
        return;
    }
    if (option == EnumOptions::Music)
    {
        musicVolume = value;
        if (mc != nullptr)
        {
            mc->onSoundOptionsChanged();
        }
    }
    if (option == EnumOptions::Sound)
    {
        soundVolume = value;
        if (mc != nullptr)
        {
            mc->onSoundOptionsChanged();
        }
    }
    if (option == EnumOptions::Sensitivity)
    {
        mouseSensitivity = value;
    }
    if (option == EnumOptions::Fov)
    {
        fovSetting = value;
    }
    if (option == EnumOptions::Gamma)
    {
        gammaSetting = value;
    }
    if (option == EnumOptions::ChatOpacity)
    {
        chatOpacity = value;
        if (mc != nullptr && mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->refreshChat();
        }
    }
    if (option == EnumOptions::ChatHeightFocused)
    {
        chatHeightFocused = value;
        if (mc != nullptr && mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->refreshChat();
        }
    }
    if (option == EnumOptions::ChatHeightUnfocused)
    {
        chatHeightUnfocused = value;
        if (mc != nullptr && mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->refreshChat();
        }
    }
    if (option == EnumOptions::ChatWidth)
    {
        chatWidth = value;
        if (mc != nullptr && mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->refreshChat();
        }
    }
    if (option == EnumOptions::ChatScale)
    {
        chatScale = value;
        if (mc != nullptr && mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->refreshChat();
        }
    }
    if (option == EnumOptions::InterfaceOpacity)
    {
        interfaceOpacity = value;
    }
    if (option == EnumOptions::PixelDensity)
    {
        pixelDensity = value;
        if (mc != nullptr)
        {
            mc->updatePixelCalc();
        }
    }
    if (option == EnumOptions::Brightness)
    {
        brightness = std::round(std::max(0.0f, std::min(1.0f, value)) * 100.0f) / 100.0f;
    }
    if (option == EnumOptions::NoclipRate)
    {
        noclipRate = value;
    }
    if (option == EnumOptions::DebugCamRate)
    {
        debugCamRate = value;
    }
    if (option == EnumOptions::DPadSize)
    {
        dPadSize = std::max(0.0f, std::min(1.0f, value));
    }
}

void GameSettings::setOptionValue(EnumOptions option, int dir)
{
    // Fullscreen and Touchscreen Mode are mandatory on touch-native
    // platforms, so their option buttons cannot change them.
    if (platform::AppPlatform::get().isTouchscreen() &&
        (option == EnumOptions::FullScreen || option == EnumOptions::Touchscreen))
    {
        return;
    }
    if (isOptionLocked(option))
    {
        return;
    }
    if (option == EnumOptions::InvertMouse)
    {
        invertMouse = !invertMouse;
    }
    if (option == EnumOptions::RenderDistance)
    {
        renderDistance = (renderDistance + dir) & 3;
    }
    if (option == EnumOptions::GuiScale)
    {
        guiScale = (guiScale + dir) & 3;
    }
    if (option == EnumOptions::Particles)
    {
        particles = (particles + dir) % 3;
    }
    if (option == EnumOptions::ViewBobbing)
    {
        viewBobbing = !viewBobbing;
    }
    if (option == EnumOptions::RenderClouds)
    {
        clouds = !clouds;
    }
    if (option == EnumOptions::AdvancedOpengl)
    {
        advancedOpengl = !advancedOpengl;
        if (mc != nullptr)
        {
            mc->onRenderOptionsChanged();
        }
    }
    if (option == EnumOptions::Anaglyph)
    {
        anaglyph = !anaglyph;
        if (mc != nullptr)
        {
            mc->refreshTextures();
        }
    }
    if (option == EnumOptions::FramerateLimit)
    {
        limitFramerate = (limitFramerate + dir + 3) % 3;
    }
    if (option == EnumOptions::Difficulty)
    {
        difficulty = (difficulty + dir) & 3;
    }
    if (option == EnumOptions::Graphics)
    {
        fancyGraphics = !fancyGraphics;
        if (mc != nullptr)
        {
            mc->onRenderOptionsChanged();
        }
    }
    if (option == EnumOptions::AmbientOcclusion)
    {
        ambientOcclusion = (ambientOcclusion + dir) % 3;
        if (mc != nullptr)
        {
            mc->onRenderOptionsChanged();
        }
    }
    if (option == EnumOptions::ChatVisibility)
    {
        chatVisibility = (chatVisibility + dir) % 3;
    }
    if (option == EnumOptions::ChatColor)
    {
        chatColours = !chatColours;
    }
    if (option == EnumOptions::ChatLinks)
    {
        chatLinks = !chatLinks;
    }
    if (option == EnumOptions::ChatLinksPrompt)
    {
        chatLinksPrompt = !chatLinksPrompt;
    }
    if (option == EnumOptions::ServerTextures)
    {
        serverTextures = !serverTextures;
    }
    if (option == EnumOptions::ShowCape)
    {
        showCape = !showCape;
    }
    if (option == EnumOptions::FullScreen)
    {
        fullScreen = !fullScreen;

        // Java compares the desired state with the DISPLAY's actual state:
        // if (this.mc.isFullScreen() != this.fullScreen) this.mc.toggleFullscreen();
        if (mc != nullptr && mc->isFullScreen() != fullScreen)
        {
            mc->toggleFullscreen();
        }
    }
    if (option == EnumOptions::Vsync)
    {
        enableVsync = !enableVsync;
        toggleVsync();
    }
    if (option == EnumOptions::SnooperEnabled)
    {
        snooperEnabled = !snooperEnabled;
    }
    if (option == EnumOptions::Touchscreen)
    {
        touchscreen = !touchscreen;
        if (mc != nullptr)
        {
            mc->refreshTouchscreenInput(touchscreen);
        }
    }
    if (option == EnumOptions::SplitControls)
    {
        splitControls = !splitControls;
    }
    if (option == EnumOptions::AutoJump)
    {
        autoJump = !autoJump;
    }
    if (option == EnumOptions::SwapJumpSneak)
    {
        swapJumpSneak = !swapJumpSneak;
    }
    if (option == EnumOptions::ShowSneak)
    {
        showSneak = !showSneak;
    }
    if (option == EnumOptions::Lefty)
    {
        leftHanded = !leftHanded;
    }
    if (option == EnumOptions::ExtraMapIcons)
    {
        extraMapIcons = !extraMapIcons;
    }
    if (option == EnumOptions::ShowFootprint)
    {
        showFootprint = !showFootprint;
    }
    if (option == EnumOptions::Vibration)
    {
        vibration = !vibration;
    }
    if (option == EnumOptions::UseController)
    {
        useController = !useController;
    }
    if (option == EnumOptions::Skin)
    {
        cycleSkin(dir);
        if (mc != nullptr && mc->thePlayer != nullptr)
        {
            mc->thePlayer->applySkin();
            mc->refreshTextures();
        }
    }
    if (option == EnumOptions::Logo)
    {
        logo = (logo + dir + 3) % 3;
    }
    if (option == EnumOptions::Interaction)
    {
        interactionStyle = (interactionStyle + dir + 2) % 2;
    }
    if (option == EnumOptions::Flight)
    {
        flightStyle = (flightStyle + dir + 2) % 2;
    }
    if (option == EnumOptions::DebugOverlay)
    {
        // Toggling the option directly toggles the debug overlay on/off
        // (rather than merely gating the F3 key).
        debugOverlay = !debugOverlay;
        showDebugInfo = debugOverlay;
    }
    if (option == EnumOptions::HideGui)
    {
        // Same shape as Debug Overlay: the option toggles the live state that
        // F1 flips, so the menu entry and the key stay in sync.
        hideGUI = !hideGUI;
    }
    if (option == EnumOptions::ThirdPersonCamera)
    {
        thirdPersonCamera = (thirdPersonCamera + dir + 2) % 2;
    }
    if (option == EnumOptions::AnimatedCharacter)
    {
        animatedCharacter = !animatedCharacter;
    }
    if (option == EnumOptions::ItemSwapAnimation)
    {
        itemSwapAnimation = !itemSwapAnimation;
    }
    if (option == EnumOptions::MusicDelay)
    {
        musicDelay = !musicDelay;
    }
    if (option == EnumOptions::ThirdPerson)
    {
        thirdPersonView = (thirdPersonView + dir + 3) % 3;
    }
    if (option == EnumOptions::DynamicHand)
    {
        dynamicHand = !dynamicHand;
    }
    if (option == EnumOptions::EntityShading)
    {
        entityShading = !entityShading;
    }
    if (option == EnumOptions::EntityShadows)
    {
        entityShadows = !entityShadows;
    }
    if (option == EnumOptions::Vignette)
    {
        vignette = !vignette;
    }
    if (option == EnumOptions::Items3D)
    {
        items3D = !items3D;
    }
    if (option == EnumOptions::VillagerHood)
    {
        villagerHood = !villagerHood;
    }
    if (option == EnumOptions::Hints)
    {
        hints = !hints;
    }
    if (option == EnumOptions::Gamertag)
    {
        gamertag = !gamertag;
    }
    if (option == EnumOptions::HurtSound)
    {
        hurtSound = !hurtSound;
    }
    if (option == EnumOptions::BackgroundType)
    {
        if (isGLESPlatform())
        {
            // GLES only offers Console (1) and Beta (2).
            backgroundType = backgroundType == 2 ? 1 : 2;
        }
        else
        {
            backgroundType = (backgroundType + dir + 3) % 3;
        }
    }
    if (option == EnumOptions::AnimatedTextures)
    {
        animatedTextures = !animatedTextures;
    }
    if (option == EnumOptions::DynamicTextures)
    {
        dynamicTextures = !dynamicTextures;
        if (!dynamicTextures && mc != nullptr)
        {
            mc->refreshTextures();
        }
    }
    if (option == EnumOptions::CustomMusic)
    {
        customMusic = !customMusic;
    }
    if (option == EnumOptions::BlockOutline)
    {
        blockOutline = (blockOutline + dir + 2) % 2;
    }
    if (option == EnumOptions::FancyGrass)
    {
        fancyGrass = !fancyGrass;
        if (mc != nullptr)
        {
            // The overlay is baked into the chunk meshes.
            mc->onRenderOptionsChanged();
        }
    }
    if (option == EnumOptions::BiomeColors)
    {
        biomeColors = (biomeColors + dir + 2) % 2;
        if (mc != nullptr)
        {
            // Block tinting is baked into the chunk meshes too.
            mc->onRenderOptionsChanged();
        }
    }
    if (option == EnumOptions::Mipmapping)
    {
        mipmapping = !mipmapping;
        if (mc != nullptr)
        {
            // The block atlas has to be re-uploaded with or without its levels.
            mc->refreshTextures();
        }
    }
    if (option == EnumOptions::RenderPipeline)
    {
        renderPipeline = (renderPipeline + dir + 3) % 3;
        applyRenderPipelineChange();
    }
    if (option == EnumOptions::MonsterAttackAnimation)
    {
        monsterAttackAnimation = !monsterAttackAnimation;
    }
    if (option == EnumOptions::Terrain)
    {
        const int previous = terrainStyle;
        terrainStyle = (terrainStyle + dir + 3) % 3;
        if (terrainStyle != previous && mc != nullptr)
        {
            // The block and item atlases are uploaded from the patched image;
            // chest/frame geometry is baked into the chunk meshes as well.
            mc->refreshTextures();
            mc->onRenderOptionsChanged();
        }
    }
    if (option == EnumOptions::UITheme)
    {
        uiTheme = (uiTheme + dir + 3) % 3;
    }
    if (option == EnumOptions::ButtonHighlight)
    {
        buttonHighlight = !buttonHighlight;
    }
    if (option == EnumOptions::Noclip)
    {
        noclip = !noclip;
    }
    if (option == EnumOptions::DebugCamEnabled)
    {
        debugCamEnable = !debugCamEnable;
    }
    if (option == EnumOptions::SmoothCamera)
    {
        smoothCamera = !smoothCamera;
        if (mc != nullptr && mc->entityRenderer != nullptr)
        {
            mc->entityRenderer->resetSmoothCamera();
        }
    }
    if (option == EnumOptions::ClickSound)
    {
        clickSound = (clickSound + dir + 2) % 2;
    }
    saveOptions();
}

void GameSettings::cycleSkin(int dir)
{
    playerSkin = (playerSkin + dir + 10) % 10;
}

bool GameSettings::hasSkin() const
{
    std::error_code ec;
    return std::filesystem::exists(skinFile(), ec);
}

std::string GameSettings::getSkinTexturePath() const
{
    static const char* const builtIn[8] = {"/mob/char.png", "/mob/char1.png", "/mob/char2.png", "/mob/char3.png", "/mob/char4.png", "/mob/char5.png", "/mob/char6.png", "/mob/char7.png"};
    if (playerSkin >= 1 && playerSkin <= 8)
    {
        return builtIn[playerSkin - 1];
    }
    if (playerSkin == 9)
    {
        std::error_code ec;
        const std::filesystem::path file = skinFile();
        if (std::filesystem::exists(file, ec))
        {
            return "%file%" + file.string();
        }
        return "";
    }
    return "";
}

void GameSettings::setOptionOrdinalValue(EnumOptions option, int value)
{
    // Sets an option to an exact ordinal value rather than cycling it,
    // so presets can force a specific configuration in either direction.
    if (isOptionLocked(option))
    {
        return;
    }
    if (option == EnumOptions::Logo)
    {
        logo = value;
    }
    if (option == EnumOptions::Interaction)
    {
        interactionStyle = value;
    }
    if (option == EnumOptions::Flight)
    {
        flightStyle = value;
    }
    if (option == EnumOptions::DebugOverlay)
    {
        debugOverlay = (value != 0);
        showDebugInfo = debugOverlay;
    }
    if (option == EnumOptions::HideGui)
    {
        hideGUI = (value != 0);
    }
    if (option == EnumOptions::ThirdPersonCamera)
    {
        thirdPersonCamera = value;
    }
    if (option == EnumOptions::ThirdPerson)
    {
        thirdPersonView = value;
    }
    if (option == EnumOptions::AdvancedOpengl)
    {
        const bool enabled = value != 0;
        if (advancedOpengl != enabled)
        {
            advancedOpengl = enabled;
            if (mc != nullptr)
            {
                mc->onRenderOptionsChanged();
            }
        }
    }
    if (option == EnumOptions::AnimatedCharacter)
    {
        animatedCharacter = (value != 0);
    }
    if (option == EnumOptions::ItemSwapAnimation)
    {
        itemSwapAnimation = (value != 0);
    }
    if (option == EnumOptions::MusicDelay)
    {
        musicDelay = (value != 0);
    }
    if (option == EnumOptions::DynamicHand)
    {
        dynamicHand = (value != 0);
    }
    if (option == EnumOptions::EntityShading)
    {
        entityShading = (value != 0);
    }
    if (option == EnumOptions::EntityShadows)
    {
        entityShadows = (value != 0);
    }
    if (option == EnumOptions::Vignette)
    {
        vignette = (value != 0);
    }
    if (option == EnumOptions::Items3D)
    {
        items3D = (value != 0);
    }
    if (option == EnumOptions::VillagerHood)
    {
        villagerHood = (value != 0);
    }
    if (option == EnumOptions::Hints)
    {
        hints = (value != 0);
    }
    if (option == EnumOptions::Gamertag)
    {
        gamertag = (value != 0);
    }
    if (option == EnumOptions::HurtSound)
    {
        hurtSound = (value != 0);
    }
    if (option == EnumOptions::BackgroundType)
    {
        backgroundType = value;
    }
    if (option == EnumOptions::AnimatedTextures)
    {
        animatedTextures = (value != 0);
    }
    if (option == EnumOptions::DynamicTextures)
    {
        const bool wasEnabled = dynamicTextures;
        dynamicTextures = (value != 0);
        if (wasEnabled && !dynamicTextures && mc != nullptr)
        {
            mc->refreshTextures();
        }
    }
    if (option == EnumOptions::CustomMusic)
    {
        customMusic = (value != 0);
    }
    if (option == EnumOptions::BlockOutline)
    {
        blockOutline = value;
    }
    if (option == EnumOptions::FancyGrass)
    {
        fancyGrass = (value != 0);
    }
    if (option == EnumOptions::BiomeColors)
    {
        biomeColors = value;
    }
    if (option == EnumOptions::Mipmapping)
    {
        const bool enabled = (value != 0);
        if (mipmapping != enabled)
        {
            mipmapping = enabled;
            if (mc != nullptr)
            {
                mc->refreshTextures();
            }
        }
    }
    if (option == EnumOptions::RenderPipeline)
    {
        const int clamped = std::max(0, std::min(2, value));
        if (renderPipeline != clamped)
        {
            renderPipeline = clamped;
            applyRenderPipelineChange();
        }
    }
    if (option == EnumOptions::MonsterAttackAnimation)
    {
        monsterAttackAnimation = (value != 0);
    }
    if (option == EnumOptions::Terrain)
    {
        const int clamped = std::max(0, std::min(2, value));
        if (terrainStyle != clamped)
        {
            terrainStyle = clamped;
            if (mc != nullptr)
            {
                mc->refreshTextures();
                mc->onRenderOptionsChanged();
            }
        }
    }
    if (option == EnumOptions::UITheme)
    {
        uiTheme = value;
    }
    if (option == EnumOptions::ClickSound)
    {
        clickSound = (value != 0) ? 1 : 0;
    }
    if (option == EnumOptions::ButtonHighlight)
    {
        buttonHighlight = (value != 0);
    }
    if (option == EnumOptions::Noclip)
    {
        noclip = (value != 0);
    }
    if (option == EnumOptions::DebugCamEnabled)
    {
        debugCamEnable = (value != 0);
    }
    if (option == EnumOptions::SplitControls)
    {
        splitControls = (value != 0);
    }
    if (option == EnumOptions::AutoJump)
    {
        autoJump = (value != 0);
    }
    if (option == EnumOptions::SwapJumpSneak)
    {
        swapJumpSneak = (value != 0);
    }
    if (option == EnumOptions::ShowSneak)
    {
        showSneak = (value != 0);
    }
    if (option == EnumOptions::ExtraMapIcons)
    {
        extraMapIcons = (value != 0);
    }
    if (option == EnumOptions::ShowFootprint)
    {
        showFootprint = (value != 0);
    }
    if (option == EnumOptions::Vibration)
    {
        vibration = (value != 0);
    }
    if (option == EnumOptions::UseController)
    {
        useController = (value != 0);
    }
    if (option == EnumOptions::SmoothCamera)
    {
        smoothCamera = (value != 0);
        if (mc != nullptr && mc->entityRenderer != nullptr)
        {
            mc->entityRenderer->resetSmoothCamera();
        }
    }
    if (option == EnumOptions::Lefty)
    {
        leftHanded = (value != 0);
    }
}

float GameSettings::getOptionFloatValue(EnumOptions option) const
{
    if (option == EnumOptions::Fov)
    {
        return fovSetting;
    }
    if (option == EnumOptions::Gamma)
    {
        return gammaSetting;
    }
    if (option == EnumOptions::Music)
    {
        return musicVolume;
    }
    if (option == EnumOptions::Sound)
    {
        return soundVolume;
    }
    if (option == EnumOptions::Sensitivity)
    {
        return mouseSensitivity;
    }
    if (option == EnumOptions::ChatOpacity)
    {
        return chatOpacity;
    }
    if (option == EnumOptions::ChatHeightFocused)
    {
        return chatHeightFocused;
    }
    if (option == EnumOptions::ChatHeightUnfocused)
    {
        return chatHeightUnfocused;
    }
    if (option == EnumOptions::ChatScale)
    {
        return chatScale;
    }
    if (option == EnumOptions::ChatWidth)
    {
        return chatWidth;
    }
    if (option == EnumOptions::InterfaceOpacity)
    {
        return interfaceOpacity;
    }
    if (option == EnumOptions::PixelDensity)
    {
        return pixelDensity;
    }
    if (option == EnumOptions::Brightness)
    {
        return brightness;
    }
    if (option == EnumOptions::NoclipRate)
    {
        return noclipRate;
    }
    if (option == EnumOptions::DebugCamRate)
    {
        return debugCamRate;
    }
    if (option == EnumOptions::DPadSize)
    {
        return dPadSize;
    }
    return 0.0f;
}

bool GameSettings::getOptionOrdinalValue(EnumOptions option) const
{
    switch (option)
    {
        case EnumOptions::InvertMouse:
            return invertMouse;
        case EnumOptions::ViewBobbing:
            return viewBobbing;
        case EnumOptions::Anaglyph:
            return anaglyph;
        case EnumOptions::AdvancedOpengl:
            return advancedOpengl;
        case EnumOptions::RenderClouds:
            return clouds;
        case EnumOptions::ChatColor:
            return chatColours;
        case EnumOptions::ChatLinks:
            return chatLinks;
        case EnumOptions::ChatLinksPrompt:
            return chatLinksPrompt;
        case EnumOptions::SnooperEnabled:
            return snooperEnabled;
        case EnumOptions::ServerTextures:
            return serverTextures;
        case EnumOptions::FullScreen:
            return fullScreen;
        case EnumOptions::Vsync:
            return enableVsync;
        case EnumOptions::ShowCape:
            return showCape;
        case EnumOptions::Touchscreen:
            return touchscreen;
        case EnumOptions::SplitControls:
            return splitControls;
        case EnumOptions::AutoJump:
            return autoJump;
        case EnumOptions::SwapJumpSneak:
            return swapJumpSneak;
        case EnumOptions::ShowSneak:
            return showSneak;
        case EnumOptions::Lefty:
            return leftHanded;
        case EnumOptions::ExtraMapIcons:
            return extraMapIcons;
        case EnumOptions::ShowFootprint:
            return showFootprint;
        case EnumOptions::Vibration:
            return vibration;
        case EnumOptions::UseController:
            return useController;
        case EnumOptions::DebugOverlay:
            return debugOverlay;
        case EnumOptions::AnimatedCharacter:
            return animatedCharacter;
        case EnumOptions::ItemSwapAnimation:
            return itemSwapAnimation;
        case EnumOptions::MusicDelay:
            return musicDelay;
        case EnumOptions::DynamicHand:
            return dynamicHand;
        case EnumOptions::EntityShading:
            return entityShading;
        case EnumOptions::EntityShadows:
            return entityShadows;
        case EnumOptions::Vignette:
            return vignette;
        case EnumOptions::Items3D:
            return items3D;
        case EnumOptions::VillagerHood:
            return villagerHood;
        case EnumOptions::Hints:
            return hints;
        case EnumOptions::Gamertag:
            return gamertag;
        case EnumOptions::HurtSound:
            return hurtSound;
        case EnumOptions::BackgroundType:
            return backgroundType != 0;
        case EnumOptions::AnimatedTextures:
            return animatedTextures;
        case EnumOptions::DynamicTextures:
            return dynamicTextures;
        case EnumOptions::CustomMusic:
            return customMusic;
        case EnumOptions::ButtonHighlight:
            return buttonHighlight;
        case EnumOptions::Noclip:
            return noclip;
        case EnumOptions::DebugCamEnabled:
            return debugCamEnable;
        case EnumOptions::SmoothCamera:
            return smoothCamera;
        case EnumOptions::ClickSound:
            return clickSound != 0;
        case EnumOptions::HideGui:
            return hideGUI;
        case EnumOptions::BlockOutline:
            return blockOutline != 0;
        case EnumOptions::FancyGrass:
            return fancyGrass;
        case EnumOptions::BiomeColors:
            return biomeColors != 0;
        case EnumOptions::Mipmapping:
            return mipmapping;
        case EnumOptions::RenderPipeline:
            return renderPipeline != 0;
        case EnumOptions::MonsterAttackAnimation:
            return monsterAttackAnimation;
        default:
            return false;
    }
}

std::string GameSettings::getKeyBinding(EnumOptions option) const
{
    RevisionEngine::StringTranslate* stringtranslate = RevisionEngine::StringTranslate::getInstance();
    const std::string s = stringtranslate->translateKey(enumOptionString(option)) + ": ";
    if (isFloatOption(option))
    {
        const float f = getOptionFloatValue(option);
        if (option == EnumOptions::Sensitivity)
        {
            if (f == 0.0f)
            {
                return s + stringtranslate->translateKey("options.sensitivity.min");
            }
            if (f == 1.0f)
            {
                return s + stringtranslate->translateKey("options.sensitivity.max");
            }
            return s + std::to_string(static_cast<int>(f * 200.0f)) + "%";
        }
        if (option == EnumOptions::Fov)
        {
            if (f == 0.0f)
            {
                return s + stringtranslate->translateKey("options.fov.min");
            }
            if (f == 1.0f)
            {
                return s + stringtranslate->translateKey("options.fov.max");
            }
            return s + std::to_string(static_cast<int>(70.0f + f * 40.0f));
        }
        if (option == EnumOptions::Gamma)
        {
            if (f == 0.0f)
            {
                return s + stringtranslate->translateKey("options.gamma.min");
            }
            if (f == 1.0f)
            {
                return s + stringtranslate->translateKey("options.gamma.max");
            }
            return s + "+" + std::to_string(static_cast<int>(f * 100.0f)) + "%";
        }
        if (option == EnumOptions::ChatOpacity)
        {
            return s + std::to_string(static_cast<int>(f * 90.0f + 10.0f)) + "%";
        }
        if (option == EnumOptions::ChatHeightFocused || option == EnumOptions::ChatHeightUnfocused)
        {
            return s + std::to_string(MathHelper::floor_float(f * (180.0f - 20.0f) + 20.0f)) + "px";
        }
        if (option == EnumOptions::ChatWidth)
        {
            return s + std::to_string(MathHelper::floor_float(f * (320.0f - 40.0f) + 40.0f)) + "px";
        }
        if (option == EnumOptions::InterfaceOpacity)
        {
            return s + std::to_string(static_cast<int>(f * 100.0f)) + "%";
        }
        if (option == EnumOptions::Brightness)
        {
            // 0% is the darkest setting, not "off"; keep the percentage form.
            return s + std::to_string(static_cast<int>(f * 100.0f + 0.5f)) + "%";
        }
        if (option == EnumOptions::PixelDensity)
        {
            char buffer[32];
            std::snprintf(buffer, sizeof(buffer), "%.2f", 3.0f + f);
            return s + buffer + " px/mm";
        }
        if (option == EnumOptions::NoclipRate || option == EnumOptions::DebugCamRate)
        {
            char buffer[32];
            std::snprintf(buffer, sizeof(buffer), "%.2fx", static_cast<double>(f));
            return s + buffer;
        }
        if (option == EnumOptions::DPadSize)
        {
            return s + std::to_string(static_cast<int>(50.0f + f * 100.0f + 0.5f)) + "%";
        }
        if (f == 0.0f)
        {
            return s + stringtranslate->translateKey("options.off");
        }
        return s + std::to_string(static_cast<int>(f * 100.0f)) + "%";
    }
    if (option == EnumOptions::AmbientOcclusion)
    {
        int i = ambientOcclusion;
        if (i < 0 || i > 2)
        {
            i = 0;
        }
        return s + stringtranslate->translateKey(AMBIENT_OCCLUSIONS[i]);
    }
    if (option == EnumOptions::HurtSound)
    {
        return s + stringtranslate->translateKey(getOptionOrdinalValue(option) ? "options.hurtSound.flesh" : "options.hurtSound.classic");
    }
    if (option == EnumOptions::ClickSound)
    {
        return s + stringtranslate->translateKey(clickSound != 0 ? "options.clickSound.wood" : "options.clickSound.click");
    }
    if (option == EnumOptions::BackgroundType)
    {
        int i = backgroundType;
        if (isGLESPlatform() && i == 0)
        {
            i = 1;
        }
        if (i < 0 || i > 2)
        {
            i = 0;
        }
        return s + stringtranslate->translateKey(BACKGROUND_TYPES[i]);
    }
    if (option == EnumOptions::BlockOutline)
    {
        return s + stringtranslate->translateKey(blockOutline != 0 ? "options.blockOutline.pocket" : "options.blockOutline.java");
    }
    if (option == EnumOptions::BiomeColors)
    {
        return s + stringtranslate->translateKey(biomeColors != 0 ? "options.biomeColors.pocket" : "options.biomeColors.java");
    }
    if (option == EnumOptions::RenderPipeline)
    {
        const char* key = "options.renderPipeline.java";
        if (renderPipeline == 1)
        {
            key = "options.renderPipeline.beta";
        }
        else if (renderPipeline == 2)
        {
            key = "options.renderPipeline.pocket";
        }
        return s + stringtranslate->translateKey(key);
    }
    if (option == EnumOptions::Terrain)
    {
        int i = terrainStyle;
        if (i < 0 || i > 2)
        {
            i = 0;
        }
        return s + stringtranslate->translateKey(TERRAIN_STYLES[i]);
    }
    if (option == EnumOptions::ButtonHighlight)
    {
        return s + (buttonHighlight ? "Console" : "Java");
    }
    if (isBooleanOption(option))
    {
        if (getOptionOrdinalValue(option))
        {
            return s + stringtranslate->translateKey("options.on");
        }
        return s + stringtranslate->translateKey("options.off");
    }
    if (option == EnumOptions::RenderDistance)
    {
        return s + stringtranslate->translateKey(RENDER_DISTANCES[renderDistance]);
    }
    if (option == EnumOptions::Difficulty)
    {
        return s + stringtranslate->translateKey(DIFFICULTIES[difficulty]);
    }
    if (option == EnumOptions::GuiScale)
    {
        int i = guiScale;
        if (i < 0 || i > 3)
        {
            i = 0;
        }
        return s + stringtranslate->translateKey(GUISCALES[i]);
    }
    if (option == EnumOptions::Particles)
    {
        return s + stringtranslate->translateKey(PARTICLES[particles]);
    }
    if (option == EnumOptions::ChatVisibility)
    {
        return s + stringtranslate->translateKey(CHAT_VISIBILITIES[chatVisibility]);
    }
    if (option == EnumOptions::FramerateLimit)
    {
        return s + stringtranslate->translateKey(LIMIT_FRAMERATES[limitFramerate]);
    }
    if (option == EnumOptions::Skin)
    {
        return s + stringtranslate->translateKey(SKINS[playerSkin]);
    }
    if (option == EnumOptions::Logo)
    {
        return s + stringtranslate->translateKey(LOGOS[logo]);
    }
    if (option == EnumOptions::Interaction)
    {
        return s + stringtranslate->translateKey(INTERACTION_STYLES[interactionStyle]);
    }
    if (option == EnumOptions::Flight)
    {
        return s + stringtranslate->translateKey(FLIGHT_STYLES[flightStyle]);
    }
    if (option == EnumOptions::ThirdPersonCamera)
    {
        return s + stringtranslate->translateKey(THIRD_PERSON_CAMERAS[thirdPersonCamera]);
    }
    if (option == EnumOptions::ThirdPerson)
    {
        int i = thirdPersonView;
        if (i < 0 || i > 2)
        {
            i = 0;
        }
        return s + stringtranslate->translateKey(THIRD_PERSON_VIEWS[i]);
    }
    if (option == EnumOptions::UITheme)
    {
        int i = uiTheme;
        if (i < 0 || i > 2)
        {
            i = 0;
        }
        return s + stringtranslate->translateKey(UI_THEMES[i]);
    }
    if (option == EnumOptions::Graphics)
    {
        if (fancyGraphics)
        {
            return s + stringtranslate->translateKey("options.graphics.fancy");
        }
        return s + stringtranslate->translateKey("options.graphics.fast");
    }
    return s;
}

void GameSettings::applyRenderPipelineChange()
{
    if (mc == nullptr)
    {
        return;
    }
    if (mc->theWorld != nullptr && mc->theWorld->worldProvider != nullptr)
    {
        // The per-chunk sky/block light levels stay as they are; only the
        // table that maps them to brightness differs between the versions.
        mc->theWorld->worldProvider->generateLightBrightnessTable();
    }
    if (mc->entityRenderer != nullptr)
    {
        mc->entityRenderer->refreshLightmap();
    }
    // Terrain bakes its light values into the chunk display lists.
    mc->onRenderOptionsChanged();
    // The Beta pig/cow skins are selected while the texture is loaded, so a
    // pipeline change has to reload the cached entity textures too.
    mc->refreshTextures();
}

void GameSettings::loadOptions()
{
    std::ifstream in(optionsFile);
    if (!in.is_open())
    {
        return;
    }
    std::string line;
    while (std::getline(in, line))
    {
        try
        {
            const std::vector<std::string> tokens = split(line, ':');
            if (tokens.empty())
            {
                continue;
            }
            const std::string& key = tokens[0];
            if (tokens.size() >= 2)
            {
                const std::string& value = tokens[1];
                if (key == "music")
                {
                    musicVolume = parseFloat(value);
                }
                if (key == "sound")
                {
                    soundVolume = parseFloat(value);
                }
                if (key == "mouseSensitivity")
                {
                    mouseSensitivity = parseFloat(value);
                }
                if (key == "fov")
                {
                    fovSetting = parseFloat(value);
                }
                if (key == "gamma")
                {
                    gammaSetting = parseFloat(value);
                }
                if (key == "invertYMouse")
                {
                    invertMouse = value == "true";
                }
                if (key == "viewDistance")
                {
                    renderDistance = std::stoi(value);
                }
                if (key == "guiScale")
                {
                    guiScale = std::max(0, std::min(3, std::stoi(value)));
                }
                if (key == "particles")
                {
                    particles = std::stoi(value);
                }
                if (key == "bobView")
                {
                    viewBobbing = value == "true";
                }
                if (key == "anaglyph3d")
                {
                    anaglyph = value == "true";
                }
                if (key == "advancedOpengl")
                {
                    advancedOpengl = value == "true";
                }
                if (key == "fpsLimit")
                {
                    limitFramerate = std::stoi(value);
                }
                if (key == "difficulty")
                {
                    difficulty = std::stoi(value);
                }
                if (key == "fancyGraphics")
                {
                    fancyGraphics = value == "true";
                }
                if (key == "ao")
                {
                    if (value == "true")
                    {
                        ambientOcclusion = 2;
                    }
                    else if (value == "false")
                    {
                        ambientOcclusion = 0;
                    }
                    else
                    {
                        ambientOcclusion = std::stoi(value);
                    }
                }
                if (key == "clouds")
                {
                    clouds = value == "true";
                }
                if (key == "skin")
                {
                    skin = value;
                }
                if (key == "lastServer")
                {
                    lastServer = value;
                }
                if (key == "lang")
                {
                    language = value;
                }
                if (key == "username")
                {
                    username = sanitizeUsername(value);
                }
                if (key == "chatVisibility")
                {
                    chatVisibility = std::stoi(value);
                }
                if (key == "chatColors")
                {
                    chatColours = value == "true";
                }
                if (key == "chatLinks")
                {
                    chatLinks = value == "true";
                }
                if (key == "chatLinksPrompt")
                {
                    chatLinksPrompt = value == "true";
                }
                if (key == "snooperEnabled")
                {
                    snooperEnabled = value == "true";
                }
                if (key == "touchscreen")
                {
                    touchscreen = value == "true";
                }
                if (key == "splitControls")
                {
                    splitControls = value == "true";
                }
                if (key == "autoJump")
                {
                    autoJump = value == "true";
                }
                if (key == "swapJumpSneak")
                {
                    swapJumpSneak = value == "true";
                }
                if (key == "showSneak")
                {
                    showSneak = value == "true";
                }
                if (key == "leftHanded")
                {
                    leftHanded = value == "true";
                }
                if (key == "dPadSize")
                {
                    dPadSize = std::max(0.0f, std::min(1.0f, parseFloat(value)));
                }
                if (key == "extraMapIcons")
                {
                    extraMapIcons = value == "true";
                }
                if (key == "showFootprint")
                {
                    showFootprint = value == "true";
                }
                if (key == "vibration")
                {
                    vibration = value == "true";
                }
                if (key == "useController")
                {
                    useController = value == "true";
                }
                if (key == "serverTextures")
                {
                    serverTextures = value == "true";
                }
                if (key == "fullscreen")
                {
                    fullScreen = value == "true";
                }
                if (key == "enableVsync")
                {
                    enableVsync = value == "true";
                }
                if (key == "showCape")
                {
                    showCape = value == "true";
                }
                if (key == "playerSkin")
                {
                    playerSkin = std::max(0, std::min(9, std::stoi(value)));
                }
                if (key == "logo")
                {
                    logo = std::max(0, std::min(2, std::stoi(value)));
                }
                if (key == "interactionStyle")
                {
                    interactionStyle = std::max(0, std::min(1, std::stoi(value)));
                }
                if (key == "flightStyle")
                {
                    flightStyle = std::max(0, std::min(1, std::stoi(value)));
                }
                if (key == "debugOverlay")
                {
                    debugOverlay = value == "true";
                }
                if (key == "hidegui" || key == "hideGUI")
                {
                    hideGUI = value == "true";
                }
                if (key == "thirdPersonCamera")
                {
                    thirdPersonCamera = std::max(0, std::min(1, std::stoi(value)));
                }
                if (key == "animatedCharacter")
                {
                    animatedCharacter = value == "true";
                }
                if (key == "itemSwapAnimation")
                {
                    itemSwapAnimation = value == "true";
                }
                if (key == "musicDelay")
                {
                    musicDelay = value == "true";
                }
                if (key == "thirdPersonView")
                {
                    thirdPersonView = std::max(0, std::min(2, std::stoi(value)));
                }
                if (key == "dynamicHand")
                {
                    dynamicHand = value == "true";
                }
                if (key == "entityShading")
                {
                    entityShading = value == "true";
                }
                if (key == "entityShadows")
                {
                    entityShadows = value == "true";
                }
                if (key == "vignette")
                {
                    vignette = value == "true";
                }
                if (key == "items3D")
                {
                    items3D = value == "true";
                }
                if (key == "villagerHood")
                {
                    villagerHood = value == "true";
                }
                if (key == "hurtSound")
                {
                    hurtSound = value == "true";
                }
                if (key == "backgroundType")
                {
                    if (isGLESPlatform())
                    {
                        // A desktop options file may hold Java (0); GLES only
                        // offers Console (1) and Beta (2).
                        backgroundType = std::stoi(value) == 2 ? 2 : 1;
                    }
                    else if (value == "true")
                    {
                        backgroundType = 2; // Beta
                    }
                    else if (value == "false")
                    {
                        backgroundType = 0; // Java
                    }
                    else
                    {
                        backgroundType = std::max(0, std::min(2, std::stoi(value)));
                    }
                }
                if (key == "animatedTextures")
                {
                    animatedTextures = value == "true";
                }
                if (key == "dynamicTextures")
                {
                    dynamicTextures = value == "true";
                }
                if (key == "customMusic")
                {
                    customMusic = value == "true";
                }
                if (key == "blockOutline")
                {
                    blockOutline = (value == "true") ? 1 : ((value == "false") ? 0 : std::max(0, std::min(1, std::stoi(value))));
                }
                if (key == "fancyGrass")
                {
                    fancyGrass = value == "true";
                }
                if (key == "biomeColors")
                {
                    biomeColors = (value == "true") ? 0 : ((value == "false") ? 1 : std::max(0, std::min(1, std::stoi(value))));
                }
                if (key == "mipmapping")
                {
                    mipmapping = value == "true";
                }
                if (key == "renderPipeline" || key == "environment")
                {
                    renderPipeline = (value == "true") ? 1 : ((value == "false") ? 0 : std::max(0, std::min(2, std::stoi(value))));
                }
                if (key == "terrainStyle")
                {
                    terrainStyle = (value == "true") ? 1 : ((value == "false") ? 0 : std::max(0, std::min(2, std::stoi(value))));
                }
                if (key == "monsterAttackAnimation")
                {
                    monsterAttackAnimation = value == "true";
                }
                if (key == "uiTheme")
                {
                    uiTheme = std::max(0, std::min(2, std::stoi(value)));
                }
                if (key == "clickSound")
                {
                    clickSound = (value == "true") ? 1 : ((value == "false") ? 0 : std::max(0, std::min(1, std::stoi(value))));
                }
                if (key == "buttonHighlight")
                {
                    buttonHighlight = value == "true";
                }
                if (key == "interfaceOpacity")
                {
                    interfaceOpacity = parseFloat(value);
                }
                if (key == "pixelDensity")
                {
                    pixelDensity = parseFloat(value);
                }
                if (key == "brightness")
                {
                    brightness = std::round(std::max(0.0f, std::min(1.0f, parseFloat(value))) * 100.0f) / 100.0f;
                }
                if (key == "chatOpacity")
                {
                    chatOpacity = parseFloat(value);
                }
                if (key == "heldItemTooltips")
                {
                    heldItemTooltips = value == "true";
                }
                if (key == "hints")
                {
                    hints = value == "true";
                }
                if (key == "gamertag")
                {
                    gamertag = value == "true";
                }
                if (key == "chatHeightFocused")
                {
                    chatHeightFocused = parseFloat(value);
                }
                if (key == "chatHeightUnfocused")
                {
                    chatHeightUnfocused = parseFloat(value);
                }
                if (key == "chatScale")
                {
                    chatScale = parseFloat(value);
                }
                if (key == "chatWidth")
                {
                    chatWidth = parseFloat(value);
                }
                for (KeyBinding* binding : keyBindings)
                {
                    if (key == std::string("key_") + binding->keyDescription)
                    {
                        binding->keyCode = std::stoi(value);
                    }
                }
            }
        }
        catch (...)
        {
            std::printf("Skipping bad option: %s\n", line.c_str());
        }
    }
    // Restore the survival bind's default so the crafting key keeps working.
    if (keyBindInventory->keyCode == keyBindCrafting->keyCode)
    {
        keyBindInventory->keyCode = 23;
    }
    KeyBinding::resetKeyBindingArrayAndHash();
    // A touch-native platform has no usable desktop mouse look; do not let an
    // old options file turn its primary input scheme off.
    if (platform::AppPlatform::get().isTouchscreen())
    {
        touchscreen = true;
        fullScreen = true;
        brightness = 0.5f;
        pixelDensity = 1.0f;
        mipmapping = false;
    }
}

float GameSettings::parseFloat(const std::string& value) const
{
    if (value == "true")
    {
        return 1.0f;
    }
    if (value == "false")
    {
        return 0.0f;
    }
    return std::stof(value);
}

std::string GameSettings::sanitizeUsername(const std::string& value)
{
    const std::size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
    {
        return "Steve";
    }
    const std::size_t last = value.find_last_not_of(" \t\r\n");
    const std::string trimmed = value.substr(first, last - first + 1);

    if (trimmed.empty() || trimmed.size() > 16)
    {
        return "Steve";
    }
    for (const char c : trimmed)
    {
        const bool allowed = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '_';
        if (!allowed)
        {
            return "Steve";
        }
    }
    return trimmed;
}

void GameSettings::saveOptions() const
{
    std::ofstream out(optionsFile);
    if (!out.is_open())
    {
        std::printf("Failed to save options\n");
        return;
    }
    out << "music:" << javaFloat(musicVolume) << "\n";
    out << "sound:" << javaFloat(soundVolume) << "\n";
    out << "invertYMouse:" << (invertMouse ? "true" : "false") << "\n";
    out << "mouseSensitivity:" << javaFloat(mouseSensitivity) << "\n";
    out << "fov:" << javaFloat(fovSetting) << "\n";
    out << "gamma:" << javaFloat(gammaSetting) << "\n";
    out << "viewDistance:" << renderDistance << "\n";
    out << "guiScale:" << guiScale << "\n";
    out << "particles:" << particles << "\n";
    out << "bobView:" << (viewBobbing ? "true" : "false") << "\n";
    out << "anaglyph3d:" << (anaglyph ? "true" : "false") << "\n";
    out << "advancedOpengl:" << (advancedOpengl ? "true" : "false") << "\n";
    out << "fpsLimit:" << limitFramerate << "\n";
    out << "difficulty:" << difficulty << "\n";
    out << "fancyGraphics:" << (fancyGraphics ? "true" : "false") << "\n";
    out << "ao:" << ambientOcclusion << "\n";
    out << "clouds:" << (clouds ? "true" : "false") << "\n";
    out << "skin:" << skin << "\n";
    out << "playerSkin:" << playerSkin << "\n";
    out << "logo:" << logo << "\n";
    out << "interactionStyle:" << interactionStyle << "\n";
    out << "flightStyle:" << flightStyle << "\n";
    out << "debugOverlay:" << (debugOverlay ? "true" : "false") << "\n";
    out << "hidegui:" << (hideGUI ? "true" : "false") << "\n";
    out << "thirdPersonCamera:" << thirdPersonCamera << "\n";
    out << "animatedCharacter:" << (animatedCharacter ? "true" : "false") << "\n";
    out << "itemSwapAnimation:" << (itemSwapAnimation ? "true" : "false") << "\n";
    out << "musicDelay:" << (musicDelay ? "true" : "false") << "\n";
    out << "thirdPersonView:" << thirdPersonView << "\n";
    out << "dynamicHand:" << (dynamicHand ? "true" : "false") << "\n";
    out << "entityShading:" << (entityShading ? "true" : "false") << "\n";
    out << "entityShadows:" << (entityShadows ? "true" : "false") << "\n";
    out << "vignette:" << (vignette ? "true" : "false") << "\n";
    out << "items3D:" << (items3D ? "true" : "false") << "\n";
    out << "villagerHood:" << (villagerHood ? "true" : "false") << "\n";
    out << "hurtSound:" << (hurtSound ? "true" : "false") << "\n";
    out << "backgroundType:" << backgroundType << "\n";
    out << "animatedTextures:" << (animatedTextures ? "true" : "false") << "\n";
    out << "dynamicTextures:" << (dynamicTextures ? "true" : "false") << "\n";
    out << "customMusic:" << (customMusic ? "true" : "false") << "\n";
    out << "blockOutline:" << blockOutline << "\n";
    out << "fancyGrass:" << (fancyGrass ? "true" : "false") << "\n";
    out << "biomeColors:" << biomeColors << "\n";
    out << "mipmapping:" << (mipmapping ? "true" : "false") << "\n";
    out << "renderPipeline:" << renderPipeline << "\n";
    out << "terrainStyle:" << terrainStyle << "\n";
    out << "monsterAttackAnimation:" << (monsterAttackAnimation ? "true" : "false") << "\n";
    out << "uiTheme:" << uiTheme << "\n";
    out << "clickSound:" << clickSound << "\n";
    out << "buttonHighlight:" << (buttonHighlight ? "true" : "false") << "\n";
    out << "interfaceOpacity:" << javaFloat(interfaceOpacity) << "\n";
    out << "pixelDensity:" << javaFloat(pixelDensity) << "\n";
    out << "brightness:" << javaFloat(brightness) << "\n";
    out << "lastServer:" << lastServer << "\n";
    out << "lang:" << language << "\n";
    out << "username:" << username << "\n";
    out << "chatVisibility:" << chatVisibility << "\n";
    out << "chatColors:" << (chatColours ? "true" : "false") << "\n";
    out << "chatLinks:" << (chatLinks ? "true" : "false") << "\n";
    out << "chatLinksPrompt:" << (chatLinksPrompt ? "true" : "false") << "\n";
    out << "chatOpacity:" << javaFloat(chatOpacity) << "\n";
    out << "heldItemTooltips:" << (heldItemTooltips ? "true" : "false") << "\n";
    out << "hints:" << (hints ? "true" : "false") << "\n";
    out << "gamertag:" << (gamertag ? "true" : "false") << "\n";
    out << "chatHeightFocused:" << javaFloat(chatHeightFocused) << "\n";
    out << "chatHeightUnfocused:" << javaFloat(chatHeightUnfocused) << "\n";
    out << "chatScale:" << javaFloat(chatScale) << "\n";
    out << "chatWidth:" << javaFloat(chatWidth) << "\n";
    out << "snooperEnabled:" << (snooperEnabled ? "true" : "false") << "\n";
    out << "touchscreen:" << (touchscreen ? "true" : "false") << "\n";
    out << "splitControls:" << (splitControls ? "true" : "false") << "\n";
    out << "autoJump:" << (autoJump ? "true" : "false") << "\n";
    out << "swapJumpSneak:" << (swapJumpSneak ? "true" : "false") << "\n";
    out << "showSneak:" << (showSneak ? "true" : "false") << "\n";
    out << "leftHanded:" << (leftHanded ? "true" : "false") << "\n";
    out << "dPadSize:" << javaFloat(dPadSize) << "\n";
    out << "extraMapIcons:" << (extraMapIcons ? "true" : "false") << "\n";
    out << "showFootprint:" << (showFootprint ? "true" : "false") << "\n";
    out << "vibration:" << (vibration ? "true" : "false") << "\n";
    out << "useController:" << (useController ? "true" : "false") << "\n";
    out << "serverTextures:" << (serverTextures ? "true" : "false") << "\n";
    out << "fullscreen:" << (fullScreen ? "true" : "false") << "\n";
    out << "enableVsync:" << (enableVsync ? "true" : "false") << "\n";
    out << "showCape:" << (showCape ? "true" : "false") << "\n";
    for (const KeyBinding* binding : keyBindings)
    {
        out << "key_" << binding->keyDescription << ":" << binding->keyCode << "\n";
    }
}

bool GameSettings::shouldRenderClouds() const
{
    // Java only draws its clouds at the two shortest distances.
    // Pocket's flat cloud sheet was part of the sky and ignored the view distance.
    return clouds && (renderDistance < 2 || util::EnvironmentMode::isPocket());
}

void GameSettings::toggleVsync()
{
    if (mc != nullptr)
    {
        mc->setVsyncEnabled(enableVsync);
    }
}

} // namespace RevisionEngine::util

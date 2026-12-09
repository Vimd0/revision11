#pragma once

#include "client/EnumOptions.h"
#include "client/KeyBinding.h"

#include <array>
#include <filesystem>
#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine::util
{

// Stores options and key bindings, and saves them to options.txt.
class GameSettings
{
public:
    static const char* const RENDER_DISTANCES[4];
    static const char* const DIFFICULTIES[4];
    static const char* const GUISCALES[4];
    static const char* const PARTICLES[3];
    static const char* const LIMIT_FRAMERATES[3];
    static const char* const CHAT_VISIBILITIES[3];
    static const char* const AMBIENT_OCCLUSIONS[3];
    static const char* const SKINS[10];
    static const char* const LOGOS[3];
    static const char* const BACKGROUND_TYPES[3];
    static const char* const INTERACTION_STYLES[2];
    static const char* const FLIGHT_STYLES[2];
    static const char* const THIRD_PERSON_CAMERAS[2];
    static const char* const THIRD_PERSON_VIEWS[3];
    static const char* const UI_THEMES[3];
    static const char* const TERRAIN_STYLES[3];

    float musicVolume;
    float soundVolume;
    float mouseSensitivity;
    bool invertMouse;
    int renderDistance;
    bool viewBobbing;
    bool anaglyph;
    bool advancedOpengl;
    int limitFramerate;
    bool fancyGraphics;
    int ambientOcclusion;
    bool clouds;
    std::string skin;
    KeyBinding* keyBindForward;
    KeyBinding* keyBindLeft;
    KeyBinding* keyBindBack;
    KeyBinding* keyBindRight;
    KeyBinding* keyBindJump;
    KeyBinding* keyBindCrafting;
    KeyBinding* keyBindInventory;
    KeyBinding* keyBindDrop;
    KeyBinding* keyBindChat;
    KeyBinding* keyBindCommand;
    KeyBinding* keyBindSneak;
    KeyBinding* keyBindAttack;
    KeyBinding* keyBindUseItem;
    KeyBinding* keyBindPlayerList;
    KeyBinding* keyBindPickBlock;
    KeyBinding* keyBindSmoothCamera;
    std::array<KeyBinding*, 16> keyBindings;
    client::Minecraft* mc;
    std::filesystem::path optionsFile;
    int difficulty;
    bool hideGUI;
    int thirdPersonView;
    bool showDebugInfo;
    std::string lastServer;
    bool noclip;
    bool smoothCamera;
    bool debugCamEnable;
    float noclipRate;
    float debugCamRate;
    float fovSetting;
    float gammaSetting;
    int guiScale;
    int particles;
    std::string language;

    // Java 1.5.2 Settings
    int chatVisibility;
    bool chatColours;
    bool chatLinks;
    bool chatLinksPrompt;
    float chatOpacity;
    float chatScale;
    float chatWidth;
    float chatHeightUnfocused;
    float chatHeightFocused;
    bool snooperEnabled;
    bool touchscreen;
    bool serverTextures;
    bool fullScreen;
    bool enableVsync;
    bool showCape;
    bool heldItemTooltips;

    // Custom Settings
    std::string username;
    int playerSkin;
    int logo;
    int interactionStyle;
    int flightStyle;
    bool debugOverlay;
    int thirdPersonCamera;
    bool animatedCharacter;
    bool itemSwapAnimation;
    bool musicDelay;
    bool dynamicHand;
    bool entityShading;
    bool entityShadows;
    bool vignette;
    bool items3D;
    bool villagerHood;
    bool hurtSound;
    int backgroundType;
    bool animatedTextures;
    bool dynamicTextures;
    bool customMusic;
    int blockOutline;
    bool fancyGrass;
    int biomeColors;
    bool mipmapping;
    int renderPipeline;
    int terrainStyle;
    bool monsterAttackAnimation;
    int uiTheme;
    int clickSound;
    bool buttonHighlight;
    float interfaceOpacity;
    float brightness;
    float pixelDensity;
    bool hints;
    bool gamertag;
    bool splitControls;
    bool autoJump;
    bool swapJumpSneak;
    bool showSneak;
    bool leftHanded;
    float dPadSize;
    bool extraMapIcons;
    bool showFootprint;
    bool vibration;
    bool useController;

    GameSettings(client::Minecraft* minecraft, const std::filesystem::path& appDir);
    GameSettings();
    ~GameSettings();

    GameSettings(const GameSettings&) = delete;
    GameSettings& operator=(const GameSettings&) = delete;

    std::string getKeyBindingDescription(int index) const;
    std::string getOptionDisplayString(int index) const;
    static std::string getKeyDisplayString(int keyCode);
    void setKeyBinding(int index, int keyCode);
    void setOptionFloatValue(EnumOptions option, float value);
    void setOptionValue(EnumOptions option, int dir);
    void setOptionOrdinalValue(EnumOptions option, int value);
    bool isOptionLocked(EnumOptions option) const;
    static bool isGLESPlatform();
    float getOptionFloatValue(EnumOptions option) const;
    bool getOptionOrdinalValue(EnumOptions option) const;
    std::string getKeyBinding(EnumOptions option) const;
    void loadOptions();
    void saveOptions() const;
    bool shouldRenderClouds() const;
    bool isFullScreen() const { return fullScreen; }
    void toggleVsync();

    float getPixelsPerMillimeter() const { return 3.0f + pixelDensity; }

    void cycleSkin(int dir);
    std::filesystem::path skinFile() const { return optionsFile.parent_path() / "skin.png"; }
    bool hasSkin() const;
    std::string getSkinTexturePath() const;

private:
    void initDefaults();
    void applyRenderPipelineChange();
    float parseFloat(const std::string& value) const;

    static std::string sanitizeUsername(const std::string& value);
};

} // namespace RevisionEngine::util

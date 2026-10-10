#pragma once

#include "util/EnumOptions.h"
#include "util/KeyBinding.h"

#include <array>
#include <filesystem>
#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine::util
{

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
    static const char* const SKINS[9];
    static const char* const LOGOS[2];
    static const char* const INTERACTION_STYLES[2];
    static const char* const FLIGHT_STYLES[2];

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
    KeyBinding* keyBindInventory;
    KeyBinding* keyBindDrop;
    KeyBinding* keyBindChat;
    KeyBinding* keyBindCommand;
    KeyBinding* keyBindSneak;
    KeyBinding* keyBindAttack;
    KeyBinding* keyBindUseItem;
    KeyBinding* keyBindPlayerList;
    KeyBinding* keyBindPickBlock;
    std::array<KeyBinding*, 14> keyBindings;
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

    // Chat settings (Java 1.5.2 GameSettings)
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

    // Custom settings
    std::string username;
    int playerSkin;
    int logo;
    int interactionStyle;
    int flightStyle;

    // Java 1.5.2 GameSettings.heldItemTooltips: gates the hotbar item name.
    bool heldItemTooltips;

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
    float getOptionFloatValue(EnumOptions option) const;
    bool getOptionOrdinalValue(EnumOptions option) const;
    std::string getKeyBinding(EnumOptions option) const;
    void loadOptions();
    void saveOptions() const;
    bool shouldRenderClouds() const;
    bool isFullScreen() const { return fullScreen; }
    void toggleVsync();

private:
    void initDefaults();
    float parseFloat(const std::string& value) const;

    static std::string sanitizeUsername(const std::string& value);
};

} // namespace RevisionEngine::util

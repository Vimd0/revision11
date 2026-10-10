#include "util/GameSettings.h"

#include "client/Minecraft.h"
#include "common/StringTranslate.h"
#include "entity/EntityPlayer.h"
#include "gui/GuiIngame.h"
#include "util/KeyNames.h"
#include "util/MathHelper.h"

#include <algorithm>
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
const char* const GameSettings::SKINS[9] = {"options.skin.auto", "options.skin.default", "options.skin.tennis", "options.skin.tuxedo", "options.skin.athlete", "options.skin.scottish", "options.skin.prisoner", "options.skin.cyclist", "options.skin.boxer"};
const char* const GameSettings::LOGOS[2] = {"options.logo.java", "options.logo.revision11"};
const char* const GameSettings::INTERACTION_STYLES[2] = {"options.interaction.java", "options.interaction.console"};
const char* const GameSettings::FLIGHT_STYLES[2] = {"options.flight.java", "options.flight.console"};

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
    advancedOpengl = false;
    limitFramerate = 1;
    fancyGraphics = true;
    ambientOcclusion = 2;
    clouds = true;
    skin = "Default";
    keyBindForward = new KeyBinding("key.forward", 17);
    keyBindLeft = new KeyBinding("key.left", 30);
    keyBindBack = new KeyBinding("key.back", 31);
    keyBindRight = new KeyBinding("key.right", 32);
    keyBindJump = new KeyBinding("key.jump", 57);
    keyBindInventory = new KeyBinding("key.inventory", 18);
    keyBindDrop = new KeyBinding("key.drop", 16);
    keyBindChat = new KeyBinding("key.chat", 20);
    keyBindCommand = new KeyBinding("key.command", 53);
    keyBindSneak = new KeyBinding("key.sneak", 42);
    keyBindAttack = new KeyBinding("key.attack", -100);
    keyBindUseItem = new KeyBinding("key.use", -99);
    keyBindPlayerList = new KeyBinding("key.playerlist", 15);
    keyBindPickBlock = new KeyBinding("key.pickItem", -98);
    keyBindings = { keyBindAttack, keyBindUseItem, keyBindForward, keyBindLeft, keyBindBack, keyBindRight, keyBindJump, keyBindSneak, keyBindDrop, keyBindInventory, keyBindChat, keyBindPlayerList, keyBindPickBlock, keyBindCommand };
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
    touchscreen = false;
    serverTextures = true;
    fullScreen = false;
    enableVsync = true;
    showCape = true;
    playerSkin = 0;
    logo = 1;
    interactionStyle = 0;
    flightStyle = 0;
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

void GameSettings::setOptionFloatValue(EnumOptions option, float value)
{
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
}

void GameSettings::setOptionValue(EnumOptions option, int dir)
{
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
    }
    if (option == EnumOptions::Skin)
    {
        playerSkin = (playerSkin + dir + 9) % 9;
        if (mc != nullptr && mc->thePlayer != nullptr)
        {
            mc->thePlayer->applySkin();
            mc->refreshTextures();
        }
    }
    if (option == EnumOptions::Logo)
    {
        logo = (logo + dir + 2) % 2;
    }
    if (option == EnumOptions::Interaction)
    {
        interactionStyle = (interactionStyle + dir + 2) % 2;
    }
    if (option == EnumOptions::Flight)
    {
        flightStyle = (flightStyle + dir + 2) % 2;
    }
    saveOptions();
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
        return s + stringtranslate->translateKey(GUISCALES[guiScale]);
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
                    guiScale = std::stoi(value);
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
                    playerSkin = std::max(0, std::min(8, std::stoi(value)));
                }
                if (key == "logo")
                {
                    logo = std::max(0, std::min(1, std::stoi(value)));
                }
                if (key == "interactionStyle")
                {
                    interactionStyle = std::max(0, std::min(1, std::stoi(value)));
                }
                if (key == "flightStyle")
                {
                    flightStyle = std::max(0, std::min(1, std::stoi(value)));
                }
                if (key == "chatOpacity")
                {
                    chatOpacity = parseFloat(value);
                }
                if (key == "heldItemTooltips")
                {
                    heldItemTooltips = value == "true";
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
    KeyBinding::resetKeyBindingArrayAndHash();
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
    out << "lastServer:" << lastServer << "\n";
    out << "lang:" << language << "\n";
    out << "username:" << username << "\n";
    out << "chatVisibility:" << chatVisibility << "\n";
    out << "chatColors:" << (chatColours ? "true" : "false") << "\n";
    out << "chatLinks:" << (chatLinks ? "true" : "false") << "\n";
    out << "chatLinksPrompt:" << (chatLinksPrompt ? "true" : "false") << "\n";
    out << "chatOpacity:" << javaFloat(chatOpacity) << "\n";
    out << "heldItemTooltips:" << (heldItemTooltips ? "true" : "false") << "\n";
    out << "chatHeightFocused:" << javaFloat(chatHeightFocused) << "\n";
    out << "chatHeightUnfocused:" << javaFloat(chatHeightUnfocused) << "\n";
    out << "chatScale:" << javaFloat(chatScale) << "\n";
    out << "chatWidth:" << javaFloat(chatWidth) << "\n";
    out << "snooperEnabled:" << (snooperEnabled ? "true" : "false") << "\n";
    out << "touchscreen:" << (touchscreen ? "true" : "false") << "\n";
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
    return renderDistance < 2 && clouds;
}

void GameSettings::toggleVsync()
{
    if (mc != nullptr)
    {
        mc->setVsyncEnabled(enableVsync);
    }
}

} // namespace RevisionEngine::util

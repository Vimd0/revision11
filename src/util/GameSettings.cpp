#include "util/GameSettings.h"

#include "client/Minecraft.h"
#include "common/StringTranslate.h"
#include "util/KeyNames.h"

#include <charconv>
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
    ambientOcclusion = true;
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
    keyBindSneak = new KeyBinding("key.sneak", 42);
    keyBindAttack = new KeyBinding("key.attack", -100);
    keyBindUseItem = new KeyBinding("key.use", -99);
    keyBindPlayerList = new KeyBinding("key.playerlist", 15);
    keyBindPickBlock = new KeyBinding("key.pickItem", -98);
    keyBindings = { keyBindAttack, keyBindUseItem, keyBindForward, keyBindLeft, keyBindBack, keyBindRight, keyBindJump, keyBindSneak, keyBindDrop, keyBindInventory, keyBindChat, keyBindPlayerList, keyBindPickBlock };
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
        ambientOcclusion = !ambientOcclusion;
        if (mc != nullptr)
        {
            mc->onRenderOptionsChanged();
        }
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
        case EnumOptions::AmbientOcclusion:
            return ambientOcclusion;
        case EnumOptions::RenderClouds:
            return clouds;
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
        if (f == 0.0f)
        {
            return s + stringtranslate->translateKey("options.off");
        }
        return s + std::to_string(static_cast<int>(f * 100.0f)) + "%";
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
    if (option == EnumOptions::FramerateLimit)
    {
        return s + stringtranslate->translateKey(LIMIT_FRAMERATES[limitFramerate]);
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
                    ambientOcclusion = value == "true";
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
    out << "ao:" << (ambientOcclusion ? "true" : "false") << "\n";
    out << "clouds:" << (clouds ? "true" : "false") << "\n";
    out << "skin:" << skin << "\n";
    out << "lastServer:" << lastServer << "\n";
    out << "lang:" << language << "\n";
    for (const KeyBinding* binding : keyBindings)
    {
        out << "key_" << binding->keyDescription << ":" << binding->keyCode << "\n";
    }
}

bool GameSettings::shouldRenderClouds() const
{
    return renderDistance < 2 && clouds;
}

} // namespace RevisionEngine::util

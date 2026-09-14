#pragma once

namespace RevisionEngine::util
{

enum class EnumOptions
{
    Music,
    Sound,
    InvertMouse,
    Sensitivity,
    Fov,
    Gamma,
    RenderDistance,
    ViewBobbing,
    Anaglyph,
    AdvancedOpengl,
    FramerateLimit,
    Difficulty,
    Graphics,
    AmbientOcclusion,
    GuiScale,
    RenderClouds,
    Particles,
    Count
};

inline const char* enumOptionString(EnumOptions option)
{
    switch (option)
    {
        case EnumOptions::Music:
            return "options.music";
        case EnumOptions::Sound:
            return "options.sound";
        case EnumOptions::InvertMouse:
            return "options.invertMouse";
        case EnumOptions::Sensitivity:
            return "options.sensitivity";
        case EnumOptions::Fov:
            return "options.fov";
        case EnumOptions::Gamma:
            return "options.gamma";
        case EnumOptions::RenderDistance:
            return "options.renderDistance";
        case EnumOptions::ViewBobbing:
            return "options.viewBobbing";
        case EnumOptions::Anaglyph:
            return "options.anaglyph";
        case EnumOptions::AdvancedOpengl:
            return "options.advancedOpengl";
        case EnumOptions::FramerateLimit:
            return "options.framerateLimit";
        case EnumOptions::Difficulty:
            return "options.difficulty";
        case EnumOptions::Graphics:
            return "options.graphics";
        case EnumOptions::AmbientOcclusion:
            return "options.ao";
        case EnumOptions::GuiScale:
            return "options.guiScale";
        case EnumOptions::RenderClouds:
            return "options.renderClouds";
        case EnumOptions::Particles:
            return "options.particles";
        case EnumOptions::Count:
            break;
    }
    return "";
}

inline bool isFloatOption(EnumOptions option)
{
    return option == EnumOptions::Music || option == EnumOptions::Sound || option == EnumOptions::Sensitivity || option == EnumOptions::Fov || option == EnumOptions::Gamma;
}

inline bool isBooleanOption(EnumOptions option)
{
    return option == EnumOptions::InvertMouse || option == EnumOptions::ViewBobbing || option == EnumOptions::Anaglyph || option == EnumOptions::AdvancedOpengl || option == EnumOptions::AmbientOcclusion || option == EnumOptions::RenderClouds;
}

inline EnumOptions enumOptionsFromOrdinal(int ordinal)
{
    if (ordinal >= 0 && ordinal < static_cast<int>(EnumOptions::Count))
    {
        return static_cast<EnumOptions>(ordinal);
    }
    return EnumOptions::Count;
}

} // namespace RevisionEngine::util

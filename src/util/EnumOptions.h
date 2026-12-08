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
    ChatVisibility,
    ChatColor,
    ChatLinks,
    ChatOpacity,
    ChatLinksPrompt,
    ServerTextures,
    SnooperEnabled,
    Touchscreen,
    FullScreen,
    Vsync,
    ShowCape,
    ChatScale,
    ChatWidth,
    ChatHeightFocused,
    ChatHeightUnfocused,
    Skin,
    Logo,
    Interaction,
    Flight,
    DebugOverlay,
    ThirdPersonCamera,
    AnimatedCharacter,
    MusicDelay,
    ThirdPerson,
    DynamicHand,
    EntityShading,
    EntityShadows,
    Vignette,
    Items3D,
    UITheme,
    InterfaceOpacity,
    PixelDensity,
    VillagerHood,
    ItemSwapAnimation,
    HurtSound,
    BackgroundType,
    AnimatedTextures,
    DynamicTextures,
    CustomMusic,
    ButtonHighlight,
    Noclip,
    NoclipRate,
    DebugCamEnabled,
    DebugCamRate,
    SmoothCamera,
    ClickSound,
    Brightness,
    HideGui,
    BlockOutline,
    FancyGrass,
    BiomeColors,
    Mipmapping,
    RenderPipeline,
    Terrain,
    MonsterAttackAnimation,
    Hints,
    Gamertag,
    SplitControls,
    AutoJump,
    SwapJumpSneak,
    ShowSneak,
    Lefty,
    DPadSize,
    ExtraMapIcons,
    ShowFootprint,
    Vibration,
    UseController,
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
        case EnumOptions::ChatVisibility:
            return "options.chat.visibility";
        case EnumOptions::ChatColor:
            return "options.chat.color";
        case EnumOptions::ChatLinks:
            return "options.chat.links";
        case EnumOptions::ChatOpacity:
            return "options.chat.opacity";
        case EnumOptions::ChatLinksPrompt:
            return "options.chat.links.prompt";
        case EnumOptions::ServerTextures:
            return "options.serverTextures";
        case EnumOptions::SnooperEnabled:
            return "options.snooper";
        case EnumOptions::Touchscreen:
            return "options.touchscreen";
        case EnumOptions::FullScreen:
            return "options.fullscreen";
        case EnumOptions::Vsync:
            return "options.vsync";
        case EnumOptions::ShowCape:
            return "options.showCape";
        case EnumOptions::ChatScale:
            return "options.chat.scale";
        case EnumOptions::ChatWidth:
            return "options.chat.width";
        case EnumOptions::ChatHeightFocused:
            return "options.chat.height.focused";
        case EnumOptions::ChatHeightUnfocused:
            return "options.chat.height.unfocused";
        case EnumOptions::Skin:
            return "options.skin";
        case EnumOptions::Logo:
            return "options.logo";
        case EnumOptions::Interaction:
            return "options.interaction";
        case EnumOptions::Flight:
            return "options.flight";
        case EnumOptions::DebugOverlay:
            return "options.debugOverlay";
        case EnumOptions::ThirdPersonCamera:
            return "options.frontThirdPerson";
        case EnumOptions::AnimatedCharacter:
            return "options.animatedCharacter";
        case EnumOptions::MusicDelay:
            return "options.musicDelay";
        case EnumOptions::ThirdPerson:
            return "options.thirdPerson";
        case EnumOptions::DynamicHand:
            return "options.dynamicHand";
        case EnumOptions::EntityShading:
            return "options.entityShading";
        case EnumOptions::EntityShadows:
            return "options.entityShadows";
        case EnumOptions::Vignette:
            return "options.vignette";
        case EnumOptions::Items3D:
            return "options.items3D";
        case EnumOptions::UITheme:
            return "options.uiTheme";
        case EnumOptions::InterfaceOpacity:
            return "options.interfaceOpacity";
        case EnumOptions::PixelDensity:
            return "options.pixelDensity";
        case EnumOptions::VillagerHood:
            return "options.villagerHood";
        case EnumOptions::ItemSwapAnimation:
            return "options.itemSwapAnimation";
        case EnumOptions::HurtSound:
            return "options.hurtSound";
        case EnumOptions::BackgroundType:
            return "options.backgroundType";
        case EnumOptions::AnimatedTextures:
            return "options.animatedTextures";
        case EnumOptions::DynamicTextures:
            return "options.dynamicTextures";
        case EnumOptions::CustomMusic:
            return "options.customMusic";
        case EnumOptions::ButtonHighlight:
            return "options.buttonHighlight";
        case EnumOptions::Noclip:
            return "options.noclip";
        case EnumOptions::NoclipRate:
            return "options.noclipRate";
        case EnumOptions::DebugCamEnabled:
            return "options.debugCamEnabled";
        case EnumOptions::DebugCamRate:
            return "options.debugCamRate";
        case EnumOptions::SmoothCamera:
            return "options.smoothCamera";
        case EnumOptions::ClickSound:
            return "options.clickSound";
        case EnumOptions::Brightness:
            return "options.brightness";
        case EnumOptions::HideGui:
            return "options.hidegui";
        case EnumOptions::BlockOutline:
            return "options.blockOutline";
        case EnumOptions::FancyGrass:
            return "options.fancyGrass";
        case EnumOptions::BiomeColors:
            return "options.biomeColors";
        case EnumOptions::Mipmapping:
            return "options.mipmapping";
        case EnumOptions::RenderPipeline:
            return "options.renderPipeline";
        case EnumOptions::Terrain:
            return "options.terrain";
        case EnumOptions::MonsterAttackAnimation:
            return "options.monsterAttackAnimation";
        case EnumOptions::Hints:
            return "options.hints";
        case EnumOptions::Gamertag:
            return "options.gamertag";
        case EnumOptions::SplitControls:
            return "options.splitControls";
        case EnumOptions::AutoJump:
            return "options.autoJump";
        case EnumOptions::SwapJumpSneak:
            return "options.swapJumpSneak";
        case EnumOptions::ShowSneak:
            return "options.showSneak";
        case EnumOptions::Lefty:
            return "options.lefty";
        case EnumOptions::DPadSize:
            return "options.dPadSize";
        case EnumOptions::ExtraMapIcons:
            return "options.extraMapIcons";
        case EnumOptions::ShowFootprint:
            return "options.showFootprint";
        case EnumOptions::Vibration:
            return "options.vibration";
        case EnumOptions::UseController:
            return "options.useController";
        case EnumOptions::Count:
            break;
    }
    return "";
}

inline bool isFloatOption(EnumOptions option)
{
    return option == EnumOptions::Music || option == EnumOptions::Sound || option == EnumOptions::Sensitivity || option == EnumOptions::Fov || option == EnumOptions::Gamma || option == EnumOptions::ChatOpacity || option == EnumOptions::ChatScale || option == EnumOptions::ChatWidth || option == EnumOptions::ChatHeightFocused || option == EnumOptions::ChatHeightUnfocused || option == EnumOptions::InterfaceOpacity || option == EnumOptions::PixelDensity || option == EnumOptions::NoclipRate || option == EnumOptions::DebugCamRate || option == EnumOptions::Brightness || option == EnumOptions::DPadSize;
}

inline bool isBooleanOption(EnumOptions option)
{
    return option == EnumOptions::InvertMouse || option == EnumOptions::ViewBobbing || option == EnumOptions::Anaglyph || option == EnumOptions::AdvancedOpengl || option == EnumOptions::RenderClouds || option == EnumOptions::ChatColor || option == EnumOptions::ChatLinks || option == EnumOptions::ChatLinksPrompt || option == EnumOptions::SnooperEnabled || option == EnumOptions::Touchscreen || option == EnumOptions::ServerTextures || option == EnumOptions::FullScreen || option == EnumOptions::Vsync || option == EnumOptions::ShowCape || option == EnumOptions::DebugOverlay || option == EnumOptions::AnimatedCharacter || option == EnumOptions::MusicDelay || option == EnumOptions::DynamicHand || option == EnumOptions::EntityShading || option == EnumOptions::EntityShadows || option == EnumOptions::Vignette || option == EnumOptions::Items3D || option == EnumOptions::VillagerHood || option == EnumOptions::ItemSwapAnimation || option == EnumOptions::HurtSound || option == EnumOptions::AnimatedTextures || option == EnumOptions::DynamicTextures || option == EnumOptions::CustomMusic || option == EnumOptions::ButtonHighlight || option == EnumOptions::Noclip || option == EnumOptions::DebugCamEnabled || option == EnumOptions::SmoothCamera || option == EnumOptions::ClickSound || option == EnumOptions::HideGui || option == EnumOptions::FancyGrass || option == EnumOptions::Mipmapping || option == EnumOptions::MonsterAttackAnimation || option == EnumOptions::Hints || option == EnumOptions::Gamertag || option == EnumOptions::SplitControls || option == EnumOptions::AutoJump || option == EnumOptions::SwapJumpSneak || option == EnumOptions::ShowSneak || option == EnumOptions::Lefty || option == EnumOptions::ExtraMapIcons || option == EnumOptions::ShowFootprint || option == EnumOptions::Vibration || option == EnumOptions::UseController;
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

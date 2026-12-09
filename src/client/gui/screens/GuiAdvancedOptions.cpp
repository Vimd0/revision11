#include "client/gui/screens/GuiAdvancedOptions.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/components/GuiSmallButton.h"
#include "client/gui/components/GuiSlider.h"
#include "client/sound/SoundManager.h"
#include "locale/StringTranslate.h"

#include "client/Minecraft.h"
#include "platform/AppPlatform.h"
#include "platform/GL.h"
#include "client/EnumOptions.h"
#include "client/GameSettings.h"

#include <cmath>

namespace RevisionEngine
{

namespace
{
void wrapSegment(FontRenderer* font, const std::string& segment, int maxWidth, std::vector<std::string>& lines)
{
    if (segment.empty())
    {
        return;
    }
    std::string current;
    std::size_t i = 0;
    while (i < segment.size())
    {
        const std::size_t space = segment.find(' ', i);
        const std::string word = segment.substr(i, space == std::string::npos ? std::string::npos : space - i);
        const std::string candidate = current.empty() ? word : current + " " + word;
        if (!current.empty() && font->getStringWidth(candidate) > maxWidth)
        {
            lines.push_back(current);
            current = word;
        }
        else
        {
            current = candidate;
        }
        if (space == std::string::npos)
        {
            break;
        }
        i = space + 1;
    }
    lines.push_back(current);
}

std::vector<std::string> wrapText(FontRenderer* font, const std::string& text, int maxWidth)
{
    std::vector<std::string> lines;
    std::size_t start = 0;
    while (true)
    {
        const std::size_t newline = text.find('\n', start);
        wrapSegment(font, text.substr(start, newline == std::string::npos ? std::string::npos : newline - start), maxWidth, lines);
        if (newline == std::string::npos)
        {
            break;
        }
        start = newline + 1;
    }
    return lines;
}
} // namespace

// Renderer
static util::EnumOptions renderingOptions[] = {
    util::EnumOptions::Logo, util::EnumOptions::BackgroundType,
    util::EnumOptions::UITheme, util::EnumOptions::InterfaceOpacity,
    util::EnumOptions::Brightness, util::EnumOptions::PixelDensity,
    util::EnumOptions::DebugOverlay, util::EnumOptions::HideGui,
    util::EnumOptions::Hints, util::EnumOptions::ButtonHighlight,
    util::EnumOptions::AnimatedCharacter, util::EnumOptions::Vignette,
    util::EnumOptions::DynamicHand, util::EnumOptions::ItemSwapAnimation,
    util::EnumOptions::EntityShading, util::EnumOptions::EntityShadows,
    util::EnumOptions::Items3D, util::EnumOptions::MonsterAttackAnimation,
    util::EnumOptions::Gamertag, util::EnumOptions::VillagerHood,
    util::EnumOptions::ExtraMapIcons, util::EnumOptions::ShowFootprint,
    util::EnumOptions::AnimatedTextures, util::EnumOptions::DynamicTextures,
    util::EnumOptions::BiomeColors, util::EnumOptions::FancyGrass,
    util::EnumOptions::BlockOutline, util::EnumOptions::Mipmapping,
    util::EnumOptions::RenderPipeline, util::EnumOptions::Terrain};

// Gameplay
static util::EnumOptions movementOptions[] = {
    util::EnumOptions::ThirdPerson, util::EnumOptions::ThirdPersonCamera,
    util::EnumOptions::Interaction, util::EnumOptions::Flight,
    util::EnumOptions::SplitControls, util::EnumOptions::AutoJump,
    util::EnumOptions::SwapJumpSneak, util::EnumOptions::ShowSneak,
    util::EnumOptions::DPadSize, util::EnumOptions::Lefty,
    util::EnumOptions::Vibration, util::EnumOptions::UseController,
    util::EnumOptions::SmoothCamera, util::EnumOptions::DebugCamEnabled,
    util::EnumOptions::MusicDelay, util::EnumOptions::CustomMusic,
    util::EnumOptions::ClickSound, util::EnumOptions::HurtSound};

// One option value in a graphics preset.
struct PresetSetting
{
    util::EnumOptions option;
    float value;
};

// Java
static const PresetSetting presetJava[] = {
    {util::EnumOptions::UITheme, 0.0f},
    {util::EnumOptions::InterfaceOpacity, 1.0f},
    {util::EnumOptions::Hints, 1.0f},
    {util::EnumOptions::ButtonHighlight, 0.0f},
    {util::EnumOptions::AnimatedCharacter, 0.0f},
    {util::EnumOptions::Vignette, 1.0f},
    {util::EnumOptions::DynamicHand, 1.0f},
    {util::EnumOptions::ItemSwapAnimation, 1.0f},
    {util::EnumOptions::EntityShading, 1.0f},
    {util::EnumOptions::EntityShadows, 1.0f},
    {util::EnumOptions::Items3D, 0.0f},
    {util::EnumOptions::MonsterAttackAnimation, 0.0f},
    {util::EnumOptions::Gamertag, 1.0f},
    {util::EnumOptions::VillagerHood, 0.0f},
    {util::EnumOptions::ExtraMapIcons, 0.0f},
    {util::EnumOptions::ShowFootprint, 0.0f},
    {util::EnumOptions::AnimatedTextures, 1.0f},
    {util::EnumOptions::DynamicTextures, 1.0f},
    {util::EnumOptions::BiomeColors, 0.0f},
    {util::EnumOptions::FancyGrass, 1.0f},
    {util::EnumOptions::BlockOutline, 0.0f},
    {util::EnumOptions::Mipmapping, 0.0f},
    {util::EnumOptions::RenderPipeline, 0.0f},
    {util::EnumOptions::Terrain, 0.0f},

    {util::EnumOptions::ThirdPersonCamera, 0.0f},
    {util::EnumOptions::Interaction, 0.0f},
    {util::EnumOptions::Flight, 0.0f},
    {util::EnumOptions::MusicDelay, 1.0f},
    {util::EnumOptions::ClickSound, 0.0f},
    {util::EnumOptions::HurtSound, 1.0f},
};

// Beta
static const PresetSetting presetBeta[] = {
    {util::EnumOptions::UITheme, 0.0f},
    {util::EnumOptions::InterfaceOpacity, 1.0f},
    {util::EnumOptions::Hints, 0.0f},
    {util::EnumOptions::ButtonHighlight, 0.0f},
    {util::EnumOptions::AnimatedCharacter, 0.0f},
    {util::EnumOptions::Vignette, 1.0f},
    {util::EnumOptions::DynamicHand, 0.0f},
    {util::EnumOptions::ItemSwapAnimation, 1.0f},
    {util::EnumOptions::EntityShading, 1.0f},
    {util::EnumOptions::EntityShadows, 1.0f},
    {util::EnumOptions::Items3D, 0.0f},
    {util::EnumOptions::MonsterAttackAnimation, 0.0f},
    {util::EnumOptions::Gamertag, 1.0f},
    {util::EnumOptions::VillagerHood, 0.0f},
    {util::EnumOptions::ExtraMapIcons, 0.0f},
    {util::EnumOptions::ShowFootprint, 0.0f},
    {util::EnumOptions::AnimatedTextures, 1.0f},
    {util::EnumOptions::DynamicTextures, 1.0f},
    {util::EnumOptions::BiomeColors, 0.0f},
    {util::EnumOptions::FancyGrass, 1.0f},
    {util::EnumOptions::BlockOutline, 0.0f},
    {util::EnumOptions::Mipmapping, 0.0f},
    {util::EnumOptions::RenderPipeline, 1.0f},
    {util::EnumOptions::Terrain, 1.0f},

    {util::EnumOptions::ThirdPersonCamera, 0.0f},
    {util::EnumOptions::Interaction, 1.0f},
    {util::EnumOptions::Flight, 0.0f},
    {util::EnumOptions::MusicDelay, 1.0f},
    {util::EnumOptions::ClickSound, 0.0f},
    {util::EnumOptions::HurtSound, 0.0f},
};

// Console
static const PresetSetting presetConsole[] = {
    {util::EnumOptions::UITheme, 1.0f},
    {util::EnumOptions::InterfaceOpacity, 0.8f},
    {util::EnumOptions::Hints, 1.0f},
    {util::EnumOptions::ButtonHighlight, 1.0f},
    {util::EnumOptions::AnimatedCharacter, 1.0f},
    {util::EnumOptions::Vignette, 0.0f},
    {util::EnumOptions::DynamicHand, 1.0f},
    {util::EnumOptions::ItemSwapAnimation, 1.0f},
    {util::EnumOptions::EntityShading, 1.0f},
    {util::EnumOptions::EntityShadows, 1.0f},
    {util::EnumOptions::Items3D, 0.0f},
    {util::EnumOptions::MonsterAttackAnimation, 0.0f},
    {util::EnumOptions::Gamertag, 1.0f},
    {util::EnumOptions::VillagerHood, 0.0f},
    {util::EnumOptions::ExtraMapIcons, 0.0f},
    {util::EnumOptions::ShowFootprint, 0.0f},
    {util::EnumOptions::AnimatedTextures, 1.0f},
    {util::EnumOptions::DynamicTextures, 1.0f},
    {util::EnumOptions::BiomeColors, 0.0f},
    {util::EnumOptions::FancyGrass, 1.0f},
    {util::EnumOptions::BlockOutline, 0.0f},
    {util::EnumOptions::Mipmapping, 1.0f},
    {util::EnumOptions::RenderPipeline, 0.0f},
    {util::EnumOptions::Terrain, 0.0f},

    {util::EnumOptions::ThirdPersonCamera, 1.0f},
    {util::EnumOptions::Interaction, 1.0f},
    {util::EnumOptions::Flight, 1.0f},
    {util::EnumOptions::MusicDelay, 0.0f},
    {util::EnumOptions::ClickSound, 1.0f},
    {util::EnumOptions::HurtSound, 1.0f},
};

// Pocket
static const PresetSetting presetPocket[] = {
    {util::EnumOptions::UITheme, 2.0f},
    {util::EnumOptions::InterfaceOpacity, 1.0f},
    {util::EnumOptions::Hints, 1.0f},
    {util::EnumOptions::ButtonHighlight, 0.0f},
    {util::EnumOptions::AnimatedCharacter, 0.0f},
    {util::EnumOptions::Vignette, 0.0f},
    {util::EnumOptions::DynamicHand, 0.0f},
    {util::EnumOptions::ItemSwapAnimation, 0.0f},
    {util::EnumOptions::EntityShading, 0.0f},
    {util::EnumOptions::EntityShadows, 0.0f},
    {util::EnumOptions::Items3D, 0.0f},
    {util::EnumOptions::MonsterAttackAnimation, 1.0f},
    {util::EnumOptions::Gamertag, 1.0f},
    {util::EnumOptions::VillagerHood, 0.0f},
    {util::EnumOptions::ExtraMapIcons, 0.0f},
    {util::EnumOptions::ShowFootprint, 0.0f},
    {util::EnumOptions::AnimatedTextures, 1.0f},
    {util::EnumOptions::DynamicTextures, 1.0f},
    {util::EnumOptions::BiomeColors, 1.0f},
    {util::EnumOptions::FancyGrass, 0.0f},
    {util::EnumOptions::BlockOutline, 1.0f},
    {util::EnumOptions::Mipmapping, 0.0f},
    {util::EnumOptions::RenderPipeline, 2.0f},
    {util::EnumOptions::Terrain, 2.0f},

    {util::EnumOptions::ThirdPersonCamera, 0.0f},
    {util::EnumOptions::Interaction, 0.0f},
    {util::EnumOptions::Flight, 0.0f},
    {util::EnumOptions::MusicDelay, 1.0f},
    {util::EnumOptions::ClickSound, 0.0f},
    {util::EnumOptions::HurtSound, 0.0f},
};

// Default
static const PresetSetting presetDefaults[] = {
    {util::EnumOptions::Logo, 1.0f},
    {util::EnumOptions::BackgroundType, 1.0f},
    {util::EnumOptions::UITheme, 0.0f},
    {util::EnumOptions::InterfaceOpacity, 1.0f},
    {util::EnumOptions::Brightness, 0.5f},
    {util::EnumOptions::PixelDensity, 1.0f},
    {util::EnumOptions::DebugOverlay, 0.0f},
    {util::EnumOptions::HideGui, 0.0f},
    {util::EnumOptions::Hints, 1.0f},
    {util::EnumOptions::ButtonHighlight, 1.0f},
    {util::EnumOptions::AnimatedCharacter, 1.0f},
    {util::EnumOptions::Vignette, 1.0f},
    {util::EnumOptions::DynamicHand, 1.0f},
    {util::EnumOptions::ItemSwapAnimation, 1.0f},
    {util::EnumOptions::EntityShading, 1.0f},
    {util::EnumOptions::EntityShadows, 1.0f},
    {util::EnumOptions::Items3D, 1.0f},
    {util::EnumOptions::MonsterAttackAnimation, 1.0f},
    {util::EnumOptions::Gamertag, 1.0f},
    {util::EnumOptions::VillagerHood, 1.0f},
    {util::EnumOptions::ExtraMapIcons, 1.0f},
    {util::EnumOptions::ShowFootprint, 1.0f},
    {util::EnumOptions::AnimatedTextures, 1.0f},
    {util::EnumOptions::DynamicTextures, 1.0f},
    {util::EnumOptions::BiomeColors, 0.0f},
    {util::EnumOptions::FancyGrass, 1.0f},
    {util::EnumOptions::BlockOutline, 0.0f},
    {util::EnumOptions::Mipmapping, 0.0f},
    {util::EnumOptions::RenderPipeline, 0.0f},
    {util::EnumOptions::Terrain, 0.0f},

    {util::EnumOptions::ThirdPerson, 0.0f},
    {util::EnumOptions::ThirdPersonCamera, 0.0f},
    {util::EnumOptions::Interaction, 0.0f},
    {util::EnumOptions::Flight, 0.0f},
    {util::EnumOptions::SplitControls, 0.0f},
    {util::EnumOptions::AutoJump, 0.0f},
    {util::EnumOptions::SwapJumpSneak, 0.0f},
    {util::EnumOptions::ShowSneak, 1.0f},
    {util::EnumOptions::DPadSize, 0.3f},
    {util::EnumOptions::Lefty, 0.0f},
    {util::EnumOptions::Vibration, 1.0f},
    {util::EnumOptions::UseController, 0.0f},
    {util::EnumOptions::SmoothCamera, 0.0f},
    {util::EnumOptions::DebugCamEnabled, 0.0f},
    {util::EnumOptions::MusicDelay, 0.0f},
    {util::EnumOptions::CustomMusic, 1.0f},
    {util::EnumOptions::ClickSound, 0.0f},
    {util::EnumOptions::HurtSound, 1.0f},
};

GuiAdvancedOptions::GuiAdvancedOptions(GuiScreen* parent, util::GameSettings* gamesettings) : parentGuiScreen(parent), guiGameSettings(gamesettings), doneButton(nullptr), selectedGroup(0)
{
    buildGroups();
}

void GuiAdvancedOptions::buildGroups()
{
    groups.clear();

    OptionGroup rendering;
    rendering.titleKey = "options.rendering";
    rendering.options = renderingOptions;
    rendering.numOptions = sizeof(renderingOptions) / sizeof(renderingOptions[0]);
    groups.push_back(rendering);

    OptionGroup movement;
    movement.titleKey = "options.gameplay";
    movement.options = movementOptions;
    movement.numOptions = sizeof(movementOptions) / sizeof(movementOptions[0]);
    groups.push_back(movement);

    OptionGroup presets;
    presets.titleKey = "options.presets";
    presets.messageKey = "options.presets.info";
    presets.options = nullptr;
    presets.numOptions = 0;
    presets.actions.push_back({300, "options.presets.java"});
    presets.actions.push_back({304, "options.presets.beta"});
    presets.actions.push_back({301, "options.presets.console"});
    presets.actions.push_back({302, "options.presets.pocket"});
    presets.actions.push_back({303, "options.presets.reset", true});
    groups.push_back(presets);
}

void GuiAdvancedOptions::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();

    for (std::size_t i = 0; i < groups.size(); i++)
    {
        OptionGroup& group = groups[i];
        group.tabText = stringtranslate->translateKey(group.titleKey + ".short");
        group.optionButtons.clear();
        if (!group.actions.empty())
        {
            // Action group (e.g. Presets): a fixed set of named buttons.
            for (const ActionDef& action : group.actions)
            {
                GuiButton* button = new GuiSmallButton(action.id, 0, 0, stringtranslate->translateKey(action.labelKey));
                group.optionButtons.push_back(button);
                controlList.push_back(button);
            }
        }
        else
        {
            for (int k = 0; k < group.numOptions; k++)
            {
                util::EnumOptions enumoptions = group.options[k];
                GuiButton* button;
                if (util::isFloatOption(enumoptions))
                {
                    button = new GuiSlider(static_cast<int>(enumoptions), 0, 0, &group.options[k], guiGameSettings->getKeyBinding(enumoptions), guiGameSettings->getOptionFloatValue(enumoptions));
                }
                else
                {
                    button = new GuiSmallButton(static_cast<int>(enumoptions), 0, 0, &group.options[k], guiGameSettings->getKeyBinding(enumoptions));
                }
                // Locked options keep their disabled face here as well, so the
                // advanced screen cannot be used to bypass the video screen.
                if (guiGameSettings->isOptionLocked(enumoptions))
                {
                    button->enabled = false;
                }
                group.optionButtons.push_back(button);
                controlList.push_back(button);
            }
        }
    }

    doneButton = new GuiButton(200, width / 2 - 100, 0, stringtranslate->translateKey("gui.done"));
    controlList.push_back(doneButton);

    layoutControls();
}

void GuiAdvancedOptions::layoutControls()
{
    if (selectedGroup < 0)
    {
        selectedGroup = 0;
    }
    if (selectedGroup >= static_cast<int>(groups.size()))
    {
        selectedGroup = static_cast<int>(groups.size()) - 1;
    }

    const int tabGap = 4;
    const int tabHeight = 20;
    const int numGroups = static_cast<int>(groups.size());

    // Size the tab row so it always fits on screen, even at low resolutions.
    int tabWidth = 100;
    const int available = width - 40;
    if (numGroups > 0)
    {
        int total = tabWidth * numGroups + tabGap * (numGroups - 1);
        if (total > available)
        {
            tabWidth = (available - tabGap * (numGroups - 1)) / numGroups;
            if (tabWidth < 50)
            {
                tabWidth = 50;
            }
        }
    }

    const int totalWidth = tabWidth * numGroups + tabGap * (numGroups - 1);
    const int tabY = height / 7 - 24;
    const int startX = width / 2 - totalWidth / 2;

    for (int i = 0; i < numGroups; i++)
    {
        OptionGroup& group = groups[i];
        group.tabX = startX + i * (tabWidth + tabGap);
        group.tabY = tabY;
        group.tabWidth = tabWidth;
        group.tabHeight = tabHeight;
    }

    // Only the selected group's rows are shown.
    const int optionsY = tabY + tabHeight + 14;
    const int doneY = height / 6 + 168;

    scrollLineTop = tabY + tabHeight + 5;
    scrollLineBottom = height - scrollLineTop;
    scrollContentStart = optionsY;
    scrollBarX = width - 6;
    amountScrolled = 0.0f;
    scrollDragging = false;

    StringTranslate* stringtranslate = StringTranslate::getInstance();
    for (int i = 0; i < numGroups; i++)
    {
        OptionGroup& group = groups[i];
        const bool selected = (i == selectedGroup);
        const bool vertical = !group.actions.empty();
        const int total = static_cast<int>(group.optionButtons.size());

        int messageHeight = 0;
        if (vertical && !group.messageKey.empty())
        {
            const std::vector<std::string> lines = wrapText(fontRenderer, stringtranslate->translateKey(group.messageKey), width - 40);
            messageHeight = static_cast<int>(lines.size()) * 10 + 8;
        }

        int gridHeight = 0;
        if (vertical && total > 0)
        {
            int gaps = 0;
            for (const ActionDef& action : group.actions)
            {
                if (action.gapBefore)
                {
                    ++gaps;
                }
            }
            gridHeight = (total - 1) * 24 + 20 + gaps * 24;
        }

        int startY = optionsY;
        if (vertical && total > 0)
        {
            const int blockHeight = messageHeight + gridHeight;
            startY = (optionsY + doneY - 20 - blockHeight) / 2;
            if (startY < optionsY)
            {
                startY = optionsY;
            }
        }

        group.contentY = startY;
        group.baseX.assign(group.optionButtons.size(), 0);
        group.baseY.assign(group.optionButtons.size(), 0);
        int y = startY + messageHeight;
        const int resetY = scrollLineBottom - 24;
        for (std::size_t k = 0; k < group.optionButtons.size(); k++)
        {
            GuiButton* button = group.optionButtons[k];
            button->visible = selected;
            // A pad may be plugged in or removed while the screen is open, so
            // the controller option follows detection on every re-layout.
            if (button->id == static_cast<int>(util::EnumOptions::UseController))
            {
                button->enabled = controllerAttached();
            }
            int bx;
            int by;
            const bool resetButton = vertical && k < group.actions.size() &&
                group.actions[k].id == 303;
            if (vertical)
            {
                if (resetButton)
                {
                    bx = width / 2 - button->width / 2;
                    by = resetY;
                    group.baseX[k] = bx;
                    group.baseY[k] = by;
                    if (selected)
                    {
                        button->xPosition = bx;
                        button->yPosition = by;
                    }
                    continue;
                }
                if (k < group.actions.size() && group.actions[k].gapBefore)
                {
                    y += 14;
                }
                bx = width / 2 - button->width / 2;
                by = y;
                y += 24;
            }
            else
            {
                bx = (width / 2 - 155) + (static_cast<int>(k) % 2) * 160;
                by = startY + 24 * (static_cast<int>(k) / 2);
            }
            group.baseX[k] = bx;
            group.baseY[k] = by;
            if (selected)
            {
                button->xPosition = bx;
                button->yPosition = by;
            }
        }

        // Pixel extent of the row block, used for the overflow/scrollbar test.
        if (vertical)
        {
            group.scrollExtent = messageHeight + gridHeight;
        }
        else if (total > 0)
        {
            const int rows = (total + 1) / 2;
            group.scrollExtent = (rows - 1) * 24 + 20;
        }
        else
        {
            group.scrollExtent = 0;
        }
    }

    doneButton->xPosition = width / 2 - 100;
    // Place the Done button just below the bottom white separator line so it
    // remains fixed in the bottom-middle as requested.
    doneButton->yPosition = scrollLineBottom + 4;
}

void GuiAdvancedOptions::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }

    if (guibutton->id < 100 && dynamic_cast<GuiSmallButton*>(guibutton) != nullptr)
    {
        GuiSmallButton* smallbtn = static_cast<GuiSmallButton*>(guibutton);
        guiGameSettings->setOptionValue(*smallbtn->returnEnumOptions(), 1);
        guibutton->displayString = guiGameSettings->getKeyBinding(util::enumOptionsFromOrdinal(guibutton->id));
    }
    if (guibutton->id >= 300 && guibutton->id <= 304)
    {
        applyPreset(guibutton->id);
        return;
    }
    if (guibutton->id == 200)
    {
        mc->gameSettings->saveOptions();
        mc->displayGuiScreen(parentGuiScreen);
    }
}

void GuiAdvancedOptions::applyPreset(int id)
{
    const PresetSetting* settings = nullptr;
    std::size_t count = 0;
    switch (id)
    {
        case 300:
            settings = presetJava;
            count = sizeof(presetJava) / sizeof(presetJava[0]);
            break;
        case 304:
            settings = presetBeta;
            count = sizeof(presetBeta) / sizeof(presetBeta[0]);
            break;
        case 301:
            settings = presetConsole;
            count = sizeof(presetConsole) / sizeof(presetConsole[0]);
            break;
        case 302:
            settings = presetPocket;
            count = sizeof(presetPocket) / sizeof(presetPocket[0]);
            break;
        case 303:
            settings = presetDefaults;
            count = sizeof(presetDefaults) / sizeof(presetDefaults[0]);
            break;
        default:
            return;
    }

    for (std::size_t i = 0; i < count; i++)
    {
        const PresetSetting& setting = settings[i];
        if (util::isFloatOption(setting.option))
        {
            guiGameSettings->setOptionFloatValue(setting.option, setting.value);
        }
        else
        {
            guiGameSettings->setOptionOrdinalValue(setting.option, static_cast<int>(setting.value));
        }
    }

    // Auto Jump is a platform default, not a theme setting: Reset Defaults
    // enables it on touch screens and leaves it off on desktop.
    if (id == 303)
    {
        guiGameSettings->setOptionOrdinalValue(util::EnumOptions::AutoJump, platform::AppPlatform::get().isTouchscreen() ? 1 : 0);
    }

    guiGameSettings->saveOptions();
    // Block tinting / the fancy-grass overlay are baked into chunk meshes.
    if (mc != nullptr)
    {
        mc->onRenderOptionsChanged();
    }
    refreshOptionControls();
}

bool GuiAdvancedOptions::controllerAttached() const
{
    // Detection only: "Use Controller" may be disabled while currently on, if
    // the pad that was driving it has since been unplugged.
    return mc != nullptr && mc->hasController();
}

void GuiAdvancedOptions::refreshOptionControls()
{
    for (OptionGroup& group : groups)
    {
        for (GuiButton* button : group.optionButtons)
        {
            const int id = button->id;
            if (id < 0 || id >= static_cast<int>(util::EnumOptions::Count))
            {
                continue;
            }
            const util::EnumOptions option = util::enumOptionsFromOrdinal(id);
            if (GuiSlider* slider = dynamic_cast<GuiSlider*>(button))
            {
                slider->sliderValue = guiGameSettings->getOptionFloatValue(option);
                slider->displayString = guiGameSettings->getKeyBinding(option);
            }
            else if (dynamic_cast<GuiSmallButton*>(button) != nullptr)
            {
                button->displayString = guiGameSettings->getKeyBinding(option);
            }
        }
    }
}

void GuiAdvancedOptions::mouseClicked(int mouseX, int mouseY, int button)
{
    // Only a real touch press defers the action to the release.
    const bool touchMode = mc != nullptr && mc->touchscreenUi();
    if (button == 0)
    {
        for (std::size_t i = 0; i < groups.size(); i++)
        {
            if (isOverTab(static_cast<int>(i), mouseX, mouseY))
            {
                playMenuClickSound(mc);
                // Selecting the already-active tab is a no-op.
                if (static_cast<int>(i) != selectedGroup)
                {
                    selectedGroup = static_cast<int>(i);
                    layoutControls();
                }
                return;
            }
        }
    }
    if (button != 0)
    {
        GuiScreen::mouseClicked(mouseX, mouseY, button);
        return;
    }

    const bool insideViewport = mouseY >= scrollLineTop && mouseY < scrollLineBottom;
    if (insideViewport)
    {
        for (GuiButton* guibutton : controlList)
        {
            if (guibutton == doneButton)
            {
                continue;
            }
            // Only fully visible rows accept focus.
            if (guibutton->yPosition < scrollLineTop || guibutton->yPosition + guibutton->height > scrollLineBottom)
            {
                continue;
            }
            if (guibutton->mousePressed(mc, mouseX, mouseY))
            {
                selectedButton = guibutton;
                if (!touchMode)
                {
                    playMenuClickSound(mc);
                    actionPerformed(guibutton);
                }
                return;
            }
        }
    }

    // Done sits below the bottom line on purpose and stays clickable.
    if (doneButton != nullptr && doneButton->mousePressed(mc, mouseX, mouseY))
    {
        selectedButton = doneButton;
        if (!touchMode)
        {
            playMenuClickSound(mc);
            actionPerformed(doneButton);
        }
    }

    // Touch drag starts on the empty viewport;
    // option buttons and tabs have already returned above.
    if (touchMode && insideViewport && selectedGroup >= 0 && selectedGroup < static_cast<int>(groups.size()))
    {
        OptionGroup& group = groups[selectedGroup];
        const bool vertical = !group.actions.empty();
        const int trackH = scrollLineBottom - scrollLineTop;
        const int contentH = group.scrollExtent + (scrollContentStart - scrollLineTop);
        if (!vertical && contentH - trackH > 0)
        {
            touchScrollActive = true;
            touchScrollMoved = false;
            touchScrollFling = false;
            touchScrollStartY = mouseY;
            touchScrollStartAmount = amountScrolled;
            touchScrollVelocity = 0.0f;
        }
    }
}

void GuiAdvancedOptions::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    GuiScreen::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
    if (mc == nullptr || !mc->touchscreenUi() || clickedButton != 0 || !touchScrollActive)
    {
        return;
    }
    if (!touchScrollMoved && std::abs(mouseY - touchScrollStartY) > 5)
    {
        touchScrollMoved = true;
    }
    if (!touchScrollMoved)
    {
        return;
    }
    const float before = amountScrolled;
    amountScrolled = touchScrollStartAmount - static_cast<float>(mouseY - touchScrollStartY);
    touchScrollVelocity = amountScrolled - before;
    (void)mouseX;
}

void GuiAdvancedOptions::scrollScreen(float amount)
{
    if (amount == 0.0f)
    {
        return;
    }
    amountScrolled -= amount * 12.0f;
    scrollVelocity = 0.0f;
    scrollFling = false;
}

void GuiAdvancedOptions::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (button == 0 && touchScrollActive)
    {
        touchScrollActive = false;
        touchScrollFling = touchScrollMoved && std::abs(touchScrollVelocity) > 0.01f;
        if (!touchScrollFling)
        {
            touchScrollVelocity = 0.0f;
        }
    }
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
}

bool GuiAdvancedOptions::isOverTab(int index, int mouseX, int mouseY) const
{
    if (index < 0 || index >= static_cast<int>(groups.size()))
    {
        return false;
    }
    const OptionGroup& group = groups[index];
    return mouseX >= group.tabX && mouseX < group.tabX + group.tabWidth && mouseY >= group.tabY && mouseY < group.tabY + group.tabHeight;
}

void GuiAdvancedOptions::drawScreen(int mouseX, int mouseY, float)
{
    drawDefaultBackground();

    for (std::size_t i = 0; i < groups.size(); i++)
    {
        OptionGroup& group = groups[i];
        const bool selected = (static_cast<int>(i) == selectedGroup);
        const bool mouseOver = isOverTab(static_cast<int>(i), mouseX, mouseY);

        if (selected)
        {
            drawRect(group.tabX, group.tabY, group.tabX + group.tabWidth, group.tabY + group.tabHeight, 0x60ffffff);
        }

        const int color = selected ? 0xffffff : (mouseOver ? 0xffffa0 : 0xa0a0a0);
        drawCenteredString(fontRenderer, group.tabText, group.tabX + group.tabWidth / 2, group.tabY + (group.tabHeight - 8) / 2, color);
    }

    if (selectedGroup >= 0 && selectedGroup < static_cast<int>(groups.size()))
    {
        OptionGroup& group = groups[selectedGroup];
        if (!group.messageKey.empty())
        {
            StringTranslate* stringtranslate = StringTranslate::getInstance();
            const std::vector<std::string> lines = wrapText(fontRenderer, stringtranslate->translateKey(group.messageKey), width - 40);
            int y = group.contentY;
            for (const std::string& line : lines)
            {
                drawCenteredString(fontRenderer, line, width / 2, y, 0xffffff);
                y += 10;
            }
        }
    }

    const bool scrolling = updateScrolling(mouseX, mouseY);
    applyScroll();

    // Draw the selected group's rows clipped to the viewport.
    if (scrolling)
    {
        enableScissor(0, scrollLineTop, width, scrollLineBottom - scrollLineTop);
    }
    const bool cursorInsideViewport = mouseY >= scrollLineTop && mouseY < scrollLineBottom;
    for (GuiButton* button : controlList)
    {
        if (button != doneButton)
        {
            // Hover feedback stops at the white separator lines.
            button->hoverHighlightEnabled = cursorInsideViewport && button->yPosition >= scrollLineTop && button->yPosition + button->height <= scrollLineBottom;
            button->drawButton(mc, mouseX, mouseY);
        }
    }
    if (scrolling)
    {
        disableScissor();
    }
    if (doneButton != nullptr)
    {
        doneButton->drawButton(mc, mouseX, mouseY);
    }

    // The two separator lines are drawn last.
    if (!groups.empty())
    {
        drawHorizontalLine(0, width, scrollLineTop, 0x40ffffff);
        drawHorizontalLine(0, width, scrollLineBottom, 0x40ffffff);
    }

    if (scrolling)
    {
        drawScrollBar();
    }
}

bool GuiAdvancedOptions::updateScrolling(int mouseX, int mouseY)
{
    if (selectedGroup < 0 || selectedGroup >= static_cast<int>(groups.size()))
    {
        return false;
    }

    OptionGroup& group = groups[selectedGroup];
    const bool vertical = !group.actions.empty();
    const int trackH = scrollLineBottom - scrollLineTop;
    const int contentH = group.scrollExtent + (scrollContentStart - scrollLineTop);
    const int maxScroll = contentH - trackH;
    const bool touchMode = mc != nullptr && mc->touchscreenUi();

    // Only the two-column option groups scroll, and only once their rows
    // overflow the viewport (13+ options at the default resolution).
    const bool active = !vertical && maxScroll > 0;
    if (!active)
    {
        amountScrolled = 0.0f;
        scrollVelocity = 0.0f;
        scrollFling = false;
        scrollDragging = false;
        contentDragging = false;
        touchScrollActive = false;
        touchScrollFling = false;
        touchScrollVelocity = 0.0f;
        return false;
    }

    // A finger drag owns the scroll position until it is lifted;
    // clamping is still applied here so the list cannot overscroll.
    if (touchScrollActive)
    {
        if (amountScrolled < 0.0f)
        {
            amountScrolled = 0.0f;
        }
        if (amountScrolled > static_cast<float>(maxScroll))
        {
            amountScrolled = static_cast<float>(maxScroll);
        }
        return true;
    }

    if (!touchMode && mc != nullptr)
    {
        int wheel = mc->getMouseDWheel();
        if (wheel != 0)
        {
            wheel = (wheel > 0) ? -1 : 1;
            amountScrolled += static_cast<float>(wheel) * 12.0f;
            scrollVelocity = 0.0f;
            scrollFling = false;
        }
    }

    const int scrollBarRight = scrollBarX + 6;
    const bool overViewport = mouseY >= scrollLineTop && mouseY < scrollLineBottom;
    if (!touchMode && mc != nullptr && mc->isMouseButtonDown(0))
    {
        const bool overBar = mouseX >= scrollBarX && mouseX <= scrollBarRight && mouseY >= scrollLineTop && mouseY <= scrollLineBottom;
        if (!scrollDragging && !contentDragging)
        {
            scrollVelocity = 0.0f;
            scrollFling = false;
            if (overBar)
            {
                scrollDragging = true;
                scrollDragY = mouseY;
            }
            else if (overViewport)
            {
                // Dragging the content itself, the way the world list scrolls.
                contentDragging = true;
                contentDragY = mouseY;
                contentDragStart = amountScrolled;
            }
        }
        if (scrollDragging)
        {
            int thumbH = trackH * trackH / contentH;
            if (thumbH < 32)
            {
                thumbH = 32;
            }
            if (thumbH > trackH - 8)
            {
                thumbH = trackH - 8;
            }
            const int travel = trackH - thumbH;
            if (travel > 0)
            {
                const float delta = static_cast<float>(mouseY - scrollDragY) * static_cast<float>(maxScroll) / static_cast<float>(travel);
                amountScrolled += delta;
                scrollVelocity = delta;
                scrollFling = true;
            }
            scrollDragY = mouseY;
        }
        else if (contentDragging)
        {
            const float before = amountScrolled;
            amountScrolled = contentDragStart - static_cast<float>(mouseY - contentDragY);
            scrollVelocity = amountScrolled - before;
            scrollFling = true;
        }
    }
    else
    {
        // Inertial touch fling after the finger lifts, matching
        // the pocket selection list 0.75 per-frame decay.
        if (mc != nullptr && mc->gameSettings != nullptr && mc->gameSettings->touchscreen &&
            touchScrollFling && std::abs(touchScrollVelocity) > 0.01f)
        {
            amountScrolled += touchScrollVelocity;
            touchScrollVelocity *= 0.75f;
            if (std::abs(touchScrollVelocity) <= 0.01f)
            {
                touchScrollVelocity = 0.0f;
                touchScrollFling = false;
            }
        }
        else if (mc != nullptr && mc->gameSettings != nullptr && mc->gameSettings->touchscreen &&
            scrollFling && std::abs(scrollVelocity) > 0.01f)
        {
            amountScrolled += scrollVelocity;
            scrollVelocity *= 0.75f;
            if (std::abs(scrollVelocity) <= 0.01f)
            {
                scrollVelocity = 0.0f;
                scrollFling = false;
            }
        }
        else
        {
            scrollVelocity = 0.0f;
            scrollFling = false;
        }
        scrollDragging = false;
        contentDragging = false;
    }

    if (amountScrolled < 0.0f)
    {
        amountScrolled = 0.0f;
    }
    if (amountScrolled > static_cast<float>(maxScroll))
    {
        amountScrolled = static_cast<float>(maxScroll);
    }
    return true;
}

void GuiAdvancedOptions::applyScroll()
{
    if (selectedGroup < 0 || selectedGroup >= static_cast<int>(groups.size()))
    {
        return;
    }

    OptionGroup& group = groups[selectedGroup];
    const bool vertical = !group.actions.empty();
    const int trackH = scrollLineBottom - scrollLineTop;
    const int contentH = group.scrollExtent + (scrollContentStart - scrollLineTop);
    const bool scrolling = !vertical && (contentH - trackH) > 0;
    const int offset = scrolling ? static_cast<int>(amountScrolled) : 0;

    for (std::size_t k = 0; k < group.optionButtons.size() && k < group.baseX.size(); k++)
    {
        GuiButton* button = group.optionButtons[k];
        button->xPosition = group.baseX[k];
        button->yPosition = group.baseY[k] - offset;
        if (scrolling)
        {
            button->visible = (button->yPosition + button->height > scrollLineTop) && (button->yPosition < scrollLineBottom);
        }
        else
        {
            button->visible = true;
        }
    }
}

void GuiAdvancedOptions::drawScrollBar()
{
    if (selectedGroup < 0 || selectedGroup >= static_cast<int>(groups.size()))
    {
        return;
    }

    OptionGroup& group = groups[selectedGroup];
    if (!group.actions.empty())
    {
        return;
    }

    const int trackH = scrollLineBottom - scrollLineTop;
    const int contentH = group.scrollExtent + (scrollContentStart - scrollLineTop);
    const int maxScroll = contentH - trackH;
    if (maxScroll <= 0)
    {
        return;
    }

    int thumbH = trackH * trackH / contentH;
    if (thumbH < 32)
    {
        thumbH = 32;
    }
    if (thumbH > trackH - 8)
    {
        thumbH = trackH - 8;
    }
    int thumbY = scrollLineTop + static_cast<int>(amountScrolled * static_cast<float>(trackH - thumbH) / static_cast<float>(maxScroll));
    if (thumbY < scrollLineTop)
    {
        thumbY = scrollLineTop;
    }

    const int left = scrollBarX;
    const int right = scrollBarX + 6;
    drawRect(left, scrollLineTop, right, scrollLineBottom, 0xff000000);
    drawRect(left, thumbY, right, thumbY + thumbH, 0xffc0c0c0);
}

void GuiAdvancedOptions::enableScissor(int x, int y, int w, int h)
{
    if (mc == nullptr || mc->displayWidth <= 0 || mc->displayHeight <= 0 || width <= 0 || height <= 0)
    {
        return;
    }
    const float sx = static_cast<float>(mc->displayWidth) / static_cast<float>(width);
    const float sy = static_cast<float>(mc->displayHeight) / static_cast<float>(height);
    const int px = static_cast<int>(static_cast<float>(x) * sx);
    const int pw = static_cast<int>(static_cast<float>(x + w) * sx) - px;
    const int pyTop = static_cast<int>(static_cast<float>(y) * sy);
    const int pyBottom = static_cast<int>(static_cast<float>(y + h) * sy);
    glEnable(3089); // GL_SCISSOR_TEST
    glScissor(px, mc->displayHeight - pyBottom, pw, pyBottom - pyTop);
}

void GuiAdvancedOptions::disableScissor()
{
    glDisable(3089); // GL_SCISSOR_TEST
}

} // namespace RevisionEngine

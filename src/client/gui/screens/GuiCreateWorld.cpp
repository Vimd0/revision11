#include "client/gui/screens/GuiCreateWorld.h"

#include "client/gui/screens/ChatAllowedCharacters.h"
#include "world/level/EnumWorldType.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/components/GuiTextField.h"
#include "world/level/storage/ISaveFormat.h"
#include "world/level/WorldInfo.h"
#include "locale/StatCollector.h"
#include "locale/StringTranslate.h"
#include "world/level/WorldSettings.h"
#include "client/Minecraft.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "client/gamemode/PlayerControllerSP.h"

#include <algorithm>
#include <cctype>
#include <random>

namespace RevisionEngine
{

namespace
{

// Java ILLEGAL_WORLD_NAMES: reserved Windows device names get underscored.
const char* const illegalWorldNames[] = { "CON", "COM", "PRN", "AUX", "CLOCK$", "NUL", "COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9", "LPT1", "LPT2", "LPT3", "LPT4", "LPT5", "LPT6", "LPT7", "LPT8", "LPT9" };

bool iequals(const std::string& a, const std::string& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); i++)
    {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
        {
            return false;
        }
    }
    return true;
}

std::string sanitizePathCharacters(const std::string& s)
{
    std::string out = s;
    for (char& c : out)
    {
        if (c == '\\' || c == '/' || c == '.' || c == '"')
        {
            c = '_';
        }
    }
    return out;
}

} // namespace

GuiCreateWorld::GuiCreateWorld(GuiScreen* parent) : parentGuiScreen(parent), textboxWorldName(nullptr), textboxSeed(nullptr), gameMode("survival"), generateStructures(true), commandsAllowed(false), commandsToggled(false), bonusItems(false), isHardcore(false), createClicked(false), moreOptions(false), seed(""), worldTypeId(0), worldSize(EnumWorldSize::INFINITE), worldFeature(EnumWorldFeature::DEFAULT), buttonGameMode(nullptr), moreWorldOptions(nullptr), buttonGenerateStructures(nullptr), buttonBonusItems(nullptr), buttonWorldType(nullptr), buttonAllowCommands(nullptr), buttonWorldFeature(nullptr), buttonWorldSize(nullptr)
{
    localizedNewWorldText = StatCollector::translateToLocal("selectWorld.newWorld");
}

GuiCreateWorld::~GuiCreateWorld()
{
    delete textboxWorldName;
    delete textboxSeed;
}

void GuiCreateWorld::updateScreen()
{
    textboxWorldName->updateCursorCounter();
    textboxSeed->updateCursorCounter();
}

void GuiCreateWorld::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();

    // No-op: Keyboard.enableRepeatEvents(true)

    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 155, height - 28, 150, 20, stringtranslate->translateKey("selectWorld.create")));
    controlList.push_back(new GuiButton(1, width / 2 + 5, height - 28, 150, 20, stringtranslate->translateKey("gui.cancel")));
    buttonGameMode = new GuiButton(2, width / 2 - 75, 115, 150, 20, stringtranslate->translateKey("selectWorld.gameMode"));
    controlList.push_back(buttonGameMode);
    moreWorldOptions = new GuiButton(3, width / 2 - 75, 187, 150, 20, stringtranslate->translateKey("selectWorld.moreWorldOptions"));
    controlList.push_back(moreWorldOptions);
    buttonGenerateStructures = new GuiButton(4, width / 2 - 155, 100, 150, 20, stringtranslate->translateKey("selectWorld.mapFeatures"));
    buttonGenerateStructures->visible = false;
    controlList.push_back(buttonGenerateStructures);
    buttonBonusItems = new GuiButton(7, width / 2 - 155, 125, 150, 20, stringtranslate->translateKey("selectWorld.bonusItems"));
    buttonBonusItems->visible = false;
    controlList.push_back(buttonBonusItems);
    buttonWorldType = new GuiButton(5, width / 2 + 5, 100, 150, 20, stringtranslate->translateKey("selectWorld.mapType"));
    buttonWorldType->visible = false;
    controlList.push_back(buttonWorldType);
    buttonAllowCommands = new GuiButton(6, width / 2 - 155, 151, 150, 20, stringtranslate->translateKey("selectWorld.allowCommands"));
    buttonAllowCommands->visible = false;
    controlList.push_back(buttonAllowCommands);
    buttonWorldFeature = new GuiButton(8, width / 2 + 5, 151, 150, 20, stringtranslate->translateKey("selectWorld.worldFeature"));
    buttonWorldFeature->visible = false;
    controlList.push_back(buttonWorldFeature);
    buttonWorldSize = new GuiButton(9, width / 2 + 5, 125, 150, 20, stringtranslate->translateKey("selectWorld.worldSize"));
    buttonWorldSize->visible = false;
    controlList.push_back(buttonWorldSize);

    textboxWorldName = new GuiTextField(this, fontRenderer, width / 2 - 100, 60, 200, 20, localizedNewWorldText);
    textboxWorldName->setFocused(true);
    textboxWorldName->setMaxStringLength(32);
    textboxSeed = new GuiTextField(this, fontRenderer, width / 2 - 100, 60, 200, 20, seed);

    setMoreOptions(moreOptions);
    makeUseableName();
    updateButtonText();
}

void GuiCreateWorld::makeUseableName()
{
    // Java: trim, then replace every allowed chat character with '_' (the
    // folder name ends up as underscores), fall back to "World".
    std::string name = textboxWorldName->getText();
    {
        const auto first = name.find_first_not_of(" \t\n\r");
        const auto last = name.find_last_not_of(" \t\n\r");
        name = first == std::string::npos ? std::string() : name.substr(first, last - first + 1);
    }
    // Java replaces every allowed chat character with '_' (invalid folder
    // characters); the port's array enumerates the forbidden set instead.
    for (char forbidden : ChatAllowedCharacters::allowedCharactersArray)
    {
        std::replace(name.begin(), name.end(), forbidden, '_');
    }
    folderName = sanitizePathCharacters(name);
    if (folderName.empty())
    {
        folderName = "World";
    }
    for (const char* const illegal : illegalWorldNames)
    {
        if (iequals(folderName, illegal))
        {
            folderName = "_" + folderName + "_";
            break;
        }
    }
    ISaveFormat* saveFormat = mc->getSaveLoader();
    if (saveFormat != nullptr)
    {
        folderName = generateUnusedFolderName(saveFormat, folderName);
    }
}

void GuiCreateWorld::updateButtonText()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    buttonGameMode->displayString = stringtranslate->translateKey("selectWorld.gameMode") + " " + stringtranslate->translateKey("selectWorld.gameMode." + gameMode);
    gameModeDescriptionLine1 = stringtranslate->translateKey("selectWorld.gameMode." + gameMode + ".line1");
    gameModeDescriptionLine2 = stringtranslate->translateKey("selectWorld.gameMode." + gameMode + ".line2");

    buttonGenerateStructures->displayString = stringtranslate->translateKey("selectWorld.mapFeatures") + " " + stringtranslate->translateKey(generateStructures ? "options.on" : "options.off");

    buttonBonusItems->displayString = stringtranslate->translateKey("selectWorld.bonusItems") + " ";
    if (bonusItems && !isHardcore)
    {
        buttonBonusItems->displayString += stringtranslate->translateKey("options.on");
    }
    else
    {
        buttonBonusItems->displayString += stringtranslate->translateKey("options.off");
    }

    buttonWorldType->displayString = stringtranslate->translateKey("selectWorld.mapType") + " " + stringtranslate->translateKey(func_46136_a(static_cast<EnumWorldType>(worldTypeId)));

    buttonAllowCommands->displayString = stringtranslate->translateKey("selectWorld.allowCommands") + " ";
    if (commandsAllowed && !isHardcore)
    {
        buttonAllowCommands->displayString += stringtranslate->translateKey("options.on");
    }
    else
    {
        buttonAllowCommands->displayString += stringtranslate->translateKey("options.off");
    }

    buttonWorldSize->displayString = stringtranslate->translateKey("selectWorld.worldSize") + " " + stringtranslate->translateKey(func_46137_a(worldSize));

    const char* featureKey = worldFeature == EnumWorldFeature::BETA ? "selectWorld.worldFeature.beta" : (worldFeature == EnumWorldFeature::POCKET ? "selectWorld.worldFeature.pocket" : "selectWorld.worldFeature.default");
    buttonWorldFeature->displayString = stringtranslate->translateKey("selectWorld.worldFeature") + " " + stringtranslate->translateKey(featureKey);
}

std::string GuiCreateWorld::generateUnusedFolderName(ISaveFormat* isaveformat, const std::string& s)
{
    std::string name = s;
    while (isaveformat->getWorldInfo(name) != nullptr)
    {
        name += "-";
    }
    return name;
}

void GuiCreateWorld::onGuiClosed()
{
    // No-op: Keyboard.enableRepeatEvents(false)
}

void GuiCreateWorld::actionPerformed(GuiButton* guibutton)
{
    if (!guibutton->enabled)
    {
        return;
    }
    if (guibutton->id == 1)
    {
        mc->displayGuiScreen(parentGuiScreen);
    }
    else if (guibutton->id == 0)
    {
        if (createClicked)
        {
            return;
        }
        createClicked = true;

        // Java: (new Random()).nextLong(), overridden by a numeric or
        // String.hashCode() seed when the seed box is non-empty.
        std::int64_t l;
        {
            std::random_device rd;
            std::mt19937_64 gen(rd());
            l = static_cast<std::int64_t>(gen());
        }
        const std::string seedText = textboxSeed->getText();
        if (!seedText.empty())
        {
            try
            {
                const std::int64_t parsed = std::stoll(seedText);
                if (parsed != 0LL)
                {
                    l = parsed;
                }
            }
            catch (...)
            {
                std::int32_t h = 0;
                for (char c : seedText)
                {
                    h = 31 * h + static_cast<std::int32_t>(c);
                }
                l = static_cast<std::int64_t>(h);
            }
        }

        WorldSettings* worldsettings = new WorldSettings(l, gameMode == "creative" ? 1 : 0, generateStructures, isHardcore, static_cast<EnumWorldType>(worldTypeId), worldSize, worldFeature);
        if (bonusItems && !isHardcore)
        {
            worldsettings->enableBonusChest();
        }
        if (commandsAllowed && !isHardcore)
        {
            worldsettings->enableCommands();
        }
        if (mc->playerController != nullptr)
        {
            delete mc->playerController;
        }
        if (gameMode == "creative")
        {
            mc->playerController = new PlayerControllerCreative(mc);
        }
        else
        {
            mc->playerController = new PlayerControllerSP(mc);
        }
        mc->startWorld(folderName, textboxWorldName->getText(), worldsettings);
        delete worldsettings;
        // Java keeps this screen until the world has loaded, then clears it;
        // clearing before startWorld would hit the worldless fallback and re-show the title screen.
        mc->displayGuiScreen(nullptr);
    }
    else if (guibutton->id == 3)
    {
        toggleMoreOptions();
    }
    else if (guibutton->id == 2)
    {
        // Java cycle: survival -> hardcore -> creative -> survival, with the
        // cheats/bonus buttons disabled (and cheats forced off) in hardcore.
        if (gameMode == "survival")
        {
            if (!commandsToggled)
            {
                commandsAllowed = false;
            }
            isHardcore = true;
            gameMode = "hardcore";
            buttonAllowCommands->enabled = false;
            buttonBonusItems->enabled = false;
        }
        else if (gameMode == "hardcore")
        {
            if (!commandsToggled)
            {
                commandsAllowed = true;
            }
            isHardcore = false;
            gameMode = "creative";
            buttonAllowCommands->enabled = true;
            buttonBonusItems->enabled = true;
        }
        else
        {
            if (!commandsToggled)
            {
                commandsAllowed = false;
            }
            gameMode = "survival";
            buttonAllowCommands->enabled = true;
            buttonBonusItems->enabled = true;
            isHardcore = false;
        }
        updateButtonText();
    }
    else if (guibutton->id == 4)
    {
        generateStructures = !generateStructures;
        updateButtonText();
    }
    else if (guibutton->id == 7)
    {
        bonusItems = !bonusItems;
        updateButtonText();
    }
    else if (guibutton->id == 5)
    {
        // Java cycles WorldType.worldTypes, skipping null/non-creatable entries.
        // The enum values are save ids, not the display cycle, so walk the five reatable entries explicitly.
        switch (static_cast<EnumWorldType>(worldTypeId))
        {
            case EnumWorldType::DEFAULT:
                worldTypeId = static_cast<int>(EnumWorldType::FLAT);
                break;
            case EnumWorldType::FLAT:
                worldTypeId = static_cast<int>(EnumWorldType::LARGE_BIOMES);
                break;
            case EnumWorldType::LARGE_BIOMES:
                worldTypeId = static_cast<int>(EnumWorldType::BETA);
                break;
            case EnumWorldType::BETA:
                worldTypeId = static_cast<int>(EnumWorldType::POCKET);
                break;
            default:
                worldTypeId = static_cast<int>(EnumWorldType::DEFAULT);
                break;
        }
        updateButtonText();
        setMoreOptions(moreOptions);
    }
    else if (guibutton->id == 6)
    {
        commandsToggled = true;
        commandsAllowed = !commandsAllowed;
        updateButtonText();
    }
    else if (guibutton->id == 8)
    {
        switch (worldFeature)
        {
            case EnumWorldFeature::DEFAULT:
                worldFeature = EnumWorldFeature::BETA;
                break;
            case EnumWorldFeature::BETA:
                worldFeature = EnumWorldFeature::POCKET;
                break;
            case EnumWorldFeature::POCKET:
            case EnumWorldFeature::Count:
                worldFeature = EnumWorldFeature::DEFAULT;
                break;
        }
        updateButtonText();
    }
    else if (guibutton->id == 9)
    {
        switch (worldSize)
        {
            case EnumWorldSize::INFINITE:
                worldSize = EnumWorldSize::CONSOLE;
                break;
            case EnumWorldSize::CONSOLE:
                worldSize = EnumWorldSize::POCKET;
                break;
            case EnumWorldSize::POCKET:
            case EnumWorldSize::Count:
                worldSize = EnumWorldSize::INFINITE;
                break;
        }
        updateButtonText();
    }
}

void GuiCreateWorld::toggleMoreOptions()
{
    setMoreOptions(!moreOptions);
}

void GuiCreateWorld::setMoreOptions(bool flag)
{
    moreOptions = flag;
    buttonGameMode->visible = !moreOptions;
    buttonGenerateStructures->visible = moreOptions;
    buttonBonusItems->visible = moreOptions;
    buttonWorldType->visible = moreOptions;
    buttonAllowCommands->visible = moreOptions;
    buttonWorldFeature->visible = moreOptions;
    buttonWorldSize->visible = moreOptions;
    if (moreOptions)
    {
        moreWorldOptions->displayString = StringTranslate::getInstance()->translateKey("gui.done");
    }
    else
    {
        moreWorldOptions->displayString = StringTranslate::getInstance()->translateKey("selectWorld.moreWorldOptions");
    }
}

void GuiCreateWorld::keyTyped(const std::string& c, int i)
{
    if (textboxWorldName->isFocused && !moreOptions)
    {
        textboxWorldName->textboxKeyTyped(c, i);
        localizedNewWorldText = textboxWorldName->getText();
    }
    else if (textboxSeed->isFocused && moreOptions)
    {
        textboxSeed->textboxKeyTyped(c, i);
        seed = textboxSeed->getText();
    }

    if (c == "\r")
    {
        actionPerformed(controlList[0]);
    }

    controlList[0]->enabled = !textboxWorldName->getText().empty();
    makeUseableName();
}

void GuiCreateWorld::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);

    if (moreOptions)
    {
        textboxSeed->mouseClicked(mouseX, mouseY, button);
    }
    else
    {
        textboxWorldName->mouseClicked(mouseX, mouseY, button);
    }
}

void GuiCreateWorld::drawScreen(int mouseX, int mouseY, float f)
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawDefaultBackground();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("selectWorld.create"), width / 2, 20, 0xffffff);

    if (moreOptions)
    {
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.enterSeed"), width / 2 - 100, 47, 0xa0a0a0);
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.seedInfo"), width / 2 - 100, 85, 0xa0a0a0);
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.allowCommands.info"), width / 2 - 150, 172, 0xa0a0a0);
        // World feature: the matching hint sits under buttonWorldFeature.
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.worldFeature.info"), width / 2 + 5, 172, 0xa0a0a0);
        textboxSeed->drawTextBox();
    }
    else
    {
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.enterName"), width / 2 - 100, 47, 0xa0a0a0);
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.resultFolder") + " " + folderName, width / 2 - 100, 85, 0xa0a0a0);
        textboxWorldName->drawTextBox();
        drawString(fontRenderer, gameModeDescriptionLine1, width / 2 - 100, 137, 0xa0a0a0);
        drawString(fontRenderer, gameModeDescriptionLine2, width / 2 - 100, 149, 0xa0a0a0);
    }

    GuiScreen::drawScreen(mouseX, mouseY, f);
}

bool GuiCreateWorld::doesGuiPauseGame()
{
    return false;
}

void GuiCreateWorld::func_82286_a(const WorldInfo* worldinfo)
{
    if (worldinfo == nullptr)
    {
        return;
    }
    localizedNewWorldText = StatCollector::translateToLocalFormatted("selectWorld.newWorld.copyOf", { worldinfo->getWorldName() });
    seed = std::to_string(worldinfo->getRandomSeed());
    worldTypeId = static_cast<int>(worldinfo->func_46133_t());
    worldSize = worldinfo->getWorldSize();
    generateStructures = worldinfo->isMapFeaturesEnabled();
    commandsAllowed = worldinfo->areCommandsAllowed();
    worldFeature = worldinfo->getWorldFeature();

    if (worldinfo->isHardcoreModeEnabled())
    {
        gameMode = "hardcore";
    }
    else if (worldinfo->getGameType() == 1)
    {
        gameMode = "creative";
    }
    else
    {
        gameMode = "survival";
    }
}

} // namespace RevisionEngine

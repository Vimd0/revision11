#include "gui/GuiCreateWorld.h"

#include "gui/ChatAllowedCharacters.h"
#include "world/EnumWorldType.h"
#include "gui/GuiButton.h"
#include "gui/GuiTextField.h"
#include "world/ISaveFormat.h"
#include "entity/PlayerControllerCreative.h"
#include "entity/PlayerControllerSP.h"
#include "common/StatCollector.h"
#include "common/StringTranslate.h"
#include "world/WorldInfo.h"
#include "world/WorldSettings.h"
#include "client/Minecraft.h"

#include <algorithm>
#include <cctype>
#include <random>

namespace RevisionEngine
{

GuiCreateWorld::GuiCreateWorld(GuiScreen* parent) : parentGuiScreen(parent), textboxWorldName(nullptr), textboxSeed(nullptr), gameMode("survival"), structuresEnabled(true), hardcoreMode(false), createClicked(false), moreOptions(false), gameModeButton(nullptr), moreWorldOptions(nullptr), generateStructuresButton(nullptr), worldTypeButton(nullptr), seed(""), worldTypeIndex(0)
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
    gameModeButton = new GuiButton(2, width / 2 - 75, 100, 150, 20, stringtranslate->translateKey("selectWorld.gameMode"));
    controlList.push_back(gameModeButton);
    moreWorldOptions = new GuiButton(3, width / 2 - 75, 172, 150, 20, stringtranslate->translateKey("selectWorld.moreWorldOptions"));
    controlList.push_back(moreWorldOptions);
    generateStructuresButton = new GuiButton(4, width / 2 - 155, 100, 150, 20, stringtranslate->translateKey("selectWorld.mapFeatures"));
    generateStructuresButton->visible = false;
    controlList.push_back(generateStructuresButton);
    worldTypeButton = new GuiButton(5, width / 2 + 5, 100, 150, 20, stringtranslate->translateKey("selectWorld.mapType"));
    worldTypeButton->visible = false;
    controlList.push_back(worldTypeButton);

    textboxWorldName = new GuiTextField(this, fontRenderer, width / 2 - 100, 60, 200, 20, localizedNewWorldText);
    textboxWorldName->isFocused = true;
    textboxWorldName->setMaxStringLength(32);
    textboxSeed = new GuiTextField(this, fontRenderer, width / 2 - 100, 60, 200, 20, seed);

    makeUseableName();
    updateGameModeLabel();
}

void GuiCreateWorld::makeUseableName()
{
    folderName = textboxWorldName->getText();
    // Trim leading/trailing spaces
    auto start = folderName.find_first_not_of(" \t\n\r");
    auto end = folderName.find_last_not_of(" \t\n\r");
    if (start == std::string::npos)
    {
        folderName.clear();
    }
    else
    {
        folderName = folderName.substr(start, end - start + 1);
    }

    // Replace disallowed characters with '_'
    for (char c : folderName)
    {
        if (c == '/' || c == '\n' || c == '\r' || c == '\t' || c == '\0' || c == '\f' || c == '`' || c == '?' || c == '*' || c == '\\' || c == '<' || c == '>' || c == '|' || c == '"' || c == ':')
        {
            folderName = folderName.replace(folderName.find(c), 1, "_");
        }
    }

    if (folderName.empty())
    {
        folderName = "World";
    }
    ISaveFormat* saveFormat = mc->getSaveLoader();
    if (saveFormat != nullptr)
    {
        folderName = generateUnusedFolderName(saveFormat, folderName);
    }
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
        mc->displayGuiScreen(nullptr);
        if (createClicked)
        {
            return;
        }
        createClicked = true;

        // Parse seed
        std::int64_t l = 0;
        std::random_device rd;
        std::mt19937_64 gen(rd());
        l = static_cast<std::int64_t>(gen());
        std::string s = textboxSeed->getText();
        if (!s.empty())
        {
            try
            {
                std::int64_t l1 = std::stoll(s);
                if (l1 != 0LL)
                {
                    l = l1;
                }
            }
            catch (...)
            {
                // Use Java-faithful String.hashCode() as seed
                // Java: h = 31 * h + s.charAt(i) for each char
                std::int32_t h = 0;
                for (char c : s)
                {
                    h = 31 * h + static_cast<std::int32_t>(c);
                }
                l = static_cast<std::int64_t>(h);
            }
        }

        int gameType = 0;
        if (gameMode == "creative")
        {
            gameType = 1;
            mc->playerController = new PlayerControllerCreative(mc);
        }
        else
        {
            mc->playerController = new PlayerControllerSP(mc);
        }

        EnumWorldType worldType = EnumWorldType::DEFAULT;
        if (worldTypeIndex == 1)
        {
            worldType = EnumWorldType::FLAT;
        }

        WorldSettings* ws = new WorldSettings(l, gameType, structuresEnabled, hardcoreMode, worldType);
        mc->startWorld(folderName, textboxWorldName->getText(), ws);
        delete ws;
        // Java GuiCreateWorld line 162: displayGuiScreen(null) after startWorld.
        mc->displayGuiScreen(nullptr);
    }
    else if (guibutton->id == 3)
    {
        moreOptions = !moreOptions;
        gameModeButton->visible = !moreOptions;
        generateStructuresButton->visible = moreOptions;
        worldTypeButton->visible = moreOptions;
        if (moreOptions)
        {
            StringTranslate* stringtranslate = StringTranslate::getInstance();
            moreWorldOptions->displayString = stringtranslate->translateKey("gui.done");
        }
        else
        {
            StringTranslate* stringtranslate = StringTranslate::getInstance();
            moreWorldOptions->displayString = stringtranslate->translateKey("selectWorld.moreWorldOptions");
        }
    }
    else if (guibutton->id == 2)
    {
        if (gameMode == "survival")
        {
            gameMode = "hardcore";
            hardcoreMode = true;
        }
        else if (gameMode == "hardcore")
        {
            gameMode = "creative";
            hardcoreMode = false;
        }
        else
        {
            gameMode = "survival";
            hardcoreMode = false;
        }
        updateGameModeLabel();
    }
    else if (guibutton->id == 4)
    {
        structuresEnabled = !structuresEnabled;
        updateGameModeLabel();
    }
    else if (guibutton->id == 5)
    {
        worldTypeIndex++;
        if (worldTypeIndex >= static_cast<int>(EnumWorldType::Count))
        {
            worldTypeIndex = 0;
        }
        updateGameModeLabel();
    }
}

void GuiCreateWorld::keyTyped(char c, int i)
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
    if (c == '\r')
    {
        actionPerformed(controlList[0]);
    }
    controlList[0]->enabled = !textboxWorldName->getText().empty();
    makeUseableName();
}

void GuiCreateWorld::mouseClicked(int mouseX, int mouseY, int button)
{
    GuiScreen::mouseClicked(mouseX, mouseY, button);
    if (!moreOptions)
    {
        textboxWorldName->mouseClicked(mouseX, mouseY, button);
    }
    else
    {
        textboxSeed->mouseClicked(mouseX, mouseY, button);
    }
}

void GuiCreateWorld::drawScreen(int mouseX, int mouseY, float f)
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    drawDefaultBackground();
    drawCenteredString(fontRenderer, stringtranslate->translateKey("selectWorld.create"), width / 2, 20, 0xffffff);
    if (!moreOptions)
    {
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.enterName"), width / 2 - 100, 47, 0xa0a0a0);
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.resultFolder") + " " + folderName, width / 2 - 100, 85, 0xa0a0a0);
        textboxWorldName->drawTextBox();
        drawString(fontRenderer, gameModeDescriptionLine1, width / 2 - 100, 122, 0xa0a0a0);
        drawString(fontRenderer, gameModeDescriptionLine2, width / 2 - 100, 134, 0xa0a0a0);
    }
    else
    {
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.enterSeed"), width / 2 - 100, 47, 0xa0a0a0);
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.seedInfo"), width / 2 - 100, 85, 0xa0a0a0);
        drawString(fontRenderer, stringtranslate->translateKey("selectWorld.mapFeatures.info"), width / 2 - 150, 122, 0xa0a0a0);
        textboxSeed->drawTextBox();
    }
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

void GuiCreateWorld::selectNextField()
{
    if (textboxWorldName->isFocused)
    {
        textboxWorldName->setFocused(false);
        textboxSeed->setFocused(true);
    }
    else
    {
        textboxWorldName->setFocused(true);
        textboxSeed->setFocused(false);
    }
}

bool GuiCreateWorld::doesGuiPauseGame()
{
    return true;
}

void GuiCreateWorld::updateGameModeLabel()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    gameModeButton->displayString = stringtranslate->translateKey("selectWorld.gameMode") + " " + stringtranslate->translateKey("selectWorld.gameMode." + gameMode);
    gameModeDescriptionLine1 = stringtranslate->translateKey("selectWorld.gameMode." + gameMode + ".line1");
    gameModeDescriptionLine2 = stringtranslate->translateKey("selectWorld.gameMode." + gameMode + ".line2");

    generateStructuresButton->displayString = stringtranslate->translateKey("selectWorld.mapFeatures") + " ";
    if (structuresEnabled)
    {
        generateStructuresButton->displayString += stringtranslate->translateKey("options.on");
    }
    else
    {
        generateStructuresButton->displayString += stringtranslate->translateKey("options.off");
    }

    worldTypeButton->displayString = stringtranslate->translateKey("selectWorld.mapType") + " " + stringtranslate->translateKey(func_46136_a(worldTypeIndex == 1 ? EnumWorldType::FLAT : EnumWorldType::DEFAULT));
}

} // namespace RevisionEngine

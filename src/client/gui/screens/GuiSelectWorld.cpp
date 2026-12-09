#include "client/gui/screens/GuiSelectWorld.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiCreateWorld.h"
#include "client/gui/screens/GuiRenameWorld.h"
#include "client/gui/screens/GuiYesNo.h"
#include "world/level/storage/ISaveFormat.h"
#include "world/level/storage/ISaveHandler.h"
#include "world/level/WorldInfo.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "client/gamemode/PlayerControllerSP.h"
#include "world/level/storage/SaveFormatComparator.h"
#include "locale/StringTranslate.h"
#include "client/renderer/Tessellator.h"
#include "world/level/chunk/storage/ThreadedFileIOBase.h"
#include "client/Minecraft.h"

#include <algorithm>
#include <cstdio>
#include <ctime>

namespace RevisionEngine
{

GuiWorldSlot::GuiWorldSlot(GuiSelectWorld* parent, client::Minecraft* minecraft, int width, int height, int top, int bottom, int slotHeight) : GuiSlot(minecraft, width, height, top, bottom, slotHeight), selectWorld(parent), selectedWorld(-1)
{
}

int GuiWorldSlot::getSize()
{
    return static_cast<int>(selectWorld->saveList.size());
}

void GuiWorldSlot::elementClicked(int index, bool doubleClick)
{
    if (index < 0 || index >= static_cast<int>(selectWorld->saveList.size()))
    {
        return;
    }

    selectedWorld = index;
    selectWorld->selectedWorld = index;

    bool valid = selectedWorld >= 0 && selectedWorld < static_cast<int>(selectWorld->saveList.size());
    selectWorld->buttonSelect->enabled = valid;
    selectWorld->buttonDelete->enabled = valid;
    selectWorld->buttonRename->enabled = valid;
    selectWorld->buttonRecreate->enabled = valid;

    if (doubleClick && valid)
    {
        selectWorld->selectWorld(selectedWorld);
    }
}

bool GuiWorldSlot::isSelected(int index)
{
    return index == selectedWorld;
}

void GuiWorldSlot::drawBackground()
{
    selectWorld->drawDefaultBackground();
}

void GuiWorldSlot::drawSlot(int index, int x, int y, int slotWidth, Tessellator* tessellator)
{
    (void)slotWidth;
    (void)tessellator;

    if (index < 0 || index >= static_cast<int>(selectWorld->saveList.size()))
    {
        return;
    }

    SaveFormatComparator* comp = selectWorld->saveList[index];

    // Line 1: World display name (or localized "World N" fallback)
    std::string worldName = comp->getDisplayName();
    if (worldName.empty())
    {
        worldName = selectWorld->localizedWorldText + " " + std::to_string(index + 1);
    }

    // Line 2: Filename + formatted date
    char dateBuf[64];
    std::time_t timestamp = static_cast<std::time_t>(comp->getLastTimePlayed() / 1000);
    std::tm* tm = std::localtime(&timestamp);
    if (tm != nullptr)
    {
        std::strftime(dateBuf, sizeof(dateBuf), "%c", tm);
    }
    else
    {
        std::snprintf(dateBuf, sizeof(dateBuf), "%lld", static_cast<long long>(comp->getLastTimePlayed()));
    }
    std::string fileNameAndDate = comp->getFileName() + " (" + dateBuf + ")";

    std::string gameMode;
    if (comp->requiresConversion())
    {
        gameMode = selectWorld->localizedMustConvertText;
    }
    else
    {
        int gameType = comp->getGameType();
        if (comp->isHardcoreModeEnabled())
        {
            gameMode = "\247" "4" + StringTranslate::getInstance()->translateKey("gameMode.hardcore") + "\247" "r";
        }
        else if (gameType >= 0 && gameType < 2)
        {
            gameMode = selectWorld->localizedGameModeText[gameType];
        }
        else if (gameType >= 2)
        {
            gameMode = selectWorld->localizedGameModeText[0];
        }

        if (comp->getCheatsEnabled())
        {
            gameMode += ", " + StringTranslate::getInstance()->translateKey("selectWorld.cheats");
        }
    }

    selectWorld->fontRenderer->drawStringWithShadow(worldName, x + 2, y + 1, 0xffffff);
    selectWorld->fontRenderer->drawStringWithShadow(fileNameAndDate, x + 2, y + 12, 0x808080);
    selectWorld->fontRenderer->drawStringWithShadow(gameMode, x + 2, y + 22, 0x808080);
}

GuiSelectWorld::GuiSelectWorld(GuiScreen* parent) : parentScreen(parent), selected(false), selectedWorld(-1), worldSlotContainer(nullptr), buttonRename(nullptr), buttonSelect(nullptr), buttonDelete(nullptr), buttonRecreate(nullptr)
{
}

GuiSelectWorld::~GuiSelectWorld()
{
    delete worldSlotContainer;
    for (SaveFormatComparator* comp : saveList)
    {
        delete comp;
    }
    saveList.clear();
}

void GuiSelectWorld::loadSaves()
{
    for (SaveFormatComparator* comp : saveList)
    {
        delete comp;
    }
    saveList.clear();

    ISaveFormat* saveFormat = mc->getSaveLoader();
    if (saveFormat != nullptr)
    {
        saveList = saveFormat->getSaveList();
    }

    // Sort by last time played (newest first).
    std::sort(saveList.begin(), saveList.end(), [](const SaveFormatComparator* a, const SaveFormatComparator* b)
        {
            return a->getLastTimePlayed() > b->getLastTimePlayed();
        });

    selectedWorld = -1;
}

void GuiSelectWorld::initGui()
{
    StringTranslate* st = StringTranslate::getInstance();
    screenTitle = st->translateKey("selectWorld.title");
    localizedMustConvertText = st->translateKey("selectWorld.conversion");
    localizedWorldText = st->translateKey("selectWorld.world");
    localizedGameModeText[0] = st->translateKey("gameMode.survival");
    localizedGameModeText[1] = st->translateKey("gameMode.creative");

    loadSaves();

    worldSlotContainer = new GuiWorldSlot(this, mc, width, height, 32, height - 64, 36);
    worldSlotContainer->registerScrollButtons(4, 5);

    controlList.push_back(buttonSelect = new GuiButton(1, width / 2 - 154, height - 52, 150, 20, st->translateKey("selectWorld.select")));
    controlList.push_back(new GuiButton(3, width / 2 + 4, height - 52, 150, 20,  st->translateKey("selectWorld.create")));
    controlList.push_back(buttonRename = new GuiButton(6, width / 2 - 154, height - 28, 72, 20, st->translateKey("selectWorld.rename")));
    controlList.push_back(buttonDelete = new GuiButton(2, width / 2 - 76, height - 28, 72, 20, st->translateKey("selectWorld.delete")));
    controlList.push_back(buttonRecreate = new GuiButton(7, width / 2 + 4, height - 28, 72, 20, st->translateKey("selectWorld.recreate")));
    controlList.push_back(new GuiButton(0, width / 2 + 82, height - 28, 72, 20, st->translateKey("gui.cancel")));

    selectedWorld = -1;
    buttonSelect->enabled = false;
    buttonRename->enabled = false;
    buttonDelete->enabled = false;
    buttonRecreate->enabled = false;
}

void GuiSelectWorld::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    worldSlotContainer->drawScreen(mouseX, mouseY, partialTicks);
    drawCenteredString(fontRenderer, screenTitle, width / 2, 20, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

void GuiSelectWorld::mouseClicked(int mouseX, int mouseY, int button)
{
    // Start the list gesture before the base class may act on a button and
    // replace this screen (desktop presses fire actionPerformed immediately).
    if (button == 0 && worldSlotContainer != nullptr)
    {
        worldSlotContainer->touchDown(mouseX, mouseY);
    }
    GuiScreen::mouseClicked(mouseX, mouseY, button);
}

void GuiSelectWorld::mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick)
{
    GuiScreen::mouseClickMove(mouseX, mouseY, clickedButton, timeSinceLastClick);
    if (clickedButton == 0 && worldSlotContainer != nullptr)
    {
        worldSlotContainer->touchDrag(mouseX, mouseY);
    }
}

void GuiSelectWorld::mouseMovedOrUp(int mouseX, int mouseY, int button)
{
    if (button == 0 && worldSlotContainer != nullptr &&
        worldSlotContainer->touchUp(mouseX, mouseY))
    {
        // A double-click may have replaced this screen already.
        return;
    }
    GuiScreen::mouseMovedOrUp(mouseX, mouseY, button);
}

void GuiSelectWorld::scrollScreen(float amount)
{
    if (worldSlotContainer != nullptr)
    {
        worldSlotContainer->scrollBy(amount);
    }
}

void GuiSelectWorld::actionPerformed(GuiButton* button)
{
    if (!button->enabled)
    {
        return;
    }

    if (button->id == 1)
    {
        // Select
        selectWorld(selectedWorld);
    }
    else if (button->id == 3)
    {
        // Create
        mc->displayGuiScreen(new GuiCreateWorld(this));
    }
    else if (button->id == 6)
    {
        // Rename — open GuiRenameWorld with the selected world's filename
        if (selectedWorld >= 0 &&
            selectedWorld < static_cast<int>(saveList.size()))
        {
            SaveFormatComparator* comp = saveList[selectedWorld];
            std::string filename = comp->getFileName();
            mc->displayGuiScreen(new GuiRenameWorld(this, filename));
        }
    }
    else if (button->id == 7)
    {
        // Java: Re-Create — prefill GuiCreateWorld from the selected world's
        // WorldInfo (func_82286_a) and show it.
        if (selectedWorld >= 0 &&
            selectedWorld < static_cast<int>(saveList.size()))
        {
            SaveFormatComparator* comp = saveList[selectedWorld];
            GuiCreateWorld* guiCreateWorld = new GuiCreateWorld(this);
            ISaveFormat* isaveformat = mc->getSaveLoader();
            ISaveHandler* isavehandler = isaveformat->getSaveLoader(comp->getFileName(), false);
            WorldInfo* worldinfo = isavehandler->loadWorldInfo();
            guiCreateWorld->func_82286_a(worldinfo);
            delete worldinfo;
            mc->displayGuiScreen(guiCreateWorld);
        }
    }
    else if (button->id == 2)
    {
        // Delete — show confirmation dialog
        if (selectedWorld >= 0 &&
            selectedWorld < static_cast<int>(saveList.size()))
        {
            SaveFormatComparator* comp = saveList[selectedWorld];
            std::string worldName = comp->getDisplayName();
            if (worldName.empty())
            {
                worldName = comp->getFileName();
            }
            StringTranslate* st = StringTranslate::getInstance();
            mc->displayGuiScreen(new GuiYesNo(this, st->translateKey("selectWorld.deleteQuestion"), "\"" + worldName + "\"", st->translateKey("selectWorld.deleteButton"), st->translateKey("gui.cancel"), selectedWorld));
        }
    }
    else if (button->id == 0)
    {
        // Cancel — return to parent screen
        mc->displayGuiScreen(parentScreen);
    }
    else
    {
        worldSlotContainer->actionPerformed(button);
    }
}

void GuiSelectWorld::deleteWorld(bool flag, int index)
{
    if (flag)
    {
        ISaveFormat* saveFormat = mc->getSaveLoader();
        if (saveFormat != nullptr && index >= 0 && index < static_cast<int>(saveList.size()))
        {
            // Drain the IO queue first so background writes don't recreate
            // the region files after we delete them.
            ThreadedFileIOBase::threadedIOInstance().waitForFinish();
            saveFormat->flushCache();
            saveFormat->deleteWorldDirectory(saveList[index]->getFileName());
            loadSaves();
        }
    }
    mc->displayGuiScreen(this);
}

void GuiSelectWorld::selectWorld(int i)
{
    if (i < 0 || i >= static_cast<int>(saveList.size()))
    {
        return;
    }

    if (selected)
    {
        return;
    }

    mc->displayGuiScreen(nullptr);
    selected = true;

    SaveFormatComparator* comp = saveList[i];
    std::string filename = comp->getFileName();

    if (comp->requiresConversion())
    {
        // deferred: world conversion screen not ported
        std::printf("GuiSelectWorld: world %s requires conversion (not yet implemented)\n", filename.c_str());
        return;
    }

    std::string displayName = comp->getDisplayName();
    if (displayName.empty())
    {
        displayName = filename;
    }

    int gameType = comp->getGameType();

    if (mc->playerController != nullptr)
    {
        delete mc->playerController;
    }
    if (gameType == 1) // Creative
    {
        mc->playerController = new PlayerControllerCreative(mc);
    }
    else // Survival
    {
        mc->playerController = new PlayerControllerSP(mc);
    }

    mc->startWorld(filename, displayName, nullptr);
    mc->displayGuiScreen(nullptr);
}

bool GuiSelectWorld::doesGuiPauseGame()
{
    return true;
}

} // namespace RevisionEngine

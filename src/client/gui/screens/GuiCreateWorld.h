#pragma once

#include "client/gui/GuiScreen.h"
#include "world/level/EnumWorldFeature.h"
#include "world/level/EnumWorldSize.h"

#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class GuiButton;
class GuiTextField;
class ISaveFormat;
class WorldInfo;
class WorldSettings;

// Screen that configures and creates a new world.
class GuiCreateWorld : public GuiScreen
{
public:
    explicit GuiCreateWorld(GuiScreen* parent);
    virtual ~GuiCreateWorld();

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void actionPerformed(GuiButton* button) override;
    void keyTyped(const std::string& c, int keyCode) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void updateScreen() override;
    void onGuiClosed() override;
    bool doesGuiPauseGame() override;

    void func_82286_a(const WorldInfo* worldinfo); // 1.5.2 func_82286_a: prefill from an existing world (Re-Create).

    static std::string generateUnusedFolderName(ISaveFormat* isaveformat, const std::string& s);

private:
    void makeUseableName();
    void updateButtonText();
    void setMoreOptions(bool flag);
    void toggleMoreOptions();

    GuiScreen* parentGuiScreen;
    GuiTextField* textboxWorldName;
    GuiTextField* textboxSeed;
    std::string folderName;
    std::string gameMode;
    bool generateStructures;
    bool commandsAllowed;
    bool commandsToggled;
    bool bonusItems;
    bool isHardcore;
    bool createClicked;
    bool moreOptions;
    std::string seed;
    std::string localizedNewWorldText;
    int worldTypeId;
    EnumWorldSize worldSize;
    EnumWorldFeature worldFeature;

    GuiButton* buttonGameMode;
    GuiButton* moreWorldOptions;
    GuiButton* buttonGenerateStructures;
    GuiButton* buttonBonusItems;
    GuiButton* buttonWorldType;
    GuiButton* buttonAllowCommands;
    GuiButton* buttonWorldFeature;
    GuiButton* buttonWorldSize;
    std::string gameModeDescriptionLine1;
    std::string gameModeDescriptionLine2;
};

} // namespace RevisionEngine

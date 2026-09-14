#pragma once

#include "GuiScreen.h"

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
class WorldSettings;

class GuiCreateWorld : public GuiScreen
{
public:
    explicit GuiCreateWorld(GuiScreen* parent);
    virtual ~GuiCreateWorld();

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void actionPerformed(GuiButton* button) override;
    void keyTyped(char c, int keyCode) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void updateScreen() override;
    void onGuiClosed() override;
    void selectNextField() override;
    bool doesGuiPauseGame() override;

    static std::string generateUnusedFolderName(ISaveFormat* isaveformat, const std::string& s);

private:
    void makeUseableName();
    void updateGameModeLabel();

    GuiScreen* parentGuiScreen;
    GuiTextField* textboxWorldName;
    GuiTextField* textboxSeed;
    std::string folderName;
    std::string gameMode;
    bool structuresEnabled;
    bool hardcoreMode;
    bool createClicked;
    bool moreOptions;
    GuiButton* gameModeButton;
    GuiButton* moreWorldOptions;
    GuiButton* generateStructuresButton;
    GuiButton* worldTypeButton;
    std::string gameModeDescriptionLine1;
    std::string gameModeDescriptionLine2;
    std::string seed;
    std::string localizedNewWorldText;
    int worldTypeIndex;
};

} // namespace RevisionEngine


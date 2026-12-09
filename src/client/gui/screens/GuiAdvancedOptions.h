#pragma once

#include "client/gui/GuiScreen.h"

#include <string>
#include <vector>

namespace RevisionEngine
{
class GuiButton;
}

namespace RevisionEngine::util
{
class GameSettings;
enum class EnumOptions;
}

namespace RevisionEngine
{

// Advanced graphics and world option screen.
class GuiAdvancedOptions : public GuiScreen
{
public:
    GuiAdvancedOptions(GuiScreen* parent, util::GameSettings* gamesettings);
    ~GuiAdvancedOptions() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void actionPerformed(GuiButton* button) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void scrollScreen(float amount) override;

private:
    struct ActionDef
    {
        int id;
        std::string labelKey;
        bool gapBefore = false;
    };

    struct OptionGroup
    {
        std::string titleKey;
        std::string tabText;
        std::string messageKey;
        util::EnumOptions* options;
        int numOptions;
        std::vector<ActionDef> actions;
        int tabX;
        int tabY;
        int tabWidth;
        int tabHeight;
        int contentY;
        std::vector<GuiButton*> optionButtons;
        std::vector<int> baseX;
        std::vector<int> baseY;
        int scrollExtent = 0;
    };

    void buildGroups();
    void layoutControls();
    void applyScroll();
    bool updateScrolling(int mouseX, int mouseY);
    void drawScrollBar();
    void enableScissor(int x, int y, int w, int h);
    void disableScissor();
    void applyPreset(int id);
    void refreshOptionControls();
    bool isOverTab(int index, int mouseX, int mouseY) const;
    bool controllerAttached() const;

    GuiScreen* parentGuiScreen;
    util::GameSettings* guiGameSettings;
    GuiButton* doneButton;
    std::vector<OptionGroup> groups;
    int selectedGroup;

    int scrollLineTop = 0;
    int scrollLineBottom = 0;
    int scrollContentStart = 0;
    int scrollBarX = 0;
    float amountScrolled = 0.0f;
    float scrollVelocity = 0.0f;
    bool scrollFling = false;
    bool scrollDragging = false;
    int scrollDragY = 0;
    bool contentDragging = false;
    int contentDragY = 0;
    float contentDragStart = 0.0f;
    bool touchScrollActive = false;
    bool touchScrollMoved = false;
    bool touchScrollFling = false;
    int touchScrollStartY = 0;
    float touchScrollStartAmount = 0.0f;
    float touchScrollVelocity = 0.0f;
};

} // namespace RevisionEngine
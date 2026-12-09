#pragma once

#include "client/gui/GuiScreen.h"
#include "client/gui/components/GuiSlot.h"

#include <string>
#include <vector>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class GuiButton;
class SaveFormatComparator;
class Tessellator;

// World list rows for the select-world screen.
class GuiWorldSlot : public GuiSlot
{
public:
    GuiWorldSlot(class GuiSelectWorld* parent, client::Minecraft* minecraft, int width, int height, int top, int bottom, int slotHeight);

protected:
    int getSize() override;
    void elementClicked(int index, bool doubleClick) override;
    bool isSelected(int index) override;
    void drawBackground() override;
    void drawSlot(int index, int x, int y, int slotWidth, Tessellator* tessellator) override;

private:
    class GuiSelectWorld* selectWorld;
    int selectedWorld;
};

// World selection screen with create, delete and play actions.
class GuiSelectWorld : public GuiScreen
{
    friend class GuiWorldSlot;
public:
    explicit GuiSelectWorld(GuiScreen* parent);
    virtual ~GuiSelectWorld();

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void scrollScreen(float amount) override;
    void actionPerformed(GuiButton* button) override;
    void deleteWorld(bool flag, int index) override;
    bool doesGuiPauseGame() override;

    // Accessed by GuiWorldSlot
    std::vector<SaveFormatComparator*> saveList;
    std::string localizedGameModeText[2];
    std::string localizedMustConvertText;
    std::string localizedWorldText;

private:
    void loadSaves();
    void selectWorld(int i);

    GuiScreen* parentScreen;
    std::string screenTitle;
    bool selected;
    int selectedWorld;
    GuiWorldSlot* worldSlotContainer;
    GuiButton* buttonRename;
    GuiButton* buttonSelect;
    GuiButton* buttonDelete;
    GuiButton* buttonRecreate;
};

} // namespace RevisionEngine


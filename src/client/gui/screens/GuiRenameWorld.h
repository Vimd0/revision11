#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class GuiTextField;

// Screen that renames a saved world.
class GuiRenameWorld : public GuiScreen
{
public:
    GuiRenameWorld(GuiScreen* parent, const std::string& worldName);
    ~GuiRenameWorld() = default;

    void initGui() override;
    void onGuiClosed() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(const std::string& c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;

private:
    GuiScreen* parentGuiScreen;
    GuiTextField* theGuiTextField;
    const std::string worldName;
};

} // namespace RevisionEngine


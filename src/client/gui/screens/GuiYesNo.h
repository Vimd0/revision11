#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class GuiButton;
class GuiScreen;

// Generic yes/no confirmation dialog.
class GuiYesNo : public GuiScreen
{
public:
    GuiYesNo(GuiScreen* parent, const std::string& message1, const std::string& message2, const std::string& buttonText1, const std::string& buttonText2, int worldNumber);
    virtual ~GuiYesNo() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void confirmClicked(bool flag, int id) override;

protected:
    void actionPerformed(GuiButton* button) override;

    GuiScreen* parentScreen;
    std::string message1;
    std::string message2;
    std::string buttonText1;
    std::string buttonText2;
    int worldNumber;
};

} // namespace RevisionEngine

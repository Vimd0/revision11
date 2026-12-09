#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

class GuiSleepMP : public GuiScreen
{
public:
    GuiSleepMP() = default;
    ~GuiSleepMP() = default;

    void initGui() override;
    void keyTyped(const std::string& c, int keyCode) override;
    bool doesGuiPauseGame() override;

protected:
    void actionPerformed(GuiButton* button) override;

private:
    void stopSleeping();
};

} // namespace RevisionEngine

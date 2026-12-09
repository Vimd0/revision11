#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

class GuiButton;

// Warning screen shown when option files conflict.
class GuiConflictWarning : public GuiScreen
{
public:
    GuiConflictWarning();
    virtual ~GuiConflictWarning() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void actionPerformed(GuiButton* button) override;

private:
    int updateCounter;
};

} // namespace RevisionEngine

#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

// Placeholder screen kept for unused menu entries.
class GuiUnused : public GuiScreen
{
public:
    GuiUnused(const std::string& message1, const std::string& message2) : message1(message1), message2(message2)
    {
    }
    ~GuiUnused() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(const std::string& c, int keyCode) override;

private:
    std::string message1;
    std::string message2;
};

} // namespace RevisionEngine


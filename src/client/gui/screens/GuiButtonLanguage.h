#pragma once

#include "client/gui/components/GuiButton.h"

namespace RevisionEngine
{

// icon button that renders the language icon from /gui/gui.png.
class GuiButtonLanguage : public GuiButton
{
public:
    GuiButtonLanguage(int id, int x, int y);
    ~GuiButtonLanguage() = default;

    void drawButton(client::Minecraft* minecraft, int mouseX, int mouseY) override;
};

} // namespace RevisionEngine


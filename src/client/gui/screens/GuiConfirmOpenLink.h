#pragma once

#include "client/gui/screens/GuiYesNo.h"

#include <string>

namespace RevisionEngine
{

// Confirmation dialog shown before opening an external link.
class GuiConfirmOpenLink : public GuiYesNo
{
public:
    GuiConfirmOpenLink(GuiScreen* parent, const std::string& url, int par3, bool trusted);

    void initGui() override;
    void actionPerformed(GuiButton* guibutton) override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

    // Java func_92026_h: hide the warning line (unused by chat, kept for parity).
    void func_92026_h() { field_92027_q = false; }

private:
    void copyLinkToClipboard();

    std::string openLinkWarning;
    std::string copyLinkButtonText;
    std::string field_92028_p;
    bool field_92027_q;
};

} // namespace RevisionEngine

#include "client/gui/screens/GuiConfirmOpenLink.h"

#include "client/gui/components/GuiButton.h"
#include "client/gui/FontRenderer.h"
#include "locale/StringTranslate.h"

namespace RevisionEngine
{

GuiConfirmOpenLink::GuiConfirmOpenLink(GuiScreen* parent, const std::string& url, int par3, bool trusted) : GuiYesNo(parent, StringTranslate::getInstance()->translateKey(trusted ? "chat.link.confirmTrusted" : "chat.link.confirm"), url, std::string(), std::string(), par3), field_92028_p(url), field_92027_q(true)
{
    StringTranslate* var5 = StringTranslate::getInstance();
    buttonText1 = var5->translateKey(trusted ? "chat.link.open" : "gui.yes");
    buttonText2 = var5->translateKey(trusted ? "gui.cancel" : "gui.no");
    copyLinkButtonText = var5->translateKey("chat.copy");
    openLinkWarning = var5->translateKey("chat.link.warning");
}

void GuiConfirmOpenLink::initGui()
{
    controlList.push_back(new GuiButton(0, width / 3 - 83 + 0, height / 6 + 96, 100, 20, buttonText1));
    controlList.push_back(new GuiButton(2, width / 3 - 83 + 105, height / 6 + 96, 100, 20, copyLinkButtonText));
    controlList.push_back(new GuiButton(1, width / 3 - 83 + 210, height / 6 + 96, 100, 20, buttonText2));
}

void GuiConfirmOpenLink::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 2)
    {
        copyLinkToClipboard();
    }

    parentScreen->confirmClicked(guibutton->id == 0, worldNumber);
}

void GuiConfirmOpenLink::copyLinkToClipboard()
{
    setClipboardString(field_92028_p);
}

void GuiConfirmOpenLink::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    GuiYesNo::drawScreen(mouseX, mouseY, partialTicks);

    if (field_92027_q)
    {
        drawCenteredString(fontRenderer, openLinkWarning, width / 2, 110, 16764108);
    }
}

} // namespace RevisionEngine

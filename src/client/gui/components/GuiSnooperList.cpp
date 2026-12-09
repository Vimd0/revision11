#include "client/gui/components/GuiSnooperList.h"

#include "client/gui/screens/GuiSnooper.h"
#include "client/Minecraft.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/Tessellator.h"

namespace RevisionEngine
{

GuiSnooperList::GuiSnooperList(GuiSnooper* parent) : GuiSlot(parent->mc, parent->width, parent->height, 80, parent->height - 40, parent->fontRenderer->FONT_HEIGHT + 1), snooperGui(parent)
{
}

int GuiSnooperList::getSize()
{
    return static_cast<int>(snooperGui->getSnooperLines().size());
}

void GuiSnooperList::elementClicked(int, bool)
{
}

bool GuiSnooperList::isSelected(int)
{
    return false;
}

void GuiSnooperList::drawBackground()
{
}

void GuiSnooperList::drawSlot(int par1, int, int par3, int, Tessellator*)
{
    const std::vector<std::string>& lines = snooperGui->getSnooperLines();
    const std::vector<std::string>& values = snooperGui->getSnooperValues();
    if (par1 < 0 || par1 >= static_cast<int>(lines.size()))
    {
        return;
    }
    mc->fontRenderer->drawString(lines[static_cast<std::size_t>(par1)], 10, par3, 0xffffff);
    if (par1 < static_cast<int>(values.size()))
    {
        mc->fontRenderer->drawString(values[static_cast<std::size_t>(par1)], 230, par3, 0xffffff);
    }
}

int GuiSnooperList::getScrollBarX() const
{
    return snooperGui->width - 10;
}

} // namespace RevisionEngine

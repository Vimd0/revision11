#include "GuiSlotStats.h"
#include "GuiStats.h"
#include "stats/StatCrafting.h"
#include "stats/StatFileWriter.h"
#include "renderer/FontRenderer.h"
#include "item/Item.h"
#include "common/StringTranslate.h"
#include "common/StatCollector.h"
#include "renderer/Tessellator.h"
#include "common/SoundManager.h"
#include "client/Minecraft.h"

#include "client/Minecraft.h"

#include <algorithm>

namespace RevisionEngine
{

GuiSlotStats::GuiSlotStats(GuiStats* guistats) : GuiSlot(GuiStats::getMinecraft(guistats), guistats->width, guistats->height, 32, guistats->height - 64, 20), field_27268_b(-1), field_27271_e(-1), field_27270_f(0), field_27269_g(guistats)
{
    setAllowSelectionHighlight(false);
    setHasHeader(true, 20);
}

void GuiSlotStats::elementClicked(int, bool)
{
}

bool GuiSlotStats::isSelected(int)
{
    return false;
}

void GuiSlotStats::drawBackground()
{
    field_27269_g->drawDefaultBackground();
}

void GuiSlotStats::drawHeader(int i, int j, Tessellator*)
{
    if (!mc->isMouseButtonDown(0))
    {
        field_27268_b = -1;
    }
    if (field_27268_b == 0)
    {
        GuiStats::drawSpriteSt(field_27269_g, (i + 115) - 18, j + 1, 0, 0);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27269_g, (i + 115) - 18, j + 1, 0, 18);
    }
    if (field_27268_b == 1)
    {
        GuiStats::drawSpriteSt(field_27269_g, (i + 165) - 18, j + 1, 0, 0);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27269_g, (i + 165) - 18, j + 1, 0, 18);
    }
    if (field_27268_b == 2)
    {
        GuiStats::drawSpriteSt(field_27269_g, (i + 215) - 18, j + 1, 0, 0);
    }
    else
    {
        GuiStats::drawSpriteSt(field_27269_g, (i + 215) - 18, j + 1, 0, 18);
    }
    if (field_27271_e != -1)
    {
        int c = 79;
        int byte0 = 18;
        if (field_27271_e == 1)
        {
            c = 129;
        }
        else if (field_27271_e == 2)
        {
            c = 179;
        }
        if (field_27270_f == 1)
        {
            byte0 = 36;
        }
        GuiStats::drawSpriteSt(field_27269_g, i + c, j + 1, byte0, 0);
    }
}

void GuiSlotStats::func_27255_a(int i, int j)
{
    field_27268_b = -1;
    if (i >= 79 && i < 115)
    {
        field_27268_b = 0;
    }
    else if (i >= 129 && i < 165)
    {
        field_27268_b = 1;
    }
    else if (i >= 179 && i < 215)
    {
        field_27268_b = 2;
    }
    if (field_27268_b >= 0)
    {
        func_27266_c(field_27268_b);
        if (mc->sndManager != nullptr)
        {
            mc->sndManager->playSoundFX("random.click", 1.0f, 1.0f);
        }
    }
}

int GuiSlotStats::getSize()
{
    return static_cast<int>(field_27273_c.size());
}

StatCrafting* GuiSlotStats::func_27264_b(int i)
{
    return field_27273_c[i];
}

void GuiSlotStats::func_27265_a(StatCrafting* statcrafting, int i, int j, bool flag)
{
    if (statcrafting != nullptr)
    {
        std::string s = statcrafting->func_27084_a(GuiStats::getStatsFileWriter(field_27269_g)->writeStat(statcrafting));
        GuiStats::drawStringSt(field_27269_g, GuiStats::getFontRenderer1(field_27269_g), s, i - GuiStats::getFontRenderer1(field_27269_g)->getStringWidth(s), j + 5, flag ? 0xffffff : 0x909090);
    }
    else
    {
        std::string s1 = "-";
        GuiStats::drawStringSt(field_27269_g, GuiStats::getFontRenderer1(field_27269_g), s1, i - GuiStats::getFontRenderer1(field_27269_g)->getStringWidth(s1), j + 5, flag ? 0xffffff : 0x909090);
    }
}

void GuiSlotStats::func_27257_b(int i, int j)
{
    if (j < top || j > bottom)
    {
        return;
    }
    int k = getSlotIndexFromScreenCoords(i, j);
    int l = field_27269_g->width / 2 - 92 - 16;
    if (k >= 0)
    {
        if (i < l + 40 || i > l + 40 + 20)
        {
            return;
        }
        StatCrafting* statcrafting = func_27264_b(k);
        func_27267_a(statcrafting, i, j);
    }
    else
    {
        std::string s;
        if (i >= (l + 115) - 18 && i <= l + 115)
        {
            s = func_27263_a(0);
        }
        else if (i >= (l + 165) - 18 && i <= l + 165)
        {
            s = func_27263_a(1);
        }
        else if (i >= (l + 215) - 18 && i <= l + 215)
        {
            s = func_27263_a(2);
        }
        else
        {
            return;
        }
        s = StringTranslate::getInstance()->translateKey(s);
        if (!s.empty())
        {
            int i1 = i + 12;
            int j1 = j - 12;
            int k1 = GuiStats::getFontRenderer1(field_27269_g)->getStringWidth(s);
            GuiStats::drawGradientRectSt(field_27269_g, i1 - 3, j1 - 3, i1 + k1 + 3, j1 + 8 + 3, 0xc0000000, 0xc0000000);
            GuiStats::getFontRenderer1(field_27269_g)->drawStringWithShadow(s, i1, j1, -1);
        }
    }
}

void GuiSlotStats::func_27267_a(StatCrafting* statcrafting, int i, int j)
{
    if (statcrafting == nullptr)
    {
        return;
    }
    Item* item = Item::itemsList[statcrafting->func_25072_b()];
    std::string s = StringTranslate::getInstance()->translateNamedKey(item->getItemName());
    if (!s.empty())
    {
        int k = i + 12;
        int l = j - 12;
        int i1 = GuiStats::getFontRenderer1(field_27269_g)->getStringWidth(s);
        GuiStats::drawGradientRectSt(field_27269_g, k - 3, l - 3, k + i1 + 3, l + 8 + 3, 0xc0000000, 0xc0000000);
        GuiStats::getFontRenderer1(field_27269_g)->drawStringWithShadow(s, k, l, -1);
    }
}

void GuiSlotStats::func_27266_c(int i)
{
    if (i != field_27271_e)
    {
        field_27271_e = i;
        field_27270_f = -1;
    }
    else if (field_27270_f == -1)
    {
        field_27270_f = 1;
    }
    else
    {
        field_27271_e = -1;
        field_27270_f = 0;
    }
    std::sort(field_27273_c.begin(), field_27273_c.end(), field_27272_d);
}

} // namespace RevisionEngine

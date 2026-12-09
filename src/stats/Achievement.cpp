#include "stats/Achievement.h"

#include "stats/AchievementList.h"
#include "stats/IStatStringFormat.h"
#include "world/item/ItemStack.h"
#include "locale/StatCollector.h"

namespace RevisionEngine
{

Achievement::Achievement(int i, const std::string& s, int j, int k, Item* item, Achievement* achievement) : Achievement(i, s, j, k, new ItemStack(item), achievement)
{
}

Achievement::Achievement(int i, const std::string& s, int j, int k, Block* block, Achievement* achievement) : Achievement(i, s, j, k, new ItemStack(block), achievement)
{
}

Achievement::Achievement(int i, const std::string& s, int j, int k, ItemStack* itemstack, Achievement* achievement) : StatBase(0x500000 + i, "achievement." + s), displayColumn(j), displayRow(k), parentAchievement(achievement), theItemStack(itemstack), achievementDescription("achievement." + s + ".desc"), statStringFormatter(nullptr), isSpecial(false)
{
    if (j < AchievementList::minDisplayColumn)
    {
        AchievementList::minDisplayColumn = j;
    }
    if (k < AchievementList::minDisplayRow)
    {
        AchievementList::minDisplayRow = k;
    }
    if (j > AchievementList::maxDisplayColumn)
    {
        AchievementList::maxDisplayColumn = j;
    }
    if (k > AchievementList::maxDisplayRow)
    {
        AchievementList::maxDisplayRow = k;
    }
}

Achievement* Achievement::setIndependent()
{
    isIndependent = true;
    return this;
}

Achievement* Achievement::setSpecial()
{
    isSpecial = true;
    return this;
}

Achievement* Achievement::registerAchievement()
{
    StatBase::registerStat();
    AchievementList::achievementList.push_back(this);
    return this;
}

bool Achievement::isAchievement()
{
    return true;
}

std::string Achievement::getDescription()
{
    if (statStringFormatter != nullptr)
    {
        return statStringFormatter->formatString(StatCollector::translateToLocal(achievementDescription));
    }
    return StatCollector::translateToLocal(achievementDescription);
}

Achievement* Achievement::setStatStringFormatter(IStatStringFormat* istatstringformat)
{
    statStringFormatter = istatstringformat;
    return this;
}

bool Achievement::getSpecial()
{
    return isSpecial;
}

StatBase* Achievement::registerStat()
{
    return registerAchievement();
}

Achievement* Achievement::initIndependentStat()
{
    return setIndependent();
}

} // namespace RevisionEngine

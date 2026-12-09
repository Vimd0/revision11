#pragma once

#include "stats/StatBase.h"

#include <string>

namespace RevisionEngine
{

class Achievement;
class Block;
class IStatStringFormat;
class Item;
class ItemStack;

// An achievement with its icon, description and parent.
class Achievement : public StatBase
{
public:
    const int displayColumn;
    const int displayRow;
    Achievement* const parentAchievement;
    ItemStack* const theItemStack;

    Achievement(int i, const std::string& s, int j, int k, Item* item, Achievement* achievement);
    Achievement(int i, const std::string& s, int j, int k, Block* block, Achievement* achievement);
    Achievement(int i, const std::string& s, int j, int k, ItemStack* itemstack, Achievement* achievement);

    Achievement* setIndependent();
    Achievement* setSpecial();
    Achievement* registerAchievement();

    bool isAchievement() override;
    std::string getDescription();
    Achievement* setStatStringFormatter(IStatStringFormat* istatstringformat);
    bool getSpecial();

    StatBase* registerStat() override;
    Achievement* initIndependentStat() override;

private:
    std::string achievementDescription;
    IStatStringFormat* statStringFormatter;
    bool isSpecial;
};

} // namespace RevisionEngine

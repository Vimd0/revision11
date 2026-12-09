#pragma once

#include <vector>

namespace RevisionEngine
{

class Achievement;

// Creates and registers every achievement.
class AchievementList
{
public:
    static int minDisplayColumn;
    static int minDisplayRow;
    static int maxDisplayColumn;
    static int maxDisplayRow;
    static std::vector<Achievement*> achievementList;
    static Achievement* openInventory;
    static Achievement* mineWood;
    static Achievement* buildWorkBench;
    static Achievement* buildPickaxe;
    static Achievement* buildFurnace;
    static Achievement* acquireIron;
    static Achievement* buildHoe;
    static Achievement* makeBread;
    static Achievement* bakeCake;
    static Achievement* buildBetterPickaxe;
    static Achievement* cookFish;
    static Achievement* onARail;
    static Achievement* buildSword;
    static Achievement* killEnemy;
    static Achievement* killCow;
    static Achievement* flyPig;
    static Achievement* snipeSkeleton;
    static Achievement* diamonds;
    static Achievement* portal;
    static Achievement* ghast;
    static Achievement* blazeRod;
    static Achievement* potion;
    static Achievement* theEnd;
    static Achievement* theEnd2;
    static Achievement* enchantments;
    static Achievement* overkill;
    static Achievement* bookcase;

    AchievementList();

    static void func_27374_a();
};

} // namespace RevisionEngine

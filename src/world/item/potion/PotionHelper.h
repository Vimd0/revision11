#pragma once

#include "world/item/potion/PotionEffect.h"

#include <array>
#include <string>
#include <unordered_map>
#include <vector>

namespace RevisionEngine
{

// Brewing helpers: effect lists and potion color blending.
class PotionHelper
{
public:
    static const std::string* field_40367_a;

    static const std::string sugarEffect;
    static const std::string ghastTearEffect;
    static const std::string spiderEyeEffect;
    static const std::string fermentedSpiderEyeEffect;
    static const std::string speckledMelonEffect;
    static const std::string blazePowderEffect;
    static const std::string magmaCreamEffect;
    static const std::string redstoneEffect;
    static const std::string glowstoneEffect;
    static const std::string gunpowderEffect;

    static bool isBitOn(int value, int bit);
    static int func_40352_a(int value);
    static int func_40354_a(const std::vector<PotionEffect>& effects);
    static int func_40358_a(int damage, bool flag);
    static std::string func_40359_b(int damage);
    static std::vector<PotionEffect> getPotionEffects(int damage, bool flag);
    static int brewPotionData(int damage, const std::string& effect);
    static int func_40351_a(int i, int j, int k, int l, int i1, int j1);

private:
    static std::unordered_map<int, std::string>& field_40370_l();
    static std::unordered_map<int, std::string>& field_40371_m();
    static std::unordered_map<int, int>& field_40368_n();

    static int isFlagSet(int value, int bit);
    static int isFlagUnset(int value, int bit);
    static int func_40347_a(bool flag, bool flag1, bool flag2, int byte0, int j2, int k2, int k);
    static int getOnBitCount(int value);
    static int func_40355_a(const std::string& s, int i, int j, int k);
    static int brewBitOperations(int i, int j, bool flag, bool flag1, bool flag2);

    static const std::array<std::string, 32> potionPrefixes;
};

} // namespace RevisionEngine

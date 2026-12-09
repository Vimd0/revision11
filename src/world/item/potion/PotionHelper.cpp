#include "world/item/potion/PotionHelper.h"

#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"

#include <cmath>
#include <cstddef>

namespace RevisionEngine
{

const std::string* PotionHelper::field_40367_a = nullptr;

const std::string PotionHelper::sugarEffect = "-0+1-2-3&4-4+13";
const std::string PotionHelper::ghastTearEffect = "+0-1-2-3&4-4+13";
const std::string PotionHelper::spiderEyeEffect = "-0-1+2-3&4-4+13";
const std::string PotionHelper::fermentedSpiderEyeEffect = "-0+3-4+13";
const std::string PotionHelper::speckledMelonEffect = "+0-1+2-3&4-4+13";
const std::string PotionHelper::blazePowderEffect = "+0-1-2+3&4-4+13";
const std::string PotionHelper::magmaCreamEffect = "+0+1-2-3&4-4+13";
const std::string PotionHelper::redstoneEffect = "-5+6-7";
const std::string PotionHelper::glowstoneEffect = "+5-6-7";
const std::string PotionHelper::gunpowderEffect = "+14&13-13";

const std::array<std::string, 32> PotionHelper::potionPrefixes = {
    "potion.prefix.mundane", "potion.prefix.uninteresting", "potion.prefix.bland", "potion.prefix.clear", "potion.prefix.milky", "potion.prefix.diffuse", "potion.prefix.artless", "potion.prefix.thin", "potion.prefix.awkward", "potion.prefix.flat",
    "potion.prefix.bulky", "potion.prefix.bungling", "potion.prefix.buttered", "potion.prefix.smooth", "potion.prefix.suave", "potion.prefix.debonair", "potion.prefix.thick", "potion.prefix.elegant", "potion.prefix.fancy", "potion.prefix.charming",
    "potion.prefix.dashing", "potion.prefix.refined", "potion.prefix.cordial", "potion.prefix.sparkling", "potion.prefix.potent", "potion.prefix.foul", "potion.prefix.odorless", "potion.prefix.rank", "potion.prefix.harsh", "potion.prefix.acrid",
    "potion.prefix.gross", "potion.prefix.stinky"
};

std::unordered_map<int, std::string>& PotionHelper::field_40370_l()
{
    static std::unordered_map<int, std::string> map = {
        { Potion::regeneration->getId(), "0 & !1 & !2 & !3 & 0+6" },
        { Potion::moveSpeed->getId(), "!0 & 1 & !2 & !3 & 1+6" },
        { Potion::fireResistance->getId(), "0 & 1 & !2 & !3 & 0+6" },
        { Potion::heal->getId(), "0 & !1 & 2 & !3" },
        { Potion::poison->getId(), "!0 & !1 & 2 & !3 & 2+6" },
        { Potion::weakness->getId(), "!0 & !1 & !2 & 3 & 3+6" },
        { Potion::harm->getId(), "!0 & !1 & 2 & 3" },
        { Potion::moveSlowdown->getId(), "!0 & 1 & !2 & 3 & 3+6" },
        { Potion::damageBoost->getId(), "0 & !1 & !2 & 3 & 3+6" }
    };
    return map;
}

std::unordered_map<int, std::string>& PotionHelper::field_40371_m()
{
    static std::unordered_map<int, std::string> map = {
        { Potion::moveSpeed->getId(), "5" },
        { Potion::digSpeed->getId(), "5" },
        { Potion::damageBoost->getId(), "5" },
        { Potion::regeneration->getId(), "5" },
        { Potion::harm->getId(), "5" },
        { Potion::heal->getId(), "5" },
        { Potion::resistance->getId(), "5" },
        { Potion::poison->getId(), "5" }
    };
    return map;
}

std::unordered_map<int, int>& PotionHelper::field_40368_n()
{
    static std::unordered_map<int, int> map;
    return map;
}

bool PotionHelper::isBitOn(int value, int bit)
{
    return (value & 1 << bit) != 0;
}

int PotionHelper::func_40352_a(int value)
{
    return func_40351_a(value, 5, 4, 3, 2, 1);
}

int PotionHelper::func_40354_a(const std::vector<PotionEffect>& effects)
{
    int i = 0x385dc6;
    if (effects.empty())
    {
        return i;
    }
    float f = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    float f3 = 0.0f;
    for (const PotionEffect& effect : effects)
    {
        int j = Potion::potionTypes[static_cast<std::size_t>(effect.getPotionID())]->getLiquidColor();
        int k = 0;
        while (k <= effect.getAmplifier())
        {
            f += static_cast<float>(j >> 16 & 0xff) / 255.0f;
            f1 += static_cast<float>(j >> 8 & 0xff) / 255.0f;
            f2 += static_cast<float>(j >> 0 & 0xff) / 255.0f;
            f3++;
            k++;
        }
    }
    f = (f / f3) * 255.0f;
    f1 = (f1 / f3) * 255.0f;
    f2 = (f2 / f3) * 255.0f;
    return static_cast<int>(f) << 16 | static_cast<int>(f1) << 8 | static_cast<int>(f2);
}

int PotionHelper::func_40358_a(int damage, bool flag)
{
    if (!flag)
    {
        std::unordered_map<int, int>& cache = field_40368_n();
        auto it = cache.find(damage);
        if (it != cache.end())
        {
            return it->second;
        }
        int j = func_40354_a(getPotionEffects(damage, false));
        cache[damage] = j;
        return j;
    }
    return func_40354_a(getPotionEffects(damage, true));
}

std::string PotionHelper::func_40359_b(int damage)
{
    int j = func_40352_a(damage);
    return potionPrefixes[j];
}

int PotionHelper::func_40347_a(bool flag, bool flag1, bool flag2, int byte0, int j2, int k2, int k)
{
    int i1 = 0;
    if (flag)
    {
        i1 = isFlagUnset(k, j2);
    }
    else if (byte0 != -1)
    {
        if (byte0 == 0 && getOnBitCount(k) == j2)
        {
            i1 = 1;
        }
        else if (byte0 == 1 && getOnBitCount(k) > j2)
        {
            i1 = 1;
        }
        else if (byte0 == 2 && getOnBitCount(k) < j2)
        {
            i1 = 1;
        }
    }
    else
    {
        i1 = isFlagSet(k, j2);
    }
    if (flag1)
    {
        i1 *= k2;
    }
    if (flag2)
    {
        i1 *= -1;
    }
    return i1;
}

int PotionHelper::getOnBitCount(int value)
{
    int count = 0;
    for (; value > 0; count++)
    {
        value &= value - 1;
    }
    return count;
}

int PotionHelper::func_40355_a(const std::string& s, int i, int j, int k)
{
    if (i >= static_cast<int>(s.length()) || j < 0 || i >= j)
    {
        return 0;
    }
    std::size_t l = s.find('|', static_cast<std::size_t>(i));
    if (l != std::string::npos && static_cast<int>(l) < j)
    {
        int i1 = func_40355_a(s, i, static_cast<int>(l) - 1, k);
        if (i1 > 0)
        {
            return i1;
        }
        int k1 = func_40355_a(s, static_cast<int>(l) + 1, j, k);
        if (k1 > 0)
        {
            return k1;
        }
        return 0;
    }
    std::size_t j1 = s.find('&', static_cast<std::size_t>(i));
    if (j1 != std::string::npos && static_cast<int>(j1) < j)
    {
        int l1 = func_40355_a(s, i, static_cast<int>(j1) - 1, k);
        if (l1 <= 0)
        {
            return 0;
        }
        int i2 = func_40355_a(s, static_cast<int>(j1) + 1, j, k);
        if (i2 <= 0)
        {
            return 0;
        }
        return l1 > i2 ? l1 : i2;
    }
    bool flag = false;
    bool flag1 = false;
    bool flag2 = false;
    bool flag3 = false;
    bool flag4 = false;
    int byte0 = -1;
    int j2 = 0;
    int k2 = 0;
    int l2 = 0;
    for (int i3 = i; i3 < j; i3++)
    {
        char c = s[static_cast<std::size_t>(i3)];
        if (c >= '0' && c <= '9')
        {
            if (flag)
            {
                k2 = c - 48;
                flag1 = true;
            }
            else
            {
                j2 *= 10;
                j2 += c - 48;
                flag2 = true;
            }
            continue;
        }
        if (c == '*')
        {
            flag = true;
            continue;
        }
        if (c == '!')
        {
            if (flag2)
            {
                l2 += func_40347_a(flag3, flag1, flag4, byte0, j2, k2, k);
                flag2 = flag1 = flag = flag4 = flag3 = false;
                j2 = k2 = 0;
                byte0 = -1;
            }
            flag3 = true;
            continue;
        }
        if (c == '-')
        {
            if (flag2)
            {
                l2 += func_40347_a(flag3, flag1, flag4, byte0, j2, k2, k);
                flag2 = flag1 = flag = flag4 = flag3 = false;
                j2 = k2 = 0;
                byte0 = -1;
            }
            flag4 = true;
            continue;
        }
        if (c == '=' || c == '<' || c == '>')
        {
            if (flag2)
            {
                l2 += func_40347_a(flag3, flag1, flag4, byte0, j2, k2, k);
                flag2 = flag1 = flag = flag4 = flag3 = false;
                j2 = k2 = 0;
                byte0 = -1;
            }
            if (c == '=')
            {
                byte0 = 0;
                continue;
            }
            if (c == '<')
            {
                byte0 = 2;
                continue;
            }
            if (c == '>')
            {
                byte0 = 1;
            }
            continue;
        }
        if (c == '+' && flag2)
        {
            l2 += func_40347_a(flag3, flag1, flag4, byte0, j2, k2, k);
            flag2 = flag1 = flag = flag4 = flag3 = false;
            j2 = k2 = 0;
            byte0 = -1;
        }
    }
    if (flag2)
    {
        l2 += func_40347_a(flag3, flag1, flag4, byte0, j2, k2, k);
    }
    return l2;
}

std::vector<PotionEffect> PotionHelper::getPotionEffects(int damage, bool flag)
{
    std::vector<PotionEffect> effects;
    for (Potion* potion : Potion::potionTypes)
    {
        if (potion == nullptr || (potion->func_40612_i() && !flag))
        {
            continue;
        }
        std::unordered_map<int, std::string>& map = field_40370_l();
        auto it = map.find(potion->getId());
        if (it == map.end())
        {
            continue;
        }
        const std::string& s = it->second;
        int l = func_40355_a(s, 0, static_cast<int>(s.length()), damage);
        if (l <= 0)
        {
            continue;
        }
        int i1 = 0;
        std::unordered_map<int, std::string>& amplifierMap = field_40371_m();
        auto it2 = amplifierMap.find(potion->getId());
        if (it2 != amplifierMap.end())
        {
            i1 = func_40355_a(it2->second, 0, static_cast<int>(it2->second.length()), damage);
            if (i1 < 0)
            {
                i1 = 0;
            }
        }
        if (potion->isInstant())
        {
            l = 1;
        }
        else
        {
            l = 1200 * (l * 3 + (l - 1) * 2);
            l >>= i1;
            l = static_cast<int>(std::round(static_cast<double>(l) * potion->func_40610_g()));
            if ((damage & 0x4000) != 0)
            {
                l = static_cast<int>(std::round(static_cast<double>(l) * 0.75 + 0.5));
            }
        }
        effects.emplace_back(potion->getId(), l, i1);
    }
    return effects;
}

int PotionHelper::brewBitOperations(int i, int j, bool flag, bool flag1, bool flag2)
{
    if (flag2)
    {
        if (!isBitOn(i, j))
        {
            return 0;
        }
    }
    else if (flag)
    {
        i &= ~(1 << j);
    }
    else if (flag1)
    {
        if ((i & 1 << j) != 0)
        {
            i &= ~(1 << j);
        }
        else
        {
            i |= 1 << j;
        }
    }
    else
    {
        i |= 1 << j;
    }
    return i;
}

int PotionHelper::brewPotionData(int damage, const std::string& effect)
{
    bool flag = false;
    int j = static_cast<int>(effect.length());
    bool flag1 = false;
    bool flag2 = false;
    bool flag3 = false;
    bool flag4 = false;
    int k = 0;
    for (int l = flag ? 1 : 0; l < j; l++)
    {
        char c = effect[static_cast<std::size_t>(l)];
        if (c >= '0' && c <= '9')
        {
            k *= 10;
            k += c - 48;
            flag1 = true;
            continue;
        }
        if (c == '!')
        {
            if (flag1)
            {
                damage = brewBitOperations(damage, k, flag3, flag2, flag4);
                flag1 = flag3 = flag2 = flag4 = false;
                k = 0;
            }
            flag2 = true;
            continue;
        }
        if (c == '-')
        {
            if (flag1)
            {
                damage = brewBitOperations(damage, k, flag3, flag2, flag4);
                flag1 = flag3 = flag2 = flag4 = false;
                k = 0;
            }
            flag3 = true;
            continue;
        }
        if (c == '+')
        {
            if (flag1)
            {
                damage = brewBitOperations(damage, k, flag3, flag2, flag4);
                flag1 = flag3 = flag2 = flag4 = false;
                k = 0;
            }
            continue;
        }
        if (c != '&')
        {
            continue;
        }
        if (flag1)
        {
            damage = brewBitOperations(damage, k, flag3, flag2, flag4);
            flag1 = flag3 = flag2 = flag4 = false;
            k = 0;
        }
        flag4 = true;
    }
    if (flag1)
    {
        damage = brewBitOperations(damage, k, flag3, flag2, flag4);
    }
    return damage & 0x7fff;
}

int PotionHelper::func_40351_a(int i, int j, int k, int l, int i1, int j1)
{
    return (isBitOn(i, j) ? 0x10 : 0) | (isBitOn(i, k) ? 8 : 0) | (isBitOn(i, l) ? 4 : 0) | (isBitOn(i, i1) ? 2 : 0) | (isBitOn(i, j1) ? 1 : 0);
}

int PotionHelper::isFlagSet(int value, int bit)
{
    return isBitOn(value, bit) ? 1 : 0;
}

int PotionHelper::isFlagUnset(int value, int bit)
{
    return isBitOn(value, bit) ? 0 : 1;
}

} // namespace RevisionEngine

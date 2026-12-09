#include "world/item/enchantment/EnchantmentNameParts.h"

namespace RevisionEngine
{

EnchantmentNameParts* EnchantmentNameParts::field_40253_a = new EnchantmentNameParts();

EnchantmentNameParts::EnchantmentNameParts() : field_40252_c {"the", "elder", "scrolls", "klaatu", "berata", "niktu", "xyzzy", "bless", "curse", "light", "darkness", "fire", "air", "earth", "water", "hot", "dry", "cold", "wet", "ignite", "snuff", "embiggen", "twist","shorten", "stretch", "fiddle", "destroy", "imbue", "galvanize", "enchant", "free", "limited", "range", "of", "towards", "inside", "sphere", "cube", "self", "other", "ball", "mental", "physical", "grow", "shrink", "demon", "elemental", "spirit", "animal", "creature", "beast", "humanoid", "undead", "fresh", "stale"}
{
}

std::string EnchantmentNameParts::func_40249_a()
{
    int i = field_40251_b.nextInt(2) + 3;
    std::string s;
    for (int j = 0; j < i; j++)
    {
        if (j > 0)
        {
            s += " ";
        }
        s += field_40252_c[field_40251_b.nextInt(static_cast<int>(field_40252_c.size()))];
    }
    return s;
}

void EnchantmentNameParts::func_40250_a(long long l)
{
    field_40251_b.setSeed(l);
}

} // namespace RevisionEngine

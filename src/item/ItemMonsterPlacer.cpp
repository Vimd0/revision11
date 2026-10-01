#include "item/ItemMonsterPlacer.h"
#include "entity/EntityList.h"
#include "entity/EntityPlayer.h"
#include "world/World.h"
#include "block/Facing.h"
#include "common/StatCollector.h"
#include "item/ItemStack.h"
#include "entity/PlayerCapabilities.h"

namespace RevisionEngine
{

ItemMonsterPlacer::ItemMonsterPlacer(int i) : Item(i)
{
    setMaxStackSize(16); // TU11
    setHasSubtypes(true);
}

std::string ItemMonsterPlacer::getItemDisplayName(ItemStack* itemstack)
{
    std::string s = StatCollector::translateToLocal(getItemName() + ".name");
    std::string s1 = EntityList::func_44040_a(itemstack->getItemDamage());
    if (!s1.empty())
    {
        s = s + " " + StatCollector::translateToLocal("entity." + s1 + ".name");
    }
    return s;
}

int ItemMonsterPlacer::getColorFromDamage(int i, int j)
{
    auto it = EntityList::field_44041_a.find(i);
    if (it != EntityList::field_44041_a.end() && it->second != nullptr)
    {
        if (j == 0)
        {
            return it->second->field_46061_b;
        }
        else
        {
            return it->second->field_46062_c;
        }
    }
    return 0xffffff;
}

bool ItemMonsterPlacer::func_46058_c()
{
    return true;
}

int ItemMonsterPlacer::func_46057_a(int i, int j)
{
    if (j > 0)
    {
        return Item::func_46057_a(i, j) + 16;
    }
    else
    {
        return Item::func_46057_a(i, j);
    }
}

bool ItemMonsterPlacer::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    i += Facing::offsetsXForSide[l];
    j += Facing::offsetsYForSide[l];
    k += Facing::offsetsZForSide[l];
    Entity* entity = EntityList::createEntity(itemstack->getItemDamage(), world);
    if (entity != nullptr)
    {
        if (!entityplayer->capabilities->depleteBuckets)
        {
            itemstack->stackSize--;
        }
        entity->setLocationAndAngles(static_cast<double>(i) + 0.5, j, static_cast<double>(k) + 0.5, 0.0f, 0.0f);
        world->spawnEntityInWorld(entity);
    }
    return true;
}

} // namespace RevisionEngine

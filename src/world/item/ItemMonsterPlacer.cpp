#include "world/item/ItemMonsterPlacer.h"
#include "world/entity/EntityList.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"
#include "world/Facing.h"
#include "locale/StatCollector.h"
#include "world/item/ItemStack.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/animal/EntityAnimal.h"
#include "world/entity/EntityLiving.h"
#include "util/Random.h"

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
        EntityLiving* entityliving = dynamic_cast<EntityLiving*>(entity);
        if (entityliving != nullptr)
        {
            // Allow to spawn entities with varients.
            entityliving->finalizeMobSpawn();
            EntityAnimal* entityanimal = dynamic_cast<EntityAnimal*>(entityliving);
            if (entityanimal != nullptr && world->rand->nextFloat() < 0.5f)
            {
                entityanimal->setDelay(-24000);
            }
        }
        world->spawnEntityInWorld(entity);
    }
    return true;
}

} // namespace RevisionEngine

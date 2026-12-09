#include "world/item/ItemSaddle.h"

#include "world/entity/EntityLiving.h"
#include "world/entity/animal/EntityPig.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemSaddle::ItemSaddle(int i) : Item(i)
{
    maxStackSize = 1;
}

void ItemSaddle::useItemOnEntity(ItemStack* itemstack, EntityLiving* entityliving)
{
    if (dynamic_cast<EntityPig*>(entityliving) != nullptr)
    {
        EntityPig* entitypig = static_cast<EntityPig*>(entityliving);
        if (!entitypig->getSaddled())
        {
            entitypig->setSaddled(true);
            itemstack->stackSize--;
        }
    }
}

bool ItemSaddle::hitEntity(ItemStack* itemstack, EntityLiving* entityliving, EntityLiving*)
{
    useItemOnEntity(itemstack, entityliving);
    return true;
}

} // namespace RevisionEngine

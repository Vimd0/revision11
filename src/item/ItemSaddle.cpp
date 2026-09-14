#include "item/ItemSaddle.h"

#include "entity/EntityLiving.h"
#include "entity/EntityPig.h"
#include "item/ItemStack.h"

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

bool ItemSaddle::hitEntity(ItemStack* itemstack, EntityLiving* entityliving, EntityLiving* entityliving1)
{
    useItemOnEntity(itemstack, entityliving);
    return true;
}

} // namespace RevisionEngine

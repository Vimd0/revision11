#include "world/item/ItemCoal.h"

#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemCoal::ItemCoal(int i) : Item(i)
{
    setHasSubtypes(true);
    setMaxDamage(0);
}

std::string ItemCoal::getItemNameIS(ItemStack* itemstack)
{
    if (itemstack->getItemDamage() == 1)
    {
        return "item.charcoal";
    }
    else
    {
        return "item.coal";
    }
}

} // namespace RevisionEngine

#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemStack;

// Fire charge that launches a ghast fireball.
class ItemFireball : public Item
{
public:
    ItemFireball(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine

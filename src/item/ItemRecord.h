#pragma once

#include "item/Item.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class ItemStack;

class ItemRecord : public Item
{
public:
    const std::string recordName;

    ItemRecord(int i, const std::string& s);

    EnumRarity getRarity(ItemStack* itemstack) override;
    void addInformation(ItemStack* itemstack, std::vector<std::string>& list) override;
    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine

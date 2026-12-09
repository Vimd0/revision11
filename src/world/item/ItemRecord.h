#pragma once

#include "world/item/Item.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class ItemStack;

// Music disc that plays in a jukebox.
class ItemRecord : public Item
{
public:
    const std::string recordName;
    const std::string recordTitle;
    const std::string recordArtist;

    ItemRecord(int i, const std::string& s, const std::string& title = "", const std::string& artist = "C418");

    std::string getRecordDisplayText() const;
    EnumRarity getRarity(ItemStack* itemstack) override;
    void addInformation(ItemStack* itemstack, std::vector<std::string>& list) override;
    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine

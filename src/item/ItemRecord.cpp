#include "item/ItemRecord.h"

#include "block/Block.h"
#include "block/BlockJukeBox.h"
#include "entity/EntityPlayer.h"
#include "item/ItemStack.h"
#include "world/World.h"

namespace RevisionEngine
{

ItemRecord::ItemRecord(int i, const std::string& s, const std::string& title, const std::string& artist) : Item(i), recordName(s), recordTitle(title.empty() ? s : title), recordArtist(artist)
{
    maxStackSize = 1;
}

std::string ItemRecord::getRecordDisplayText() const
{
    return recordArtist + " - " + recordTitle;
}

EnumRarity ItemRecord::getRarity(ItemStack* itemstack)
{
    (void)itemstack;
    return EnumRarity::rare;
}

void ItemRecord::addInformation(ItemStack*, std::vector<std::string>& list)
{
    list.push_back(getRecordDisplayText());
}

bool ItemRecord::onItemUse(ItemStack* itemstack, EntityPlayer*, World* world, int i, int j, int k, int)
{
    if (world->getBlockId(i, j, k) == Block::jukebox->blockID && world->getBlockMetadata(i, j, k) == 0)
    {
        if (world->multiplayerWorld)
        {
            return true;
        }
        else
        {
            static_cast<BlockJukeBox*>(Block::jukebox)->ejectRecord(world, i, j, k, shiftedIndex);
            world->playAuxSFXAtEntity(nullptr, 1005, i, j, k, shiftedIndex);
            itemstack->stackSize--;
            return true;
        }
    }
    else
    {
        return false;
    }
}

} // namespace RevisionEngine


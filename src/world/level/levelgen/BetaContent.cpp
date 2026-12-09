#include "world/level/levelgen/BetaContent.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockCoral.h"
#include "client/Minecraft.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

namespace BetaContent
{

bool isBetaWorld(const World* world)
{
    return world != nullptr && world->isBetaWorldFeature();
}

bool isCurrentWorldBeta()
{
    client::Minecraft* minecraft = client::Minecraft::theMinecraft;
    return minecraft != nullptr && isBetaWorld(minecraft->theWorld);
}

bool isAllowedBlock(const Block* block, int metadata)
{
    if (block == nullptr)
    {
        return false;
    }

    // Beta 1.7.3 registered block ids 1 through 96 only. Coral (Pocket
    // Edition's block 244) is a deliberate exception: the Beta feature offers it too.
    const int id = block->blockID;
    if (block != Block::coral && (id < 1 || id > 96))
    {
        return false;
    }
    if (metadata < 0)
    {
        return true;
    }

    switch (id)
    {
        case 5:  // Beta planks have no wood-type metadata
            return metadata == 0;
        case 6:  // sapling: oak, spruce, birch
        case 17: // wood: oak, spruce, birch
        case 18: // leaves: oak, spruce, birch
            return metadata <= 2;
        case 24: // sandstone had no auxiliary types
            return metadata == 0;
        case 31: // tall grass: grass, fern (no dead shrub item)
            return metadata == 1 || metadata == 2;
        case 35: // wool: all sixteen colours
            return metadata >= 0 && metadata < 16;
        case 43: // double stone slab: stone, sand, wood, cobble
        case 44: // stone slab: stone, sand, wood, cobble
            return metadata >= 0 && metadata <= 3;
        default:
            return metadata == 0;
    }
}

bool isAllowedItem(const Item* item, int metadata)
{
    if (item == nullptr)
    {
        return false;
    }

    // Item.shiftedIndex is 256 + the item constructor index.
    // Beta 1.7.3's item table ends at index 103 (shears), i.e. shiftedIndex 359.
    if (item == Item::field_44019_bC)
    {
        // Spawn eggs are an explicit exception for the world-creation feature;
        // actual entity spawning is still checked against the Beta entity list.
        return true;
    }
    if (item != Item::record13 && item != Item::recordCat && item != Item::quiver && item->shiftedIndex > 359)
    {
        return false;
    }
    if (metadata < 0 || const_cast<Item*>(item)->isDamageable())
    {
        return true;
    }
    if (item == Item::coal)
    {
        return metadata == 0 || metadata == 1;
    }
    if (item == Item::dyePowder)
    {
        return metadata >= 0 && metadata < 16;
    }
    if (item == Item::record13 || item == Item::recordCat)
    {
        return metadata == 0;
    }
    return metadata == 0;
}

bool isBetaBlockAccess(const IBlockAccess* access)
{
    return isBetaWorld(dynamic_cast<const World*>(access));
}

bool isAllowedStack(const ItemStack* stack)
{
    if (stack == nullptr)
    {
        return false;
    }
    if (stack->itemID < 256)
    {
        return isAllowedBlock(Block::blocksList[static_cast<std::size_t>(stack->itemID)], stack->getItemDamage());
    }
    return isAllowedItem(Item::itemsList[static_cast<std::size_t>(stack->itemID)], stack->getItemDamage());
}

bool isAllowedEntityName(const std::string& name)
{
    // EntityList.java in Beta 1.7.3 contains these mappings.
    return name == "Arrow" || name == "Snowball" || name == "Item" ||
        name == "ThrownEgg" || name == "Fireball" || name == "LightningBolt" ||
        name == "Painting" || name == "Mob" || name == "Monster" ||
        name == "Creeper" || name == "Skeleton" || name == "Spider" ||
        name == "Giant" || name == "Zombie" || name == "Slime" ||
        name == "Ghast" || name == "PigZombie" || name == "Pig" ||
        name == "Sheep" || name == "Cow" || name == "Chicken" ||
        name == "Squid" || name == "Wolf" || name == "PrimedTnt" ||
        name == "FallingSand" || name == "Minecart" || name == "Boat" ||
        name == "Player";
}

int normalizeMetadata(int itemId, int metadata)
{
    if (metadata < 0)
    {
        return metadata;
    }
    if (itemId < 256)
    {
        Block* block = Block::blocksList[static_cast<std::size_t>(itemId)];
        if (isAllowedBlock(block, metadata))
        {
            return metadata;
        }
        return isAllowedBlock(block, 0) ? 0 : metadata;
    }
    Item* item = Item::itemsList[static_cast<std::size_t>(itemId)];
    if (isAllowedItem(item, metadata))
    {
        return metadata;
    }
    return isAllowedItem(item, 0) ? 0 : metadata;
}

} // namespace BetaContent

} // namespace RevisionEngine
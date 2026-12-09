#include "world/level/levelgen/PocketContent.h"

#include "world/level/block/Block.h"
#include "client/Minecraft.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

namespace PocketContent
{

namespace
{

bool isAllowedBlockId(int id)
{
    switch (id)
    {
        // Pocket only registers these ids.
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        case 17: case 18: case 20: case 21: case 22: case 24: case 26: case 30:
        case 31: case 35: case 37: case 38: case 39: case 40: case 41: case 42:
        case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
        case 51: case 53: case 54: case 56: case 57: case 58: case 59: case 60:
        case 61: case 62: case 63: case 64: case 65: case 67: case 68: case 71:
        case 73: case 74: case 78: case 79: case 80: case 81: case 82: case 83:
        case 85: case 87: case 89: case 92: case 95: case 96: case 98: case 102: case 103:
        case 105: case 107: case 108: case 109: case 112: case 114: case 128:
        case 155: case 156: case 245: case 246: case 247: case 248: case 249:
        case 253: case 254: case 255:
            return true;
        default:
            return false;
    }
}

bool isAllowedItemId(int id)
{
    // Item constructor indices 0-65 exist in the Pocket reference.
    if (id >= 256 && id <= 321)
    {
        return true;
    }

    switch (id)
    {
        case 281: // bowl (25)
        case 282: // mushroom stew (26)
        case 323: // sign (67)
        case 324: // wooden door (68)
        case 325: // bucket (69)
        case 326: // water bucket (70)
        case 327: // lava bucket (71)
        case 330: // iron door (74)
        case 332: // snowball (76)
        case 334: // leather (78)
        case 335: // milk bucket (79)
        case 336: // brick (80)
        case 337: // clay (81)
        case 338: // reeds (82)
        case 339: // paper (83)
        case 340: // book (84)
        case 341: // slime ball (85)
        case 344: // egg (88)
        case 348: // glowstone dust (92)
        case 351: // dye powder (95)
        case 352: // bone (96)
        case 353: // sugar (97)
        case 354: // cake (98)
        case 355: // bed (99)
        case 359: // shears (103)
        case 360: // melon slice (104)
        case 362: // melon seeds (106)
        case 363: // raw beef (107)
        case 364: // cooked beef (108)
        case 365: // raw chicken (109)
        case 366: // cooked chicken (110)
        case 405: // nether brick (149)
        case 456: // tripod camera (200), a Pocket Edition item
        case 457: // quiver (201), storage for the arrow it sits beside
            return true;
        default:
            return false;
    }
}

} // namespace

bool isPocketWorld(const World* world)
{
    return world != nullptr && world->isPocketWorldFeature();
}

bool isPocketBlockAccess(const IBlockAccess* access)
{
    return isPocketWorld(dynamic_cast<const World*>(access));
}

bool isCurrentWorldPocket()
{
    client::Minecraft* minecraft = client::Minecraft::theMinecraft;
    return minecraft != nullptr && isPocketWorld(minecraft->theWorld);
}

bool isAllowedBlock(const Block* block, int metadata)
{
    if (block == nullptr)
    {
        return false;
    }

    const int id = block->blockID;

    // Only the oak variant maps.
    if (block == Block::woodSingleSlab || block == Block::woodDoubleSlab)
    {
        return metadata < 0 || metadata == 0;
    }
    if (!isAllowedBlockId(id))
    {
        return false;
    }
    if (metadata < 0)
    {
        return true;
    }

    switch (id)
    {
        case 5:  // no wood-type metadata
            return metadata == 0;
        case 6:  // sapling: oak, spruce, birch
        case 17: // log: oak, spruce, birch
        case 18: // leaves: oak, spruce, birch
            return metadata >= 0 && metadata <= 2;
        case 24: // sandstone texture variants
            return metadata >= 0 && metadata <= 2;
        case 35: // wool: all sixteen colours
            return metadata >= 0 && metadata < 16;
        case 43: // double slab: stone, sand, wood, cobble, brick, stone brick
        case 44: // slab
            return metadata >= 0 && metadata <= 5;
        case 98: // stone bricks
            return metadata >= 0 && metadata <= 2;
        case 155: // quartz block
            return metadata >= 0 && metadata <= 2;
        case 92: // cake: six eaten stages
            return metadata >= 0 && metadata <= 5;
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

    if (item == Item::field_44019_bC)
    {
        // Spawn eggs are an explicit exception; the egg's entity is still
        // checked against the Pocket entity list when it is used.
        return true;
    }
    if (!isAllowedItemId(item->shiftedIndex))
    {
        return false;
    }
    if (metadata < 0)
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
    return metadata == 0;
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
    // Pocket mob set
    return name == "Arrow" || name == "Snowball" || name == "ThrownEgg" ||
        name == "Camera" ||
        name == "Item" || name == "Painting" || name == "PrimedTnt" ||
        name == "FallingSand" || name == "LightningBolt" ||
        name == "Chicken" || name == "Cow" || name == "Pig" ||
        name == "Sheep" || name == "Zombie" ||
        name == "Creeper" || name == "Skeleton" || name == "Spider" ||
        name == "PigZombie" || name == "Player";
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

} // namespace PocketContent

} // namespace RevisionEngine

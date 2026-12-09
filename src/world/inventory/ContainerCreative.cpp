#include "world/inventory/ContainerCreative.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockDeadBush.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockLeaves.h"
#include "world/level/block/BlockCoral.h"
#include "world/level/block/BlockMycelium.h"
#include "world/level/block/BlockTallGrass.h"
#include "world/entity/EntityList.h"
#include "world/entity/player/EntityPlayer.h"
#include "client/gui/screens/GuiContainerCreative.h"
#include "world/inventory/InventoryBasic.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemPotion.h"
#include "world/item/ItemStack.h"
#include "world/inventory/Slot.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/level/World.h"

#include <cstddef>

namespace RevisionEngine
{

ContainerCreative::ContainerCreative(EntityPlayer* entityplayer)
{
    // metadata is tracked by per-block counters below.
    struct BlockEntry
    {
        Block* block;
    };

    // Counters for metadata variants.
    int woodMeta = 0;
    int saplingMeta = 0;
    int stoneBrickMeta = 0;
    int tallGrassMeta = 0;
    int leavesMeta = 0;

    // Helper lambda: add a block with computed metadata.
    auto addBlock = [&](Block* block, int meta)
    {
        itemList.push_back(new ItemStack(block, 1, meta));
    };

    // Helper lambda: add a block with auto-incrementing metadata.
    auto addBlockAuto = [&](Block* block, int& counter)
    {
        itemList.push_back(new ItemStack(block, 1, counter));
        counter++;
    };

    addBlock(Block::cobblestone, 0);
    addBlock(Block::stone, 0);
    addBlock(Block::oreDiamond, 0);
    addBlock(Block::oreGold, 0);
    addBlock(Block::oreIron, 0);
    addBlock(Block::oreCoal, 0);
    addBlock(Block::oreLapis, 0);
    addBlock(Block::oreRedstone, 0);
    addBlockAuto(Block::stoneBrick, stoneBrickMeta);
    addBlockAuto(Block::stoneBrick, stoneBrickMeta);
    addBlockAuto(Block::stoneBrick, stoneBrickMeta);
    addBlock(Block::silverfish, 0);
    addBlock(Block::silverfish, 1);
    addBlock(Block::silverfish, 2);
    addBlock(Block::blockClay, 0);
    addBlock(Block::blockDiamond, 0);
    addBlock(Block::blockGold, 0);
    addBlock(Block::blockSteel, 0);
    addBlock(Block::bedrock, 0);
    addBlock(Block::blockLapis, 0);
    addBlock(Block::brick, 0);
    addBlock(Block::cobblestoneMossy, 0);
    addBlock(Block::stairSingle, 0);
    addBlock(Block::stairSingle, 1);
    if (BetaContent::isBetaWorld(entityplayer->worldObj))
    {
        addBlock(Block::stairSingle, 2);
    }
    addBlock(Block::woodSingleSlab, 0);
    addBlock(Block::woodSingleSlab, 1);
    addBlock(Block::woodSingleSlab, 2);
    addBlock(Block::stairSingle, 3);
    addBlock(Block::stairSingle, 4);
    addBlock(Block::stairSingle, 5);
    addBlock(Block::obsidian, 0);
    addBlock(Block::netherrack, 0);
    addBlock(Block::slowSand, 0);
    addBlock(Block::glowStone, 0);
    addBlockAuto(Block::wood, woodMeta);
    addBlockAuto(Block::wood, woodMeta);
    addBlockAuto(Block::wood, woodMeta);
    addBlockAuto(static_cast<Block*>(Block::leaves), leavesMeta);
    addBlockAuto(static_cast<Block*>(Block::leaves), leavesMeta);
    addBlockAuto(static_cast<Block*>(Block::leaves), leavesMeta);
    addBlock(Block::dirt, 0);
    addBlock(static_cast<Block*>(Block::grass), 0);
    addBlock(Block::sand, 0);
    addBlock(Block::sandStone, 0);
    addBlock(Block::sandStone, 1);
    addBlock(Block::sandStone, 2);
    addBlock(Block::gravel, 0);
    addBlock(Block::web, 0);
    addBlock(Block::planks, 0);
    addBlock(Block::planks, 1);
    addBlock(Block::planks, 2);
    addBlockAuto(Block::sapling, saplingMeta);
    addBlockAuto(Block::sapling, saplingMeta);
    addBlockAuto(Block::sapling, saplingMeta);
    addBlock(static_cast<Block*>(Block::deadBush), 0);
    addBlock(Block::sponge, 0);
    addBlock(Block::ice, 0);
    addBlock(Block::blockSnow, 0);
    addBlock(Block::snow, 0);
    addBlock(static_cast<Block*>(Block::plantYellow), 0);
    addBlock(static_cast<Block*>(Block::plantRed), 0);
    addBlock(static_cast<Block*>(Block::mushroomBrown), 0);
    addBlock(static_cast<Block*>(Block::mushroomRed), 0);
    addBlock(Block::cactus, 0);
    addBlock(Block::melon, 0);
    addBlock(Block::pumpkin, 0);
    addBlock(Block::pumpkinLantern, 0);
    addBlock(Block::vine, 0);
    addBlock(Block::fenceIron, 0);
    addBlock(Block::thinGlass, 0);
    addBlock(Block::netherBrick, 0);
    addBlock(Block::netherFence, 0);
    addBlock(Block::stairsNetherBrick, 0);
    addBlock(Block::whiteStone, 0);
    addBlock(static_cast<Block*>(Block::mycelium), 0);
    addBlock(Block::waterlily, 0);
    addBlockAuto(static_cast<Block*>(Block::tallGrass), tallGrassMeta);
    addBlockAuto(static_cast<Block*>(Block::tallGrass), tallGrassMeta);
    addBlockAuto(static_cast<Block*>(Block::tallGrass), tallGrassMeta);
    addBlock(Block::chest, 0);
    addBlock(Block::workbench, 0);
    addBlock(Block::glass, 0);
    addBlock(Block::tnt, 0);
    addBlock(Block::bookShelf, 0);
    for (int i = 0; i < 16; i++) // 16 wool colors (metadata 0-15)
    {
        addBlock(Block::cloth, i);
    }
    addBlock(Block::dispenser, 0);
    addBlock(Block::stoneOvenIdle, 0);
    addBlock(Block::music, 0);
    addBlock(Block::jukebox, 0);
    addBlock(Block::pistonStickyBase, 0);
    addBlock(Block::pistonBase, 0);
    addBlock(Block::fence, 0);
    addBlock(Block::fenceGate, 0);
    addBlock(Block::ladder, 0);
    addBlock(Block::rail, 0);
    addBlock(Block::railPowered, 0);
    addBlock(Block::railDetector, 0);
    addBlock(Block::torchWood, 0);
    addBlock(Block::stairCompactPlanks, 0);
    addBlock(Block::stairsWoodSpruce, 0);
    addBlock(Block::stairsWoodBirch, 0);
    addBlock(Block::stairCompactCobblestone, 0);
    addBlock(Block::stairsBrick, 0);
    addBlock(Block::stairsStoneBrickSmooth, 0);
    addBlock(Block::stairsSandStone, 0);
    addBlock(Block::lever, 0);
    addBlock(Block::pressurePlateStone, 0);
    addBlock(Block::pressurePlatePlanks, 0);
    addBlock(Block::torchRedstoneActive, 0);
    addBlock(Block::button, 0);
    addBlock(Block::woodenButton, 0);
    addBlock(Block::trapdoor, 0);
    addBlock(Block::enchantmentTable, 0);
    addBlock(Block::endPortalFrame, 0);
    addBlock(Block::stonecutterBench, 0);
    addBlock(Block::netherReactor, 0);
    addBlock(Block::coral, 0);

    // Music disks: pulled out of the generic loop so the potions added below
    // appear ahead of them in the catalog.
    std::vector<Item*> records =
    {
        Item::record13, Item::recordCat, Item::recordBlocks, Item::recordChirp,
        Item::recordFar, Item::recordMall, Item::recordMellohi, Item::recordStal,
        Item::recordStrad, Item::recordWard, Item::record11, Item::recordTamed,
    };
    auto isRecord = [&records](Item* item)
    {
        for (Item* record : records)
        {
            if (record != nullptr && item == record)
            {
                return true;
            }
        }
        return false;
    };

    // Everything with an ID >= 256 except for the items below.
    for (int i = 256; i < 32000; i++)
    {
        if (Item::itemsList[i] != nullptr && Item::itemsList[i]->shiftedIndex != Item::potion->shiftedIndex && Item::itemsList[i]->shiftedIndex != Item::field_44019_bC->shiftedIndex && Item::itemsList[i] != Item::quiver && Item::itemsList[i] != Item::camera && !isRecord(Item::itemsList[i]))
        {
            itemList.push_back(new ItemStack(Item::itemsList[i]));
            if (Item::itemsList[i] == Item::coal)
            {
                itemList.push_back(new ItemStack(Item::coal->shiftedIndex, 1, 1));
            }
            if (Item::itemsList[i] == Item::arrow)
            {
                // The quiver belongs beside the arrows it stores.
                itemList.push_back(new ItemStack(Item::quiver));
            }
        }
    }

    if (PocketContent::isPocketWorld(entityplayer->worldObj))
    {
        itemList.push_back(new ItemStack(Item::camera));
    }

    auto addPotion = [&](int damage)
    {
        itemList.push_back(new ItemStack(Item::potion->shiftedIndex, 1, damage));
    };

    const int potionBase[] =
    {
        8193, // regeneration
        8194, // swiftness
        8195, // fire resistance
        8196, // poison
        8197, // healing
        8201, // strength
        8202, // slowness
        8204, // harming
    };

    const int splash = 0x4000;
    addPotion(0); // water bottle
    addPotion(8208); // awkward potion

    for (int base : potionBase)
    {
        addPotion(base);
        addPotion(base + 0x40);
        addPotion(base + 0x20);
    }
    
    for (int base : potionBase)
    {
        addPotion(base + splash);
        addPotion(base + 0x40 + splash);
        addPotion(base + 0x20 + splash);
    }

    for (Item* record : records)
    {
        itemList.push_back(new ItemStack(record));
    }

    for (int j = 1; j < 16; j++)
    {
        itemList.push_back(new ItemStack(Item::dyePowder->shiftedIndex, 1, j));
    }

    for (auto& pair : EntityList::field_44041_a)
    {
        const std::string entityName = EntityList::func_44040_a(pair.first);
        const bool allowed = !BetaContent::isBetaWorld(entityplayer->worldObj) && !PocketContent::isPocketWorld(entityplayer->worldObj) ? true : (BetaContent::isBetaWorld(entityplayer->worldObj) ? BetaContent::isAllowedEntityName(entityName) : PocketContent::isAllowedEntityName(entityName));
        if (allowed)
        {
            itemList.push_back(new ItemStack(Item::field_44019_bC->shiftedIndex, 1, pair.first));
        }
    }

    const bool pocketWorld = PocketContent::isPocketWorld(entityplayer->worldObj);

    if (BetaContent::isBetaWorld(entityplayer->worldObj))
    {
        for (std::vector<ItemStack*>::iterator it = itemList.begin(); it != itemList.end();)
        {
            if (!BetaContent::isAllowedStack(*it))
            {
                delete *it;
                it = itemList.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }
    else if (pocketWorld)
    {
        for (std::vector<ItemStack*>::iterator it = itemList.begin(); it != itemList.end();)
        {
            if (!PocketContent::isAllowedStack(*it))
            {
                delete *it;
                it = itemList.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    InventoryBasic* inv = GuiContainerCreative::getInventory();
    for (int k = 0; k < 9; k++)
    {
        for (int l = 0; l < 8; l++)
        {
            addSlot(new Slot(inv, l + k * 8, 8 + l * 18, 18 + k * 18));
        }
    }

    InventoryPlayer* inventoryplayer = entityplayer->inventory;
    for (int i3 = 0; i3 < 9; i3++)
    {
        addSlot(new Slot(inventoryplayer, i3, 8 + i3 * 18, 184));
    }

    scrollTo(0.0f);
}

ContainerCreative::~ContainerCreative()
{
    for (ItemStack* itemstack : itemList)
    {
        delete itemstack;
    }
    itemList.clear();

    InventoryBasic* catalog = GuiContainerCreative::getInventory();
    for (int i = 0; i < catalog->getSizeInventory(); i++)
    {
        delete catalog->getStackInSlot(i);
        catalog->setInventorySlotContents(i, nullptr);
    }
}

bool ContainerCreative::canInteractWith(EntityPlayer*)
{
    return true;
}

void ContainerCreative::scrollTo(float f)
{
    int i = static_cast<int>((itemList.size() / 8 - 8) + 1);
    int j = static_cast<int>(static_cast<double>(f * static_cast<float>(i)) + 0.5);
    if (j < 0)
    {
        j = 0;
    }
    InventoryBasic* catalog = GuiContainerCreative::getInventory();
    for (int k = 0; k < 9; k++)
    {
        for (int l = 0; l < 8; l++)
        {
            const int catalogSlot = l + k * 8;
            int i1 = l + (k + j) * 8;
            ItemStack* copy = (i1 >= 0 && i1 < static_cast<int>(itemList.size()) && itemList[i1] != nullptr) ? itemList[i1]->copy() : nullptr;
            ItemStack* old = catalog->getStackInSlot(catalogSlot);
            catalog->setInventorySlotContents(catalogSlot, copy);
            delete old;
        }
    }
}

ItemStack* ContainerCreative::transferStackInSlot(int i)
{
    Slot* slot = (i >= 0 && i < static_cast<int>(inventorySlots.size())) ? inventorySlots[i] : nullptr;
    if (slot == nullptr || !slot->getHasStack())
    {
        return nullptr;
    }
    if (slot->inventory == GuiContainerCreative::getInventory())
    {
        return nullptr;
    }

    (void)i;
    return nullptr;
}

void ContainerCreative::retrySlotClick(int, int, bool, EntityPlayer*)
{
}

} // namespace RevisionEngine


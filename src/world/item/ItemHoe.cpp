#include "world/item/ItemHoe.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockGrass.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"

namespace RevisionEngine
{

ItemHoe::ItemHoe(int i, EnumToolMaterial enumtoolmaterial) : Item(i)
{
    maxStackSize = 1;
    setMaxDamage(enumToolMaterialMaxUses(enumtoolmaterial));
}

bool ItemHoe::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (!entityplayer->canPlayerEdit(i, j, k))
    {
        return false;
    }
    int i1 = world->getBlockId(i, j, k);
    int j1 = world->getBlockId(i, j + 1, k);
    if (l != 0 && j1 == 0 && i1 == Block::grass->blockID || i1 == Block::dirt->blockID)
    {
        Block* block = Block::tilledField;
        world->playSoundEffect(static_cast<float>(i) + 0.5f, static_cast<float>(j) + 0.5f, static_cast<float>(k) + 0.5f, block->stepSound->stepSoundDir2(), (block->stepSound->getVolume() + 1.0f) / 2.0f, block->stepSound->getPitch() * 0.8f);
        if (world->multiplayerWorld)
        {
            return true;
        }
        else
        {
            world->setBlockWithNotify(i, j, k, block->blockID);
            itemstack->damageItem(1, entityplayer);
            return true;
        }
    }
    else
    {
        return false;
    }
}

bool ItemHoe::isFull3D()
{
    return true;
}

} // namespace RevisionEngine

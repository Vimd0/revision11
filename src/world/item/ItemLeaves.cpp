#include "world/item/ItemLeaves.h"

#include "world/level/ColorizerFoliage.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockLeaves.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemLeaves::ItemLeaves(int i) : ItemBlock(i)
{
    setMaxDamage(0);
    setHasSubtypes(true);
}

int ItemLeaves::getMetadata(int i)
{
    return i | 4;
}

int ItemLeaves::getIconFromDamage(int i)
{
    return Block::leaves->getBlockTextureFromSideAndMetadata(0, i);
}

int ItemLeaves::getColorFromDamage(int i, int j)
{
    (void)j;
    if ((i & 1) == 1)
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorPine();
    }
    if ((i & 2) == 2)
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorBirch();
    }
    return RevisionEngine::util::ColorizerFoliage::getFoliageColorBasic();
}

std::string ItemLeaves::getItemNameIS(ItemStack* itemstack)
{
    static const char* const woodNames[] = {"oak", "spruce", "birch", "jungle"};
    int i = itemstack->getItemDamage() & 3;
    return ItemBlock::getItemNameIS(itemstack) + "." + woodNames[i];
}

} // namespace RevisionEngine

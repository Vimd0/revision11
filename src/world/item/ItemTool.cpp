#include "world/item/ItemTool.h"

#include "world/level/block/Block.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

ItemTool::ItemTool(int i, int j, EnumToolMaterial enumtoolmaterial, const std::vector<Block*>& ablock) : Item(i), blocksEffectiveAgainst(ablock)
{
    efficiencyOnProperMaterial = 4.0f;
    toolMaterial = enumtoolmaterial;
    maxStackSize = 1;
    setMaxDamage(enumToolMaterialMaxUses(enumtoolmaterial));
    efficiencyOnProperMaterial = enumToolMaterialEfficiencyOnProperMaterial(enumtoolmaterial);
    damageVsEntity = j + enumToolMaterialDamageVsEntity(enumtoolmaterial);
}

float ItemTool::getStrVsBlock(ItemStack* itemstack, Block* block)
{
    (void)itemstack;
    for (size_t i = 0; i < blocksEffectiveAgainst.size(); i++)
    {
        if (blocksEffectiveAgainst[i] == block)
        {
            return efficiencyOnProperMaterial;
        }
    }
    return 1.0f;
}

bool ItemTool::hitEntity(ItemStack* itemstack, EntityLiving*, EntityLiving* entityliving1)
{
    itemstack->damageItem(2, entityliving1);
    return true;
}

bool ItemTool::onBlockDestroyed(ItemStack* itemstack, int, int, int, int, EntityLiving* entityliving)
{
    itemstack->damageItem(1, entityliving);
    return true;
}

int ItemTool::getDamageVsEntity(Entity*)
{
    return damageVsEntity;
}

bool ItemTool::isFull3D()
{
    return true;
}

int ItemTool::getItemEnchantability()
{
    return enumToolMaterialEnchantability(toolMaterial);
}

} // namespace RevisionEngine

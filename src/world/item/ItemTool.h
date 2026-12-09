#pragma once

#include "world/item/Item.h"
#include "world/item/EnumToolMaterial.h"

#include <vector>

namespace RevisionEngine
{

class Block;
class ItemStack;

// Base class for tools with material, speed and durability.
class ItemTool : public Item
{
public:
    float getStrVsBlock(ItemStack* itemstack, Block* block) override;
    bool hitEntity(ItemStack* itemstack, EntityLiving* entityliving, EntityLiving* entityliving1) override;
    bool onBlockDestroyed(ItemStack* itemstack, int i, int j, int k, int l, EntityLiving* entityliving) override;
    int getDamageVsEntity(Entity* entity) override;
    bool isFull3D() override;
    int getItemEnchantability() override;

protected:
    ItemTool(int i, int j, EnumToolMaterial enumtoolmaterial, const std::vector<Block*>& ablock);

    float efficiencyOnProperMaterial;
    EnumToolMaterial toolMaterial;

private:
    const std::vector<Block*>& blocksEffectiveAgainst;
    int damageVsEntity;
};

} // namespace RevisionEngine

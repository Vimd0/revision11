#include "world/entity/EntityPainting.h"

#include <string>

#include "world/entity/item/EntityItem.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "nbt/NBTTagCompound.h"

namespace RevisionEngine
{

EntityPainting::EntityPainting(World* world) : EntityHanging(world), art(EnumArt::Kebab)
{
}

EntityPainting::EntityPainting(World* world, int x, int y, int z, int dir) : EntityHanging(world, x, y, z, dir), art(EnumArt::Kebab)
{
    std::vector<EnumArt> arraylist;
    std::size_t i1 = enumArtAllCount();
    for (std::size_t j1 = 0; j1 < i1; j1++)
    {
        EnumArt enumart = enumArtAll(j1);
        art = enumart;
        setDirection(dir);
        if (onValidSurface())
        {
            arraylist.push_back(enumart);
        }
    }
    if (arraylist.size() > 0)
    {
        art = arraylist[static_cast<std::size_t>(rand->nextInt(static_cast<int>(arraylist.size())))];
    }
    setDirection(dir);
}

EntityPainting::EntityPainting(World* world, int x, int y, int z, int dir, const std::string& artTitle) : EntityHanging(world, x, y, z, dir), art(EnumArt::Kebab)
{
    std::size_t i1 = enumArtAllCount();
    for (std::size_t j1 = 0; j1 < i1; j1++)
    {
        EnumArt enumart = enumArtAll(j1);
        if (enumArtTitle(enumart) == artTitle)
        {
            art = enumart;
            break;
        }
    }
    setDirection(dir);
}

const std::string EntityPainting::getEntityString()
{
    return "Painting";
}

int EntityPainting::getWidthPixels() const
{
    return enumArtSizeX(art);
}

int EntityPainting::getHeightPixels() const
{
    return enumArtSizeY(art);
}

void EntityPainting::dropItemStack()
{
    entityDropItem(new ItemStack(Item::painting), 0.0f);
}

void EntityPainting::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("Motive", enumArtTitle(art));
    EntityHanging::writeEntityToNBT(nbttagcompound);
}

void EntityPainting::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    std::string s = nbttagcompound->getString("Motive");
    std::size_t i = enumArtAllCount();
    for (std::size_t j = 0; j < i; j++)
    {
        EnumArt enumart = enumArtAll(j);
        if (enumArtTitle(enumart) == s)
        {
            art = enumart;
        }
    }
    EntityHanging::readEntityFromNBT(nbttagcompound);
}

} // namespace RevisionEngine

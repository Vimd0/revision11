#include "world/level/material/Material.h"

#include "world/level/material/MaterialLiquid.h"
#include "world/level/material/MaterialLogic.h"
#include "world/level/material/MaterialPortal.h"
#include "world/level/material/MaterialTransparent.h"
#include "world/level/material/MaterialWeb.h"

namespace RevisionEngine
{

Material::Material(const MapColor& mapColor) : canBurn(false), groundCover(false), isTranslucent(false), canHarvest(true), mobilityFlag(0), materialMapColor(mapColor)
{
}

bool Material::getIsLiquid() const
{
    return false;
}

bool Material::isSolid() const
{
    return true;
}

bool Material::getCanBlockGrass() const
{
    return true;
}

bool Material::getIsSolid() const
{
    return true;
}

bool Material::getCanBurn() const
{
    return canBurn;
}

bool Material::getIsGroundCover() const
{
    return groundCover;
}

bool Material::getIsOpaque() const
{
    if (isTranslucent)
    {
        return false;
    }
    return getIsSolid();
}

bool Material::getIsHarvestable() const
{
    return canHarvest;
}

int Material::getMaterialMobility() const
{
    return mobilityFlag;
}

Material* Material::setIsTranslucent()
{
    isTranslucent = true;
    return this;
}

Material* Material::setNoHarvest()
{
    canHarvest = false;
    return this;
}

Material* Material::setBurning()
{
    canBurn = true;
    return this;
}

Material* Material::setIsGroundCover()
{
    groundCover = true;
    return this;
}

Material* Material::setNoPushMobility()
{
    mobilityFlag = 1;
    return this;
}

Material* Material::setImmovableMobility()
{
    mobilityFlag = 2;
    return this;
}

Material* Material::air = new MaterialTransparent(MapColor::airColor);
Material* Material::grass = new Material(MapColor::grassColor);
Material* Material::ground = new Material(MapColor::dirtColor);
Material* Material::wood = (new Material(MapColor::woodColor))->setBurning();
Material* Material::rock = (new Material(MapColor::stoneColor))->setNoHarvest();
Material* Material::iron = (new Material(MapColor::ironColor))->setNoHarvest();
Material* Material::water = (new MaterialLiquid(MapColor::waterColor))->setNoPushMobility();
Material* Material::lava = (new MaterialLiquid(MapColor::tntColor))->setNoPushMobility();
Material* Material::leaves = (new Material(MapColor::foliageColor))->setBurning()->setIsTranslucent()->setNoPushMobility();
Material* Material::plants = (new MaterialLogic(MapColor::foliageColor))->setNoPushMobility();
Material* Material::vine = (new MaterialLogic(MapColor::foliageColor))->setBurning()->setNoPushMobility()->setIsGroundCover();
Material* Material::sponge = new Material(MapColor::clothColor);
Material* Material::cloth = (new Material(MapColor::clothColor))->setBurning();
Material* Material::fire = (new MaterialTransparent(MapColor::airColor))->setNoPushMobility();
Material* Material::sand = new Material(MapColor::sandColor);
Material* Material::circuits = (new MaterialLogic(MapColor::airColor))->setNoPushMobility();
Material* Material::glass = (new Material(MapColor::airColor))->setIsTranslucent();
Material* Material::tnt = (new Material(MapColor::tntColor))->setBurning()->setIsTranslucent();
Material* Material::unused = (new Material(MapColor::foliageColor))->setNoPushMobility();
Material* Material::ice = (new Material(MapColor::iceColor))->setIsTranslucent();
Material* Material::snow = (new MaterialLogic(MapColor::snowColor))->setIsGroundCover()->setIsTranslucent()->setNoHarvest()->setNoPushMobility();
Material* Material::craftedSnow = (new Material(MapColor::snowColor))->setNoHarvest();
Material* Material::cactus = (new Material(MapColor::foliageColor))->setIsTranslucent()->setNoPushMobility();
Material* Material::coral = new Material(MapColor::clothColor);
Material* Material::clay = new Material(MapColor::clayColor);
Material* Material::pumpkin = (new Material(MapColor::foliageColor))->setNoPushMobility();
Material* Material::dragonEgg = (new Material(MapColor::foliageColor))->setNoPushMobility();
Material* Material::portal = (new MaterialPortal(MapColor::airColor))->setImmovableMobility();
Material* Material::cake = (new Material(MapColor::airColor))->setNoPushMobility();
Material* Material::web = (new MaterialWeb(MapColor::clothColor))->setNoHarvest()->setNoPushMobility();
Material* Material::piston = (new Material(MapColor::stoneColor))->setImmovableMobility();

} // namespace RevisionEngine

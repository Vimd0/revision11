#include "world/level/block/Block.h"

#include "world/item/enchantment/EnchantmentHelper.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/EntityXPOrb.h"
#include "stats/StatList.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

#include "world/phys/AxisAlignedBB.h"
#include "util/EnvironmentMode.h"
#include "util/MovingObjectPosition.h"
#include "world/phys/Vec3D.h"

#include "world/level/block/BlockBed.h"
#include "world/level/block/BlockBookshelf.h"
#include "world/level/block/BlockCarriedGrass.h"
#include "world/level/block/BlockCarriedLeaves.h"
#include "world/level/block/BlockGlowingObsidian.h"
#include "world/level/block/BlockNetherReactor.h"
#include "world/level/block/BlockStonecutter.h"
#include "world/level/block/BlockBrewingStand.h"
#include "world/level/block/BlockButton.h"
#include "world/level/block/BlockButtonWood.h"
#include "world/level/block/BlockCactus.h"
#include "world/level/block/BlockCake.h"
#include "world/level/block/BlockCauldron.h"
#include "world/level/block/BlockChest.h"
#include "world/level/block/BlockClay.h"
#include "world/level/block/BlockCloth.h"
#include "world/level/block/BlockCoral.h"
#include "world/level/block/BlockCrops.h"
#include "world/level/block/BlockDeadBush.h"
#include "world/level/block/BlockDetectorRail.h"
#include "world/level/block/BlockDirt.h"
#include "world/level/block/BlockDispenser.h"
#include "world/level/block/BlockDoor.h"
#include "world/level/block/BlockDragonEgg.h"
#include "world/level/block/BlockEnchantmentTable.h"
#include "world/level/block/BlockEndPortal.h"
#include "world/level/block/BlockEndPortalFrame.h"
#include "world/level/block/BlockFarmland.h"
#include "world/level/block/BlockFence.h"
#include "world/level/block/BlockFenceGate.h"
#include "world/level/block/BlockFire.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockFlowing.h"
#include "world/level/block/BlockFurnace.h"
#include "world/level/block/BlockGlass.h"
#include "world/level/block/BlockGlowStone.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockGravel.h"
#include "world/level/block/BlockIce.h"
#include "world/level/block/BlockJukeBox.h"
#include "world/level/block/BlockLadder.h"
#include "world/level/block/BlockLeaves.h"
#include "world/level/block/BlockLever.h"
#include "world/level/block/BlockLilyPad.h"
#include "world/level/block/BlockLockedChest.h"
#include "world/level/block/BlockLog.h"
#include "world/level/block/BlockMelon.h"
#include "world/level/block/BlockMobSpawner.h"
#include "world/level/block/BlockMushroom.h"
#include "world/level/block/BlockMushroomCap.h"
#include "world/level/block/BlockMycelium.h"
#include "world/level/block/BlockNetherrack.h"
#include "world/level/block/BlockNetherStalk.h"
#include "world/level/block/BlockNote.h"
#include "world/level/block/BlockObsidian.h"
#include "world/level/block/BlockOre.h"
#include "world/level/block/BlockOreStorage.h"
#include "world/level/block/BlockPane.h"
#include "world/level/block/BlockPistonBase.h"
#include "world/level/block/BlockPistonExtension.h"
#include "world/level/block/BlockPistonMoving.h"
#include "world/level/block/BlockPortal.h"
#include "world/level/block/BlockPressurePlate.h"
#include "world/level/block/BlockPumpkin.h"
#include "world/level/block/BlockRail.h"
#include "world/level/block/BlockRedstoneOre.h"
#include "world/level/block/BlockRedstoneRepeater.h"
#include "world/level/block/BlockRedstoneTorch.h"
#include "world/level/block/BlockRedstoneWire.h"
#include "world/level/block/BlockReed.h"
#include "world/level/block/BlockSand.h"
#include "world/level/block/BlockSandStone.h"
#include "world/level/block/BlockSapling.h"
#include "world/level/block/BlockSign.h"
#include "world/level/block/BlockSilverfish.h"
#include "world/level/block/BlockSnow.h"
#include "world/level/block/BlockSnowBlock.h"
#include "world/level/block/BlockSoulSand.h"
#include "world/level/block/BlockSponge.h"
#include "world/level/block/BlockStairs.h"
#include "world/level/block/BlockStationary.h"
#include "world/level/block/BlockStem.h"
#include "world/level/block/BlockStep.h"
#include "world/level/block/BlockWood.h"
#include "world/level/block/BlockWoodSlab.h"
#include "world/level/block/BlockStone.h"
#include "world/level/block/BlockStoneBrick.h"
#include "world/level/block/BlockTallGrass.h"
#include "world/level/block/BlockTNT.h"
#include "world/level/block/BlockTorch.h"
#include "world/level/block/BlockTrapDoor.h"
#include "world/level/block/BlockVine.h"
#include "world/level/block/BlockWeb.h"
#include "world/level/block/BlockWorkbench.h"
#include "world/entity/EnumMobType.h"
#include "world/item/Item.h"
#include "world/item/ItemBlock.h"
#include "world/item/ItemCloth.h"
#include "world/item/ItemColored.h"
#include "world/item/ItemLeaves.h"
#include "world/item/ItemLilyPad.h"
#include "world/item/ItemMetadata.h"
#include "world/item/ItemPiston.h"
#include "world/item/ItemSapling.h"
#include "world/item/ItemSlab.h"
#include "world/item/ItemStack.h"
#include "locale/StatCollector.h"
#include "world/level/block/StepSoundSand.h"
#include "world/level/block/StepSoundStone.h"

#include <cstdint>
#include <stdexcept>
#include <string>

namespace RevisionEngine
{

StepSound* Block::soundPowderFootstep = new StepSound("stone", 1.0f, 1.0f);
StepSound* Block::soundWoodFootstep = new StepSound("wood", 1.0f, 1.0f);
StepSound* Block::soundGravelFootstep = new StepSound("gravel", 1.0f, 1.0f);
StepSound* Block::soundGrassFootstep = new StepSound("grass", 1.0f, 1.0f);
StepSound* Block::soundStoneFootstep = new StepSound("stone", 1.0f, 1.0f);
StepSound* Block::soundMetalFootstep = new StepSound("stone", 1.0f, 1.5f);
StepSound* Block::soundGlassFootstep = new StepSoundStone("stone", 1.0f, 1.0f);
StepSound* Block::soundClothFootstep = new StepSound("cloth", 1.0f, 1.0f);
StepSound* Block::soundSandFootstep = new StepSoundSand("sand", 1.0f, 1.0f);

std::array<Block*, 256> Block::blocksList{};
std::array<bool, 256> Block::tickOnLoad{};
std::array<bool, 256> Block::opaqueCubeLookup{};
std::array<bool, 256> Block::isBlockContainer{};
std::array<int, 256> Block::lightOpacity{};
std::array<bool, 256> Block::lightOpacitySet{};
std::array<bool, 256> Block::canBlockGrass{};
std::array<int, 256> Block::lightValue{};
std::array<bool, 256> Block::requiresSelfNotify{};
std::array<bool, 256> Block::useNeighborBrightness{};

Block* Block::stone = nullptr;
BlockGrass* Block::grass = nullptr;
Block* Block::dirt = nullptr;
Block* Block::cobblestone = nullptr;
Block* Block::planks = nullptr;
Block* Block::sapling = nullptr;
Block* Block::bedrock = nullptr;
Block* Block::waterMoving = nullptr;
Block* Block::waterStill = nullptr;
Block* Block::lavaMoving = nullptr;
Block* Block::lavaStill = nullptr;
Block* Block::sand = nullptr;
Block* Block::gravel = nullptr;
Block* Block::oreGold = nullptr;
Block* Block::oreIron = nullptr;
Block* Block::oreCoal = nullptr;
Block* Block::wood = nullptr;
BlockLeaves* Block::leaves = nullptr;
Block* Block::sponge = nullptr;
Block* Block::glass = nullptr;
Block* Block::oreLapis = nullptr;
Block* Block::blockLapis = nullptr;
Block* Block::dispenser = nullptr;
Block* Block::sandStone = nullptr;
Block* Block::music = nullptr;
Block* Block::bed = nullptr;
Block* Block::railPowered = nullptr;
Block* Block::railDetector = nullptr;
Block* Block::pistonStickyBase = nullptr;
Block* Block::web = nullptr;
BlockTallGrass* Block::tallGrass = nullptr;
BlockDeadBush* Block::deadBush = nullptr;
Block* Block::pistonBase = nullptr;
BlockPistonExtension* Block::pistonExtension = nullptr;
Block* Block::cloth = nullptr;
BlockPistonMoving* Block::pistonMoving = nullptr;
BlockFlower* Block::plantYellow = nullptr;
BlockFlower* Block::plantRed = nullptr;
BlockFlower* Block::mushroomBrown = nullptr;
BlockFlower* Block::mushroomRed = nullptr;
Block* Block::blockGold = nullptr;
Block* Block::blockSteel = nullptr;
Block* Block::stairDouble = nullptr;
Block* Block::stairSingle = nullptr;
Block* Block::woodDoubleSlab = nullptr;
Block* Block::woodSingleSlab = nullptr;
Block* Block::woodenButton = nullptr;
Block* Block::brick = nullptr;
Block* Block::tnt = nullptr;
Block* Block::bookShelf = nullptr;
Block* Block::cobblestoneMossy = nullptr;
Block* Block::obsidian = nullptr;
Block* Block::torchWood = nullptr;
BlockFire* Block::fire = nullptr;
Block* Block::mobSpawner = nullptr;
Block* Block::stairCompactPlanks = nullptr;
Block* Block::chest = nullptr;
Block* Block::redstoneWire = nullptr;
Block* Block::oreDiamond = nullptr;
Block* Block::blockDiamond = nullptr;
Block* Block::workbench = nullptr;
Block* Block::crops = nullptr;
Block* Block::tilledField = nullptr;
Block* Block::stoneOvenIdle = nullptr;
Block* Block::stoneOvenActive = nullptr;
Block* Block::signPost = nullptr;
Block* Block::doorWood = nullptr;
Block* Block::ladder = nullptr;
Block* Block::rail = nullptr;
Block* Block::stairCompactCobblestone = nullptr;
Block* Block::signWall = nullptr;
Block* Block::lever = nullptr;
Block* Block::pressurePlateStone = nullptr;
Block* Block::doorSteel = nullptr;
Block* Block::pressurePlatePlanks = nullptr;
Block* Block::oreRedstone = nullptr;
Block* Block::oreRedstoneGlowing = nullptr;
Block* Block::torchRedstoneIdle = nullptr;
Block* Block::torchRedstoneActive = nullptr;
Block* Block::button = nullptr;
Block* Block::snow = nullptr;
Block* Block::ice = nullptr;
Block* Block::blockSnow = nullptr;
Block* Block::cactus = nullptr;
Block* Block::blockClay = nullptr;
Block* Block::reed = nullptr;
Block* Block::jukebox = nullptr;
Block* Block::fence = nullptr;
Block* Block::pumpkin = nullptr;
Block* Block::netherrack = nullptr;
Block* Block::slowSand = nullptr;
Block* Block::glowStone = nullptr;
BlockPortal* Block::portal = nullptr;
Block* Block::pumpkinLantern = nullptr;
Block* Block::cake = nullptr;
Block* Block::redstoneRepeaterIdle = nullptr;
Block* Block::redstoneRepeaterActive = nullptr;
Block* Block::lockedChest = nullptr;
Block* Block::trapdoor = nullptr;
Block* Block::silverfish = nullptr;
Block* Block::stoneBrick = nullptr;
Block* Block::mushroomCapBrown = nullptr;
Block* Block::mushroomCapRed = nullptr;
Block* Block::fenceIron = nullptr;
Block* Block::thinGlass = nullptr;
Block* Block::melon = nullptr;
Block* Block::pumpkinStem = nullptr;
Block* Block::melonStem = nullptr;
Block* Block::vine = nullptr;
Block* Block::fenceGate = nullptr;
Block* Block::stairsBrick = nullptr;
Block* Block::stairsStoneBrickSmooth = nullptr;
Block* Block::stairsSandStone = nullptr;
Block* Block::stairsWoodSpruce = nullptr;
Block* Block::stairsWoodBirch = nullptr;
BlockMycelium* Block::mycelium = nullptr;
Block* Block::waterlily = nullptr;
Block* Block::netherBrick = nullptr;
Block* Block::netherFence = nullptr;
Block* Block::stairsNetherBrick = nullptr;
Block* Block::netherStalk = nullptr;
Block* Block::enchantmentTable = nullptr;
Block* Block::brewingStand = nullptr;
Block* Block::cauldron = nullptr;
Block* Block::endPortal = nullptr;
Block* Block::endPortalFrame = nullptr;
Block* Block::whiteStone = nullptr;
Block* Block::dragonEgg = nullptr;
Block* Block::stonecutterBench = nullptr;
Block* Block::glowingObsidian = nullptr;
Block* Block::netherReactor = nullptr;
Block* Block::info_updateGame1 = nullptr;
Block* Block::info_updateGame2 = nullptr;
Block* Block::grass_carried = nullptr;
Block* Block::leaves_carried = nullptr;
Block* Block::info_reserved6 = nullptr;
BlockCoral* Block::coral = nullptr;

Block::Block(int i, Material* material) : blockIndexInTexture(0), blockID(i), blockHardness(0.0f), blockResistance(0.0f), blockConstructorCalled(true), enableStats(true), minX(0.0), minY(0.0), minZ(0.0), maxX(0.0), maxY(0.0), maxZ(0.0), stepSound(soundPowderFootstep), blockParticleGravity(1.0f), blockMaterial(material), slipperiness(0.6f), blockName()
{
    if (blocksList[static_cast<std::size_t>(i)] != nullptr)
    {
        throw std::invalid_argument("Slot " + std::to_string(i) + " is already occupied by " + std::to_string(reinterpret_cast<std::intptr_t>(blocksList[static_cast<std::size_t>(i)])) + " when adding " + std::to_string(reinterpret_cast<std::intptr_t>(this)));
    }
    blocksList[static_cast<std::size_t>(i)] = this;
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    opaqueCubeLookup[static_cast<std::size_t>(i)] = isOpaqueCube();
    lightOpacity[static_cast<std::size_t>(i)] = isOpaqueCube() ? 255 : 0;
    canBlockGrass[static_cast<std::size_t>(i)] = !material->getCanBlockGrass();
    isBlockContainer[static_cast<std::size_t>(i)] = false;
}

Block::Block(int i, int j, Material* material) : Block(i, material)
{
    blockIndexInTexture = j;
}

Block* Block::setRequiresSelfNotify()
{
    requiresSelfNotify[static_cast<std::size_t>(blockID)] = true;
    return this;
}

void Block::initializeBlock()
{
}

Block* Block::setStepSound(StepSound* stepsound)
{
    stepSound = stepsound;
    return this;
}

Block* Block::setLightOpacity(int i)
{
    lightOpacity[static_cast<std::size_t>(blockID)] = i;
    lightOpacitySet[static_cast<std::size_t>(blockID)] = true;
    return this;
}

Block* Block::setLightValue(float f)
{
    lightValue[static_cast<std::size_t>(blockID)] = static_cast<int>(15.0f * f);
    return this;
}

Block* Block::setResistance(float f)
{
    blockResistance = f * 3.0f;
    return this;
}

bool Block::renderAsNormalBlock()
{
    return true;
}

int Block::getRenderType()
{
    return 0;
}

Block* Block::setHardness(float f)
{
    blockHardness = f;
    if (blockResistance < f * 5.0f)
    {
        blockResistance = f * 5.0f;
    }
    return this;
}

Block* Block::setBlockUnbreakable()
{
    setHardness(-1.0f);
    return this;
}

float Block::getHardness()
{
    return blockHardness;
}

int Block::getBlockTextureFromSideAndMetadata(int i, int)
{
    return getBlockTextureFromSide(i);
}

int Block::getBlockTextureFromSide(int)
{
    return blockIndexInTexture;
}

int Block::getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    return getBlockTextureFromSideAndMetadata(l, iblockaccess->getBlockMetadata(i, j, k));
}

bool Block::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    if (l == 0 && minY > 0.0)
    {
        return true;
    }
    if (l == 1 && maxY < 1.0)
    {
        return true;
    }
    if (l == 2 && minZ > 0.0)
    {
        return true;
    }
    if (l == 3 && maxZ < 1.0)
    {
        return true;
    }
    if (l == 4 && minX > 0.0)
    {
        return true;
    }
    if (l == 5 && maxX < 1.0)
    {
        return true;
    }
    return !iblockaccess->isBlockOpaqueCube(i, j, k);
}

bool Block::getIsBlockSolid(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    (void)l;
    return iblockaccess->getBlockMaterial(i, j, k)->isSolid();
}

Block* Block::setTickOnLoad(bool flag)
{
    tickOnLoad[static_cast<std::size_t>(blockID)] = flag;
    return this;
}

void Block::setBlockBounds(float f, float f1, float f2, float f3, float f4, float f5)
{
    minX = f;
    minY = f1;
    minZ = f2;
    maxX = f3;
    maxY = f4;
    maxZ = f5;
}

float Block::getBlockBrightness(IBlockAccess* iblockaccess, int i, int j, int k)
{
    // Beta maxes the sampled light with the block's own emission.
    // Pocket's getBrightness samples the level directly, so a light-source cell
    // uses whatever light reached it instead of being forced to full.
    const int emission = util::EnvironmentMode::isBeta() ? lightValue[static_cast<std::size_t>(blockID)] : 0;
    return iblockaccess->getBrightness(i, j, k, emission);
}

int Block::getMixedBrightnessForBlock(IBlockAccess* iblockaccess, int i, int j, int k)
{
    return iblockaccess->getLightBrightnessForSkyBlocks(i, j, k, lightValue[static_cast<std::size_t>(blockID)]);
}

bool Block::isOpaqueCube()
{
    return true;
}

bool Block::canCollideCheck(int, bool)
{
    return isCollidable();
}

bool Block::isCollidable()
{
    return true;
}

RevisionEngine::util::AxisAlignedBB* Block::getSelectedBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(i) + minX, static_cast<double>(j) + minY, static_cast<double>(k) + minZ, static_cast<double>(i) + maxX, static_cast<double>(j) + maxY, static_cast<double>(k) + maxZ);
}

RevisionEngine::util::AxisAlignedBB* Block::getCollisionBoundingBoxFromPool(World*, int i, int j, int k)
{
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(i) + minX, static_cast<double>(j) + minY, static_cast<double>(k) + minZ, static_cast<double>(i) + maxX, static_cast<double>(j) + maxY, static_cast<double>(k) + maxZ);
}

RevisionEngine::util::MovingObjectPosition* Block::collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1)
{
    using RevisionEngine::util::MovingObjectPosition;
    using RevisionEngine::util::Vec3D;
    setBlockBoundsBasedOnState(world, i, j, k);
    Vec3D* vec3d2 = vec3d->addVector(-i, -j, -k);
    Vec3D* vec3d3 = vec3d1->addVector(-i, -j, -k);
    Vec3D* vec3d4 = vec3d2->getIntermediateWithXValue(*vec3d3, minX);
    Vec3D* vec3d5 = vec3d2->getIntermediateWithXValue(*vec3d3, maxX);
    Vec3D* vec3d6 = vec3d2->getIntermediateWithYValue(*vec3d3, minY);
    Vec3D* vec3d7 = vec3d2->getIntermediateWithYValue(*vec3d3, maxY);
    Vec3D* vec3d8 = vec3d2->getIntermediateWithZValue(*vec3d3, minZ);
    Vec3D* vec3d9 = vec3d2->getIntermediateWithZValue(*vec3d3, maxZ);
    if (!isVecInsideYZBounds(vec3d4))
    {
        vec3d4 = nullptr;
    }
    if (!isVecInsideYZBounds(vec3d5))
    {
        vec3d5 = nullptr;
    }
    if (!isVecInsideXZBounds(vec3d6))
    {
        vec3d6 = nullptr;
    }
    if (!isVecInsideXZBounds(vec3d7))
    {
        vec3d7 = nullptr;
    }
    if (!isVecInsideXYBounds(vec3d8))
    {
        vec3d8 = nullptr;
    }
    if (!isVecInsideXYBounds(vec3d9))
    {
        vec3d9 = nullptr;
    }
    Vec3D* vec3d10 = nullptr;
    if (vec3d4 != nullptr && (vec3d10 == nullptr || vec3d2->distanceTo(*vec3d4) < vec3d2->distanceTo(*vec3d10)))
    {
        vec3d10 = vec3d4;
    }
    if (vec3d5 != nullptr && (vec3d10 == nullptr || vec3d2->distanceTo(*vec3d5) < vec3d2->distanceTo(*vec3d10)))
    {
        vec3d10 = vec3d5;
    }
    if (vec3d6 != nullptr && (vec3d10 == nullptr || vec3d2->distanceTo(*vec3d6) < vec3d2->distanceTo(*vec3d10)))
    {
        vec3d10 = vec3d6;
    }
    if (vec3d7 != nullptr && (vec3d10 == nullptr || vec3d2->distanceTo(*vec3d7) < vec3d2->distanceTo(*vec3d10)))
    {
        vec3d10 = vec3d7;
    }
    if (vec3d8 != nullptr && (vec3d10 == nullptr || vec3d2->distanceTo(*vec3d8) < vec3d2->distanceTo(*vec3d10)))
    {
        vec3d10 = vec3d8;
    }
    if (vec3d9 != nullptr && (vec3d10 == nullptr || vec3d2->distanceTo(*vec3d9) < vec3d2->distanceTo(*vec3d10)))
    {
        vec3d10 = vec3d9;
    }
    if (vec3d10 == nullptr)
    {
        return nullptr;
    }
    int byte0 = -1;
    if (vec3d10 == vec3d4)
    {
        byte0 = 4;
    }
    if (vec3d10 == vec3d5)
    {
        byte0 = 5;
    }
    if (vec3d10 == vec3d6)
    {
        byte0 = 0;
    }
    if (vec3d10 == vec3d7)
    {
        byte0 = 1;
    }
    if (vec3d10 == vec3d8)
    {
        byte0 = 2;
    }
    if (vec3d10 == vec3d9)
    {
        byte0 = 3;
    }
    return new MovingObjectPosition(i, j, k, byte0, vec3d10->addVector(i, j, k));
}

void Block::onEntityWalking(World*, int, int, int, Entity*)
{
}

void Block::onEntityCollidedWithBlock(World*, int, int, int, Entity*)
{
}

void Block::func_43001_a(World*, int, int, int, Entity*, float)
{
}

void Block::setBlockBoundsBasedOnState(IBlockAccess*, int, int, int)
{
}

void Block::onBlockAdded(World*, int, int, int)
{
}

void Block::onBlockPlaced(World*, int, int, int, int)
{
}

void Block::onBlockPlacedBy(World*, int, int, int, EntityLiving*)
{
}

void Block::onBlockRemoval(World*, int, int, int)
{
}

void Block::updateTick(World*, int, int, int, RevisionEngine::util::Random&)
{
}

void Block::randomDisplayTick(World*, int, int, int, RevisionEngine::util::Random&)
{
}

void Block::velocityToAddToEntity(World*, int, int, int, Entity*, RevisionEngine::util::Vec3D*)
{
}

bool Block::canPlaceBlockAt(World* world, int i, int j, int k)
{
    int l = world->getBlockId(i, j, k);
    return l == 0 || blocksList[static_cast<std::size_t>(l)]->blockMaterial->getIsGroundCover();
}

bool Block::canPlaceBlockOnSide(World* world, int i, int j, int k, int l)
{
    (void)l;
    return canPlaceBlockAt(world, i, j, k);
}

bool Block::canBlockStay(World*, int, int, int)
{
    return true;
}

void Block::onNeighborBlockChange(World*, int, int, int, int)
{
}

void Block::onBlockDestroyedByPlayer(World*, int, int, int, int)
{
}

void Block::onBlockDestroyedByExplosion(World*, int, int, int)
{
}

float Block::getExplosionResistance(Entity*)
{
    return blockResistance / 5.0f;
}

float Block::blockStrength(EntityPlayer* entityplayer)
{
    if (blockHardness < 0.0f)
    {
        return 0.0f;
    }
    if (!entityplayer->canHarvestBlock(this))
    {
        return 1.0f / blockHardness / 100.0f;
    }
    else
    {
        return entityplayer->getCurrentPlayerStrVsBlock(this) / blockHardness / 30.0f;
    }
}

bool Block::blockActivated(World*, int, int, int, EntityPlayer*)
{
    return false;
}

void Block::onBlockClicked(World*, int, int, int, EntityPlayer*)
{
}

void Block::harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l)
{
    entityplayer->addStat(StatList::mineBlockStatArray[static_cast<std::size_t>(blockID)], 1);
    entityplayer->addExhaustion(0.025f);
    if (renderAsNormalBlock() && !isBlockContainer[static_cast<std::size_t>(blockID)] && EnchantmentHelper::getSilkTouchModifier(entityplayer->inventory))
    {
        ItemStack* itemstack = createStackedBlock(l);
        if (itemstack != nullptr)
        {
            dropBlockAsItem_do(world, i, j, k, itemstack);
        }
    }
    else
    {
        int i1 = EnchantmentHelper::getFortuneModifier(entityplayer->inventory);
        dropBlockAsItem(world, i, j, k, l, i1);
    }
}

void Block::dropBlockAsItem(World* world, int i, int j, int k, int l, int i1)
{
    dropBlockAsItemWithChance(world, i, j, k, l, 1.0f, i1);
}

void Block::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int j1 = quantityDroppedWithBonus(i1, *world->rand);
    for (int k1 = 0; k1 < j1; k1++)
    {
        if (world->rand->nextFloat() > f)
        {
            continue;
        }
        int l1 = idDropped(l, *world->rand, i1);
        if (l1 > 0)
        {
            dropBlockAsItem_do(world, i, j, k, new ItemStack(l1, 1, damageDropped(l)));
        }
    }
}

void Block::dropXpOnBlockBreak(World* world, int i, int j, int k, int l)
{
    if (BetaContent::isBetaWorld(world) || PocketContent::isPocketWorld(world) || world->multiplayerWorld)
    {
        return;
    }

    while (l > 0)
    {
        const int i1 = EntityXPOrb::getXPSplit(l);
        l -= i1;
        world->spawnEntityInWorld(new EntityXPOrb(world, i + 0.5, j + 0.5, k + 0.5, i1));
    }
}

void Block::dropBlockAsItem_do(World* world, int i, int j, int k, ItemStack* itemstack)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    if (PocketContent::isPocketWorld(world) && !PocketContent::isAllowedStack(itemstack))
    {
        return;
    }
    else
    {
        float f = 0.7f;
        double d = static_cast<double>(world->rand->nextFloat() * f) + static_cast<double>(1.0f - f) * 0.5;
        double d1 = static_cast<double>(world->rand->nextFloat() * f) + static_cast<double>(1.0f - f) * 0.5;
        double d2 = static_cast<double>(world->rand->nextFloat() * f) + static_cast<double>(1.0f - f) * 0.5;
        EntityItem* entityitem = new EntityItem(world, static_cast<double>(i) + d, static_cast<double>(j) + d1, static_cast<double>(k) + d2, itemstack);
        entityitem->delayBeforeCanPickup = 10;
        world->spawnEntityInWorld(entityitem);
        return;
    }
}

bool Block::isIndirectlyPoweringTo(World*, int, int, int, int)
{
    return false;
}

bool Block::isPoweringTo(World*, int, int, int, int)
{
    return false;
}

void Block::powerBlock(World*, int, int, int, int, int)
{
}

void Block::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    RevisionEngine::util::AxisAlignedBB* axisalignedbb1 = getCollisionBoundingBoxFromPool(world, i, j, k);
    if (axisalignedbb1 != nullptr && axisalignedbb->intersectsWith(*axisalignedbb1))
    {
        arraylist.push_back(axisalignedbb1);
    }
}

int Block::tickRate()
{
    return 10;
}

int Block::quantityDropped(RevisionEngine::util::Random&)
{
    return 1;
}

int Block::idDropped(int, RevisionEngine::util::Random&, int)
{
    return blockID;
}

int Block::damageDropped(int)
{
    return 0;
}

ItemStack* Block::createStackedBlock(int i)
{
    int j = 0;
    if (blockID >= 0 && blockID < static_cast<int>(Item::itemsList.size()) && Item::itemsList[static_cast<std::size_t>(blockID)]->getHasSubtypes())
    {
        j = i;
    }
    return new ItemStack(blockID, 1, j);
}

int Block::getRenderBlockPass()
{
    return 0;
}

int Block::getBlockColor()
{
    return 0xffffff;
}

int Block::getRenderColor(int)
{
    return 0xffffff;
}

int Block::colorMultiplier(IBlockAccess*, int, int, int)
{
    return 0xffffff;
}

float Block::getAmbientOcclusionLightValue(IBlockAccess* iblockaccess, int i, int j, int k)
{
    if (util::EnvironmentMode::usesLegacyLighting())
    {
        // Beta and Pocket Edition did not have a separate geometric (0.2) corner occlusion.
        const int emission = util::EnvironmentMode::isBeta() ? lightValue[static_cast<std::size_t>(blockID)] : 0;
        return iblockaccess->getBrightness(i, j, k, emission);
    }
    return iblockaccess->isBlockNormalCube(i, j, k) ? 0.2f : 1.0f;
}

bool Block::canProvidePower()
{
    return false;
}

void Block::setBlockBoundsForItemRender()
{
}

int Block::quantityDroppedWithBonus(int, RevisionEngine::util::Random& random)
{
    return quantityDropped(random);
}

Block* Block::setBlockName(const std::string& s)
{
    blockName = "tile." + s;
    return this;
}

std::string Block::translateBlockName()
{
    return StatCollector::translateToLocal(getBlockName() + ".name");
}

std::string Block::getBlockName()
{
    return blockName;
}

int Block::transformToValidBlockId(int blockId, int x, int y, int z)
{
    if (blockId == 0 || blocksList[static_cast<std::size_t>(blockId)] != nullptr)
    {
        return blockId;
    }
    Block* replacement = ((x + y + z) & 1) == 0 ? info_updateGame1 : info_updateGame2;
    return replacement != nullptr ? replacement->blockID : 0;
}

bool Block::getEnableStats()
{
    return enableStats;
}

Block* Block::disableStats()
{
    enableStats = false;
    return this;
}

int Block::getMobilityFlag()
{
    return blockMaterial->getMaterialMobility();
}

void Block::initializeBlocks()
{
    static bool initialized = false;
    if (initialized)
    {
        return;
    }
    initialized = true;

    // Initial Java 1.1 Blocks
    stone = (new BlockStone(1, 1))->setHardness(1.5f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("stone");
    grass = static_cast<BlockGrass*>((new BlockGrass(2))->setHardness(0.6f)->setStepSound(soundGrassFootstep)->setBlockName("grass"));
    dirt = (new BlockDirt(3, 2))->setHardness(0.5f)->setStepSound(soundGravelFootstep)->setBlockName("dirt");
    cobblestone = (new Block(4, 16, Material::rock))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("stonebrick");
    planks = (new BlockWood(5))->setHardness(2.0f)->setResistance(5.0f)->setStepSound(soundWoodFootstep)->setBlockName("wood")->setRequiresSelfNotify();
    sapling = (new BlockSapling(6, 15))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("sapling")->setRequiresSelfNotify();
    bedrock = (new Block(7, 17, Material::rock))->setBlockUnbreakable()->setResistance(6000000.0f)->setStepSound(soundStoneFootstep)->setBlockName("bedrock")->disableStats();
    waterMoving = (new BlockFlowing(8, Material::water))->setHardness(100.0f)->setLightOpacity(3)->setBlockName("water")->disableStats()->setRequiresSelfNotify();
    waterStill = (new BlockStationary(9, Material::water))->setHardness(100.0f)->setLightOpacity(3)->setBlockName("water")->disableStats()->setRequiresSelfNotify();
    lavaMoving = (new BlockFlowing(10, Material::lava))->setHardness(0.0f)->setLightValue(1.0f)->setLightOpacity(255)->setBlockName("lava")->disableStats()->setRequiresSelfNotify();
    lavaStill = (new BlockStationary(11, Material::lava))->setHardness(100.0f)->setLightValue(1.0f)->setLightOpacity(255)->setBlockName("lava")->disableStats()->setRequiresSelfNotify();
    sand = (new BlockSand(12, 18))->setHardness(0.5f)->setStepSound(soundSandFootstep)->setBlockName("sand");
    gravel = (new BlockGravel(13, 19))->setHardness(0.6f)->setStepSound(soundGravelFootstep)->setBlockName("gravel");
    oreGold = (new BlockOre(14, 32))->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("oreGold");
    oreIron = (new BlockOre(15, 33))->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("oreIron");
    oreCoal = (new BlockOre(16, 34))->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("oreCoal");
    wood = (new BlockLog(17))->setHardness(2.0f)->setStepSound(soundWoodFootstep)->setBlockName("log")->setRequiresSelfNotify();
    leaves = static_cast<BlockLeaves*>((new BlockLeaves(18, 52))->setHardness(0.2f)->setLightOpacity(1)->setStepSound(soundGrassFootstep)->setBlockName("leaves")->setRequiresSelfNotify());
    sponge = (new BlockSponge(19))->setHardness(0.6f)->setStepSound(soundGrassFootstep)->setBlockName("sponge");
    glass = (new BlockGlass(20, 49, Material::glass, false))->setHardness(0.3f)->setStepSound(soundGlassFootstep)->setBlockName("glass");
    oreLapis = (new BlockOre(21, 160))->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("oreLapis");
    blockLapis = (new Block(22, 144, Material::rock))->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("blockLapis");
    dispenser = (new BlockDispenser(23))->setHardness(3.5f)->setStepSound(soundStoneFootstep)->setBlockName("dispenser")->setRequiresSelfNotify();
    sandStone = (new BlockSandStone(24))->setStepSound(soundStoneFootstep)->setHardness(0.8f)->setBlockName("sandStone");
    music = (new BlockNote(25))->setHardness(0.8f)->setBlockName("musicBlock")->setRequiresSelfNotify();
    bed = (new BlockBed(26))->setHardness(0.2f)->setBlockName("bed")->disableStats()->setRequiresSelfNotify();
    railPowered = (new BlockRail(27, 179, true))->setHardness(0.7f)->setStepSound(soundMetalFootstep)->setBlockName("goldenRail")->setRequiresSelfNotify();
    railDetector = (new BlockDetectorRail(28, 195))->setHardness(0.7f)->setStepSound(soundMetalFootstep)->setBlockName("detectorRail")->setRequiresSelfNotify();
    pistonStickyBase = (new BlockPistonBase(29, 106, true))->setBlockName("pistonStickyBase")->setRequiresSelfNotify();
    web = (new BlockWeb(30, 11))->setLightOpacity(1)->setHardness(4.0f)->setBlockName("web");
    tallGrass = static_cast<BlockTallGrass*>((new BlockTallGrass(31, 39))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("tallgrass"));
    deadBush = static_cast<BlockDeadBush*>((new BlockDeadBush(32, 55))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("deadbush"));
    pistonBase = (new BlockPistonBase(33, 107, false))->setBlockName("pistonBase")->setRequiresSelfNotify();
    pistonExtension = static_cast<BlockPistonExtension*>((new BlockPistonExtension(34, 107))->setRequiresSelfNotify());
    cloth = (new BlockCloth())->setHardness(0.8f)->setStepSound(soundClothFootstep)->setBlockName("cloth")->setRequiresSelfNotify();
    pistonMoving = new BlockPistonMoving(36);
    plantYellow = static_cast<BlockFlower*>((new BlockFlower(37, 13))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("flower"));
    plantRed = static_cast<BlockFlower*>((new BlockFlower(38, 12))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("rose"));
    mushroomBrown = static_cast<BlockFlower*>((new BlockMushroom(39, 29))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setLightValue(0.125f)->setBlockName("mushroom"));
    mushroomRed = static_cast<BlockFlower*>((new BlockMushroom(40, 28))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("mushroom"));
    blockGold = (new BlockOreStorage(41, 23))->setHardness(3.0f)->setResistance(10.0f)->setStepSound(soundMetalFootstep)->setBlockName("blockGold");
    blockSteel = (new BlockOreStorage(42, 22))->setHardness(5.0f)->setResistance(10.0f)->setStepSound(soundMetalFootstep)->setBlockName("blockIron");
    stairDouble = (new BlockStep(43, true))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("stoneSlab");
    stairSingle = (new BlockStep(44, false))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("stoneSlab");
    woodDoubleSlab = (new BlockWoodSlab(125, true))->setHardness(2.0f)->setResistance(5.0f)->setStepSound(soundWoodFootstep)->setBlockName("woodSlab");
    woodSingleSlab = (new BlockWoodSlab(126, false))->setHardness(2.0f)->setResistance(5.0f)->setStepSound(soundWoodFootstep)->setBlockName("woodSlab");
    brick = (new Block(45, 7, Material::rock))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("brick");
    tnt = (new BlockTNT(46, 8))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("tnt");
    bookShelf = (new BlockBookshelf(47, 35))->setHardness(1.5f)->setStepSound(soundWoodFootstep)->setBlockName("bookshelf");
    cobblestoneMossy = (new Block(48, 36, Material::rock))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("stoneMoss");
    obsidian = (new BlockObsidian(49, 37))->setHardness(50.0f)->setResistance(2000.0f)->setStepSound(soundStoneFootstep)->setBlockName("obsidian");
    torchWood = (new BlockTorch(50, 80))->setHardness(0.0f)->setLightValue(0.9375f)->setStepSound(soundWoodFootstep)->setBlockName("torch")->setRequiresSelfNotify();
    fire = static_cast<BlockFire*>((new BlockFire(51, 31))->setHardness(0.0f)->setLightValue(1.0f)->setStepSound(soundWoodFootstep)->setBlockName("fire")->disableStats());
    mobSpawner = (new BlockMobSpawner(52, 65))->setHardness(5.0f)->setStepSound(soundMetalFootstep)->setBlockName("mobSpawner")->disableStats();
    stairCompactPlanks = (new BlockStairs(53, planks))->setBlockName("stairsWood")->setRequiresSelfNotify();
    chest = (new BlockChest(54))->setHardness(2.5f)->setStepSound(soundWoodFootstep)->setBlockName("chest")->setRequiresSelfNotify();
    redstoneWire = (new BlockRedstoneWire(55, 164))->setHardness(0.0f)->setStepSound(soundPowderFootstep)->setBlockName("redstoneDust")->disableStats()->setRequiresSelfNotify();
    oreDiamond = (new BlockOre(56, 50))->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("oreDiamond");
    blockDiamond = (new BlockOreStorage(57, 24))->setHardness(5.0f)->setResistance(10.0f)->setStepSound(soundMetalFootstep)->setBlockName("blockDiamond");
    workbench = (new BlockWorkbench(58))->setHardness(2.5f)->setStepSound(soundWoodFootstep)->setBlockName("workbench");
    crops = (new BlockCrops(59, 88))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("crops")->disableStats()->setRequiresSelfNotify();
    tilledField = (new BlockFarmland(60))->setHardness(0.6f)->setStepSound(soundGravelFootstep)->setBlockName("farmland")->setRequiresSelfNotify();
    stoneOvenIdle = (new BlockFurnace(61, false))->setHardness(3.5f)->setStepSound(soundStoneFootstep)->setBlockName("furnace")->setRequiresSelfNotify();
    stoneOvenActive = (new BlockFurnace(62, true))->setHardness(3.5f)->setStepSound(soundStoneFootstep)->setLightValue(0.875f)->setBlockName("furnace")->setRequiresSelfNotify();
    signPost = (new BlockSign(63, nullptr, true))->setHardness(1.0f)->setStepSound(soundWoodFootstep)->setBlockName("sign")->disableStats()->setRequiresSelfNotify();
    doorWood = (new BlockDoor(64, Material::wood))->setHardness(3.0f)->setStepSound(soundWoodFootstep)->setBlockName("doorWood")->disableStats()->setRequiresSelfNotify();
    ladder = (new BlockLadder(65, 83))->setHardness(0.4f)->setStepSound(soundWoodFootstep)->setBlockName("ladder")->setRequiresSelfNotify();
    rail = (new BlockRail(66, 128, false))->setHardness(0.7f)->setStepSound(soundMetalFootstep)->setBlockName("rail")->setRequiresSelfNotify();
    stairCompactCobblestone = (new BlockStairs(67, cobblestone))->setBlockName("stairsStone")->setRequiresSelfNotify();
    signWall = (new BlockSign(68, nullptr, false))->setHardness(1.0f)->setStepSound(soundWoodFootstep)->setBlockName("sign")->disableStats()->setRequiresSelfNotify();
    lever = (new BlockLever(69, 96))->setHardness(0.5f)->setStepSound(soundWoodFootstep)->setBlockName("lever")->setRequiresSelfNotify();
    pressurePlateStone = (new BlockPressurePlate(70, stone->blockIndexInTexture, EnumMobType::mobs, Material::rock))->setHardness(0.5f)->setStepSound(soundStoneFootstep)->setBlockName("pressurePlate")->setRequiresSelfNotify();
    doorSteel = (new BlockDoor(71, Material::iron))->setHardness(5.0f)->setStepSound(soundMetalFootstep)->setBlockName("doorIron")->disableStats()->setRequiresSelfNotify();
    pressurePlatePlanks = (new BlockPressurePlate(72, planks->blockIndexInTexture, EnumMobType::everything, Material::wood))->setHardness(0.5f)->setStepSound(soundWoodFootstep)->setBlockName("pressurePlate")->setRequiresSelfNotify();
    oreRedstone = (new BlockRedstoneOre(73, 51, false))->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("oreRedstone")->setRequiresSelfNotify();
    oreRedstoneGlowing = (new BlockRedstoneOre(74, 51, true))->setLightValue(0.625f)->setHardness(3.0f)->setResistance(5.0f)->setStepSound(soundStoneFootstep)->setBlockName("oreRedstone")->setRequiresSelfNotify();
    torchRedstoneIdle = (new BlockRedstoneTorch(75, 115, false))->setHardness(0.0f)->setStepSound(soundWoodFootstep)->setBlockName("notGate")->setRequiresSelfNotify();
    torchRedstoneActive = (new BlockRedstoneTorch(76, 99, true))->setHardness(0.0f)->setLightValue(0.5f)->setStepSound(soundWoodFootstep)->setBlockName("notGate")->setRequiresSelfNotify();
    button = (new BlockButton(77, stone->blockIndexInTexture))->setHardness(0.5f)->setStepSound(soundStoneFootstep)->setBlockName("button")->setRequiresSelfNotify();
    woodenButton = (new BlockButtonWood(143))->setHardness(0.5f)->setStepSound(soundWoodFootstep)->setBlockName("button")->setRequiresSelfNotify();
    snow = (new BlockSnow(78, 66))->setHardness(0.1f)->setStepSound(soundClothFootstep)->setBlockName("snow")->setLightOpacity(0);
    ice = (new BlockIce(79, 67))->setHardness(0.5f)->setLightOpacity(3)->setStepSound(soundGlassFootstep)->setBlockName("ice");
    blockSnow = (new BlockSnowBlock(80, 66))->setHardness(0.2f)->setStepSound(soundClothFootstep)->setBlockName("snow");
    cactus = (new BlockCactus(81, 70))->setHardness(0.4f)->setStepSound(soundClothFootstep)->setBlockName("cactus");
    blockClay = (new BlockClay(82, 72))->setHardness(0.6f)->setStepSound(soundGravelFootstep)->setBlockName("clay");
    reed = (new BlockReed(83, 73))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("reeds")->disableStats();
    jukebox = (new BlockJukeBox(84, 74))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("jukebox")->setRequiresSelfNotify();
    fence = (new BlockFence(85, 4))->setHardness(2.0f)->setResistance(5.0f)->setStepSound(soundWoodFootstep)->setBlockName("fence");
    pumpkin = (new BlockPumpkin(86, 102, false))->setHardness(1.0f)->setStepSound(soundWoodFootstep)->setBlockName("pumpkin")->setRequiresSelfNotify();
    netherrack = (new BlockNetherrack(87, 103))->setHardness(0.4f)->setStepSound(soundStoneFootstep)->setBlockName("hellrock");
    slowSand = (new BlockSoulSand(88, 104))->setHardness(0.5f)->setStepSound(soundSandFootstep)->setBlockName("hellsand");
    glowStone = (new BlockGlowStone(89, 105, Material::glass))->setHardness(0.3f)->setStepSound(soundGlassFootstep)->setLightValue(1.0f)->setBlockName("lightgem");
    portal = static_cast<BlockPortal*>((new BlockPortal(90, 14))->setHardness(-1.0f)->setStepSound(soundGlassFootstep)->setLightValue(0.75f)->setBlockName("portal"));
    pumpkinLantern = (new BlockPumpkin(91, 102, true))->setHardness(1.0f)->setStepSound(soundWoodFootstep)->setLightValue(1.0f)->setBlockName("litpumpkin")->setRequiresSelfNotify();
    cake = (new BlockCake(92, 121))->setHardness(0.5f)->setStepSound(soundClothFootstep)->setBlockName("cake")->disableStats()->setRequiresSelfNotify();
    redstoneRepeaterIdle = (new BlockRedstoneRepeater(93, false))->setHardness(0.0f)->setStepSound(soundWoodFootstep)->setBlockName("diode")->disableStats()->setRequiresSelfNotify();
    redstoneRepeaterActive = (new BlockRedstoneRepeater(94, true))->setHardness(0.0f)->setLightValue(0.625f)->setStepSound(soundWoodFootstep)->setBlockName("diode")->disableStats()->setRequiresSelfNotify();
    lockedChest = (new BlockLockedChest(95))->setHardness(0.0f)->setLightValue(1.0f)->setStepSound(soundWoodFootstep)->setBlockName("lockedchest")->setTickOnLoad(true)->setRequiresSelfNotify();
    trapdoor = (new BlockTrapDoor(96, Material::wood))->setHardness(3.0f)->setStepSound(soundWoodFootstep)->setBlockName("trapdoor")->disableStats()->setRequiresSelfNotify();
    silverfish = (new BlockSilverfish(97))->setHardness(0.75f)->setBlockName("monsterStoneEgg");
    stoneBrick = (new BlockStoneBrick(98))->setHardness(1.5f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("stonebricksmooth");
    mushroomCapBrown = (new BlockMushroomCap(99, Material::wood, 142, 0))->setHardness(0.2f)->setStepSound(soundWoodFootstep)->setBlockName("mushroom")->setRequiresSelfNotify();
    mushroomCapRed = (new BlockMushroomCap(100, Material::wood, 142, 1))->setHardness(0.2f)->setStepSound(soundWoodFootstep)->setBlockName("mushroom")->setRequiresSelfNotify();
    fenceIron = (new BlockPane(101, 85, 85, Material::iron, true))->setHardness(5.0f)->setResistance(10.0f)->setStepSound(soundMetalFootstep)->setBlockName("fenceIron");
    thinGlass = (new BlockPane(102, 49, 148, Material::glass, false))->setHardness(0.3f)->setStepSound(soundGlassFootstep)->setBlockName("thinGlass");
    melon = (new BlockMelon(103))->setHardness(1.0f)->setStepSound(soundWoodFootstep)->setBlockName("melon");
    pumpkinStem = (new BlockStem(104, pumpkin))->setHardness(0.0f)->setStepSound(soundWoodFootstep)->setBlockName("pumpkinStem")->setRequiresSelfNotify();
    melonStem = (new BlockStem(105, melon))->setHardness(0.0f)->setStepSound(soundWoodFootstep)->setBlockName("pumpkinStem")->setRequiresSelfNotify();
    vine = (new BlockVine(106))->setHardness(0.2f)->setStepSound(soundGrassFootstep)->setBlockName("vine")->setRequiresSelfNotify();
    fenceGate = (new BlockFenceGate(107, 4))->setHardness(2.0f)->setResistance(5.0f)->setStepSound(soundWoodFootstep)->setBlockName("fenceGate")->setRequiresSelfNotify();
    stairsBrick = (new BlockStairs(108, brick))->setBlockName("stairsBrick")->setRequiresSelfNotify();
    stairsStoneBrickSmooth = (new BlockStairs(109, stoneBrick))->setBlockName("stairsStoneBrickSmooth")->setRequiresSelfNotify();
    mycelium = static_cast<BlockMycelium*>((new BlockMycelium(110))->setHardness(0.6f)->setStepSound(soundGrassFootstep)->setBlockName("mycel"));
    waterlily = (new BlockLilyPad(111, 76))->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("waterlily");
    netherBrick = (new Block(112, 224, Material::rock))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("netherBrick");
    netherFence = (new BlockFence(113, 224, Material::rock))->setHardness(2.0f)->setResistance(10.0f)->setStepSound(soundStoneFootstep)->setBlockName("netherFence");
    stairsNetherBrick = (new BlockStairs(114, netherBrick))->setBlockName("stairsNetherBrick")->setRequiresSelfNotify();
    netherStalk = (new BlockNetherStalk(115))->setBlockName("netherStalk")->setRequiresSelfNotify();
    enchantmentTable = (new BlockEnchantmentTable(116))->setHardness(5.0f)->setResistance(2000.0f)->setBlockName("enchantmentTable");
    brewingStand = (new BlockBrewingStand(117))->setHardness(0.5f)->setLightValue(0.125f)->setBlockName("brewingStand")->setRequiresSelfNotify();
    cauldron = (new BlockCauldron(118))->setHardness(2.0f)->setBlockName("cauldron")->setRequiresSelfNotify();
    endPortal = (new BlockEndPortal(119, Material::portal))->setHardness(-1.0f)->setResistance(6000000.0f);
    endPortalFrame = (new BlockEndPortalFrame(120))->setStepSound(soundGlassFootstep)->setLightValue(0.125f)->setHardness(-1.0f)->setBlockName("endPortalFrame")->setRequiresSelfNotify()->setResistance(6000000.0f);
    whiteStone = (new Block(121, 175, Material::rock))->setHardness(3.0f)->setResistance(15.0f)->setStepSound(soundStoneFootstep)->setBlockName("whiteStone");
    dragonEgg = (new BlockDragonEgg(122, 167))->setHardness(3.0f)->setResistance(15.0f)->setStepSound(soundStoneFootstep)->setLightValue(0.125f)->setBlockName("dragonEgg");

    // Blocks from Java 1.5.2
    stairsSandStone = (new BlockStairs(128, sandStone, 0))->setBlockName("stairsSandStone")->setRequiresSelfNotify();
    stairsWoodSpruce = (new BlockStairs(134, planks, 1))->setBlockName("stairsWoodSpruce")->setRequiresSelfNotify();
    stairsWoodBirch = (new BlockStairs(135, planks, 2))->setBlockName("stairsWoodBirch")->setRequiresSelfNotify();

    // Blocks from Pocket Edition
    stonecutterBench = (new BlockStonecutter(245, 13 + 2 * 16))->setHardness(2.5f)->setStepSound(soundStoneFootstep)->setBlockName("stonecutter");
    glowingObsidian = (new BlockGlowingObsidian(246, 10 + 16 * 13))->setHardness(10.0f)->setResistance(2000.0f)->setLightValue(14.0f / 16.0f)->setStepSound(soundStoneFootstep)->setBlockName("glowingobsidian");
    netherReactor = (new BlockNetherReactor(247, 10 + 14 * 16))->setHardness(3.0f)->setStepSound(soundMetalFootstep)->setBlockName("netherreactor");
    info_updateGame1 = (new Block(248, 252, Material::ground))->setHardness(1.0f)->setStepSound(soundGravelFootstep)->setBlockName("info_update");
    info_updateGame2 = (new Block(249, 253, Material::ground))->setHardness(1.0f)->setStepSound(soundGravelFootstep)->setBlockName("info_update");
    grass_carried = (new BlockCarriedGrass(253, 3))->setHardness(0.6f)->setStepSound(soundGrassFootstep)->setBlockName("grass");
    leaves_carried = (new BlockCarriedLeaves(254, 11 + 14 * 16))->setHardness(0.2f)->setLightOpacity(1)->setStepSound(soundGrassFootstep)->setBlockName("leaves");
    info_reserved6 = (new Block(255, 1, Material::ground))->setHardness(1.0f)->setStepSound(soundGravelFootstep)->setBlockName("info_reserved6");

    // Custom Blocks
    coral = new BlockCoral(244, 132);
    coral->setHardness(0.0f)->setStepSound(soundGrassFootstep)->setBlockName("coral");

    // Auxiliary
    Item::itemsList[static_cast<std::size_t>(cloth->blockID)] = (new ItemCloth(cloth->blockID - 256))->setItemName("cloth");
    Item::itemsList[static_cast<std::size_t>(wood->blockID)] = (new ItemMetadata(wood->blockID - 256, wood))->setBlockNames({"oak", "spruce", "birch", "jungle"})->setItemName("log");
    Item::itemsList[static_cast<std::size_t>(planks->blockID)] = (new ItemMetadata(planks->blockID - 256, planks))->setBlockNames({"oak", "spruce", "birch", "jungle"})->setItemName("wood");
    Item::itemsList[static_cast<std::size_t>(stoneBrick->blockID)] = (new ItemMetadata(stoneBrick->blockID - 256, stoneBrick))->setBlockNames({"default", "mossy", "cracked", "chiseled"})->setItemName("stonebricksmooth");
    Item::itemsList[static_cast<std::size_t>(silverfish->blockID)] = (new ItemMetadata(silverfish->blockID - 256, silverfish))->setBlockNames({"stone", "cobble", "brick"})->setItemName("monsterStoneEgg");
    Item::itemsList[static_cast<std::size_t>(sandStone->blockID)] = (new ItemMetadata(sandStone->blockID - 256, sandStone))->setBlockNames({"default", "chiseled", "smooth"})->setItemName("sandstone");
    Item::itemsList[static_cast<std::size_t>(stairSingle->blockID)] = (new ItemSlab(stairSingle->blockID - 256, stairSingle, stairDouble, false))->setItemName("stoneSlab");
    Item::itemsList[static_cast<std::size_t>(stairDouble->blockID)] = (new ItemSlab(stairDouble->blockID - 256, stairSingle, stairDouble, true))->setItemName("stoneSlab");
    Item::itemsList[static_cast<std::size_t>(woodSingleSlab->blockID)] = (new ItemSlab(woodSingleSlab->blockID - 256, woodSingleSlab, woodDoubleSlab, false))->setItemName("woodSlab");
    Item::itemsList[static_cast<std::size_t>(woodDoubleSlab->blockID)] = (new ItemSlab(woodDoubleSlab->blockID - 256, woodSingleSlab, woodDoubleSlab, true))->setItemName("woodSlab");
    Item::itemsList[static_cast<std::size_t>(sapling->blockID)] = (new ItemSapling(sapling->blockID - 256))->setItemName("sapling");
    Item::itemsList[static_cast<std::size_t>(leaves->blockID)] = (new ItemLeaves(leaves->blockID - 256))->setItemName("leaves");
    Item::itemsList[static_cast<std::size_t>(vine->blockID)] = new ItemColored(vine->blockID - 256, false);
    Item::itemsList[static_cast<std::size_t>(tallGrass->blockID)] = (new ItemColored(tallGrass->blockID - 256, true))->setBlockNames({"shrub", "grass", "fern"});
    Item::itemsList[static_cast<std::size_t>(waterlily->blockID)] = new ItemLilyPad(waterlily->blockID - 256);
    Item::itemsList[static_cast<std::size_t>(pistonBase->blockID)] = new ItemPiston(pistonBase->blockID - 256);
    Item::itemsList[static_cast<std::size_t>(pistonStickyBase->blockID)] = new ItemPiston(pistonStickyBase->blockID - 256);

    for (int i = 0; i < 256; i++)
    {
        if (blocksList[static_cast<std::size_t>(i)] == nullptr)
        {
            continue;
        }
        if (Item::itemsList[static_cast<std::size_t>(i)] == nullptr)
        {
            Item::itemsList[static_cast<std::size_t>(i)] = new ItemBlock(i - 256);
            blocksList[static_cast<std::size_t>(i)]->initializeBlock();
        }
        bool flag = false;
        if (i > 0 && blocksList[static_cast<std::size_t>(i)]->getRenderType() == 10)
        {
            flag = true;
        }
        if (i > 0 && dynamic_cast<BlockStep*>(blocksList[static_cast<std::size_t>(i)]) != nullptr)
        {
            flag = true;
        }
        if (i == tilledField->blockID)
        {
            flag = true;
        }
        useNeighborBrightness[static_cast<std::size_t>(i)] = flag;
    }
    for (int i = 0; i < 256; i++)
    {
        if (blocksList[static_cast<std::size_t>(i)] == nullptr)
        {
            continue;
        }
        bool flag = blocksList[static_cast<std::size_t>(i)]->isOpaqueCube();
        opaqueCubeLookup[static_cast<std::size_t>(i)] = flag;
        if (!lightOpacitySet[static_cast<std::size_t>(i)])
        {
            lightOpacity[static_cast<std::size_t>(i)] = flag ? 255 : 0;
        }
    }
    canBlockGrass[0] = true;
    StatList::initBreakableStats();
}

bool Block::isVecInsideYZBounds(RevisionEngine::util::Vec3D* vec3d) const
{
    if (vec3d == nullptr)
    {
        return false;
    }
    return vec3d->yCoord >= minY && vec3d->yCoord <= maxY && vec3d->zCoord >= minZ && vec3d->zCoord <= maxZ;
}

bool Block::isVecInsideXZBounds(RevisionEngine::util::Vec3D* vec3d) const
{
    if (vec3d == nullptr)
    {
        return false;
    }
    return vec3d->xCoord >= minX && vec3d->xCoord <= maxX && vec3d->zCoord >= minZ && vec3d->zCoord <= maxZ;
}

bool Block::isVecInsideXYBounds(RevisionEngine::util::Vec3D* vec3d) const
{
    if (vec3d == nullptr)
    {
        return false;
    }
    return vec3d->xCoord >= minX && vec3d->xCoord <= maxX && vec3d->yCoord >= minY && vec3d->yCoord <= maxY;
}

} // namespace RevisionEngine

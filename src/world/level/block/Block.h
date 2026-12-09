#pragma once

#include "world/level/material/Material.h"
#include "world/level/block/StepSound.h"

#include <array>
#include <string>
#include <vector>

namespace RevisionEngine::util
{
class AxisAlignedBB;
class MovingObjectPosition;
class Random;
class Vec3D;
}

namespace RevisionEngine
{
class EntityLiving;
class ItemStack;
}

namespace RevisionEngine
{

class Block;
class BlockCoral;
class BlockGrass;
class BlockLeaves;
class BlockTallGrass;
class BlockDeadBush;
class BlockPistonExtension;
class BlockPistonMoving;
class BlockFlower;
class BlockFire;
class BlockPortal;
class BlockMycelium;
class Entity;
class EntityPlayer;
class IBlockAccess;
class World;

class Block
{
public:
    static StepSound* soundPowderFootstep;
    static StepSound* soundWoodFootstep;
    static StepSound* soundGravelFootstep;
    static StepSound* soundGrassFootstep;
    static StepSound* soundStoneFootstep;
    static StepSound* soundMetalFootstep;
    static StepSound* soundGlassFootstep;
    static StepSound* soundClothFootstep;
    static StepSound* soundSandFootstep;
    static std::array<Block*, 256> blocksList;
    static std::array<bool, 256> tickOnLoad;
    static std::array<bool, 256> opaqueCubeLookup;
    static std::array<bool, 256> isBlockContainer;
    static std::array<int, 256> lightOpacity;
    static std::array<bool, 256> lightOpacitySet;
    static std::array<bool, 256> canBlockGrass;
    static std::array<int, 256> lightValue;
    static std::array<bool, 256> requiresSelfNotify;
    static std::array<bool, 256> useNeighborBrightness;

    static Block* stone;
    static BlockGrass* grass;
    static Block* dirt;
    static Block* cobblestone;
    static Block* planks;
    static Block* sapling;
    static Block* bedrock;
    static Block* waterMoving;
    static Block* waterStill;
    static Block* lavaMoving;
    static Block* lavaStill;
    static Block* sand;
    static Block* gravel;
    static Block* oreGold;
    static Block* oreIron;
    static Block* oreCoal;
    static Block* wood;
    static BlockLeaves* leaves;
    static Block* sponge;
    static Block* glass;
    static Block* oreLapis;
    static Block* blockLapis;
    static Block* dispenser;
    static Block* sandStone;
    static Block* music;
    static Block* bed;
    static Block* railPowered;
    static Block* railDetector;
    static Block* pistonStickyBase;
    static Block* web;
    static BlockTallGrass* tallGrass;
    static BlockDeadBush* deadBush;
    static Block* pistonBase;
    static BlockPistonExtension* pistonExtension;
    static Block* cloth;
    static BlockPistonMoving* pistonMoving;
    static BlockFlower* plantYellow;
    static BlockFlower* plantRed;
    static BlockFlower* mushroomBrown;
    static BlockFlower* mushroomRed;
    static Block* blockGold;
    static Block* blockSteel;
    static Block* stairDouble;
    static Block* stairSingle;
    static Block* woodDoubleSlab;
    static Block* woodSingleSlab;
    static Block* woodenButton;
    static Block* brick;
    static Block* tnt;
    static Block* bookShelf;
    static Block* cobblestoneMossy;
    static Block* obsidian;
    static Block* torchWood;
    static BlockFire* fire;
    static Block* mobSpawner;
    static Block* stairCompactPlanks;
    static Block* chest;
    static Block* redstoneWire;
    static Block* oreDiamond;
    static Block* blockDiamond;
    static Block* workbench;
    static Block* crops;
    static Block* tilledField;
    static Block* stoneOvenIdle;
    static Block* stoneOvenActive;
    static Block* signPost;
    static Block* doorWood;
    static Block* ladder;
    static Block* rail;
    static Block* stairCompactCobblestone;
    static Block* signWall;
    static Block* lever;
    static Block* pressurePlateStone;
    static Block* doorSteel;
    static Block* pressurePlatePlanks;
    static Block* oreRedstone;
    static Block* oreRedstoneGlowing;
    static Block* torchRedstoneIdle;
    static Block* torchRedstoneActive;
    static Block* button;
    static Block* snow;
    static Block* ice;
    static Block* blockSnow;
    static Block* cactus;
    static Block* blockClay;
    static Block* reed;
    static Block* jukebox;
    static Block* fence;
    static Block* pumpkin;
    static Block* netherrack;
    static Block* slowSand;
    static Block* glowStone;
    static BlockPortal* portal;
    static Block* pumpkinLantern;
    static Block* cake;
    static Block* redstoneRepeaterIdle;
    static Block* redstoneRepeaterActive;
    static Block* lockedChest;
    static Block* trapdoor;
    static Block* silverfish;
    static Block* stoneBrick;
    static Block* mushroomCapBrown;
    static Block* mushroomCapRed;
    static Block* fenceIron;
    static Block* thinGlass;
    static Block* melon;
    static Block* pumpkinStem;
    static Block* melonStem;
    static Block* vine;
    static Block* fenceGate;
    static Block* stairsBrick;
    static Block* stairsStoneBrickSmooth;
    static BlockMycelium* mycelium;
    static Block* waterlily;
    static Block* netherBrick;
    static Block* netherFence;
    static Block* stairsNetherBrick;
    static Block* netherStalk;
    static Block* enchantmentTable;
    static Block* brewingStand;
    static Block* cauldron;
    static Block* endPortal;
    static Block* endPortalFrame;
    static Block* whiteStone;
    static Block* dragonEgg;

    static Block* stairsSandStone;
    static Block* stairsWoodSpruce;
    static Block* stairsWoodBirch;

    static Block* stonecutterBench;
    static Block* glowingObsidian;
    static Block* netherReactor;
    static Block* info_updateGame1;
    static Block* info_updateGame2;
    static Block* grass_carried;
    static Block* leaves_carried;
    static Block* info_reserved6;
    static BlockCoral* coral;

    // Keeps unknown block IDs loadable by substituting an update block.
    static int transformToValidBlockId(int blockId, int x, int y, int z);

    virtual ~Block() = default;

    virtual bool renderAsNormalBlock();
    virtual int getRenderType();
    virtual float getHardness();
    virtual int getBlockTextureFromSideAndMetadata(int i, int j);
    virtual int getBlockTextureFromSide(int i);
    virtual bool isOpaqueCube();
    virtual bool canCollideCheck(int i, bool flag);
    virtual bool isCollidable();
    virtual int tickRate();
    virtual int quantityDropped(RevisionEngine::util::Random& random);
    virtual int idDropped(int i, RevisionEngine::util::Random& random, int j);
    virtual int getRenderBlockPass();
    virtual int getBlockColor();
    virtual int getRenderColor(int i);
    virtual int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k);
    virtual float getAmbientOcclusionLightValue(IBlockAccess* iblockaccess, int i, int j, int k);
    virtual int getMixedBrightnessForBlock(IBlockAccess* iblockaccess, int i, int j, int k);
    virtual float getBlockBrightness(IBlockAccess* iblockaccess, int i, int j, int k);
    virtual bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l);
    virtual bool getIsBlockSolid(IBlockAccess* iblockaccess, int i, int j, int k, int l);
    virtual int getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l);
    virtual bool canProvidePower();
    virtual void setBlockBoundsForItemRender();
    virtual int quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random);
    virtual bool getEnableStats();
    virtual int getMobilityFlag();

    virtual RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k);
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k);
    virtual RevisionEngine::util::MovingObjectPosition* collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1);
    virtual void onEntityWalking(World* world, int i, int j, int k, Entity* entity);
    virtual void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity);
    virtual void func_43001_a(World* world, int i, int j, int k, Entity* entity, float f);
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k);
    virtual void onBlockAdded(World* world, int i, int j, int k);
    virtual void onBlockRemoval(World* world, int i, int j, int k);
    virtual void onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l);
    virtual void onBlockDestroyedByExplosion(World* world, int i, int j, int k);
    virtual float getExplosionResistance(Entity* entity);
    virtual float blockStrength(EntityPlayer* entityplayer);
    virtual bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer);
    virtual void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer);
    virtual void harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l);
    virtual void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1);
    virtual void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random);
    virtual void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random);
    virtual void velocityToAddToEntity(World* world, int i, int j, int k, Entity* entity, RevisionEngine::util::Vec3D* vec3d);
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k);
    virtual bool canPlaceBlockOnSide(World* world, int i, int j, int k, int l);
    virtual bool canBlockStay(World* world, int i, int j, int k);
    virtual void onBlockPlaced(World* world, int i, int j, int k, int l);
    virtual void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving);
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l);
    virtual bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l);
    virtual bool isPoweringTo(World* world, int i, int j, int k, int l);
    virtual void powerBlock(World* world, int i, int j, int k, int l, int i1);
    virtual void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist);

    static void initializeBlocks();
    void dropBlockAsItem(World* world, int i, int j, int k, int l, int i1);
    void setBlockBounds(float f, float f1, float f2, float f3, float f4, float f5);
    std::string translateBlockName();
    std::string getBlockName();

    Block* setBlockName(const std::string& s);

    int blockIndexInTexture;
    const int blockID;
    double minX;
    double minY;
    double minZ;
    double maxX;
    double maxY;
    double maxZ;
    StepSound* stepSound;
    float blockParticleGravity;
    Material* const blockMaterial;
    float slipperiness;
    float blockHardness;
    float blockResistance;

protected:
    Block(int i, Material* material);
    Block(int i, int j, Material* material);

    Block* setRequiresSelfNotify();
    virtual void initializeBlock();
    Block* setStepSound(StepSound* stepsound);
    Block* setLightOpacity(int i);
    Block* setLightValue(float f);
    Block* setResistance(float f);
    Block* setHardness(float f);
    Block* setBlockUnbreakable();
    Block* setTickOnLoad(bool flag);
    virtual int damageDropped(int i);
    Block* disableStats();
    virtual ItemStack* createStackedBlock(int i);
    void dropBlockAsItem_do(World* world, int i, int j, int k, ItemStack* itemstack);
    void dropXpOnBlockBreak(World* world, int i, int j, int k, int l);

private:
    bool isVecInsideYZBounds(RevisionEngine::util::Vec3D* vec3d) const;
    bool isVecInsideXZBounds(RevisionEngine::util::Vec3D* vec3d) const;
    bool isVecInsideXYBounds(RevisionEngine::util::Vec3D* vec3d) const;

protected:
    bool blockConstructorCalled;
    bool enableStats;

private:
    std::string blockName;
};

} // namespace RevisionEngine

#pragma once

#include <array>

namespace RevisionEngine
{

class Block;
class IBlockAccess;
class World;
class Material;
class BlockRail;
class BlockFence;
class BlockPane;
class BlockFenceGate;
class BlockCauldron;
class BlockBrewingStand;
class BlockDragonEgg;

// standard block cube (with per-vertex ambient occlusion), fluids, crossed
// squares (plants) and stairs into the global Tessellator.
class RenderBlocks
{
public:
    RenderBlocks(IBlockAccess* iblockaccess);
    RenderBlocks();

    void clearOverrideBlockTexture();
    void setOverrideBlockTexture(int i);
    void setRenderBounds(double d, double d1, double d2, double d3, double d4, double d5);
    void setRenderBoundsFromBlock(Block* block);
    void overrideBlockBounds(double d, double d1, double d2, double d3, double d4, double d5);
    void unlockBlockBounds();
    void renderBlockUsingTexture(Block* block, int i, int j, int k, int l);
    void renderBlockAllFaces(Block* block, int i, int j, int k);
    void renderPistonBaseAllFaces(Block* block, int i, int j, int k);
    void renderPistonExtensionAllFaces(Block* block, int i, int j, int k, bool flag);
    bool renderLightOnBlock(int i, int j, int k, int l);
    bool renderBlockByRenderType(Block* block, int i, int j, int k);
    bool renderCrossedSquares(Block* block, int i, int j, int k);
    void drawCrossedSquares(Block* block, int i, double d, double d1, double d2);
    bool renderBlockStairs(Block* block, int i, int j, int k);
    bool renderBlockFluids(Block* block, int i, int j, int k);
    bool renderStandardBlock(Block* block, int i, int j, int k);
    bool renderStandardBlockWithAmbientOcclusion(Block* block, int i, int j, int k, float f, float f1, float f2);
    bool renderBlockMaximumAmbientOcclusion(Block* block, int i, int j, int k, float f, float f1, float f2);
    bool renderStandardBlockWithColorMultiplier(Block* block, int i, int j, int k, float f, float f1, float f2);
    static bool renderItemIn3d(int i);
    void renderBlockAsItem(Block* block, int i, float f, float fAlpha = 1.0f);
    void renderBlockFallingSand(Block* block, World* world, int i, int j, int k);
    void renderTorchAtAngle(Block* block, double d, double d1, double d2, double d3, double d4);
    void renderBlockStemSmall(Block* block, int i, double d, double d1, double d2, double d3);
    void renderBlockCropsImpl(Block* block, int i, double d, double d1, double d2);
    void renderBottomFace(Block* block, double d, double d1, double d2, int i);
    void renderTopFace(Block* block, double d, double d1, double d2, int i);
    void renderEastFace(Block* block, double d, double d1, double d2, int i);
    void renderWestFace(Block* block, double d, double d1, double d2, int i);
    void renderNorthFace(Block* block, double d, double d1, double d2, int i);
    void renderSouthFace(Block* block, double d, double d1, double d2, int i);

    bool renderBlockTorch(Block* block, int i, int j, int k);
    bool renderBlockFire(Block* block, int i, int j, int k);
    bool renderBlockRedstoneWire(Block* block, int i, int j, int k);
    bool renderBlockCrops(Block* block, int i, int j, int k);
    bool renderBlockDoor(Block* block, int i, int j, int k);
    bool renderBlockLadder(Block* block, int i, int j, int k);
    bool renderBlockMinecartTrack(BlockRail* blockrail, int i, int j, int k);
    bool renderBlockStem(Block* block, int i, int j, int k);
    bool renderBlockLilyPad(Block* block, int i, int j, int k);
    bool renderBlockDragonEgg(BlockDragonEgg* blockdragonegg, int i, int j, int k);
    bool renderBlockFence(BlockFence* blockfence, int i, int j, int k);
    bool renderBlockLever(Block* block, int i, int j, int k);
    bool renderBlockCactus(Block* block, int i, int j, int k);
    bool renderBlockCactusImpl(Block* block, int i, int j, int k, float f, float f1, float f2);
    bool renderBlockPane(BlockPane* blockpane, int i, int j, int k);
    bool renderBlockVine(Block* block, int i, int j, int k);
    bool renderBlockFenceGate(BlockFenceGate* blockfencegate, int i, int j, int k);
    void renderBlockStemBig(Block* block, int i, int j, double d, double d1, double d2, double d3);

    IBlockAccess* blockAccess;
    static bool fancyGrass;
    bool useInventoryTint;
    bool glintOverride;
    bool consoleItemShade;
    int consoleTopColor;
    int consoleBlockColor;
    bool consoleGrassOverlay;
    bool pocketHeldGrass;
    std::array<bool, 256> catchesLight;

    double renderMinX;
    double renderMaxX;
    double renderMinY;
    double renderMaxY;
    double renderMinZ;
    double renderMaxZ;
    bool lockBlockBounds;
    bool partialRenderBounds;
    Block* renderBlock;

    double effMinX() const;

    bool updatePartialRenderBounds();
    double effMaxX() const;
    double effMinY() const;
    double effMaxY() const;
    double effMinZ() const;
    double effMaxZ() const;

private:
    void applyConsoleFaceShade(float normalY, bool topFace);
    bool renderPistonBase(Block* block, int i, int j, int k, bool flag);
    void renderPistonRodUD(double d, double d1, double d2, double d3, double d4, double d5, float f, double d6);
    void renderPistonRodSN(double d, double d1, double d2, double d3, double d4, double d5, float f, double d6);
    void renderPistonRodEW(double d, double d1, double d2, double d3, double d4, double d5, float f, double d6);
    bool renderPistonExtension(Block* block, int i, int j, int k, bool flag);
    float getFluidHeight(int i, int j, int k, Material* material);
    int getAoBrightness(int i, int j, int k, int l);
    int mixAoBrightness(int i, int j, int k, int l, double d, double d1, double d2, double d3);
    bool renderBlockBed(Block* block, int i, int j, int k);
    bool renderBlockRepeater(Block* block, int i, int j, int k);
    bool renderBlockCauldron(BlockCauldron* blockcauldron, int i, int j, int k);
    bool renderBlockBrewingStand(BlockBrewingStand* blockbrewingstand, int i, int j, int k);
    bool renderBlockEndPortalFrame(Block* block, int i, int j, int k);

    int overrideBlockTexture;
    bool flipTexture;
    bool renderAllFaces;
    int uvRotateEast;
    int uvRotateWest;
    int uvRotateSouth;
    int uvRotateNorth;
    int uvRotateTop;
    int uvRotateBottom;
    bool enableAO;
    float lightValueOwn;
    float aoLightValueXNeg;
    float aoLightValueYNeg;
    float aoLightValueZNeg;
    float aoLightValueXPos;
    float aoLightValueYPos;
    float aoLightValueZPos;
    float aoLightValueScratchXYZNNN;
    float aoLightValueScratchXYNN;
    float aoLightValueScratchXYZNNP;
    float aoLightValueScratchYZNN;
    float aoLightValueScratchYZNP;
    float aoLightValueScratchXYZPNN;
    float aoLightValueScratchXYPN;
    float aoLightValueScratchXYZPNP;
    float aoLightValueScratchXYZNPN;
    float aoLightValueScratchXYNP;
    float aoLightValueScratchXYZNPP;
    float aoLightValueScratchYZPN;
    float aoLightValueScratchXYZPPN;
    float aoLightValueScratchXYPP;
    float aoLightValueScratchYZPP;
    float aoLightValueScratchXYZPPP;
    float aoLightValueScratchXZNN;
    float aoLightValueScratchXZPN;
    float aoLightValueScratchXZNP;
    float aoLightValueScratchXZPP;
    int aoBrightnessXYZNNN;
    int aoBrightnessXYNN;
    int aoBrightnessXYZNNP;
    int aoBrightnessYZNN;
    int aoBrightnessYZNP;
    int aoBrightnessXYZPNN;
    int aoBrightnessXYPN;
    int aoBrightnessXYZPNP;
    int aoBrightnessXYZNPN;
    int aoBrightnessXYNP;
    int aoBrightnessXYZNPP;
    int aoBrightnessYZPN;
    int aoBrightnessXYZPPN;
    int aoBrightnessXYPP;
    int aoBrightnessYZPP;
    int aoBrightnessXYZPPP;
    int aoBrightnessXZNN;
    int aoBrightnessXZPN;
    int aoBrightnessXZNP;
    int aoBrightnessXZPP;
    int aoType;
    int brightnessTopLeft;
    int brightnessBottomLeft;
    int brightnessBottomRight;
    int brightnessTopRight;
    float colorRedTopLeft;
    float colorRedBottomLeft;
    float colorRedBottomRight;
    float colorRedTopRight;
    float colorGreenTopLeft;
    float colorGreenBottomLeft;
    float colorGreenBottomRight;
    float colorGreenTopRight;
    float colorBlueTopLeft;
    float colorBlueBottomLeft;
    float colorBlueBottomRight;
    float colorBlueTopRight;
    bool aoGrassXYZCPN;
    bool aoGrassXYZPPC;
    bool aoGrassXYZNPC;
    bool aoGrassXYZCPP;
    bool aoGrassXYZNCN;
    bool aoGrassXYZPCP;
    bool aoGrassXYZNCP;
    bool aoGrassXYZPCN;
    bool aoGrassXYZCNN;
    bool aoGrassXYZPNC;
    bool aoGrassXYZNNC;
    bool aoGrassXYZCNP;
};

} // namespace RevisionEngine


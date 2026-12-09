#pragma once

namespace RevisionEngine
{

class Material;
class TileEntity;
class WorldChunkManager;

// Read-only block and light access used by renderers and generators.
class IBlockAccess
{
public:
    virtual ~IBlockAccess() = default;

    virtual int getBlockId(int i, int j, int k) = 0;
    virtual TileEntity* getBlockTileEntity(int i, int j, int k) = 0;
    virtual int getLightBrightnessForSkyBlocks(int i, int j, int k, int l) = 0;
    virtual float getBrightness(int i, int j, int k, int l) = 0;
    virtual float getLightBrightness(int i, int j, int k) = 0;
    virtual int getBlockMetadata(int i, int j, int k) = 0;
    virtual Material* getBlockMaterial(int i, int j, int k) = 0;
    virtual bool isBlockOpaqueCube(int i, int j, int k) = 0;
    virtual bool isBlockNormalCube(int i, int j, int k) = 0;
    virtual bool isAirBlock(int i, int j, int k) = 0;
    virtual WorldChunkManager* getWorldChunkManager() = 0;
    virtual int getWorldHeight() = 0;
};

} // namespace RevisionEngine

#include "world/level/block/RailLogic.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockRail.h"
#include "world/level/World.h"

#include <cstddef>
#include <cstdint>

namespace RevisionEngine
{

RailLogic::RailLogic(BlockRail* blockrail, World* world, int i, int j, int k) : rail(blockrail), isPoweredRail(BlockRail::isPoweredBlockRail(static_cast<BlockRail*>(Block::blocksList[world->getBlockId(i, j, k)])))
{
    worldObj = world;
    trackX = i;
    trackY = j;
    trackZ = k;
    int l = world->getBlockId(i, j, k);
    int i1 = world->getBlockMetadata(i, j, k);
    if (BlockRail::isPoweredBlockRail(static_cast<BlockRail*>(Block::blocksList[l])))
    {
        i1 &= -9;
    }
    setConnections(i1);
}

void RailLogic::setConnections(int i)
{
    connectedTracks.clear();
    if (i == 0)
    {
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ - 1));
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ + 1));
    }
    else if (i == 1)
    {
        connectedTracks.push_back(new ChunkPosition(trackX - 1, trackY, trackZ));
        connectedTracks.push_back(new ChunkPosition(trackX + 1, trackY, trackZ));
    }
    else if (i == 2)
    {
        connectedTracks.push_back(new ChunkPosition(trackX - 1, trackY, trackZ));
        connectedTracks.push_back(new ChunkPosition(trackX + 1, trackY + 1, trackZ));
    }
    else if (i == 3)
    {
        connectedTracks.push_back(new ChunkPosition(trackX - 1, trackY + 1, trackZ));
        connectedTracks.push_back(new ChunkPosition(trackX + 1, trackY, trackZ));
    }
    else if (i == 4)
    {
        connectedTracks.push_back(new ChunkPosition(trackX, trackY + 1, trackZ - 1));
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ + 1));
    }
    else if (i == 5)
    {
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ - 1));
        connectedTracks.push_back(new ChunkPosition(trackX, trackY + 1, trackZ + 1));
    }
    else if (i == 6)
    {
        connectedTracks.push_back(new ChunkPosition(trackX + 1, trackY, trackZ));
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ + 1));
    }
    else if (i == 7)
    {
        connectedTracks.push_back(new ChunkPosition(trackX - 1, trackY, trackZ));
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ + 1));
    }
    else if (i == 8)
    {
        connectedTracks.push_back(new ChunkPosition(trackX - 1, trackY, trackZ));
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ - 1));
    }
    else if (i == 9)
    {
        connectedTracks.push_back(new ChunkPosition(trackX + 1, trackY, trackZ));
        connectedTracks.push_back(new ChunkPosition(trackX, trackY, trackZ - 1));
    }
}

void RailLogic::refreshConnectedTracks()
{
    for (int i = 0; i < (int)connectedTracks.size(); i++)
    {
        RailLogic* raillogic = getMinecartTrackLogic(*connectedTracks[i]);
        if (raillogic == nullptr || !raillogic->isConnectedTo(this))
        {
            connectedTracks.erase(connectedTracks.begin() + i);
            i--;
        }
        else
        {
            connectedTracks[i] = new ChunkPosition(raillogic->trackX, raillogic->trackY, raillogic->trackZ);
        }
    }
}

bool RailLogic::isMinecartTrack(int i, int j, int k)
{
    if (BlockRail::isRailBlockAt(worldObj, i, j, k))
    {
        return true;
    }
    if (BlockRail::isRailBlockAt(worldObj, i, j + 1, k))
    {
        return true;
    }
    return BlockRail::isRailBlockAt(worldObj, i, j - 1, k);
}

RailLogic* RailLogic::getMinecartTrackLogic(const ChunkPosition& chunkposition)
{
    if (BlockRail::isRailBlockAt(worldObj, chunkposition.x, chunkposition.y, chunkposition.z))
    {
        return new RailLogic(rail, worldObj, chunkposition.x, chunkposition.y, chunkposition.z);
    }
    if (BlockRail::isRailBlockAt(worldObj, chunkposition.x, chunkposition.y + 1, chunkposition.z))
    {
        return new RailLogic(rail, worldObj, chunkposition.x, chunkposition.y + 1, chunkposition.z);
    }
    if (BlockRail::isRailBlockAt(worldObj, chunkposition.x, chunkposition.y - 1, chunkposition.z))
    {
        return new RailLogic(rail, worldObj, chunkposition.x, chunkposition.y - 1, chunkposition.z);
    }
    else
    {
        return nullptr;
    }
}

bool RailLogic::isConnectedTo(RailLogic* raillogic)
{
    for (int i = 0; i < (int)connectedTracks.size(); i++)
    {
        ChunkPosition* chunkposition = connectedTracks[i];
        if (chunkposition->x == raillogic->trackX && chunkposition->z == raillogic->trackZ)
        {
            return true;
        }
    }
    return false;
}

bool RailLogic::isInTrack(int i, int j, int k)
{
    (void)j;
    for (int l = 0; l < (int)connectedTracks.size(); l++)
    {
        ChunkPosition* chunkposition = connectedTracks[l];
        if (chunkposition->x == i && chunkposition->z == k)
        {
            return true;
        }
    }
    return false;
}

int RailLogic::getAdjacentTracks()
{
    int i = 0;
    if (isMinecartTrack(trackX, trackY, trackZ - 1))
    {
        i++;
    }
    if (isMinecartTrack(trackX, trackY, trackZ + 1))
    {
        i++;
    }
    if (isMinecartTrack(trackX - 1, trackY, trackZ))
    {
        i++;
    }
    if (isMinecartTrack(trackX + 1, trackY, trackZ))
    {
        i++;
    }
    return i;
}

bool RailLogic::canConnectTo(RailLogic* raillogic)
{
    if (isConnectedTo(raillogic))
    {
        return true;
    }
    if (connectedTracks.size() == 2)
    {
        return false;
    }
    if (connectedTracks.size() == 0)
    {
        return true;
    }
    ChunkPosition* chunkposition = connectedTracks[0];
    return raillogic->trackY != trackY || chunkposition->y != trackY ? true : true;
}

void RailLogic::connectToNeighbor(RailLogic* raillogic)
{
    connectedTracks.push_back(new ChunkPosition(raillogic->trackX, raillogic->trackY, raillogic->trackZ));
    bool flag = isInTrack(trackX, trackY, trackZ - 1);
    bool flag1 = isInTrack(trackX, trackY, trackZ + 1);
    bool flag2 = isInTrack(trackX - 1, trackY, trackZ);
    bool flag3 = isInTrack(trackX + 1, trackY, trackZ);
    int8_t byte0 = -1;
    if (flag || flag1)
    {
        byte0 = 0;
    }
    if (flag2 || flag3)
    {
        byte0 = 1;
    }
    if (!isPoweredRail)
    {
        if (flag1 && flag3 && !flag && !flag2)
        {
            byte0 = 6;
        }
        if (flag1 && flag2 && !flag && !flag3)
        {
            byte0 = 7;
        }
        if (flag && flag2 && !flag1 && !flag3)
        {
            byte0 = 8;
        }
        if (flag && flag3 && !flag1 && !flag2)
        {
            byte0 = 9;
        }
    }
    if (byte0 == 0)
    {
        if (BlockRail::isRailBlockAt(worldObj, trackX, trackY + 1, trackZ - 1))
        {
            byte0 = 4;
        }
        if (BlockRail::isRailBlockAt(worldObj, trackX, trackY + 1, trackZ + 1))
        {
            byte0 = 5;
        }
    }
    if (byte0 == 1)
    {
        if (BlockRail::isRailBlockAt(worldObj, trackX + 1, trackY + 1, trackZ))
        {
            byte0 = 2;
        }
        if (BlockRail::isRailBlockAt(worldObj, trackX - 1, trackY + 1, trackZ))
        {
            byte0 = 3;
        }
    }
    if (byte0 < 0)
    {
        byte0 = 0;
    }
    int i = byte0;
    if (isPoweredRail)
    {
        i = worldObj->getBlockMetadata(trackX, trackY, trackZ) & 8 | byte0;
    }
    worldObj->setBlockMetadataWithNotify(trackX, trackY, trackZ, i);
}

bool RailLogic::canConnectFrom(int i, int j, int k)
{
    RailLogic* raillogic = getMinecartTrackLogic(ChunkPosition(i, j, k));
    if (raillogic == nullptr)
    {
        return false;
    }
    else
    {
        raillogic->refreshConnectedTracks();
        return raillogic->canConnectTo(this);
    }
}

void RailLogic::refreshTrackShape(bool flag, bool flag1)
{
    bool flag2 = canConnectFrom(trackX, trackY, trackZ - 1);
    bool flag3 = canConnectFrom(trackX, trackY, trackZ + 1);
    bool flag4 = canConnectFrom(trackX - 1, trackY, trackZ);
    bool flag5 = canConnectFrom(trackX + 1, trackY, trackZ);
    int8_t byte0 = -1;
    if ((flag2 || flag3) && !flag4 && !flag5)
    {
        byte0 = 0;
    }
    if ((flag4 || flag5) && !flag2 && !flag3)
    {
        byte0 = 1;
    }
    if (!isPoweredRail)
    {
        if (flag3 && flag5 && !flag2 && !flag4)
        {
            byte0 = 6;
        }
        if (flag3 && flag4 && !flag2 && !flag5)
        {
            byte0 = 7;
        }
        if (flag2 && flag4 && !flag3 && !flag5)
        {
            byte0 = 8;
        }
        if (flag2 && flag5 && !flag3 && !flag4)
        {
            byte0 = 9;
        }
    }
    if (byte0 == -1)
    {
        if (flag2 || flag3)
        {
            byte0 = 0;
        }
        if (flag4 || flag5)
        {
            byte0 = 1;
        }
        if (!isPoweredRail)
        {
            if (flag)
            {
                if (flag3 && flag5)
                {
                    byte0 = 6;
                }
                if (flag4 && flag3)
                {
                    byte0 = 7;
                }
                if (flag5 && flag2)
                {
                    byte0 = 9;
                }
                if (flag2 && flag4)
                {
                    byte0 = 8;
                }
            }
            else
            {
                if (flag2 && flag4)
                {
                    byte0 = 8;
                }
                if (flag5 && flag2)
                {
                    byte0 = 9;
                }
                if (flag4 && flag3)
                {
                    byte0 = 7;
                }
                if (flag3 && flag5)
                {
                    byte0 = 6;
                }
            }
        }
    }
    if (byte0 == 0)
    {
        if (BlockRail::isRailBlockAt(worldObj, trackX, trackY + 1, trackZ - 1))
        {
            byte0 = 4;
        }
        if (BlockRail::isRailBlockAt(worldObj, trackX, trackY + 1, trackZ + 1))
        {
            byte0 = 5;
        }
    }
    if (byte0 == 1)
    {
        if (BlockRail::isRailBlockAt(worldObj, trackX + 1, trackY + 1, trackZ))
        {
            byte0 = 2;
        }
        if (BlockRail::isRailBlockAt(worldObj, trackX - 1, trackY + 1, trackZ))
        {
            byte0 = 3;
        }
    }
    if (byte0 < 0)
    {
        byte0 = 0;
    }
    setConnections(byte0);
    int i = byte0;
    if (isPoweredRail)
    {
        i = worldObj->getBlockMetadata(trackX, trackY, trackZ) & 8 | byte0;
    }
    if (flag1 || worldObj->getBlockMetadata(trackX, trackY, trackZ) != i)
    {
        worldObj->setBlockMetadataWithNotify(trackX, trackY, trackZ, i);
        for (int j = 0; j < (int)connectedTracks.size(); j++)
        {
            RailLogic* raillogic = getMinecartTrackLogic(*connectedTracks[j]);
            if (raillogic == nullptr)
            {
                continue;
            }
            raillogic->refreshConnectedTracks();
            if (raillogic->canConnectTo(this))
            {
                raillogic->connectToNeighbor(this);
            }
        }
    }
}

int RailLogic::getNAdjacentTracks(RailLogic* raillogic)
{
    return raillogic->getAdjacentTracks();
}

} // namespace RevisionEngine

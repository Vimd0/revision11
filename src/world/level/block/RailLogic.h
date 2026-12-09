#pragma once

#include "world/level/chunk/ChunkPosition.h"

#include <vector>

namespace RevisionEngine
{

class World;
class BlockRail;

// Rail connection and curve logic.
class RailLogic
{
public:
    RailLogic(BlockRail* blockrail, World* world, int i, int j, int k);

    BlockRail* rail;
    void refreshTrackShape(bool flag, bool flag1);
    static int getNAdjacentTracks(RailLogic* raillogic);

private:
    void setConnections(int i);
    void refreshConnectedTracks();
    bool isMinecartTrack(int i, int j, int k);
    RailLogic* getMinecartTrackLogic(const ChunkPosition& chunkposition);
    bool isConnectedTo(RailLogic* raillogic);
    bool isInTrack(int i, int j, int k);
    int getAdjacentTracks();
    bool canConnectTo(RailLogic* raillogic);
    void connectToNeighbor(RailLogic* raillogic);
    bool canConnectFrom(int i, int j, int k);

    World* worldObj;
    int trackX;
    int trackY;
    int trackZ;
    const bool isPoweredRail;
    std::vector<ChunkPosition*> connectedTracks;
};

} // namespace RevisionEngine

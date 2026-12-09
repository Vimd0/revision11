#pragma once

namespace RevisionEngine
{

class WorldClient;

// Pending block update received from a server.
class WorldBlockPositionType
{
public:
    WorldBlockPositionType(WorldClient* worldclient, int i, int j, int k, int l, int i1) : worldClient(worldclient), posX(i), posY(j), posZ(k), acceptCountdown(80), blockID(l), metadata(i1)
    {
    }

    WorldClient* worldClient;
    int posX;
    int posY;
    int posZ;
    int acceptCountdown;
    int blockID;
    int metadata;
};

} // namespace RevisionEngine


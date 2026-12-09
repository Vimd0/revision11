#pragma once

#include <string>
#include <unordered_map>

#include "client/renderer/tileentity/TileEntitySpecialRenderer.h"

namespace RevisionEngine
{

class Entity;
class TileEntity;
class TileEntityMobSpawner;

// Draws the spinning mob model inside a monster spawner.
class TileEntityMobSpawnerRenderer : public TileEntitySpecialRenderer
{
public:
    TileEntityMobSpawnerRenderer();

    void renderTileEntityMobSpawner(TileEntityMobSpawner* tileentitymobspawner, double d, double d1, double d2, float f);
    void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f) override;

private:
    std::unordered_map<std::string, Entity*> entityHashMap;
};

} // namespace RevisionEngine
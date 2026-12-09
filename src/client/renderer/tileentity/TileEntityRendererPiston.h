#pragma once

#include "client/renderer/tileentity/TileEntitySpecialRenderer.h"

namespace RevisionEngine
{

class RenderBlocks;
class TileEntity;
class TileEntityPiston;
class World;

class TileEntityRendererPiston : public TileEntitySpecialRenderer
{
public:
    TileEntityRendererPiston();

    void func_31070_a(TileEntityPiston* tileentitypiston, double d, double d1, double d2, float f);
    void func_31069_a(World* world) override;
    void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f) override;

private:
    RenderBlocks* field_31071_b;
};

} // namespace RevisionEngine


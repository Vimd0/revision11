#pragma once

#include "client/renderer/tileentity/TileEntitySpecialRenderer.h"

namespace RevisionEngine
{

class SignModel;
class TileEntity;
class TileEntitySign;

class TileEntitySignRenderer : public TileEntitySpecialRenderer
{
public:
    TileEntitySignRenderer();

    void renderTileEntitySignAt(TileEntitySign* tileentitysign, double d, double d1, double d2, float f);
    void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f) override;

private:
    SignModel* signModel;
};

} // namespace RevisionEngine


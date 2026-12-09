#pragma once

#include "client/renderer/tileentity/TileEntitySpecialRenderer.h"
#include "platform/GLTypes.h"

namespace RevisionEngine
{

class TileEntity;
class TileEntityEndPortal;

// Draws the scrolling layers of the end portal.
class RenderEndPortal : public TileEntitySpecialRenderer
{
public:
    RenderEndPortal();

    void func_40446_a(TileEntityEndPortal* tileentityendportal, double d, double d1, double d2, float f);
    void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f) override;

private:
    RevisionEngine::platform::GLFloatBuffer& func_40447_a(float f, float f1, float f2, float f3);

    RevisionEngine::platform::GLFloatBuffer field_40448_a;
};

} // namespace RevisionEngine


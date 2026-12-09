#pragma once

#include <string>

namespace RevisionEngine
{

class FontRenderer;
class RenderEngine;
class TileEntity;
class TileEntityRenderer;
class World;

// Base class for renderers of tile entities that need their own drawing pass.
class TileEntitySpecialRenderer
{
public:
    TileEntitySpecialRenderer();

    virtual void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f) = 0;
    void bindTextureByName(const std::string& s);
    void setTileEntityRenderer(TileEntityRenderer* tileentityrenderer);
    virtual void func_31069_a(World* world);
    FontRenderer* getFontRenderer();

protected:
    TileEntityRenderer* tileEntityRenderer;
};

} // namespace RevisionEngine


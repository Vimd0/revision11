#pragma once

#include <typeindex>
#include <unordered_map>

namespace RevisionEngine
{

class EntityLiving;
class FontRenderer;
class RenderEngine;
class TileEntity;
class TileEntitySpecialRenderer;
class World;

// Chooses the special renderer for each tile entity and draws it.
class TileEntityRenderer
{
public:
    static TileEntityRenderer* instance;
    static double staticPlayerX;
    static double staticPlayerY;
    static double staticPlayerZ;

    RenderEngine* renderEngine;
    World* worldObj;
    EntityLiving* entityLivingPlayer;
    float playerYaw;
    float playerPitch;
    double playerX;
    double playerY;
    double playerZ;

    void cacheActiveRenderInfo(World* world, RenderEngine* renderengine, FontRenderer* fontrenderer, EntityLiving* entityliving, float f);
    void func_40742_a();
    void renderTileEntity(TileEntity* tileentity, float f);
    void renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f);
    TileEntitySpecialRenderer* getSpecialRendererForClass(const std::type_index& class1);
    TileEntitySpecialRenderer* getSpecialRendererForEntity(TileEntity* tileentity);
    FontRenderer* getFontRenderer();

private:
    TileEntityRenderer();
    void func_31072_a(World* world);

    std::unordered_map<std::type_index, TileEntitySpecialRenderer*> specialRendererMap;
    FontRenderer* fontRenderer;
};

} // namespace RevisionEngine


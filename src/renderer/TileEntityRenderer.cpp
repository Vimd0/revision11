#include "renderer/TileEntityRenderer.h"

#include "platform/GL.h"
#include "entity/EntityLiving.h"
#include "renderer/FontRenderer.h"
#include "renderer/OpenGlHelper.h"
#include "renderer/RenderEnchantmentTable.h"
#include "renderer/RenderEndPortal.h"
#include "renderer/RenderEngine.h"
#include "tileentity/TileEntity.h"
#include "tileentity/TileEntityChest.h"
#include "renderer/TileEntityChestRenderer.h"
#include "tileentity/TileEntityEnchantmentTable.h"
#include "tileentity/TileEntityEndPortal.h"
#include "tileentity/TileEntityMobSpawner.h"
#include "renderer/TileEntityMobSpawnerRenderer.h"
#include "tileentity/TileEntityPiston.h"
#include "renderer/TileEntityRendererPiston.h"
#include "tileentity/TileEntitySign.h"
#include "renderer/TileEntitySignRenderer.h"
#include "renderer/TileEntitySpecialRenderer.h"
#include "world/World.h"

namespace RevisionEngine
{

TileEntityRenderer* TileEntityRenderer::instance = new TileEntityRenderer();

double TileEntityRenderer::staticPlayerX = 0.0;
double TileEntityRenderer::staticPlayerY = 0.0;
double TileEntityRenderer::staticPlayerZ = 0.0;

TileEntityRenderer::TileEntityRenderer()
{
    specialRendererMap[std::type_index(typeid(TileEntitySign))] = new TileEntitySignRenderer();
    specialRendererMap[std::type_index(typeid(TileEntityPiston))] = new TileEntityRendererPiston();
    specialRendererMap[std::type_index(typeid(TileEntityChest))] = new TileEntityChestRenderer();
    specialRendererMap[std::type_index(typeid(TileEntityEnchantmentTable))] = new RenderEnchantmentTable();
    specialRendererMap[std::type_index(typeid(TileEntityEndPortal))] = new RenderEndPortal();
    specialRendererMap[std::type_index(typeid(TileEntityMobSpawner))] = new TileEntityMobSpawnerRenderer();
    for (auto& pair : specialRendererMap)
    {
        pair.second->setTileEntityRenderer(this);
    }
}

void TileEntityRenderer::cacheActiveRenderInfo(World* world, RenderEngine* renderengine, FontRenderer* fontrenderer, EntityLiving* entityliving, float f)
{
    if (worldObj != world)
    {
        func_31072_a(world);
    }
    renderEngine = renderengine;
    entityLivingPlayer = entityliving;
    fontRenderer = fontrenderer;
    playerYaw = entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f;
    playerPitch = entityliving->prevRotationPitch + (entityliving->rotationPitch - entityliving->prevRotationPitch) * f;
    playerX = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * static_cast<double>(f);
    playerY = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f);
    playerZ = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * static_cast<double>(f);
}

void TileEntityRenderer::func_40742_a()
{
}

void TileEntityRenderer::renderTileEntity(TileEntity* tileentity, float f)
{
    if (tileentity->getDistanceFrom(playerX, playerY, playerZ) < 4096.0)
    {
        int i = worldObj->getLightBrightnessForSkyBlocks(tileentity->xCoord, tileentity->yCoord, tileentity->zCoord, 0);
        int j = i % 0x10000;
        int k = i / 0x10000;
        OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, static_cast<float>(j) / 1.0f, static_cast<float>(k) / 1.0f);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        renderTileEntityAt(tileentity, static_cast<double>(tileentity->xCoord) - staticPlayerX, static_cast<double>(tileentity->yCoord) - staticPlayerY, static_cast<double>(tileentity->zCoord) - staticPlayerZ, f);
    }
}

void TileEntityRenderer::renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f)
{
    TileEntitySpecialRenderer* tileentityspecialrenderer = getSpecialRendererForEntity(tileentity);
    if (tileentityspecialrenderer != nullptr)
    {
        tileentityspecialrenderer->renderTileEntityAt(tileentity, d, d1, d2, f);
    }
}

TileEntitySpecialRenderer* TileEntityRenderer::getSpecialRendererForClass(const std::type_index& class1)
{
    auto it = specialRendererMap.find(class1);
    TileEntitySpecialRenderer* tileentityspecialrenderer = it != specialRendererMap.end() ? it->second : nullptr;
    if (tileentityspecialrenderer == nullptr && class1 != std::type_index(typeid(TileEntity)))
    {
        specialRendererMap[class1] = nullptr;
    }
    return tileentityspecialrenderer;
}

bool TileEntityRenderer::hasSpecialRenderer(TileEntity* tileentity)
{
    return getSpecialRendererForEntity(tileentity) != nullptr;
}

TileEntitySpecialRenderer* TileEntityRenderer::getSpecialRendererForEntity(TileEntity* tileentity)
{
    if (tileentity == nullptr)
    {
        return nullptr;
    }
    return getSpecialRendererForClass(std::type_index(typeid(*tileentity)));
}

void TileEntityRenderer::func_31072_a(World* world)
{
    worldObj = world;
    for (auto& pair : specialRendererMap)
    {
        TileEntitySpecialRenderer* tileentityspecialrenderer = pair.second;
        if (tileentityspecialrenderer != nullptr)
        {
            tileentityspecialrenderer->func_31069_a(world);
        }
    }
}

FontRenderer* TileEntityRenderer::getFontRenderer()
{
    return fontRenderer;
}

} // namespace RevisionEngine


#include "client/renderer/tileentity/TileEntityMobSpawnerRenderer.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityList.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "world/level/block/entity/TileEntityMobSpawner.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

TileEntityMobSpawnerRenderer::TileEntityMobSpawnerRenderer()
{
}

void TileEntityMobSpawnerRenderer::renderTileEntityMobSpawner(TileEntityMobSpawner* tileentitymobspawner, double d, double d1, double d2, float f)
{
    glPushMatrix();
    glTranslatef(static_cast<float>(d) + 0.5f, static_cast<float>(d1), static_cast<float>(d2) + 0.5f);
    const bool lightingWasEnabled = glIsEnabled(2896) != 0;
    RenderHelper::enableStandardItemLighting(RenderManager::getInstance()->options->entityShading);
    Entity* entity = nullptr;
    std::unordered_map<std::string, Entity*>::iterator it = entityHashMap.find(tileentitymobspawner->getMobID());
    if (it != entityHashMap.end())
    {
        entity = it->second;
    }
    if (entity == nullptr)
    {
        // created without a world and bound to the tile entity's world below.
        entity = EntityList::createEntityInWorld(tileentitymobspawner->getMobID(), nullptr);
        entityHashMap[tileentitymobspawner->getMobID()] = entity;
    }
    if (entity != nullptr)
    {
        entity->setWorld(tileentitymobspawner->worldObj);
        float f1 = 0.4375f;
        glTranslatef(0.0f, 0.4f, 0.0f);
        glRotatef(static_cast<float>(tileentitymobspawner->yaw2 + (tileentitymobspawner->yaw - tileentitymobspawner->yaw2) * static_cast<double>(f)) * 10.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(-30.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.4f, 0.0f);
        glScalef(f1, f1, f1);
        entity->setLocationAndAngles(d, d1, d2, 0.0f, 0.0f);
        RenderManager::getInstance()->renderEntityWithPosYaw(entity, 0.0, 0.0, 0.0, 0.0f, f);
    }
    glPopMatrix();
    if (lightingWasEnabled)
    {
        RenderHelper::enableStandardItemLighting();
    }
    else
    {
        RenderHelper::disableStandardItemLighting();
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void TileEntityMobSpawnerRenderer::renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f)
{
    renderTileEntityMobSpawner(static_cast<TileEntityMobSpawner*>(tileentity), d, d1, d2, f);
}

} // namespace RevisionEngine
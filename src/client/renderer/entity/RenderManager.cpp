#include "client/renderer/entity/RenderManager.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/monster/EntityBlaze.h"
#include "world/entity/item/EntityBoat.h"
#include "world/entity/item/EntityCamera.h"
#include "world/entity/monster/EntityCaveSpider.h"
#include "world/entity/animal/EntityChicken.h"
#include "world/entity/animal/EntityCow.h"
#include "world/entity/monster/EntityCreeper.h"
#include "world/entity/monster/EntityDragon.h"
#include "world/entity/projectile/EntityDragonFireball.h"
#include "world/entity/projectile/EntityEgg.h"
#include "world/entity/EntityEnderCrystal.h"
#include "world/entity/projectile/EntityEnderEye.h"
#include "world/entity/projectile/EntityEnderPearl.h"
#include "world/entity/projectile/EntityExpBottle.h"
#include "world/entity/monster/EntityEnderman.h"
#include "world/entity/item/EntityFallingSand.h"
#include "world/entity/projectile/EntityFireball.h"
#include "world/entity/projectile/EntityFishHook.h"
#include "world/entity/monster/EntityGhast.h"
#include "world/entity/monster/EntityGiantZombie.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityItemFrame.h"
#include "world/entity/EntityLightningBolt.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntityMagmaCube.h"
#include "world/entity/item/EntityMinecart.h"
#include "world/entity/animal/EntityMooshroom.h"
#include "world/entity/EntityPainting.h"
#include "world/entity/animal/EntityPig.h"
#include "world/entity/monster/EntityPigZombie.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/EntityPlayerSP.h"
#include "world/entity/projectile/EntityPotion.h"
#include "world/entity/animal/EntitySheep.h"
#include "world/entity/monster/EntitySilverfish.h"
#include "world/entity/monster/EntitySkeleton.h"
#include "world/entity/monster/EntitySlime.h"
#include "world/entity/projectile/EntitySmallFireball.h"
#include "world/entity/projectile/EntitySnowball.h"
#include "world/entity/monster/EntitySnowman.h"
#include "world/entity/animal/EntitySquid.h"
#include "world/entity/item/EntityTNTPrimed.h"
#include "world/entity/EntityVillager.h"
#include "world/entity/animal/EntityWolf.h"
#include "world/entity/EntityXPOrb.h"
#include "client/gui/FontRenderer.h"
#include "client/model/ModelBiped.h"
#include "client/model/ModelCow.h"
#include "client/model/ModelSheep1.h"
#include "client/model/ModelSheep2.h"
#include "client/model/ModelZombie.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/Render.h"
#include "client/renderer/entity/RenderArrow.h"
#include "client/renderer/entity/RenderBlaze.h"
#include "client/renderer/entity/RenderBoat.h"
#include "client/renderer/culling/RenderCamera.h"
#include "client/renderer/entity/RenderCaveSpider.h"
#include "client/renderer/entity/RenderChicken.h"
#include "client/renderer/entity/RenderCow.h"
#include "client/renderer/entity/RenderCreeper.h"
#include "client/renderer/entity/RenderDragon.h"
#include "client/renderer/entity/RenderEnderCrystal.h"
#include "client/renderer/entity/RenderEnderman.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/entity/RenderFallingSand.h"
#include "client/renderer/entity/RenderFireball.h"
#include "client/renderer/entity/RenderFish.h"
#include "client/renderer/entity/RenderGhast.h"
#include "client/renderer/entity/RenderGiantZombie.h"
#include "client/renderer/entity/RenderItem.h"
#include "client/renderer/entity/RenderLightningBolt.h"
#include "client/renderer/entity/RenderLiving.h"
#include "client/renderer/entity/RenderMagmaCube.h"
#include "client/renderer/entity/RenderMinecart.h"
#include "client/renderer/entity/RenderMooshroom.h"
#include "client/renderer/entity/RenderItemFrame.h"
#include "client/renderer/entity/RenderPainting.h"
#include "client/renderer/entity/RenderPig.h"
#include "client/renderer/entity/RenderPigZombie.h"
#include "client/renderer/entity/RenderPlayer.h"
#include "client/renderer/entity/RenderSilverfish.h"
#include "client/renderer/entity/RenderSheep.h"
#include "client/renderer/entity/RenderSkeleton.h"
#include "client/renderer/entity/RenderSlime.h"
#include "client/renderer/entity/RenderSnowball.h"
#include "client/renderer/entity/RenderSnowMan.h"
#include "client/renderer/entity/RenderSpider.h"
#include "client/renderer/entity/RenderSquid.h"
#include "client/renderer/entity/RenderTNTPrimed.h"
#include "client/renderer/entity/RenderVillager.h"
#include "client/renderer/entity/RenderWolf.h"
#include "client/renderer/entity/RenderXPOrb.h"
#include "client/renderer/entity/RenderZombie.h"
#include "world/level/World.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

RenderManager* RenderManager::instance = nullptr;

RenderManager* RenderManager::getInstance()
{
    static RenderManager mgr;
    instance = &mgr;
    return &mgr;
}

double RenderManager::renderPosX = 0.0;
double RenderManager::renderPosY = 0.0;
double RenderManager::renderPosZ = 0.0;

RenderManager::RenderManager()
{
    // Java registers the entity class -> renderer map entries here.
    entityRenderMap[std::type_index(typeid(EntityPlayer))] = new RenderPlayer();
    entityRenderMap[std::type_index(typeid(EntityItem))] = new RenderItem();
    entityRenderMap[std::type_index(typeid(EntityLiving))] = new RenderLiving(new ModelBiped(), 0.5f);
    entityRenderMap[std::type_index(typeid(EntitySpider))] = new RenderSpider();
    entityRenderMap[std::type_index(typeid(EntityCaveSpider))] = new RenderCaveSpider();
    entityRenderMap[std::type_index(typeid(EntityPig))] = new RenderPig();
    entityRenderMap[std::type_index(typeid(EntitySheep))] = new RenderSheep(new ModelSheep2(), new ModelSheep1(), 0.7f);
    entityRenderMap[std::type_index(typeid(EntityCow))] = new RenderCow();
    entityRenderMap[std::type_index(typeid(EntityMooshroom))] = new RenderMooshroom(new ModelCow(), 0.7f);
    entityRenderMap[std::type_index(typeid(EntityWolf))] = new RenderWolf();
    entityRenderMap[std::type_index(typeid(EntityChicken))] = new RenderChicken();
    entityRenderMap[std::type_index(typeid(EntitySilverfish))] = new RenderSilverfish();
    entityRenderMap[std::type_index(typeid(EntityCreeper))] = new RenderCreeper();
    entityRenderMap[std::type_index(typeid(EntityEnderman))] = new RenderEnderman();
    entityRenderMap[std::type_index(typeid(EntitySnowman))] = new RenderSnowMan();
    entityRenderMap[std::type_index(typeid(EntitySkeleton))] = new RenderSkeleton();
    entityRenderMap[std::type_index(typeid(EntityBlaze))] = new RenderBlaze();
    entityRenderMap[std::type_index(typeid(EntityZombie))] = new RenderZombie();
    entityRenderMap[std::type_index(typeid(EntityPigZombie))] = new RenderPigZombie();
    entityRenderMap[std::type_index(typeid(EntitySlime))] = new RenderSlime();
    entityRenderMap[std::type_index(typeid(EntityMagmaCube))] = new RenderMagmaCube();
    entityRenderMap[std::type_index(typeid(EntityGiantZombie))] = new RenderGiantZombie(new ModelZombie(), 0.5f, 6.0f);
    entityRenderMap[std::type_index(typeid(EntityGhast))] = new RenderGhast();
    entityRenderMap[std::type_index(typeid(EntitySquid))] = new RenderSquid();
    entityRenderMap[std::type_index(typeid(EntityVillager))] = new RenderVillager();
    entityRenderMap[std::type_index(typeid(EntityDragon))] = new RenderDragon();
    entityRenderMap[std::type_index(typeid(EntitySnowball))] = new RenderSnowball(14);    // snowball: iconCoord(14, 0) = 14
    entityRenderMap[std::type_index(typeid(EntityEgg))] = new RenderSnowball(12);         // egg: iconCoord(12, 0) = 12
    entityRenderMap[std::type_index(typeid(EntityEnderPearl))] = new RenderSnowball(107); // enderPearl: iconCoord(11, 6) = 107
    entityRenderMap[std::type_index(typeid(EntityEnderEye))] = new RenderSnowball(155);   // eyeOfEnder: iconCoord(11, 9) = 155
    entityRenderMap[std::type_index(typeid(EntityPotion))] = new RenderSnowball(154);     // potion splash icon
    entityRenderMap[std::type_index(typeid(EntityExpBottle))] = new RenderSnowball(171);  // expBottle: iconCoord(11, 10) = 171
    entityRenderMap[std::type_index(typeid(EntityArrow))] = new RenderArrow();
    entityRenderMap[std::type_index(typeid(EntityFireball))] = new RenderFireball(2.0f);
    entityRenderMap[std::type_index(typeid(EntitySmallFireball))] = new RenderFireball(0.5f);
    entityRenderMap[std::type_index(typeid(EntityDragonFireball))] = new RenderFireball(2.0f, 15 + 14 * 16); // Console dragon fireballs use sprite at (15, 14).
    entityRenderMap[std::type_index(typeid(EntityXPOrb))] = new RenderXPOrb();
    entityRenderMap[std::type_index(typeid(EntityTNTPrimed))] = new RenderTNTPrimed();
    entityRenderMap[std::type_index(typeid(EntityFallingSand))] = new RenderFallingSand();
    entityRenderMap[std::type_index(typeid(EntityMinecart))] = new RenderMinecart();
    entityRenderMap[std::type_index(typeid(EntityBoat))] = new RenderBoat();
    entityRenderMap[std::type_index(typeid(EntityFishHook))] = new RenderFish();
    entityRenderMap[std::type_index(typeid(EntityLightningBolt))] = new RenderLightningBolt();
    entityRenderMap[std::type_index(typeid(EntityPainting))] = new RenderPainting();
    entityRenderMap[std::type_index(typeid(EntityItemFrame))] = new RenderItemFrame();
    entityRenderMap[std::type_index(typeid(EntityCamera))] = new RenderCamera();
    entityRenderMap[std::type_index(typeid(EntityEnderCrystal))] = new RenderEnderCrystal();
    for (auto& pair : entityRenderMap)
    {
        pair.second->setRenderManager(this);
    }
}

Render* RenderManager::getEntityClassRenderObject(const std::type_index& class1)
{
    auto it = entityRenderMap.find(class1);
    Render* render = it != entityRenderMap.end() ? it->second : nullptr;
    if (render == nullptr && class1 != std::type_index(typeid(Entity)))
    {
        if (class1 == std::type_index(typeid(EntityPlayer)))
        {
            render = getEntityClassRenderObject(std::type_index(typeid(EntityLiving)));
        }
        else if (class1 == std::type_index(typeid(EntityPlayerSP)))
        {
            render = getEntityClassRenderObject(std::type_index(typeid(EntityPlayer)));
        }
        if (render != nullptr)
        {
            // Never memoize a miss: a null entry would make this type
            // unrenderable for the rest of the session.
            entityRenderMap[class1] = render;
        }
    }
    return render;
}

Render* RenderManager::getEntityRenderObject(Entity* entity)
{
    if (entity == nullptr)
    {
        return nullptr;
    }
    Render* render = getEntityClassRenderObject(std::type_index(typeid(*entity)));
    if (render != nullptr)
    {
        return render;
    }
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        render = getEntityClassRenderObject(std::type_index(typeid(EntityPlayer)));
    }
    else if (dynamic_cast<EntityLiving*>(entity) != nullptr)
    {
        render = getEntityClassRenderObject(std::type_index(typeid(EntityLiving)));
    }
    if (render != nullptr)
    {
        // Only memoize real results. Caching a null here would make the miss
        // permanent for the rest of the session.
        entityRenderMap[std::type_index(typeid(*entity))] = render;
    }
    return render;
}

void RenderManager::cacheActiveRenderInfo(World* world, RenderEngine* renderengine, FontRenderer* fontrenderer, EntityLiving* entityliving, RevisionEngine::util::GameSettings* gamesettings, float f)
{
    worldObj = world;
    renderEngine = renderengine;
    options = gamesettings;
    livingPlayer = entityliving;
    fontRenderer = fontrenderer;
    if (entityliving->isPlayerSleeping())
    {
        int i = world->getBlockId(RevisionEngine::util::MathHelper::floor_double(entityliving->posX), RevisionEngine::util::MathHelper::floor_double(entityliving->posY), RevisionEngine::util::MathHelper::floor_double(entityliving->posZ));
        if (i == Block::bed->blockID)
        {
            int j = world->getBlockMetadata(RevisionEngine::util::MathHelper::floor_double(entityliving->posX), RevisionEngine::util::MathHelper::floor_double(entityliving->posY), RevisionEngine::util::MathHelper::floor_double(entityliving->posZ));
            int k = j & 3;
            playerViewY = static_cast<float>(k * 90 + 180);
            playerViewX = 0.0f;
        }
    }
    else
    {
        playerViewY = entityliving->prevRotationYaw + (entityliving->rotationYaw - entityliving->prevRotationYaw) * f;
        playerViewX = entityliving->prevRotationPitch + (entityliving->rotationPitch - entityliving->prevRotationPitch) * f;
    }
    if (gamesettings->thirdPersonView == 2)
    {
        playerViewY += 180.0f;
    }
    field_1222_l = entityliving->lastTickPosX + (entityliving->posX - entityliving->lastTickPosX) * static_cast<double>(f);
    field_1221_m = entityliving->lastTickPosY + (entityliving->posY - entityliving->lastTickPosY) * static_cast<double>(f);
    field_1220_n = entityliving->lastTickPosZ + (entityliving->posZ - entityliving->lastTickPosZ) * static_cast<double>(f);
}

void RenderManager::renderEntity(Entity* entity, float f)
{
    double d = entity->lastTickPosX + (entity->posX - entity->lastTickPosX) * static_cast<double>(f);
    double d1 = entity->lastTickPosY + (entity->posY - entity->lastTickPosY) * static_cast<double>(f);
    double d2 = entity->lastTickPosZ + (entity->posZ - entity->lastTickPosZ) * static_cast<double>(f);
    float f1 = entity->prevRotationYaw + (entity->rotationYaw - entity->prevRotationYaw) * f;
    int i = entity->getEntityBrightnessForRender(f);
    if (entity->isBurning())
    {
        i = 0xf000f0;
    }
    int j = i % 0x10000;
    int k = i / 0x10000;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, static_cast<float>(j) / 1.0f, static_cast<float>(k) / 1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    renderEntityWithPosYaw(entity, d - renderPosX, d1 - renderPosY, d2 - renderPosZ, f1, f);
}

void RenderManager::renderEntityWithPosYaw(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    Render* render = getEntityRenderObject(entity);
    if (render != nullptr)
    {
        render->doRender(entity, d, d1, d2, f, f1);
        render->doRenderShadowAndFire(entity, d, d1, d2, f, f1);
    }
}

void RenderManager::set(World* world)
{
    worldObj = world;
}

double RenderManager::getDistanceToCamera(double d, double d1, double d2)
{
    double d3 = d - field_1222_l;
    double d4 = d1 - field_1221_m;
    double d5 = d2 - field_1220_n;
    return d3 * d3 + d4 * d4 + d5 * d5;
}

FontRenderer* RenderManager::getFontRenderer()
{
    return fontRenderer;
}

} // namespace RevisionEngine


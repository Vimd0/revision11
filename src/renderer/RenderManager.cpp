#include "renderer/RenderManager.h"

#include "platform/GL.h"
#include "block/Block.h"
#include "entity/Entity.h"
#include "entity/EntityArrow.h"
#include "entity/EntityBlaze.h"
#include "entity/EntityBoat.h"
#include "entity/EntityCamera.h"
#include "entity/EntityCaveSpider.h"
#include "entity/EntityChicken.h"
#include "entity/EntityCow.h"
#include "entity/EntityCreeper.h"
#include "entity/EntityDragon.h"
#include "entity/EntityDragonFireball.h"
#include "entity/EntityEgg.h"
#include "entity/EntityEnderCrystal.h"
#include "entity/EntityEnderEye.h"
#include "entity/EntityEnderPearl.h"
#include "entity/EntityExpBottle.h"
#include "entity/EntityEnderman.h"
#include "entity/EntityFallingSand.h"
#include "entity/EntityFireball.h"
#include "entity/EntityFishHook.h"
#include "entity/EntityGhast.h"
#include "entity/EntityGiantZombie.h"
#include "entity/EntityItem.h"
#include "entity/EntityItemFrame.h"
#include "entity/EntityLightningBolt.h"
#include "entity/EntityLiving.h"
#include "entity/EntityMagmaCube.h"
#include "entity/EntityMinecart.h"
#include "entity/EntityMooshroom.h"
#include "entity/EntityPainting.h"
#include "entity/EntityPig.h"
#include "entity/EntityPigZombie.h"
#include "entity/EntityPlayer.h"
#include "entity/EntityPlayerSP.h"
#include "entity/EntityPotion.h"
#include "entity/EntitySheep.h"
#include "entity/EntitySilverfish.h"
#include "entity/EntitySkeleton.h"
#include "entity/EntitySlime.h"
#include "entity/EntitySmallFireball.h"
#include "entity/EntitySnowball.h"
#include "entity/EntitySnowman.h"
#include "entity/EntitySquid.h"
#include "entity/EntityTNTPrimed.h"
#include "entity/EntityVillager.h"
#include "entity/EntityWolf.h"
#include "entity/EntityXPOrb.h"
#include "renderer/FontRenderer.h"
#include "renderer/ModelBiped.h"
#include "renderer/ModelCow.h"
#include "renderer/ModelSheep1.h"
#include "renderer/ModelSheep2.h"
#include "renderer/ModelZombie.h"
#include "renderer/OpenGlHelper.h"
#include "renderer/Render.h"
#include "renderer/RenderArrow.h"
#include "renderer/RenderBlaze.h"
#include "renderer/RenderBoat.h"
#include "renderer/RenderCamera.h"
#include "renderer/RenderCaveSpider.h"
#include "renderer/RenderChicken.h"
#include "renderer/RenderCow.h"
#include "renderer/RenderCreeper.h"
#include "renderer/RenderDragon.h"
#include "renderer/RenderEnderCrystal.h"
#include "renderer/RenderEnderman.h"
#include "renderer/RenderEngine.h"
#include "renderer/RenderFallingSand.h"
#include "renderer/RenderFireball.h"
#include "renderer/RenderFish.h"
#include "renderer/RenderGhast.h"
#include "renderer/RenderGiantZombie.h"
#include "renderer/RenderItem.h"
#include "renderer/RenderLightningBolt.h"
#include "renderer/RenderLiving.h"
#include "renderer/RenderMagmaCube.h"
#include "renderer/RenderMinecart.h"
#include "renderer/RenderMooshroom.h"
#include "renderer/RenderItemFrame.h"
#include "renderer/RenderPainting.h"
#include "renderer/RenderPig.h"
#include "renderer/RenderPigZombie.h"
#include "renderer/RenderPlayer.h"
#include "renderer/RenderSilverfish.h"
#include "renderer/RenderSheep.h"
#include "renderer/RenderSkeleton.h"
#include "renderer/RenderSlime.h"
#include "renderer/RenderSnowball.h"
#include "renderer/RenderSnowMan.h"
#include "renderer/RenderSpider.h"
#include "renderer/RenderSquid.h"
#include "renderer/RenderTNTPrimed.h"
#include "renderer/RenderVillager.h"
#include "renderer/RenderWolf.h"
#include "renderer/RenderXPOrb.h"
#include "renderer/RenderZombie.h"
#include "world/World.h"
#include "util/GameSettings.h"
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


#pragma once

#include <typeindex>
#include <unordered_map>

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class Entity;
class EntityLiving;
class FontRenderer;
class ItemRenderer;
class Render;
class RenderEngine;
class World;

// Chooses the renderer for each entity and draws it at the camera-relative position.
class RenderManager
{
public:
    static RenderManager* instance;
    static RenderManager* getInstance();
    static double renderPosX;
    static double renderPosY;
    static double renderPosZ;

    RenderEngine* renderEngine;
    ItemRenderer* itemRenderer;
    World* worldObj;
    EntityLiving* livingPlayer;
    float playerViewY;
    float playerViewX;
    RevisionEngine::util::GameSettings* options;
    double field_1222_l;
    double field_1221_m;
    double field_1220_n;
    bool guiRender = false;

    Render* getEntityClassRenderObject(const std::type_index& class1);
    Render* getEntityRenderObject(Entity* entity);
    void cacheActiveRenderInfo(World* world, RenderEngine* renderengine, FontRenderer* fontrenderer, EntityLiving* entityliving, RevisionEngine::util::GameSettings* gamesettings, float f);
    void renderEntity(Entity* entity, float f);
    void renderEntityWithPosYaw(Entity* entity, double d, double d1, double d2, float f, float f1);
    void set(World* world);
    double getDistanceToCamera(double d, double d1, double d2);
    FontRenderer* getFontRenderer();

private:
    RenderManager();

    std::unordered_map<std::type_index, Render*> entityRenderMap;
    FontRenderer* fontRenderer;
};

} // namespace RevisionEngine


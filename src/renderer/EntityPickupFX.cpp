#include "renderer/EntityPickupFX.h"

#include "entity/Entity.h"
#include "renderer/OpenGlHelper.h"
#include "renderer/RenderManager.h"
#include "renderer/Tessellator.h"
#include "util/MathHelper.h"

#include "platform/GL.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityPickupFX::EntityPickupFX(World* world, Entity* entity, Entity* entity1, float f) : EntityFX(world, entity->posX, entity->posY, entity->posZ, entity->motionX, entity->motionY, entity->motionZ)
{
    age = 0;
    maxAge = 0;
    field_675_a = entity;
    field_679_o = entity1;
    maxAge = 3;
    field_676_r = f;
}

void EntityPickupFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float f6 = (static_cast<float>(age) + f) / static_cast<float>(maxAge);
    f6 *= f6;
    double d = field_675_a->posX;
    double d1 = field_675_a->posY;
    double d2 = field_675_a->posZ;
    double d3 = field_679_o->lastTickPosX + (field_679_o->posX - field_679_o->lastTickPosX) * static_cast<double>(f);
    double d4 = field_679_o->lastTickPosY + (field_679_o->posY - field_679_o->lastTickPosY) * static_cast<double>(f) + static_cast<double>(field_676_r);
    double d5 = field_679_o->lastTickPosZ + (field_679_o->posZ - field_679_o->lastTickPosZ) * static_cast<double>(f);
    double d6 = d + (d3 - d) * static_cast<double>(f6);
    double d7 = d1 + (d4 - d1) * static_cast<double>(f6);
    double d8 = d2 + (d5 - d2) * static_cast<double>(f6);
    int i = MathHelper::floor_double(d6);
    int j = MathHelper::floor_double(d7 + static_cast<double>(yOffset / 2.0f));
    int k = MathHelper::floor_double(d8);
    int l = getEntityBrightnessForRender(f);
    int i1 = l % 0x10000;
    int j1 = l / 0x10000;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, static_cast<float>(i1) / 1.0f, static_cast<float>(j1) / 1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    d6 -= interpPosX;
    d7 -= interpPosY;
    d8 -= interpPosZ;
    RenderManager::getInstance()->renderEntityWithPosYaw(field_675_a, static_cast<float>(d6), static_cast<float>(d7), static_cast<float>(d8), field_675_a->rotationYaw, f);
}

void EntityPickupFX::onUpdate()
{
    age++;
    if (age == maxAge)
    {
        setEntityDead();
    }
}

int EntityPickupFX::getFXLayer()
{
    return 3;
}

} // namespace RevisionEngine

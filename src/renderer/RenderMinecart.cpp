#include "renderer/RenderMinecart.h"

#include <cmath>

#include "platform/GL.h"
#include "block/Block.h"
#include "entity/Entity.h"
#include "entity/EntityMinecart.h"
#include "renderer/ModelMinecart.h"
#include "renderer/RenderBlocks.h"
#include "util/MathHelper.h"
#include "util/Vec3D.h"

namespace RevisionEngine
{

RenderMinecart::RenderMinecart() : modelMinecart(new ModelMinecart())
{
    shadowSize = 0.5f;
}

void RenderMinecart::func_152_a(EntityMinecart* entityminecart, double d, double d1, double d2, float f, float f1)
{
    glPushMatrix();
    long long l = (long long)entityminecart->entityId * 0x1d66f537LL;
    l = l * l * 0x105cb26d1LL + l * 0x181c9LL;
    float f2 = (((float)(l >> 16 & 7LL) + 0.5f) / 8.0f - 0.5f) * 0.004f;
    float f3 = (((float)(l >> 20 & 7LL) + 0.5f) / 8.0f - 0.5f) * 0.004f;
    float f4 = (((float)(l >> 24 & 7LL) + 0.5f) / 8.0f - 0.5f) * 0.004f;
    glTranslatef(f2, f3, f4);
    double d3 = entityminecart->lastTickPosX + (entityminecart->posX - entityminecart->lastTickPosX) * (double)f1;
    double d4 = entityminecart->lastTickPosY + (entityminecart->posY - entityminecart->lastTickPosY) * (double)f1;
    double d5 = entityminecart->lastTickPosZ + (entityminecart->posZ - entityminecart->lastTickPosZ) * (double)f1;
    double d6 = 0.30000001192092896;
    util::Vec3D* vec3d = entityminecart->func_514_g(d3, d4, d5);
    float f5 = entityminecart->prevRotationPitch + (entityminecart->rotationPitch - entityminecart->prevRotationPitch) * f1;
    if (vec3d != nullptr)
    {
        util::Vec3D* vec3d1 = entityminecart->func_515_a(d3, d4, d5, d6);
        util::Vec3D* vec3d2 = entityminecart->func_515_a(d3, d4, d5, -d6);
        if (vec3d1 == nullptr)
        {
            vec3d1 = vec3d;
        }
        if (vec3d2 == nullptr)
        {
            vec3d2 = vec3d;
        }
        d += vec3d->xCoord - d3;
        d1 += (vec3d1->yCoord + vec3d2->yCoord) / 2.0 - d4;
        d2 += vec3d->zCoord - d5;
        util::Vec3D* vec3d3 = vec3d2->addVector(-vec3d1->xCoord, -vec3d1->yCoord, -vec3d1->zCoord);
        if (vec3d3->lengthVector() != 0.0)
        {
            vec3d3 = vec3d3->normalize();
            f = (float)((std::atan2(vec3d3->zCoord, vec3d3->xCoord) * 180.0) / 3.141592653589793);
            f5 = (float)(std::atan(vec3d3->yCoord) * 73.0);
        }
    }
    glTranslatef((float)d, (float)d1, (float)d2);
    glRotatef(180.0f - f, 0.0f, 1.0f, 0.0f);
    glRotatef(-f5, 0.0f, 0.0f, 1.0f);
    float f6 = (float)entityminecart->func_41023_l() - f1;
    float f7 = (float)entityminecart->func_41025_i() - f1;
    if (f7 < 0.0f)
    {
        f7 = 0.0f;
    }
    if (f6 > 0.0f)
    {
        glRotatef(((util::MathHelper::sin(f6) * f6 * f7) / 10.0f) * (float)entityminecart->func_41030_m(), 1.0f, 0.0f, 0.0f);
    }
    if (entityminecart->minecartType != 0)
    {
        loadTexture("/terrain.png");
        float f8 = 0.75f;
        glScalef(f8, f8, f8);
        if (entityminecart->minecartType == 1)
        {
            glTranslatef(-0.5f, 0.0f, 0.5f);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
            (new RenderBlocks())->renderBlockAsItem(Block::chest, 0, entityminecart->getEntityBrightness(f1));
            glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.5f, 0.0f, -0.5f);
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
        else if (entityminecart->minecartType == 2)
        {
            glTranslatef(0.0f, 0.3125f, 0.0f);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
            (new RenderBlocks())->renderBlockAsItem(Block::stoneOvenIdle, 0, entityminecart->getEntityBrightness(f1));
            glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, -0.3125f, 0.0f);
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        }
        glScalef(1.0f / f8, 1.0f / f8, 1.0f / f8);
    }
    loadTexture("/item/cart.png");
    glScalef(-1.0f, -1.0f, 1.0f);
    modelMinecart->render(entityminecart, 0.0f, 0.0f, -0.1f, 0.0f, 0.0f, 0.0625f);
    glPopMatrix();
}

void RenderMinecart::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    func_152_a(dynamic_cast<EntityMinecart*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine


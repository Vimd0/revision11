#include "client/renderer/entity/RenderSquid.h"

#include "platform/GL.h"
#include "world/entity/animal/EntitySquid.h"
#include "client/model/ModelSquid.h"

namespace RevisionEngine
{

RenderSquid::RenderSquid() : RenderLiving(new ModelSquid(), 0.7f)
{
}

void RenderSquid::rotateCorpse(EntityLiving* entityliving, float, float f1, float f2)
{
    EntitySquid* squid = static_cast<EntitySquid*>(entityliving);
    float f3 = squid->prevSquishPitch + (squid->squishPitch - squid->prevSquishPitch) * f2;
    float f4 = squid->prevSquishYaw + (squid->squishYaw - squid->prevSquishYaw) * f2;
    glTranslatef(0.0f, 0.5f, 0.0f);
    glRotatef(180.0f - f1, 0.0f, 1.0f, 0.0f);
    glRotatef(f3, 1.0f, 0.0f, 0.0f);
    glRotatef(f4, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, -1.2f, 0.0f);
}

float RenderSquid::handleRotationFloat(EntityLiving* entityliving, float f)
{
    EntitySquid* squid = static_cast<EntitySquid*>(entityliving);
    return squid->lastTentacleAngle + (squid->tentacleAngle - squid->lastTentacleAngle) * f;
}

} // namespace RevisionEngine


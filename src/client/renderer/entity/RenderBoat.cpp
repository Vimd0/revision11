#include "client/renderer/entity/RenderBoat.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "world/entity/item/EntityBoat.h"
#include "client/model/ModelBoat.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

RenderBoat::RenderBoat() : modelBoat(new ModelBoat())
{
    shadowSize = 0.5f;
}

void RenderBoat::renderBoat(EntityBoat* entityboat, double d, double d1, double d2, float f, float f1)
{
    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    glRotatef(180.0f - f, 0.0f, 1.0f, 0.0f);
    float f2 = (float)entityboat->getTimeSinceHit() - f1;
    float f3 = (float)entityboat->getDamageTaken() - f1;
    if (f3 < 0.0f)
    {
        f3 = 0.0f;
    }
    if (f2 > 0.0f)
    {
        glRotatef(((RevisionEngine::util::MathHelper::sin(f2) * f2 * f3) / 10.0f) * (float)entityboat->getForwardDirection(), 1.0f, 0.0f, 0.0f);
    }
    loadTexture("/terrain.png");
    float f4 = 0.75f;
    glScalef(f4, f4, f4);
    glScalef(1.0f / f4, 1.0f / f4, 1.0f / f4);
    loadTexture("/item/boat.png");
    glScalef(-1.0f, -1.0f, 1.0f);
    modelBoat->render(entityboat, 0.0f, 0.0f, -0.1f, 0.0f, 0.0f, 0.0625f);
    glPopMatrix();
}

void RenderBoat::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderBoat(dynamic_cast<EntityBoat*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine


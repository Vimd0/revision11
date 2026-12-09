#include "client/renderer/entity/RenderFireball.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/Tessellator.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

RenderFireball::RenderFireball(float scale, int icon)
{
    shadowSize = 0.0f;
    field_40295_a = scale;
    field_40296_b = icon;
}

void RenderFireball::doRender(Entity* entity, double d, double d1, double d2, float, float)
{
    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    glEnable(32826);
    float f2 = field_40295_a;
    glScalef(f2 / 1.0f, f2 / 1.0f, f2 / 1.0f);
    int byte0 = field_40296_b;
    // Beta's ghast reuse the snowball sprite (icon 14).
    // Make dragon fireball have it too.
    const std::string entityName = entity != nullptr ? entity->getEntityString() : std::string();
    if (util::EnvironmentMode::isBeta() && (entityName == "Fireball" || entityName == "DragonFireball"))
    {
        byte0 = 14;
    }
    loadTexture("/gui/items.png");
    Tessellator& tessellator = Tessellator::instance;
    float f3 = static_cast<float>((byte0 % 16) * 16 + 0) / 256.0f;
    float f4 = static_cast<float>((byte0 % 16) * 16 + 16) / 256.0f;
    float f5 = static_cast<float>((byte0 / 16) * 16 + 0) / 256.0f;
    float f6 = static_cast<float>((byte0 / 16) * 16 + 16) / 256.0f;
    float f7 = 1.0f;
    float f8 = 0.5f;
    float f9 = 0.25f;
    glRotatef(180.0f - renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
    glRotatef(-renderManager->playerViewX, 1.0f, 0.0f, 0.0f);
    tessellator.startDrawingQuads();
    tessellator.setNormal(0.0f, 1.0f, 0.0f);
    tessellator.addVertexWithUV(0.0f - f8, 0.0f - f9, 0.0, f3, f6);
    tessellator.addVertexWithUV(f7 - f8, 0.0f - f9, 0.0, f4, f6);
    tessellator.addVertexWithUV(f7 - f8, 1.0f - f9, 0.0, f4, f5);
    tessellator.addVertexWithUV(0.0f - f8, 1.0f - f9, 0.0, f3, f5);
    tessellator.draw();
    glDisable(32826);
    glPopMatrix();
}

} // namespace RevisionEngine

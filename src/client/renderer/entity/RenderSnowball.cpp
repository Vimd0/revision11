#include "client/renderer/entity/RenderSnowball.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityPotion.h"
#include "world/item/potion/PotionHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/Tessellator.h"

namespace RevisionEngine
{

RenderSnowball::RenderSnowball(int iconIndex) : itemIconIndex(iconIndex)
{
    // ender-eye projectiles) does not set a shadow size; these cast no shadow.
}

void RenderSnowball::doRender(Entity* entity, double d, double d1, double d2, float, float)
{
    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    glEnable(32826);
    glScalef(0.5f, 0.5f, 0.5f);
    loadTexture("/gui/items.png");
    Tessellator& tessellator = Tessellator::instance;
    if (itemIconIndex == 154)
    {
        int i = PotionHelper::func_40358_a(static_cast<EntityPotion*>(entity)->potionDamage, false);
        float f2 = static_cast<float>(i >> 16 & 0xff) / 255.0f;
        float f3 = static_cast<float>(i >> 8 & 0xff) / 255.0f;
        float f4 = static_cast<float>(i & 0xff) / 255.0f;
        glColor3f(f2, f3, f4);
        glPushMatrix();
        renderSnowballIcon(tessellator, 141);
        glPopMatrix();
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    renderSnowballIcon(tessellator, itemIconIndex);
    glDisable(32826);
    glPopMatrix();
}

void RenderSnowball::renderSnowballIcon(Tessellator& tessellator, int i)
{
    float f = static_cast<float>((i % 16) * 16 + 0) / 256.0f;
    float f1 = static_cast<float>((i % 16) * 16 + 16) / 256.0f;
    float f2 = static_cast<float>((i / 16) * 16 + 0) / 256.0f;
    float f3 = static_cast<float>((i / 16) * 16 + 16) / 256.0f;
    float f4 = 1.0f;
    float f5 = 0.5f;
    float f6 = 0.25f;
    glRotatef(180.0f - renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
    glRotatef(-renderManager->playerViewX, 1.0f, 0.0f, 0.0f);
    tessellator.startDrawingQuads();
    tessellator.setNormal(0.0f, 1.0f, 0.0f);
    tessellator.addVertexWithUV(0.0f - f5, 0.0f - f6, 0.0, f, f3);
    tessellator.addVertexWithUV(f4 - f5, 0.0f - f6, 0.0, f1, f3);
    tessellator.addVertexWithUV(f4 - f5, f4 - f6, 0.0, f1, f2);
    tessellator.addVertexWithUV(0.0f - f5, f4 - f6, 0.0, f, f2);
    tessellator.draw();
}

} // namespace RevisionEngine


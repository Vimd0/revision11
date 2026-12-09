#include "client/renderer/entity/RenderTNTPrimed.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/entity/Entity.h"
#include "world/entity/item/EntityTNTPrimed.h"
#include "client/renderer/RenderBlocks.h"

namespace RevisionEngine
{

RenderTNTPrimed::RenderTNTPrimed()
{
    shadowSize = 0.5f;
}

void RenderTNTPrimed::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    EntityTNTPrimed* tnt = dynamic_cast<EntityTNTPrimed*>(entity);
    if (!tnt) return;

    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    if (static_cast<float>(tnt->fuse) - f1 + 1.0f < 10.0f)
    {
        float f2 = 1.0f - (static_cast<float>(tnt->fuse) - f1 + 1.0f) / 10.0f;
        if (f2 < 0.0f)
        {
            f2 = 0.0f;
        }
        if (f2 > 1.0f)
        {
            f2 = 1.0f;
        }
        f2 *= f2;
        f2 *= f2;
        float f4 = 1.0f + f2 * 0.3f;
        glScalef(f4, f4, f4);
    }
    float f3 = (1.0f - (static_cast<float>(tnt->fuse) - f1 + 1.0f) / 100.0f) * 0.8f;
    loadTexture("/terrain.png");
    RenderBlocks renderblocks;
    renderblocks.renderBlockAsItem(Block::tnt, 0, entity->getEntityBrightness(f1));
    if ((tnt->fuse / 5) % 2 == 0)
    {
        glDisable(3553);
        glDisable(2896);
        glEnable(3042);
        glBlendFunc(770, 772);
        glColor4f(1.0f, 1.0f, 1.0f, f3);
        renderblocks.renderBlockAsItem(Block::tnt, 0, 1.0f);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glDisable(3042);
        glEnable(2896);
        glEnable(3553);
    }
    glPopMatrix();
}

} // namespace RevisionEngine


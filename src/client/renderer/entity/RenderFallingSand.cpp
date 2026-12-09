#include "client/renderer/entity/RenderFallingSand.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/entity/item/EntityFallingSand.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

RenderFallingSand::RenderFallingSand()
{
    shadowSize = 0.5f;
}

void RenderFallingSand::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    (void)f1;
    EntityFallingSand* sand = dynamic_cast<EntityFallingSand*>(entity);
    if (!sand) return;

    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    loadTexture("/terrain.png");
    Block* block = Block::blocksList[sand->blockID];
    World* world = sand->worldObj;
    glDisable(2896);
    RenderBlocks renderblocks;
    if (block == Block::dragonEgg)
    {
        renderblocks.blockAccess = world;
        Tessellator& tessellator = Tessellator::instance;
        tessellator.startDrawingQuads();
        tessellator.setTranslationD(static_cast<float>(-RevisionEngine::util::MathHelper::floor_double(sand->posX)) - 0.5f, static_cast<float>(-RevisionEngine::util::MathHelper::floor_double(sand->posY)) - 0.5f, static_cast<float>(-RevisionEngine::util::MathHelper::floor_double(sand->posZ)) - 0.5f);
        renderblocks.renderBlockByRenderType(block, RevisionEngine::util::MathHelper::floor_double(sand->posX), RevisionEngine::util::MathHelper::floor_double(sand->posY), RevisionEngine::util::MathHelper::floor_double(sand->posZ));
        tessellator.setTranslationD(0.0, 0.0, 0.0);
        tessellator.draw();
    }
    else
    {
        renderblocks.renderBlockFallingSand(block, world, RevisionEngine::util::MathHelper::floor_double(sand->posX), RevisionEngine::util::MathHelper::floor_double(sand->posY), RevisionEngine::util::MathHelper::floor_double(sand->posZ));
    }
    glEnable(2896);
    glPopMatrix();
}

} // namespace RevisionEngine


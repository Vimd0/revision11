#include "client/renderer/entity/RenderMooshroom.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockFlower.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/animal/EntityMooshroom.h"
#include "client/model/ModelCow.h"
#include "client/model/ModelQuadruped.h"
#include "client/model/ModelRenderer.h"
#include "client/renderer/RenderBlocks.h"
#include "util/EnvironmentMode.h"
#include "world/level/World.h"

namespace RevisionEngine
{

RenderMooshroom::RenderMooshroom(ModelBase* modelbase, float f) : RenderLiving(modelbase, f), javaModel(mainModel), betaModel(new ModelCowBeta(false))
{
}

void RenderMooshroom::func_40273_a(EntityMooshroom* entitymooshroom, double d, double d1, double d2, float f, float f1)
{
    // Beta mooshrooms inherit the Beta cow horns,
    // but not the upside-down rump.
    const bool betaTerrain = util::EnvironmentMode::isBetaTerrain();
    mainModel = (util::EnvironmentMode::isBeta() || betaTerrain) ? betaModel : javaModel;
    RenderLiving::doRenderLiving(entitymooshroom, d, d1, d2, f, f1);
}

void RenderMooshroom::func_40272_a(EntityMooshroom* entitymooshroom, float f)
{
    RenderLiving::renderEquippedItems(entitymooshroom, f);
    if (entitymooshroom->isChild())
    {
        return;
    }
    loadTexture("/terrain.png");
    glEnable(2884);
    glPushMatrix();
    glScalef(1.0f, -1.0f, 1.0f);
    glTranslatef(0.2f, 0.4f, 0.5f);
    glRotatef(42.0f, 0.0f, 1.0f, 0.0f);
    renderBlocks->renderBlockAsItem(Block::mushroomRed, 0, 1.0f);
    glTranslatef(0.1f, 0.0f, -0.6f);
    glRotatef(42.0f, 0.0f, 1.0f, 0.0f);
    renderBlocks->renderBlockAsItem(Block::mushroomRed, 0, 1.0f);
    glPopMatrix();
    glPushMatrix();
    (static_cast<ModelQuadruped*>(mainModel))->head->postRender(0.0625f);
    glScalef(1.0f, -1.0f, 1.0f);
    glTranslatef(0.0f, 0.75f, -0.2f);
    glRotatef(12.0f, 0.0f, 1.0f, 0.0f);
    renderBlocks->renderBlockAsItem(Block::mushroomRed, 0, 1.0f);
    glPopMatrix();
    glDisable(2884);
}

void RenderMooshroom::renderEquippedItems(EntityLiving* entityliving, float f)
{
    func_40272_a(static_cast<EntityMooshroom*>(entityliving), f);
}

void RenderMooshroom::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    func_40273_a(static_cast<EntityMooshroom*>(entityliving), d, d1, d2, f, f1);
}

void RenderMooshroom::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    func_40273_a(static_cast<EntityMooshroom*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine


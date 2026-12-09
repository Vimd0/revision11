#include "client/renderer/entity/RenderSnowMan.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntitySnowman.h"
#include "world/item/Item.h"
#include "client/renderer/ItemRenderer.h"
#include "world/item/ItemStack.h"
#include "client/model/ModelSnowMan.h"
#include "client/model/ModelRenderer.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/entity/RenderManager.h"

namespace RevisionEngine
{

RenderSnowMan::RenderSnowMan() : RenderLiving(new ModelSnowMan(), 0.5f), snowmanModel(static_cast<ModelSnowMan*>(mainModel))
{
    setRenderPassModel(snowmanModel);
}

int RenderSnowMan::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    (void)entityliving;
    (void)f;
    if (i == 1)
    {
        loadTexture("/mob/snowman.png");
        return 1;
    }
    return -1;
}

void RenderSnowMan::renderEquippedItems(EntityLiving* entityliving, float f)
{
    (void)f;
    RenderLiving::renderEquippedItems(entityliving, f);
    EntitySnowman* entitysnowman = dynamic_cast<EntitySnowman*>(entityliving);
    if (entitysnowman != nullptr && entitysnowman->getSheared())
    {
        return;
    }
    ItemStack itemstack(Block::pumpkin, 1);
    if (itemstack.getItem() != nullptr && itemstack.getItem()->shiftedIndex < 256)
    {
        glPushMatrix();
        snowmanModel->field_40305_c->postRender(0.0625f);
        if (Block::blocksList[itemstack.itemID] != nullptr && RenderBlocks::renderItemIn3d(Block::blocksList[itemstack.itemID]->getRenderType()))
        {
            float f1 = 0.625f;
            glTranslatef(0.0f, -0.34375f, 0.0f);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
            glScalef(f1, -f1, f1);
        }
        renderManager->itemRenderer->renderItem(entityliving, &itemstack, 0);
        glPopMatrix();
    }
}

} // namespace RevisionEngine

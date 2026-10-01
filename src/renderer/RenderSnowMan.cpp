#include "renderer/RenderSnowMan.h"

#include "platform/GL.h"
#include "block/Block.h"
#include "entity/EntityLiving.h"
#include "entity/EntitySnowman.h"
#include "item/Item.h"
#include "renderer/ItemRenderer.h"
#include "item/ItemStack.h"
#include "renderer/ModelSnowMan.h"
#include "renderer/ModelRenderer.h"
#include "renderer/RenderBlocks.h"
#include "renderer/RenderManager.h"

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

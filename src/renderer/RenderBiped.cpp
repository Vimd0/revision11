#include "renderer/RenderBiped.h"

#include "platform/GL.h"
#include "block/Block.h"
#include "entity/EntityLiving.h"
#include "item/Item.h"
#include "renderer/ItemRenderer.h"
#include "item/ItemStack.h"
#include "renderer/ModelBiped.h"
#include "renderer/ModelRenderer.h"
#include "renderer/RenderBlocks.h"
#include "renderer/RenderManager.h"

namespace RevisionEngine
{

RenderBiped::RenderBiped(ModelBiped* modelbiped, float f) : RenderLiving(modelbiped, f), modelBipedMain(modelbiped)
{
}

void RenderBiped::renderEquippedItems(EntityLiving* entityliving, float f)
{
    (void)f;
    ItemStack* itemstack = entityliving->getHeldItem();
    if (itemstack != nullptr)
    {
        glPushMatrix();
        modelBipedMain->bipedRightArm->postRender(0.0625f);
        glTranslatef(-0.0625f, 0.4375f, 0.0625f);
        if (itemstack->itemID < 256 && Block::blocksList[static_cast<std::size_t>(itemstack->itemID)] != nullptr && RenderBlocks::renderItemIn3d(Block::blocksList[static_cast<std::size_t>(itemstack->itemID)]->getRenderType()))
        {
            float f1 = 0.5f;
            glTranslatef(0.0f, 0.1875f, -0.3125f);
            f1 *= 0.75f;
            glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
            glScalef(f1, -f1, f1);
        }
        else if (itemstack->itemID == Item::bow->shiftedIndex)
        {
            float f2 = 0.625f;
            glTranslatef(0.0f, 0.125f, 0.3125f);
            glRotatef(-20.0f, 0.0f, 1.0f, 0.0f);
            glScalef(f2, -f2, f2);
            glRotatef(-100.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        }
        else if (Item::itemsList[static_cast<std::size_t>(itemstack->itemID)]->isFull3D())
        {
            float f3 = 0.625f;
            if (Item::itemsList[static_cast<std::size_t>(itemstack->itemID)]->shouldRotateAroundWhenRendering())
            {
                glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
                glTranslatef(0.0f, -0.125f, 0.0f);
            }
            glTranslatef(0.0f, 0.1875f, 0.0f);
            glScalef(f3, -f3, f3);
            glRotatef(-100.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        }
        else
        {
            float f4 = 0.375f;
            glTranslatef(0.25f, 0.1875f, -0.1875f);
            glScalef(f4, f4, f4);
            glRotatef(60.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(20.0f, 0.0f, 0.0f, 1.0f);
        }
        renderManager->itemRenderer->renderItem(entityliving, itemstack, 0);
        glPopMatrix();
    }
}

} // namespace RevisionEngine

#include "renderer/RenderItemFrame.h"

#include "platform/GL.h"
#include "block/Block.h"
#include "block/Direction.h"
#include "entity/Entity.h"
#include "entity/EntityItem.h"
#include "entity/EntityItemFrame.h"
#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "item/ItemMap.h"
#include "item/ItemStack.h"
#include "renderer/ItemRenderer.h"
#include "renderer/MapItemRenderer.h"
#include "renderer/RenderBlocks.h"
#include "renderer/RenderEngine.h"
#include "renderer/RenderItem.h"
#include "renderer/RenderManager.h"
#include "renderer/Tessellator.h"
#include "renderer/TextureCompassFX.h"
#include "util/MathHelper.h"
#include "world/MapData.h"
#include "world/World.h"

namespace RevisionEngine
{

RenderItemFrame::RenderItemFrame() : renderBlocksInstance(new RenderBlocks()), field_94147_f(124)
{
    shadowSize = 0.0f;
}

RenderItemFrame::~RenderItemFrame()
{
    delete renderBlocksInstance;
}

void RenderItemFrame::func_82404_a(EntityItemFrame* entityitemframe, double d, double d1, double d2, float f, float f1)
{
    (void)f;
    (void)f1;
    glPushMatrix();
    float var10 = static_cast<float>(entityitemframe->posX - d) - 0.5f;
    float var11 = static_cast<float>(entityitemframe->posY - d1) - 0.5f;
    float var12 = static_cast<float>(entityitemframe->posZ - d2) - 0.5f;
    int var13 = entityitemframe->xPosition + Direction::field_35871_a[entityitemframe->getDirection()];
    int var14 = entityitemframe->yPosition;
    int var15 = entityitemframe->zPosition + Direction::field_35870_b[entityitemframe->getDirection()];
    glTranslatef(static_cast<float>(var13) - var10, static_cast<float>(var14) - var11, static_cast<float>(var15) - var12);
    renderFrameItemAsBlock(entityitemframe);
    func_82402_b(entityitemframe);
    glPopMatrix();
}

void RenderItemFrame::renderFrameItemAsBlock(EntityItemFrame* entityitemframe)
{
    // Render the item frame's item as a block.
    glPushMatrix();
    loadTexture("/terrain.png");
    glRotatef(entityitemframe->rotationYaw, 0.0f, 1.0f, 0.0f);
    Block* var2 = Block::planks;
    float var3 = 0.0625f;
    float var4 = 0.75f;
    float var5 = var4 / 2.0f;
    glPushMatrix();
    renderBlocksInstance->overrideBlockBounds(0.0, static_cast<double>(0.5f - var5 + 0.0625f), static_cast<double>(0.5f - var5 + 0.0625f), static_cast<double>(var3 * 0.5f), static_cast<double>(0.5f + var5 - 0.0625f), static_cast<double>(0.5f + var5 - 0.0625f));
    renderBlocksInstance->setOverrideBlockTexture(field_94147_f);
    renderBlocksInstance->renderBlockAsItem(var2, 0, 1.0f);
    renderBlocksInstance->clearOverrideBlockTexture();
    renderBlocksInstance->unlockBlockBounds();
    glPopMatrix();
    renderBlocksInstance->setOverrideBlockTexture(Block::planks->getBlockTextureFromSideAndMetadata(1, 2));
    glPushMatrix();
    renderBlocksInstance->overrideBlockBounds(0.0, static_cast<double>(0.5f - var5), static_cast<double>(0.5f - var5), static_cast<double>(var3 + 1.0e-4f), static_cast<double>(var3 + 0.5f - var5), static_cast<double>(0.5f + var5));
    renderBlocksInstance->renderBlockAsItem(var2, 0, 1.0f);
    glPopMatrix();
    glPushMatrix();
    renderBlocksInstance->overrideBlockBounds(0.0, static_cast<double>(0.5f + var5 - var3), static_cast<double>(0.5f - var5), static_cast<double>(var3 + 1.0e-4f), static_cast<double>(0.5f + var5), static_cast<double>(0.5f + var5));
    renderBlocksInstance->renderBlockAsItem(var2, 0, 1.0f);
    glPopMatrix();
    glPushMatrix();
    renderBlocksInstance->overrideBlockBounds(0.0, static_cast<double>(0.5f - var5), static_cast<double>(0.5f - var5), static_cast<double>(var3), static_cast<double>(0.5f + var5), static_cast<double>(var3 + 0.5f - var5));
    renderBlocksInstance->renderBlockAsItem(var2, 0, 1.0f);
    glPopMatrix();
    glPushMatrix();
    renderBlocksInstance->overrideBlockBounds(0.0, static_cast<double>(0.5f - var5), static_cast<double>(0.5f + var5 - var3), static_cast<double>(var3), static_cast<double>(0.5f + var5), static_cast<double>(0.5f + var5));
    renderBlocksInstance->renderBlockAsItem(var2, 0, 1.0f);
    glPopMatrix();
    renderBlocksInstance->unlockBlockBounds();
    renderBlocksInstance->clearOverrideBlockTexture();
    glPopMatrix();
}

void RenderItemFrame::func_82402_b(EntityItemFrame* entityitemframe)
{
    ItemStack* var2 = entityitemframe->getDisplayedItem();

    if (var2 != nullptr)
    {
        EntityItem* var3 = new EntityItem(entityitemframe->worldObj, 0.0, 0.0, 0.0, var2);
        var3->item->stackSize = 1;
        var3->field_804_d = 0.0f;
        glPushMatrix();
        glTranslatef(-0.453125f * static_cast<float>(Direction::field_35871_a[entityitemframe->getDirection()]), -0.18f, -0.453125f * static_cast<float>(Direction::field_35870_b[entityitemframe->getDirection()]));
        glRotatef(180.0f + entityitemframe->rotationYaw, 0.0f, 1.0f, 0.0f);
        glRotatef(static_cast<float>(-90 * entityitemframe->getRotation()), 0.0f, 0.0f, 1.0f);

        switch (entityitemframe->getRotation())
        {
        case 1:
            glTranslatef(-0.16f, -0.16f, 0.0f);
            break;

        case 2:
            glTranslatef(0.0f, -0.32f, 0.0f);
            break;

        case 3:
            glTranslatef(0.16f, -0.16f, 0.0f);
        }

        if (var3->item->getItem() == Item::map)
        {
            loadTexture("/misc/mapbg.png");
            Tessellator& var4 = Tessellator::instance;
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
            glScalef(0.00390625f, 0.00390625f, 0.00390625f);
            glTranslatef(-65.0f, -107.0f, -3.0f);
            glNormal3f(0.0f, 0.0f, -1.0f);
            var4.startDrawingQuads();
            int var5 = 7;
            var4.addVertexWithUV(static_cast<double>(0 - var5), static_cast<double>(128 + var5), 0.0, 0.0, 1.0);
            var4.addVertexWithUV(static_cast<double>(128 + var5), static_cast<double>(128 + var5), 0.0, 1.0, 1.0);
            var4.addVertexWithUV(static_cast<double>(128 + var5), static_cast<double>(0 - var5), 0.0, 1.0, 0.0);
            var4.addVertexWithUV(static_cast<double>(0 - var5), static_cast<double>(0 - var5), 0.0, 0.0, 0.0);
            var4.draw();
            MapData* var6 = Item::map->getMapData(var3->item, entityitemframe->worldObj);
            glTranslatef(0.0f, 0.0f, -1.0f);

            if (var6 != nullptr)
            {
                RenderManager::instance->itemRenderer->mapItemRenderer->renderMap(nullptr, RenderManager::instance->renderEngine, var6);
            }
        }
        else
        {
            TextureCompassFX* compass = TextureCompassFX::compassTexture;

            if (var3->item != nullptr && var3->item->getItem() == Item::compass && compass != nullptr)
            {
                const double savedAngle = compass->currentAngle;
                const double savedDelta = compass->angleDelta;
                compass->currentAngle = 0.0;
                compass->angleDelta = 0.0;
                compass->updateCompass(entityitemframe->worldObj, entityitemframe->posX, entityitemframe->posZ, static_cast<double>(RevisionEngine::util::MathHelper::wrapAngleTo180_float(static_cast<float>(180 + entityitemframe->getDirection() * 90))), false, true);

                RenderItem::renderInFrame = true;
                RenderManager::instance->renderEntityWithPosYaw(var3, 0.0, 0.0, 0.0, 0.0f, 0.0f);
                RenderItem::renderInFrame = false;

                compass->currentAngle = savedAngle;
                compass->angleDelta = savedDelta;
                compass->updateAnimation();
            }
            else
            {
                RenderItem::renderInFrame = true;
                RenderManager::instance->renderEntityWithPosYaw(var3, 0.0, 0.0, 0.0, 0.0f, 0.0f);
                RenderItem::renderInFrame = false;
            }
        }

        glPopMatrix();
        delete var3;
    }
}

void RenderItemFrame::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    func_82404_a(dynamic_cast<EntityItemFrame*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

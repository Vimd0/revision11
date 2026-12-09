#include "client/renderer/tileentity/TileEntityChestRenderer.h"

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockChest.h"
#include "client/model/ModelChest.h"
#include "client/model/ModelLargeChest.h"
#include "client/model/ModelRenderer.h"
#include "client/renderer/tileentity/ChestItemRenderHelper.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "world/level/block/entity/TileEntityChest.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"

namespace RevisionEngine
{

TileEntityChestRenderer::TileEntityChestRenderer()
{
    field_35377_b = new ModelChest();
    field_35378_c = new ModelLargeChest();
}

void TileEntityChestRenderer::func_35376_a(TileEntityChest* tileentitychest, double d, double d1, double d2, float f)
{
    // Beta terrain draws the chest as a normal atlas-lit block;
    // the chest model would otherwise render on top of it.
    if (util::EnvironmentMode::isBetaTerrain())
    {
        return;
    }
    int i;
    if (tileentitychest->worldObj == nullptr)
    {
        i = 0;
    }
    else
    {
        Block* block = tileentitychest->getBlockType();
        i = tileentitychest->getBlockMetadata();
        if (block != nullptr && i == 0)
        {
            static_cast<BlockChest*>(block)->unifyAdjacentChests(tileentitychest->worldObj, tileentitychest->xCoord, tileentitychest->yCoord, tileentitychest->zCoord);
            i = tileentitychest->getBlockMetadata();
        }
        tileentitychest->checkForAdjacentChests();
    }
    if (tileentitychest->adjacentChestZNeg != nullptr || tileentitychest->adjacentChestXNeg != nullptr)
    {
        return;
    }
    // Keep the lighting change scoped to the model draw
    RenderManager* renderManager = RenderManager::getInstance();
    const bool entityShading = renderManager == nullptr || renderManager->options == nullptr || renderManager->options->entityShading;
    const bool itemPreview = tileentitychest->worldObj == nullptr;
    const float itemAlpha = itemPreview && ChestItemRenderHelper::instance != nullptr ? ChestItemRenderHelper::instance->getItemAlpha() : 1.0f;
    const bool suppressChestLighting = !itemPreview && !entityShading;
    if (suppressChestLighting)
    {
        RenderHelper::disableStandardItemLighting();
    }
    ModelChest* modelchest;
    if (tileentitychest->adjacentChestXPos != nullptr || tileentitychest->adjacentChestZPos != nullptr)
    {
        modelchest = field_35378_c;
        bindTextureByName("/item/largechest.png");
    }
    else
    {
        modelchest = field_35377_b;
        bindTextureByName("/item/chest.png");
    }
    glPushMatrix();
    glEnable(32826);
    glColor4f(1.0f, 1.0f, 1.0f, itemAlpha);
    glTranslatef(static_cast<float>(d), static_cast<float>(d1) + 1.0f, static_cast<float>(d2) + 1.0f);
    glScalef(1.0f, -1.0f, -1.0f);
    glTranslatef(0.5f, 0.5f, 0.5f);
    int j = 0;
    if (i == 2)
    {
        j = 180;
    }
    if (i == 3)
    {
        j = 0;
    }
    if (i == 4)
    {
        j = 90;
    }
    if (i == 5)
    {
        j = -90;
    }
    if (i == 2 && tileentitychest->adjacentChestXPos != nullptr)
    {
        glTranslatef(1.0f, 0.0f, 0.0f);
    }
    if (i == 5 && tileentitychest->adjacentChestZPos != nullptr)
    {
        glTranslatef(0.0f, 0.0f, -1.0f);
    }
    glRotatef(static_cast<float>(j), 0.0f, 1.0f, 0.0f);
    glTranslatef(-0.5f, -0.5f, -0.5f);
    float f1 = tileentitychest->prevLidAngle + (tileentitychest->lidAngle - tileentitychest->prevLidAngle) * f;
    if (tileentitychest->adjacentChestZNeg != nullptr)
    {
        float f2 = tileentitychest->adjacentChestZNeg->prevLidAngle + (tileentitychest->adjacentChestZNeg->lidAngle - tileentitychest->adjacentChestZNeg->prevLidAngle) * f;
        if (f2 > f1)
        {
            f1 = f2;
        }
    }
    if (tileentitychest->adjacentChestXNeg != nullptr)
    {
        float f3 = tileentitychest->adjacentChestXNeg->prevLidAngle + (tileentitychest->adjacentChestXNeg->lidAngle - tileentitychest->adjacentChestXNeg->prevLidAngle) * f;
        if (f3 > f1)
        {
            f1 = f3;
        }
    }
    f1 = 1.0f - f1;
    f1 = 1.0f - f1 * f1 * f1;
    modelchest->chestLid->rotateAngleX = -((f1 * 3.141593f) / 2.0f);
    modelchest->func_35402_a();
    glDisable(32826);
    glPopMatrix();
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    if (suppressChestLighting)
    {
        RenderHelper::enableStandardItemLighting(false);
    }
}

void TileEntityChestRenderer::renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f)
{
    func_35376_a(static_cast<TileEntityChest*>(tileentity), d, d1, d2, f);
}

} // namespace RevisionEngine


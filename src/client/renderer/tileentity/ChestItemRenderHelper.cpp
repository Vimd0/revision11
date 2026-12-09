#include "client/renderer/tileentity/ChestItemRenderHelper.h"

#include "world/level/block/entity/TileEntityChest.h"
#include "client/renderer/tileentity/TileEntityRenderer.h"

namespace RevisionEngine
{

ChestItemRenderHelper* ChestItemRenderHelper::instance = new ChestItemRenderHelper();

ChestItemRenderHelper::ChestItemRenderHelper() : itemAlpha(1.0f)
{
    field_35610_b = new TileEntityChest();
    instance = this;
}

void ChestItemRenderHelper::func_35609_a(Block* block, int i, float f, float alpha)
{
    (void)block;
    (void)i;
    (void)f;
    itemAlpha = alpha < 0.0f ? 0.0f : (alpha > 1.0f ? 1.0f : alpha);
    TileEntityRenderer::instance->renderTileEntityAt(field_35610_b, 0.0, 0.0, 0.0, 0.0f);
}

float ChestItemRenderHelper::getItemAlpha() const
{
    return itemAlpha;
}

} // namespace RevisionEngine


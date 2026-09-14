#include "renderer/ChestItemRenderHelper.h"

#include "tileentity/TileEntityChest.h"
#include "renderer/TileEntityRenderer.h"

namespace RevisionEngine
{

ChestItemRenderHelper* ChestItemRenderHelper::instance = new ChestItemRenderHelper();

ChestItemRenderHelper::ChestItemRenderHelper()
{
    field_35610_b = new TileEntityChest();
    instance = this;
}

void ChestItemRenderHelper::func_35609_a(Block* block, int i, float f)
{
    (void)block;
    (void)i;
    (void)f;
    TileEntityRenderer::instance->renderTileEntityAt(field_35610_b, 0.0, 0.0, 0.0, 0.0f);
}

} // namespace RevisionEngine


#include "client/renderer/tileentity/TileEntityRendererPiston.h"

#include "client/Minecraft.h"
#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockPistonBase.h"
#include "world/level/block/BlockPistonExtension.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/Tessellator.h"
#include "world/level/block/entity/TileEntityPiston.h"
#include "world/level/World.h"

namespace RevisionEngine
{

TileEntityRendererPiston::TileEntityRendererPiston()
{
}

void TileEntityRendererPiston::func_31070_a(TileEntityPiston* tileentitypiston, double d, double d1, double d2, float f)
{
    Block* block = Block::blocksList[tileentitypiston->getStoredBlockID()];
    if (block != nullptr && tileentitypiston->func_31008_a(f) < 1.0f)
    {
        Tessellator& tessellator = Tessellator::instance;
        bindTextureByName("/terrain.png");
        RenderHelper::disableStandardItemLighting();
        glBlendFunc(770, 771);
        glEnable(3042);
        glDisable(2884);
        if (RevisionEngine::client::Minecraft::isAmbientOcclusionEnabled())
        {
            glShadeModel(7425);
        }
        else
        {
            glShadeModel(7424);
        }
        tessellator.startDrawingQuads();
        tessellator.setTranslationD((static_cast<float>(d) - static_cast<float>(tileentitypiston->xCoord)) + tileentitypiston->func_31017_b(f), (static_cast<float>(d1) - static_cast<float>(tileentitypiston->yCoord)) + tileentitypiston->func_31014_c(f), (static_cast<float>(d2) - static_cast<float>(tileentitypiston->zCoord)) + tileentitypiston->func_31013_d(f));
        tessellator.setColorOpaque(1, 1, 1);
        if (block == Block::pistonExtension && tileentitypiston->func_31008_a(f) < 0.5f)
        {
            field_31071_b->renderPistonExtensionAllFaces(block, tileentitypiston->xCoord, tileentitypiston->yCoord, tileentitypiston->zCoord, false);
        }
        else if (tileentitypiston->func_31012_k() && !tileentitypiston->isExtending())
        {
            Block::pistonExtension->func_31052_a_(static_cast<BlockPistonBase*>(block)->func_31040_i());
            field_31071_b->renderPistonExtensionAllFaces(Block::pistonExtension, tileentitypiston->xCoord, tileentitypiston->yCoord, tileentitypiston->zCoord, tileentitypiston->func_31008_a(f) < 0.5f);
            Block::pistonExtension->func_31051_a();
            tessellator.setTranslationD(static_cast<float>(d) - static_cast<float>(tileentitypiston->xCoord), static_cast<float>(d1) - static_cast<float>(tileentitypiston->yCoord), static_cast<float>(d2) - static_cast<float>(tileentitypiston->zCoord));
            field_31071_b->renderPistonBaseAllFaces(block, tileentitypiston->xCoord, tileentitypiston->yCoord, tileentitypiston->zCoord);
        }
        else
        {
            field_31071_b->renderBlockAllFaces(block, tileentitypiston->xCoord, tileentitypiston->yCoord, tileentitypiston->zCoord);
        }
        tessellator.setTranslationD(0.0, 0.0, 0.0);
        tessellator.draw();
        RenderHelper::enableStandardItemLighting();
    }
}

void TileEntityRendererPiston::func_31069_a(World* world)
{
    field_31071_b = new RenderBlocks(world);
}

void TileEntityRendererPiston::renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f)
{
    func_31070_a(static_cast<TileEntityPiston*>(tileentity), d, d1, d2, f);
}

} // namespace RevisionEngine


#include "client/renderer/RenderBlocks.h"

#include "platform/GL.h"
#include "client/Minecraft.h"
#include "util/ConsoleColours.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockBed.h"
#include "world/level/block/BlockBrewingStand.h"
#include "world/level/block/BlockCauldron.h"
#include "world/level/block/BlockDragonEgg.h"
#include "world/level/block/BlockEndPortalFrame.h"
#include "world/level/block/BlockFence.h"
#include "world/level/block/BlockFenceGate.h"
#include "world/level/block/BlockFire.h"
#include "world/level/block/BlockFluid.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockLeaves.h"
#include "world/level/block/BlockPane.h"
#include "world/level/block/BlockPistonBase.h"
#include "world/level/block/BlockPistonExtension.h"
#include "world/level/block/BlockRail.h"
#include "world/level/block/BlockRedstoneRepeater.h"
#include "world/level/block/BlockRedstoneWire.h"
#include "world/level/block/BlockStem.h"
#include "world/level/block/BlockTallGrass.h"
#include "client/renderer/tileentity/ChestItemRenderHelper.h"
#include "world/Direction.h"
#include "client/renderer/entity/EntityRenderer.h"
#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "client/renderer/Tessellator.h"
#include "client/renderer/RenderHelper.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

#include <cmath>
#include <cstdint>

namespace RevisionEngine
{

bool RenderBlocks::fancyGrass = true;

RenderBlocks::RenderBlocks(IBlockAccess* iblockaccess)
{
    overrideBlockTexture = -1;
    flipTexture = false;
    renderAllFaces = false;
    useInventoryTint = true;
    glintOverride = false;
    consoleItemShade = false;
    consoleTopColor = -1;
    consoleBlockColor = -1;
    consoleGrassOverlay = false;
    pocketHeldGrass = false;
    uvRotateEast = 0;
    uvRotateWest = 0;
    uvRotateSouth = 0;
    uvRotateNorth = 0;
    uvRotateTop = 0;
    uvRotateBottom = 0;
    enableAO = false;
    aoType = 1;
    blockAccess = iblockaccess;
    renderBlock = nullptr;
    renderMinX = 0.0;
    renderMaxX = 1.0;
    renderMinY = 0.0;
    renderMaxY = 1.0;
    renderMinZ = 0.0;
    renderMaxZ = 1.0;
    lockBlockBounds = false;
    partialRenderBounds = false;
    for (int i = 0; i < 256; i++)
    {
        Block* block = Block::blocksList[static_cast<std::size_t>(i)];
        if (block == nullptr)
        {
            continue;
        }
        if (block == Block::ice)
        {
            catchesLight[static_cast<std::size_t>(i)] = true;
        }
        if (block->renderAsNormalBlock() && block->isOpaqueCube())
        {
            catchesLight[static_cast<std::size_t>(i)] = true;
        }
    }
}

RenderBlocks::RenderBlocks()
{
    overrideBlockTexture = -1;
    flipTexture = false;
    renderAllFaces = false;
    useInventoryTint = true;
    glintOverride = false;
    consoleItemShade = false;
    consoleTopColor = -1;
    consoleBlockColor = -1;
    consoleGrassOverlay = false;
    pocketHeldGrass = false;
    uvRotateEast = 0;
    uvRotateWest = 0;
    uvRotateSouth = 0;
    uvRotateNorth = 0;
    uvRotateTop = 0;
    uvRotateBottom = 0;
    enableAO = false;
    aoType = 1;
    blockAccess = nullptr;
    renderBlock = nullptr;
    renderMinX = 0.0;
    renderMaxX = 1.0;
    renderMinY = 0.0;
    renderMaxY = 1.0;
    renderMinZ = 0.0;
    renderMaxZ = 1.0;
    lockBlockBounds = false;
    partialRenderBounds = false;
}

void RenderBlocks::setOverrideBlockTexture(int i)
{
    overrideBlockTexture = i;
}

void RenderBlocks::setRenderBounds(double d, double d1, double d2, double d3, double d4, double d5)
{
    if (lockBlockBounds)
    {
        return;
    }
    renderMinX = d;
    renderMaxX = d3;
    renderMinY = d1;
    renderMaxY = d4;
    renderMinZ = d2;
    renderMaxZ = d5;
    partialRenderBounds = updatePartialRenderBounds();
}

void RenderBlocks::setRenderBoundsFromBlock(Block* blockIn)
{
    if (lockBlockBounds)
    {
        return;
    }
    renderBlock = blockIn;
    renderMinX = blockIn->minX;
    renderMaxX = blockIn->maxX;
    renderMinY = blockIn->minY;
    renderMaxY = blockIn->maxY;
    renderMinZ = blockIn->minZ;
    renderMaxZ = blockIn->maxZ;
    partialRenderBounds = updatePartialRenderBounds();
}

bool RenderBlocks::updatePartialRenderBounds()
{
    return RevisionEngine::client::Minecraft::isAmbientOcclusionEnabled() && RevisionEngine::client::Minecraft::theMinecraft != nullptr && RevisionEngine::client::Minecraft::theMinecraft->gameSettings->ambientOcclusion >= 2 && (renderMinX > 0.0 || renderMaxX < 1.0 || renderMinY > 0.0 || renderMaxY < 1.0 || renderMinZ > 0.0 || renderMaxZ < 1.0);
}

void RenderBlocks::overrideBlockBounds(double d, double d1, double d2, double d3, double d4, double d5)
{
    renderMinX = d;
    renderMaxX = d3;
    renderMinY = d1;
    renderMaxY = d4;
    renderMinZ = d2;
    renderMaxZ = d5;
    lockBlockBounds = true;
    partialRenderBounds = updatePartialRenderBounds();
}

void RenderBlocks::unlockBlockBounds()
{
    lockBlockBounds = false;
}

double RenderBlocks::effMinX() const
{
    return renderMinX;
}

double RenderBlocks::effMaxX() const
{
    return renderMaxX;
}

double RenderBlocks::effMinY() const
{
    return renderMinY;
}

double RenderBlocks::effMaxY() const
{
    return renderMaxY;
}

double RenderBlocks::effMinZ() const
{
    return renderMinZ;
}

double RenderBlocks::effMaxZ() const
{
    return renderMaxZ;
}

void RenderBlocks::clearOverrideBlockTexture()
{
    overrideBlockTexture = -1;
}

void RenderBlocks::renderBlockUsingTexture(Block* block, int i, int j, int k, int l)
{
    overrideBlockTexture = l;
    renderBlockByRenderType(block, i, j, k);
    overrideBlockTexture = -1;
}

void RenderBlocks::renderBlockAllFaces(Block* block, int i, int j, int k)
{
    renderAllFaces = true;
    renderBlockByRenderType(block, i, j, k);
    renderAllFaces = false;
}

void RenderBlocks::renderPistonBaseAllFaces(Block* block, int i, int j, int k)
{
    renderAllFaces = true;
    renderPistonBase(block, i, j, k, true);
    renderAllFaces = false;
}

void RenderBlocks::renderPistonExtensionAllFaces(Block* block, int i, int j, int k, bool flag)
{
    renderAllFaces = true;
    renderPistonExtension(block, i, j, k, flag);
    renderAllFaces = false;
}

bool RenderBlocks::renderPistonBase(Block* block, int i, int j, int k, bool flag)
{
    int l = blockAccess->getBlockMetadata(i, j, k);
    bool flag1 = flag || (l & 8) != 0;
    int i1 = BlockPistonBase::getOrientation(l);
    if (flag1)
    {
        switch (i1)
        {
            case 0:
                uvRotateEast = 3;
                uvRotateWest = 3;
                uvRotateSouth = 3;
                uvRotateNorth = 3;
                setRenderBounds(0.0, 0.25, 0.0, 1.0, 1.0, 1.0);
                break;

            case 1:
                setRenderBounds(0.0, 0.0, 0.0, 1.0, 0.75, 1.0);
                break;

            case 2:
                uvRotateSouth = 1;
                uvRotateNorth = 2;
                setRenderBounds(0.0, 0.0, 0.25, 1.0, 1.0, 1.0);
                break;

            case 3:
                uvRotateSouth = 2;
                uvRotateNorth = 1;
                uvRotateTop = 3;
                uvRotateBottom = 3;
                setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 0.75);
                break;

            case 4:
                uvRotateEast = 1;
                uvRotateWest = 2;
                uvRotateTop = 2;
                uvRotateBottom = 1;
                setRenderBounds(0.25, 0.0, 0.0, 1.0, 1.0, 1.0);
                break;

            case 5:
                uvRotateEast = 2;
                uvRotateWest = 1;
                uvRotateTop = 1;
                uvRotateBottom = 2;
                setRenderBounds(0.0, 0.0, 0.0, 0.75, 1.0, 1.0);
                break;
        }
        renderStandardBlock(block, i, j, k);
        uvRotateEast = 0;
        uvRotateWest = 0;
        uvRotateSouth = 0;
        uvRotateNorth = 0;
        uvRotateTop = 0;
        uvRotateBottom = 0;
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    }
    else
    {
        switch (i1)
        {
            case 0:
                uvRotateEast = 3;
                uvRotateWest = 3;
                uvRotateSouth = 3;
                uvRotateNorth = 3;
                break;

            case 2:
                uvRotateSouth = 1;
                uvRotateNorth = 2;
                break;

            case 3:
                uvRotateSouth = 2;
                uvRotateNorth = 1;
                uvRotateTop = 3;
                uvRotateBottom = 3;
                break;

            case 4:
                uvRotateEast = 1;
                uvRotateWest = 2;
                uvRotateTop = 2;
                uvRotateBottom = 1;
                break;

            case 5:
                uvRotateEast = 2;
                uvRotateWest = 1;
                uvRotateTop = 1;
                uvRotateBottom = 2;
                break;
        }
        renderStandardBlock(block, i, j, k);
        uvRotateEast = 0;
        uvRotateWest = 0;
        uvRotateSouth = 0;
        uvRotateNorth = 0;
        uvRotateTop = 0;
        uvRotateBottom = 0;
    }
    return true;
}

void RenderBlocks::renderPistonRodUD(double d, double d1, double d2, double d3, double d4, double d5, float f, double d6)
{
    int i = 108;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    Tessellator& tessellator = Tessellator::instance;
    double d7 = static_cast<float>(j) / 256.0f;
    double d8 = static_cast<float>(k) / 256.0f;
    double d9 = (static_cast<double>(j) + d6 - 0.01) / 256.0;
    double d10 = (static_cast<double>(static_cast<float>(k) + 4.0f) - 0.01) / 256.0;
    tessellator.setColorOpaque_F(f, f, f);
    tessellator.addVertexWithUV(d, d3, d4, d9, d8);
    tessellator.addVertexWithUV(d, d2, d4, d7, d8);
    tessellator.addVertexWithUV(d1, d2, d5, d7, d10);
    tessellator.addVertexWithUV(d1, d3, d5, d9, d10);
}

void RenderBlocks::renderPistonRodSN(double d, double d1, double d2, double d3, double d4, double d5, float f, double d6)
{
    int i = 108;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    Tessellator& tessellator = Tessellator::instance;
    double d7 = static_cast<float>(j) / 256.0f;
    double d8 = static_cast<float>(k) / 256.0f;
    double d9 = (static_cast<double>(j) + d6 - 0.01) / 256.0;
    double d10 = (static_cast<double>(static_cast<float>(k) + 4.0f) - 0.01) / 256.0;
    tessellator.setColorOpaque_F(f, f, f);
    tessellator.addVertexWithUV(d, d2, d5, d9, d8);
    tessellator.addVertexWithUV(d, d2, d4, d7, d8);
    tessellator.addVertexWithUV(d1, d3, d4, d7, d10);
    tessellator.addVertexWithUV(d1, d3, d5, d9, d10);
}

void RenderBlocks::renderPistonRodEW(double d, double d1, double d2, double d3, double d4, double d5, float f, double d6)
{
    int i = 108;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    Tessellator& tessellator = Tessellator::instance;
    double d7 = static_cast<float>(j) / 256.0f;
    double d8 = static_cast<float>(k) / 256.0f;
    double d9 = (static_cast<double>(j) + d6 - 0.01) / 256.0;
    double d10 = (static_cast<double>(static_cast<float>(k) + 4.0f) - 0.01) / 256.0;
    tessellator.setColorOpaque_F(f, f, f);
    tessellator.addVertexWithUV(d1, d2, d4, d9, d8);
    tessellator.addVertexWithUV(d, d2, d4, d7, d8);
    tessellator.addVertexWithUV(d, d3, d5, d7, d10);
    tessellator.addVertexWithUV(d1, d3, d5, d9, d10);
}

bool RenderBlocks::renderPistonExtension(Block* block, int i, int j, int k, bool flag)
{
    int l = blockAccess->getBlockMetadata(i, j, k);
    int i1 = BlockPistonExtension::func_31050_c(l);
    float f = block->getBlockBrightness(blockAccess, i, j, k);
    float f1 = flag ? 1.0f : 0.5f;
    double d = flag ? 16.0 : 8.0;
    switch (i1)
    {
        case 0:
            uvRotateEast = 3;
            uvRotateWest = 3;
            uvRotateSouth = 3;
            uvRotateNorth = 3;
            setRenderBounds(0.0, 0.0, 0.0, 1.0, 0.25, 1.0);
            renderStandardBlock(block, i, j, k);
            renderPistonRodUD(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.625f, static_cast<float>(j) + 0.25f, static_cast<float>(j) + 0.25f + f1, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.625f, f * 0.8f, d);
            renderPistonRodUD(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.375f, static_cast<float>(j) + 0.25f, static_cast<float>(j) + 0.25f + f1, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.375f, f * 0.8f, d);
            renderPistonRodUD(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.375f, static_cast<float>(j) + 0.25f, static_cast<float>(j) + 0.25f + f1, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.625f, f * 0.6f, d);
            renderPistonRodUD(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.625f, static_cast<float>(j) + 0.25f, static_cast<float>(j) + 0.25f + f1, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.375f, f * 0.6f, d);
            break;

        case 1:
            setRenderBounds(0.0, 0.75, 0.0, 1.0, 1.0, 1.0);
            renderStandardBlock(block, i, j, k);
            renderPistonRodUD(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.625f, (static_cast<float>(j) - 0.25f + 1.0f) - f1, static_cast<float>(j) - 0.25f + 1.0f, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.625f, f * 0.8f, d);
            renderPistonRodUD(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.375f, (static_cast<float>(j) - 0.25f + 1.0f) - f1, static_cast<float>(j) - 0.25f + 1.0f, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.375f, f * 0.8f, d);
            renderPistonRodUD(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.375f, (static_cast<float>(j) - 0.25f + 1.0f) - f1, static_cast<float>(j) - 0.25f + 1.0f, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.625f, f * 0.6f, d);
            renderPistonRodUD(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.625f, (static_cast<float>(j) - 0.25f + 1.0f) - f1, static_cast<float>(j) - 0.25f + 1.0f, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.375f, f * 0.6f, d);
            break;

        case 2:
            uvRotateSouth = 1;
            uvRotateNorth = 2;
            setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 0.25);
            renderStandardBlock(block, i, j, k);
            renderPistonRodSN(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.375f, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.375f, static_cast<float>(k) + 0.25f, static_cast<float>(k) + 0.25f + f1, f * 0.6f, d);
            renderPistonRodSN(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.625f, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.625f, static_cast<float>(k) + 0.25f, static_cast<float>(k) + 0.25f + f1, f * 0.6f, d);
            renderPistonRodSN(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.625f, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.375f, static_cast<float>(k) + 0.25f, static_cast<float>(k) + 0.25f + f1, f * 0.5f, d);
            renderPistonRodSN(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.375f, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.625f, static_cast<float>(k) + 0.25f, static_cast<float>(k) + 0.25f + f1, f, d);
            break;

        case 3:
            uvRotateSouth = 2;
            uvRotateNorth = 1;
            uvRotateTop = 3;
            uvRotateBottom = 3;
            setRenderBounds(0.0, 0.0, 0.75, 1.0, 1.0, 1.0);
            renderStandardBlock(block, i, j, k);
            renderPistonRodSN(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.375f, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.375f, (static_cast<float>(k) - 0.25f + 1.0f) - f1, static_cast<float>(k) - 0.25f + 1.0f, f * 0.6f, d);
            renderPistonRodSN(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.625f, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.625f, (static_cast<float>(k) - 0.25f + 1.0f) - f1, static_cast<float>(k) - 0.25f + 1.0f, f * 0.6f, d);
            renderPistonRodSN(static_cast<float>(i) + 0.375f, static_cast<float>(i) + 0.625f, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.375f, (static_cast<float>(k) - 0.25f + 1.0f) - f1, static_cast<float>(k) - 0.25f + 1.0f, f * 0.5f, d);
            renderPistonRodSN(static_cast<float>(i) + 0.625f, static_cast<float>(i) + 0.375f, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.625f, (static_cast<float>(k) - 0.25f + 1.0f) - f1, static_cast<float>(k) - 0.25f + 1.0f, f, d);
            break;

        case 4:
            uvRotateEast = 1;
            uvRotateWest = 2;
            uvRotateTop = 2;
            uvRotateBottom = 1;
            setRenderBounds(0.0, 0.0, 0.0, 0.25, 1.0, 1.0);
            renderStandardBlock(block, i, j, k);
            renderPistonRodEW(static_cast<float>(i) + 0.25f, static_cast<float>(i) + 0.25f + f1, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.375f, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.375f, f * 0.5f, d);
            renderPistonRodEW(static_cast<float>(i) + 0.25f, static_cast<float>(i) + 0.25f + f1, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.625f, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.625f, f, d);
            renderPistonRodEW(static_cast<float>(i) + 0.25f, static_cast<float>(i) + 0.25f + f1, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.625f, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.375f, f * 0.6f, d);
            renderPistonRodEW(static_cast<float>(i) + 0.25f, static_cast<float>(i) + 0.25f + f1, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.375f, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.625f, f * 0.6f, d);
            break;

        case 5:
            uvRotateEast = 2;
            uvRotateWest = 1;
            uvRotateTop = 1;
            uvRotateBottom = 2;
            setRenderBounds(0.75, 0.0, 0.0, 1.0, 1.0, 1.0);
            renderStandardBlock(block, i, j, k);
            renderPistonRodEW((static_cast<float>(i) - 0.25f + 1.0f) - f1, static_cast<float>(i) - 0.25f + 1.0f, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.375f, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.375f, f * 0.5f, d);
            renderPistonRodEW((static_cast<float>(i) - 0.25f + 1.0f) - f1, static_cast<float>(i) - 0.25f + 1.0f, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.625f, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.625f, f, d);
            renderPistonRodEW((static_cast<float>(i) - 0.25f + 1.0f) - f1, static_cast<float>(i) - 0.25f + 1.0f, static_cast<float>(j) + 0.375f, static_cast<float>(j) + 0.625f, static_cast<float>(k) + 0.375f, static_cast<float>(k) + 0.375f, f * 0.6f, d);
            renderPistonRodEW((static_cast<float>(i) - 0.25f + 1.0f) - f1, static_cast<float>(i) - 0.25f + 1.0f, static_cast<float>(j) + 0.625f, static_cast<float>(j) + 0.375f, static_cast<float>(k) + 0.625f, static_cast<float>(k) + 0.625f, f * 0.6f, d);
            break;
    }
    uvRotateEast = 0;
    uvRotateWest = 0;
    uvRotateSouth = 0;
    uvRotateNorth = 0;
    uvRotateTop = 0;
    uvRotateBottom = 0;
    setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    return true;
}

bool RenderBlocks::renderLightOnBlock(int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return false;
}

bool RenderBlocks::renderBlockByRenderType(Block* block, int i, int j, int k)
{
    int l = block->getRenderType();
    block->setBlockBoundsBasedOnState(blockAccess, i, j, k);
    setRenderBoundsFromBlock(block);
    if (l == 0)
    {
        return renderStandardBlock(block, i, j, k);
    }
    if (l == 4)
    {
        return renderBlockFluids(block, i, j, k);
    }
    if (l == 1)
    {
        return renderCrossedSquares(block, i, j, k);
    }
    if (l == 10)
    {
        return renderBlockStairs(block, i, j, k);
    }
    if (l == 13)
    {
        return renderBlockCactus(block, i, j, k);
    }
    if (l == 19)
    {
        return renderBlockStem(block, i, j, k);
    }
    if (l == 23)
    {
        return renderBlockLilyPad(block, i, j, k);
    }
    if (l == 6)
    {
        return renderBlockCrops(block, i, j, k);
    }
    if (l == 2)
    {
        return renderBlockTorch(block, i, j, k);
    }
    if (l == 3)
    {
        return renderBlockFire(block, i, j, k);
    }
    if (l == 5)
    {
        return renderBlockRedstoneWire(block, i, j, k);
    }
    if (l == 8)
    {
        return renderBlockLadder(block, i, j, k);
    }
    if (l == 7)
    {
        return renderBlockDoor(block, i, j, k);
    }
    if (l == 9)
    {
        return renderBlockMinecartTrack(static_cast<BlockRail*>(block), i, j, k);
    }
    if (l == 27)
    {
        return renderBlockDragonEgg(static_cast<BlockDragonEgg*>(block), i, j, k);
    }
    if (l == 11)
    {
        return renderBlockFence(static_cast<BlockFence*>(block), i, j, k);
    }
    if (l == 12)
    {
        return renderBlockLever(block, i, j, k);
    }
    if (l == 14)
    {
        return renderBlockBed(block, i, j, k);
    }
    if (l == 15)
    {
        return renderBlockRepeater(block, i, j, k);
    }
    if (l == 16)
    {
        return renderPistonBase(block, i, j, k, false);
    }
    if (l == 17)
    {
        return renderPistonExtension(block, i, j, k, true);
    }
    if (l == 18)
    {
        return renderBlockPane(static_cast<BlockPane*>(block), i, j, k);
    }
    if (l == 20)
    {
        return renderBlockVine(block, i, j, k);
    }
    if (l == 21)
    {
        return renderBlockFenceGate(static_cast<BlockFenceGate*>(block), i, j, k);
    }
    if (l == 24)
    {
        return renderBlockCauldron(static_cast<BlockCauldron*>(block), i, j, k);
    }
    if (l == 25)
    {
        return renderBlockBrewingStand(static_cast<BlockBrewingStand*>(block), i, j, k);
    }
    if (l == 26)
    {
        return renderBlockEndPortalFrame(block, i, j, k);
    }
    return false;
}

bool RenderBlocks::renderCrossedSquares(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f = 1.0f;
    int l = block->colorMultiplier(blockAccess, i, j, k);
    float f1 = static_cast<float>(l >> 16 & 0xff) / 255.0f;
    float f2 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
    float f3 = static_cast<float>(l & 0xff) / 255.0f;
    if (EntityRenderer::anaglyphEnable)
    {
        float f4 = (f1 * 30.0f + f2 * 59.0f + f3 * 11.0f) / 100.0f;
        float f5 = (f1 * 30.0f + f2 * 70.0f) / 100.0f;
        float f6 = (f1 * 30.0f + f3 * 70.0f) / 100.0f;
        f1 = f4;
        f2 = f5;
        f3 = f6;
    }
    tessellator.setColorOpaque_F(f * f1, f * f2, f * f3);
    double d = i;
    double d1 = j;
    double d2 = k;
    if (block == static_cast<Block*>(Block::tallGrass))
    {
        std::int64_t l1 = static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(i) * 0x2fc20fu)) ^ static_cast<std::int64_t>(k) * 0x6ebfff5LL ^ static_cast<std::int64_t>(j);
        l1 = l1 * l1 * 0x285b825LL + l1 * 11LL;
        d += (static_cast<double>(static_cast<float>(l1 >> 16 & 15) / 15.0f) - 0.5) * 0.5;
        d1 += (static_cast<double>(static_cast<float>(l1 >> 20 & 15) / 15.0f) - 1.0) * 0.20000000000000001;
        d2 += (static_cast<double>(static_cast<float>(l1 >> 24 & 15) / 15.0f) - 0.5) * 0.5;
    }
    drawCrossedSquares(block, blockAccess->getBlockMetadata(i, j, k), d, d1, d2);
    return true;
}

void RenderBlocks::drawCrossedSquares(Block* block, int i, double d, double d1, double d2)
{
    Tessellator& tessellator = Tessellator::instance;
    int j = block->getBlockTextureFromSideAndMetadata(0, i);
    if (overrideBlockTexture >= 0)
    {
        j = overrideBlockTexture;
    }
    int k = (j & 0xf) << 4;
    int l = j & 0xf0;
    double d3 = static_cast<float>(k) / 256.0f;
    double d4 = (static_cast<float>(k) + 15.99f) / 256.0f;
    double d5 = static_cast<float>(l) / 256.0f;
    double d6 = (static_cast<float>(l) + 15.99f) / 256.0f;
    double d7 = (d + 0.5) - 0.45000000000000001;
    double d8 = d + 0.5 + 0.45000000000000001;
    double d9 = (d2 + 0.5) - 0.45000000000000001;
    double d10 = d2 + 0.5 + 0.45000000000000001;
    tessellator.addVertexWithUV(d7, d1 + 1.0, d9, d3, d5);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d9, d3, d6);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d10, d4, d6);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d10, d4, d5);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d10, d3, d5);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d10, d3, d6);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d9, d4, d6);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d9, d4, d5);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d10, d3, d5);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d10, d3, d6);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d9, d4, d6);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d9, d4, d5);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d9, d3, d5);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d9, d3, d6);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d10, d4, d6);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d10, d4, d5);
}

bool RenderBlocks::renderBlockStairs(Block* block, int i, int j, int k)
{
    bool flag = false;
    int l = blockAccess->getBlockMetadata(i, j, k);
    if (l == 0)
    {
        block->setBlockBounds(0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 1.0f);
        setRenderBounds(0.0, 0.0, 0.0, 0.5, 0.5, 1.0);
        renderStandardBlock(block, i, j, k);
        block->setBlockBounds(0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        setRenderBounds(0.5, 0.0, 0.0, 1.0, 1.0, 1.0);
        renderStandardBlock(block, i, j, k);
        flag = true;
    }
    else if (l == 1)
    {
        block->setBlockBounds(0.0f, 0.0f, 0.0f, 0.5f, 1.0f, 1.0f);
        setRenderBounds(0.0, 0.0, 0.0, 0.5, 1.0, 1.0);
        renderStandardBlock(block, i, j, k);
        block->setBlockBounds(0.5f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f);
        setRenderBounds(0.5, 0.0, 0.0, 1.0, 0.5, 1.0);
        renderStandardBlock(block, i, j, k);
        flag = true;
    }
    else if (l == 2)
    {
        block->setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f);
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 0.5, 0.5);
        renderStandardBlock(block, i, j, k);
        block->setBlockBounds(0.0f, 0.0f, 0.5f, 1.0f, 1.0f, 1.0f);
        setRenderBounds(0.0, 0.0, 0.5, 1.0, 1.0, 1.0);
        renderStandardBlock(block, i, j, k);
        flag = true;
    }
    else if (l == 3)
    {
        block->setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.5f);
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 0.5);
        renderStandardBlock(block, i, j, k);
        block->setBlockBounds(0.0f, 0.0f, 0.5f, 1.0f, 0.5f, 1.0f);
        setRenderBounds(0.0, 0.0, 0.5, 1.0, 0.5, 1.0);
        renderStandardBlock(block, i, j, k);
        flag = true;
    }
    block->setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    return flag;
}

bool RenderBlocks::renderBlockFluids(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = block->colorMultiplier(blockAccess, i, j, k);
    float f = static_cast<float>(l >> 16 & 0xff) / 255.0f;
    float f1 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
    float f2 = static_cast<float>(l & 0xff) / 255.0f;
    bool flag = block->shouldSideBeRendered(blockAccess, i, j + 1, k, 1);
    bool flag1 = block->shouldSideBeRendered(blockAccess, i, j - 1, k, 0);
    std::array<bool, 4> aflag{};
    aflag[0] = block->shouldSideBeRendered(blockAccess, i, j, k - 1, 2);
    aflag[1] = block->shouldSideBeRendered(blockAccess, i, j, k + 1, 3);
    aflag[2] = block->shouldSideBeRendered(blockAccess, i - 1, j, k, 4);
    aflag[3] = block->shouldSideBeRendered(blockAccess, i + 1, j, k, 5);
    if (!flag && !flag1 && !aflag[0] && !aflag[1] && !aflag[2] && !aflag[3])
    {
        return false;
    }
    bool flag2 = false;
    float f3 = 0.5f;
    float f4 = 1.0f;
    float f5 = 0.8f;
    float f6 = 0.6f;
    double d = 0.0;
    double d1 = 1.0;
    Material* material = block->blockMaterial;
    int i1 = blockAccess->getBlockMetadata(i, j, k);
    double d2 = getFluidHeight(i, j, k, material);
    double d3 = getFluidHeight(i, j, k + 1, material);
    double d4 = getFluidHeight(i + 1, j, k + 1, material);
    double d5 = getFluidHeight(i + 1, j, k, material);
    double d6 = 0.0010000000474974513;
    if (renderAllFaces || flag)
    {
        flag2 = true;
        int j1 = block->getBlockTextureFromSideAndMetadata(1, i1);
        float f8 = static_cast<float>(BlockFluid::func_293_a(blockAccess, i, j, k, material));
        if (f8 > -999.0f)
        {
            j1 = block->getBlockTextureFromSideAndMetadata(2, i1);
        }
        d2 -= d6;
        d3 -= d6;
        d4 -= d6;
        d5 -= d6;
        int i2 = (j1 & 0xf) << 4;
        int k2 = j1 & 0xf0;
        double d7 = (static_cast<double>(i2) + 8.0) / 256.0;
        double d8 = (static_cast<double>(k2) + 8.0) / 256.0;
        if (f8 < -999.0f)
        {
            f8 = 0.0f;
        }
        else
        {
            d7 = static_cast<float>(i2 + 16) / 256.0f;
            d8 = static_cast<float>(k2 + 16) / 256.0f;
        }
        double d10 = static_cast<double>(RevisionEngine::util::MathHelper::sin(f8) * 8.0f) / 256.0;
        double d12 = static_cast<double>(RevisionEngine::util::MathHelper::cos(f8) * 8.0f) / 256.0;
        tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
        float f9 = 1.0f;
        tessellator.setColorOpaque_F(f4 * f9 * f, f4 * f9 * f1, f4 * f9 * f2);
        tessellator.addVertexWithUV(i + 0, static_cast<double>(j) + d2, k + 0, d7 - d12 - d10, (d8 - d12) + d10);
        tessellator.addVertexWithUV(i + 0, static_cast<double>(j) + d3, k + 1, (d7 - d12) + d10, d8 + d12 + d10);
        tessellator.addVertexWithUV(i + 1, static_cast<double>(j) + d4, k + 1, d7 + d12 + d10, (d8 + d12) - d10);
        tessellator.addVertexWithUV(i + 1, static_cast<double>(j) + d5, k + 0, (d7 + d12) - d10, d8 - d12 - d10);
    }
    if (renderAllFaces || flag1)
    {
        tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k));
        float f7 = 1.0f;
        tessellator.setColorOpaque_F(f3 * f7, f3 * f7, f3 * f7);
        renderBottomFace(block, i, static_cast<double>(j) + d6, k, block->getBlockTextureFromSide(0));
        flag2 = true;
    }
    for (int k1 = 0; k1 < 4; k1++)
    {
        int l1 = i;
        int j2 = j;
        int l2 = k;
        if (k1 == 0)
        {
            l2--;
        }
        if (k1 == 1)
        {
            l2++;
        }
        if (k1 == 2)
        {
            l1--;
        }
        if (k1 == 3)
        {
            l1++;
        }
        int i3 = block->getBlockTextureFromSideAndMetadata(k1 + 2, i1);
        int j3 = (i3 & 0xf) << 4;
        int k3 = i3 & 0xf0;
        if (!renderAllFaces && !aflag[static_cast<std::size_t>(k1)])
        {
            continue;
        }
        double d9;
        double d11;
        double d13;
        double d14;
        double d15;
        double d16;
        if (k1 == 0)
        {
            d9 = d2;
            d11 = d5;
            d13 = i;
            d15 = i + 1;
            d14 = static_cast<double>(k) + d6;
            d16 = static_cast<double>(k) + d6;
        }
        else if (k1 == 1)
        {
            d9 = d4;
            d11 = d3;
            d13 = i + 1;
            d15 = i;
            d14 = static_cast<double>(k + 1) - d6;
            d16 = static_cast<double>(k + 1) - d6;
        }
        else if (k1 == 2)
        {
            d9 = d3;
            d11 = d2;
            d13 = static_cast<double>(i) + d6;
            d15 = static_cast<double>(i) + d6;
            d14 = k + 1;
            d16 = k;
        }
        else
        {
            d9 = d5;
            d11 = d4;
            d13 = static_cast<double>(i + 1) - d6;
            d15 = static_cast<double>(i + 1) - d6;
            d14 = k;
            d16 = k + 1;
        }
        flag2 = true;
        double d17 = static_cast<float>(j3 + 0) / 256.0f;
        double d18 = (static_cast<double>(j3 + 16) - 0.01) / 256.0;
        double d19 = (static_cast<double>(k3) + (1.0 - d9) * 16.0) / 256.0;
        double d20 = (static_cast<double>(k3) + (1.0 - d11) * 16.0) / 256.0;
        double d21 = (static_cast<double>(k3 + 16) - 0.01) / 256.0;
        tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, l1, j2, l2));
        float f10 = 1.0f;
        if (k1 < 2)
        {
            f10 *= f5;
        }
        else
        {
            f10 *= f6;
        }
        tessellator.setColorOpaque_F(f4 * f10 * f, f4 * f10 * f1, f4 * f10 * f2);
        tessellator.addVertexWithUV(d13, static_cast<double>(j) + d9, d14, d17, d19);
        tessellator.addVertexWithUV(d15, static_cast<double>(j) + d11, d16, d18, d20);
        tessellator.addVertexWithUV(d15, j + 0, d16, d18, d21);
        tessellator.addVertexWithUV(d13, j + 0, d14, d17, d21);
    }

    block->minY = d;
    block->maxY = d1;
    return flag2;
}

float RenderBlocks::getFluidHeight(int i, int j, int k, Material* material)
{
    int l = 0;
    float f = 0.0f;
    for (int i1 = 0; i1 < 4; i1++)
    {
        int j1 = i - (i1 & 1);
        int k1 = j;
        int l1 = k - (i1 >> 1 & 1);
        if (blockAccess->getBlockMaterial(j1, k1 + 1, l1) == material)
        {
            return 1.0f;
        }
        Material* material1 = blockAccess->getBlockMaterial(j1, k1, l1);
        if (material1 == material)
        {
            int i2 = blockAccess->getBlockMetadata(j1, k1, l1);
            if (i2 >= 8 || i2 == 0)
            {
                f += BlockFluid::getFluidHeightPercent(i2) * 10.0f;
                l += 10;
            }
            f += BlockFluid::getFluidHeightPercent(i2);
            l++;
            continue;
        }
        if (!material1->isSolid())
        {
            f++;
            l++;
        }
    }

    return 1.0f - f / static_cast<float>(l);
}

bool RenderBlocks::renderStandardBlock(Block* block, int i, int j, int k)
{
    int l = block->colorMultiplier(blockAccess, i, j, k);
    float f = static_cast<float>(l >> 16 & 0xff) / 255.0f;
    float f1 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
    float f2 = static_cast<float>(l & 0xff) / 255.0f;
    if (EntityRenderer::anaglyphEnable)
    {
        float f3 = (f * 30.0f + f1 * 59.0f + f2 * 11.0f) / 100.0f;
        float f4 = (f * 30.0f + f1 * 70.0f) / 100.0f;
        float f5 = (f * 30.0f + f2 * 70.0f) / 100.0f;
        f = f3;
        f1 = f4;
        f2 = f5;
    }
    // Minimum uses 1.7.3's corner-interpolated brightness; maximum adds the
    // sub-block AO interpolation for partial bounds. Keep aoType in step.
    if (RevisionEngine::client::Minecraft::theMinecraft != nullptr && RevisionEngine::client::Minecraft::theMinecraft->gameSettings != nullptr)
    {
        aoType = RevisionEngine::client::Minecraft::theMinecraft->gameSettings->ambientOcclusion;
    }
    partialRenderBounds = updatePartialRenderBounds();
    const bool legacyLighting = util::EnvironmentMode::usesLegacyLighting();
    const int lightValue = Block::lightValue[static_cast<std::size_t>(block->blockID)];
    if (blockAccess != nullptr && block->blockID == Block::leaves->blockID)
    {
        const int id = block->blockID;
        if (blockAccess->getBlockId(i - 1, j, k) == id && blockAccess->getBlockId(i + 1, j, k) == id &&
            blockAccess->getBlockId(i, j - 1, k) == id && blockAccess->getBlockId(i, j + 1, k) == id &&
            blockAccess->getBlockId(i, j, k - 1) == id && blockAccess->getBlockId(i, j, k + 1) == id)
        {
            return renderStandardBlockWithColorMultiplier(block, i, j, k, f, f1, f2);
        }
    }
    // b1.7.3 and Pocket Edition apply smooth lighting to every block, including emitters.
    if (RevisionEngine::client::Minecraft::isAmbientOcclusionEnabled() && (legacyLighting || lightValue == 0))
    {
        if (partialRenderBounds)
        {
            return renderBlockMaximumAmbientOcclusion(block, i, j, k, f, f1, f2);
        }
        return renderStandardBlockWithAmbientOcclusion(block, i, j, k, f, f1, f2);
    }
    return renderStandardBlockWithColorMultiplier(block, i, j, k, f, f1, f2);
}

bool RenderBlocks::renderStandardBlockWithAmbientOcclusion(Block* block, int i, int j, int k, float f, float f1, float f2)
{
    enableAO = true;
    bool flag = false;
    float f3 = lightValueOwn;
    float f10 = lightValueOwn;
    float f17 = lightValueOwn;
    float f24 = lightValueOwn;
    (void)f3;
    (void)f10;
    (void)f17;
    (void)f24;
    bool flag1 = true;
    bool flag2 = true;
    bool flag3 = true;
    bool flag4 = true;
    bool flag5 = true;
    bool flag6 = true;
    lightValueOwn = block->getAmbientOcclusionLightValue(blockAccess, i, j, k);
    aoLightValueXNeg = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
    aoLightValueYNeg = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
    aoLightValueZNeg = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
    aoLightValueXPos = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
    aoLightValueYPos = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
    aoLightValueZPos = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
    int l = block->getMixedBrightnessForBlock(blockAccess, i, j, k);
    int i1 = l;
    int j1 = l;
    int k1 = l;
    int l1 = l;
    int i2 = l;
    int j2 = l;
    if (effMinY() <= 0.0)
    {
        j1 = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
    }
    if (effMaxY() >= 1.0)
    {
        i2 = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
    }
    if (effMinX() <= 0.0)
    {
        i1 = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
    }
    if (effMaxX() >= 1.0)
    {
        l1 = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
    }
    if (effMinZ() <= 0.0)
    {
        k1 = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
    }
    if (effMaxZ() >= 1.0)
    {
        j2 = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
    }
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(0xf000f0);
    aoGrassXYZPPC = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j + 1, k))];
    aoGrassXYZPNC = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j - 1, k))];
    aoGrassXYZPCP = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j, k + 1))];
    aoGrassXYZPCN = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j, k - 1))];
    aoGrassXYZNPC = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j + 1, k))];
    aoGrassXYZNNC = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j - 1, k))];
    aoGrassXYZNCN = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j, k - 1))];
    aoGrassXYZNCP = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j, k + 1))];
    aoGrassXYZCPP = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j + 1, k + 1))];
    aoGrassXYZCPN = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j + 1, k - 1))];
    aoGrassXYZCNP = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j - 1, k + 1))];
    aoGrassXYZCNN = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j - 1, k - 1))];
    if (block->blockIndexInTexture == 3)
    {
        flag1 = flag3 = flag4 = flag5 = flag6 = false;
    }
    if (overrideBlockTexture >= 0)
    {
        flag1 = flag3 = flag4 = flag5 = flag6 = false;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j - 1, k, 0))
    {
        float f4;
        float f11;
        float f18;
        float f25;
        if (aoType > 0)
        {
            if (effMinY() <= 0.0)
            {
                j--;
            }
            aoBrightnessXYNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
            aoBrightnessYZNN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
            aoBrightnessYZNP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
            aoBrightnessXYPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
            aoLightValueScratchXYNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
            aoLightValueScratchYZNN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
            aoLightValueScratchYZNP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
            aoLightValueScratchXYPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
            if (aoGrassXYZCNN || aoGrassXYZNNC)
            {
                aoLightValueScratchXYZNNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k - 1);
                aoBrightnessXYZNNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k - 1);
            }
            else
            {
                aoLightValueScratchXYZNNN = aoLightValueScratchXYNN;
                aoBrightnessXYZNNN = aoBrightnessXYNN;
            }
            if (aoGrassXYZCNP || aoGrassXYZNNC)
            {
                aoLightValueScratchXYZNNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k + 1);
                aoBrightnessXYZNNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k + 1);
            }
            else
            {
                aoLightValueScratchXYZNNP = aoLightValueScratchXYNN;
                aoBrightnessXYZNNP = aoBrightnessXYNN;
            }
            if (aoGrassXYZCNN || aoGrassXYZPNC)
            {
                aoLightValueScratchXYZPNN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k - 1);
                aoBrightnessXYZPNN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k - 1);
            }
            else
            {
                aoLightValueScratchXYZPNN = aoLightValueScratchXYPN;
                aoBrightnessXYZPNN = aoBrightnessXYPN;
            }
            if (aoGrassXYZCNP || aoGrassXYZPNC)
            {
                aoLightValueScratchXYZPNP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k + 1);
                aoBrightnessXYZPNP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k + 1);
            }
            else
            {
                aoLightValueScratchXYZPNP = aoLightValueScratchXYPN;
                aoBrightnessXYZPNP = aoBrightnessXYPN;
            }
            if (effMinY() <= 0.0)
            {
                j++;
            }
            f4 = (aoLightValueScratchXYZNNP + aoLightValueScratchXYNN + aoLightValueScratchYZNP + aoLightValueYNeg) / 4.0f;
            f25 = (aoLightValueScratchYZNP + aoLightValueYNeg + aoLightValueScratchXYZPNP + aoLightValueScratchXYPN) / 4.0f;
            f18 = (aoLightValueYNeg + aoLightValueScratchYZNN + aoLightValueScratchXYPN + aoLightValueScratchXYZPNN) / 4.0f;
            f11 = (aoLightValueScratchXYNN + aoLightValueScratchXYZNNN + aoLightValueYNeg + aoLightValueScratchYZNN) / 4.0f;
            brightnessTopLeft = getAoBrightness(aoBrightnessXYZNNP, aoBrightnessXYNN, aoBrightnessYZNP, j1);
            brightnessTopRight = getAoBrightness(aoBrightnessYZNP, aoBrightnessXYZPNP, aoBrightnessXYPN, j1);
            brightnessBottomRight = getAoBrightness(aoBrightnessYZNN, aoBrightnessXYPN, aoBrightnessXYZPNN, j1);
            brightnessBottomLeft = getAoBrightness(aoBrightnessXYNN, aoBrightnessXYZNNN, aoBrightnessYZNN, j1);
        }
        else
        {
            f4 = f11 = f18 = f25 = aoLightValueYNeg;
            brightnessTopLeft = brightnessBottomLeft = brightnessBottomRight = brightnessTopRight = aoBrightnessXYNN;
        }
        colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = (flag1 ? f : 1.0f) * 0.5f;
        colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = (flag1 ? f1 : 1.0f) * 0.5f;
        colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = (flag1 ? f2 : 1.0f) * 0.5f;
        colorRedTopLeft *= f4;
        colorGreenTopLeft *= f4;
        colorBlueTopLeft *= f4;
        colorRedBottomLeft *= f11;
        colorGreenBottomLeft *= f11;
        colorBlueBottomLeft *= f11;
        colorRedBottomRight *= f18;
        colorGreenBottomRight *= f18;
        colorBlueBottomRight *= f18;
        colorRedTopRight *= f25;
        colorGreenTopRight *= f25;
        colorBlueTopRight *= f25;
        renderBottomFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 0));
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j + 1, k, 1))
    {
        float f5;
        float f12;
        float f19;
        float f26;
        if (aoType > 0)
        {
            if (effMaxY() >= 1.0)
            {
                j++;
            }
            aoBrightnessXYNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
            aoBrightnessXYPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
            aoBrightnessYZPN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
            aoBrightnessYZPP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
            aoLightValueScratchXYNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
            aoLightValueScratchXYPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
            aoLightValueScratchYZPN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
            aoLightValueScratchYZPP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
            if (aoGrassXYZCPN || aoGrassXYZNPC)
            {
                aoLightValueScratchXYZNPN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k - 1);
                aoBrightnessXYZNPN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k - 1);
            }
            else
            {
                aoLightValueScratchXYZNPN = aoLightValueScratchXYNP;
                aoBrightnessXYZNPN = aoBrightnessXYNP;
            }
            if (aoGrassXYZCPN || aoGrassXYZPPC)
            {
                aoLightValueScratchXYZPPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k - 1);
                aoBrightnessXYZPPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k - 1);
            }
            else
            {
                aoLightValueScratchXYZPPN = aoLightValueScratchXYPP;
                aoBrightnessXYZPPN = aoBrightnessXYPP;
            }
            if (aoGrassXYZCPP || aoGrassXYZNPC)
            {
                aoLightValueScratchXYZNPP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k + 1);
                aoBrightnessXYZNPP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k + 1);
            }
            else
            {
                aoLightValueScratchXYZNPP = aoLightValueScratchXYNP;
                aoBrightnessXYZNPP = aoBrightnessXYNP;
            }
            if (aoGrassXYZCPP || aoGrassXYZPPC)
            {
                aoLightValueScratchXYZPPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k + 1);
                aoBrightnessXYZPPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k + 1);
            }
            else
            {
                aoLightValueScratchXYZPPP = aoLightValueScratchXYPP;
                aoBrightnessXYZPPP = aoBrightnessXYPP;
            }
            if (effMaxY() >= 1.0)
            {
                j--;
            }
            f26 = (aoLightValueScratchXYZNPP + aoLightValueScratchXYNP + aoLightValueScratchYZPP + aoLightValueYPos) / 4.0f;
            f5 = (aoLightValueScratchYZPP + aoLightValueYPos + aoLightValueScratchXYZPPP + aoLightValueScratchXYPP) / 4.0f;
            f12 = (aoLightValueYPos + aoLightValueScratchYZPN + aoLightValueScratchXYPP + aoLightValueScratchXYZPPN) / 4.0f;
            f19 = (aoLightValueScratchXYNP + aoLightValueScratchXYZNPN + aoLightValueYPos + aoLightValueScratchYZPN) / 4.0f;
            brightnessTopRight = getAoBrightness(aoBrightnessXYZNPP, aoBrightnessXYNP, aoBrightnessYZPP, i2);
            brightnessTopLeft = getAoBrightness(aoBrightnessYZPP, aoBrightnessXYZPPP, aoBrightnessXYPP, i2);
            brightnessBottomLeft = getAoBrightness(aoBrightnessYZPN, aoBrightnessXYPP, aoBrightnessXYZPPN, i2);
            brightnessBottomRight = getAoBrightness(aoBrightnessXYNP, aoBrightnessXYZNPN, aoBrightnessYZPN, i2);
        }
        else
        {
            f5 = f12 = f19 = f26 = aoLightValueYPos;
            brightnessTopLeft = brightnessBottomLeft = brightnessBottomRight = brightnessTopRight = i2;
        }
        colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = flag2 ? f : 1.0f;
        colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = flag2 ? f1 : 1.0f;
        colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = flag2 ? f2 : 1.0f;
        colorRedTopLeft *= f5;
        colorGreenTopLeft *= f5;
        colorBlueTopLeft *= f5;
        colorRedBottomLeft *= f12;
        colorGreenBottomLeft *= f12;
        colorBlueBottomLeft *= f12;
        colorRedBottomRight *= f19;
        colorGreenBottomRight *= f19;
        colorBlueBottomRight *= f19;
        colorRedTopRight *= f26;
        colorGreenTopRight *= f26;
        colorBlueTopRight *= f26;
        renderTopFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 1));
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k - 1, 2))
    {
        float f6;
        float f13;
        float f20;
        float f27;
        if (aoType > 0)
        {
            if (effMinZ() <= 0.0)
            {
                k--;
            }
            aoLightValueScratchXZNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
            aoLightValueScratchYZNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
            aoLightValueScratchYZPN = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
            aoLightValueScratchXZPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
            aoBrightnessXZNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
            aoBrightnessYZNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
            aoBrightnessYZPN = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
            aoBrightnessXZPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
            if (aoGrassXYZNCN || aoGrassXYZCNN)
            {
                aoLightValueScratchXYZNNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j - 1, k);
                aoBrightnessXYZNNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j - 1, k);
            }
            else
            {
                aoLightValueScratchXYZNNN = aoLightValueScratchXZNN;
                aoBrightnessXYZNNN = aoBrightnessXZNN;
            }
            if (aoGrassXYZNCN || aoGrassXYZCPN)
            {
                aoLightValueScratchXYZNPN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j + 1, k);
                aoBrightnessXYZNPN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j + 1, k);
            }
            else
            {
                aoLightValueScratchXYZNPN = aoLightValueScratchXZNN;
                aoBrightnessXYZNPN = aoBrightnessXZNN;
            }
            if (aoGrassXYZPCN || aoGrassXYZCNN)
            {
                aoLightValueScratchXYZPNN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j - 1, k);
                aoBrightnessXYZPNN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j - 1, k);
            }
            else
            {
                aoLightValueScratchXYZPNN = aoLightValueScratchXZPN;
                aoBrightnessXYZPNN = aoBrightnessXZPN;
            }
            if (aoGrassXYZPCN || aoGrassXYZCPN)
            {
                aoLightValueScratchXYZPPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j + 1, k);
                aoBrightnessXYZPPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j + 1, k);
            }
            else
            {
                aoLightValueScratchXYZPPN = aoLightValueScratchXZPN;
                aoBrightnessXYZPPN = aoBrightnessXZPN;
            }
            if (effMinZ() <= 0.0)
            {
                k++;
            }
            f6 = (aoLightValueScratchXZNN + aoLightValueScratchXYZNPN + aoLightValueZNeg + aoLightValueScratchYZPN) / 4.0f;
            f13 = (aoLightValueZNeg + aoLightValueScratchYZPN + aoLightValueScratchXZPN + aoLightValueScratchXYZPPN) / 4.0f;
            f20 = (aoLightValueScratchYZNN + aoLightValueZNeg + aoLightValueScratchXYZPNN + aoLightValueScratchXZPN) / 4.0f;
            f27 = (aoLightValueScratchXYZNNN + aoLightValueScratchXZNN + aoLightValueScratchYZNN + aoLightValueZNeg) / 4.0f;
            brightnessTopLeft = getAoBrightness(aoBrightnessXZNN, aoBrightnessXYZNPN, aoBrightnessYZPN, k1);
            brightnessBottomLeft = getAoBrightness(aoBrightnessYZPN, aoBrightnessXZPN, aoBrightnessXYZPPN, k1);
            brightnessBottomRight = getAoBrightness(aoBrightnessYZNN, aoBrightnessXYZPNN, aoBrightnessXZPN, k1);
            brightnessTopRight = getAoBrightness(aoBrightnessXYZNNN, aoBrightnessXZNN, aoBrightnessYZNN, k1);
        }
        else
        {
            f6 = f13 = f20 = f27 = aoLightValueZNeg;
            brightnessTopLeft = brightnessBottomLeft = brightnessBottomRight = brightnessTopRight = k1;
        }
        colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = (flag3 ? f : 1.0f) * 0.8f;
        colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = (flag3 ? f1 : 1.0f) * 0.8f;
        colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = (flag3 ? f2 : 1.0f) * 0.8f;
        colorRedTopLeft *= f6;
        colorGreenTopLeft *= f6;
        colorBlueTopLeft *= f6;
        colorRedBottomLeft *= f13;
        colorGreenBottomLeft *= f13;
        colorBlueBottomLeft *= f13;
        colorRedBottomRight *= f20;
        colorGreenBottomRight *= f20;
        colorBlueBottomRight *= f20;
        colorRedTopRight *= f27;
        colorGreenTopRight *= f27;
        colorBlueTopRight *= f27;
        int k2 = block->getBlockTexture(blockAccess, i, j, k, 2);
        renderEastFace(block, i, j, k, k2);
        if (fancyGrass && k2 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderEastFace(block, i, j, k, 38);
        }
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k + 1, 3))
    {
        float f7;
        float f14;
        float f21;
        float f28;
        if (aoType > 0)
        {
            if (effMaxZ() >= 1.0)
            {
                k++;
            }
            aoLightValueScratchXZNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
            aoLightValueScratchXZPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
            aoLightValueScratchYZNP = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
            aoLightValueScratchYZPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
            aoBrightnessXZNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
            aoBrightnessXZPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
            aoBrightnessYZNP = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
            aoBrightnessYZPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
            if (aoGrassXYZNCP || aoGrassXYZCNP)
            {
                aoLightValueScratchXYZNNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j - 1, k);
                aoBrightnessXYZNNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j - 1, k);
            }
            else
            {
                aoLightValueScratchXYZNNP = aoLightValueScratchXZNP;
                aoBrightnessXYZNNP = aoBrightnessXZNP;
            }
            if (aoGrassXYZNCP || aoGrassXYZCPP)
            {
                aoLightValueScratchXYZNPP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j + 1, k);
                aoBrightnessXYZNPP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j + 1, k);
            }
            else
            {
                aoLightValueScratchXYZNPP = aoLightValueScratchXZNP;
                aoBrightnessXYZNPP = aoBrightnessXZNP;
            }
            if (aoGrassXYZPCP || aoGrassXYZCNP)
            {
                aoLightValueScratchXYZPNP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j - 1, k);
                aoBrightnessXYZPNP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j - 1, k);
            }
            else
            {
                aoLightValueScratchXYZPNP = aoLightValueScratchXZPP;
                aoBrightnessXYZPNP = aoBrightnessXZPP;
            }
            if (aoGrassXYZPCP || aoGrassXYZCPP)
            {
                aoLightValueScratchXYZPPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j + 1, k);
                aoBrightnessXYZPPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j + 1, k);
            }
            else
            {
                aoLightValueScratchXYZPPP = aoLightValueScratchXZPP;
                aoBrightnessXYZPPP = aoBrightnessXZPP;
            }
            if (effMaxZ() >= 1.0)
            {
                k--;
            }
            f7 = (aoLightValueScratchXZNP + aoLightValueScratchXYZNPP + aoLightValueZPos + aoLightValueScratchYZPP) / 4.0f;
            f28 = (aoLightValueZPos + aoLightValueScratchYZPP + aoLightValueScratchXZPP + aoLightValueScratchXYZPPP) / 4.0f;
            f21 = (aoLightValueScratchYZNP + aoLightValueZPos + aoLightValueScratchXYZPNP + aoLightValueScratchXZPP) / 4.0f;
            f14 = (aoLightValueScratchXYZNNP + aoLightValueScratchXZNP + aoLightValueScratchYZNP + aoLightValueZPos) / 4.0f;
            brightnessTopLeft = getAoBrightness(aoBrightnessXZNP, aoBrightnessXYZNPP, aoBrightnessYZPP, j2);
            brightnessTopRight = getAoBrightness(aoBrightnessYZPP, aoBrightnessXZPP, aoBrightnessXYZPPP, j2);
            brightnessBottomRight = getAoBrightness(aoBrightnessYZNP, aoBrightnessXYZPNP, aoBrightnessXZPP, j2);
            brightnessBottomLeft = getAoBrightness(aoBrightnessXYZNNP, aoBrightnessXZNP, aoBrightnessYZNP, j2);
        }
        else
        {
            f7 = f14 = f21 = f28 = aoLightValueZPos;
            brightnessTopLeft = brightnessBottomLeft = brightnessBottomRight = brightnessTopRight = j2;
        }
        colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = (flag4 ? f : 1.0f) * 0.8f;
        colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = (flag4 ? f1 : 1.0f) * 0.8f;
        colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = (flag4 ? f2 : 1.0f) * 0.8f;
        colorRedTopLeft *= f7;
        colorGreenTopLeft *= f7;
        colorBlueTopLeft *= f7;
        colorRedBottomLeft *= f14;
        colorGreenBottomLeft *= f14;
        colorBlueBottomLeft *= f14;
        colorRedBottomRight *= f21;
        colorGreenBottomRight *= f21;
        colorBlueBottomRight *= f21;
        colorRedTopRight *= f28;
        colorGreenTopRight *= f28;
        colorBlueTopRight *= f28;
        int l2 = block->getBlockTexture(blockAccess, i, j, k, 3);
        renderWestFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 3));
        if (fancyGrass && l2 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderWestFace(block, i, j, k, 38);
        }
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i - 1, j, k, 4))
    {
        float f8;
        float f15;
        float f22;
        float f29;
        if (aoType > 0)
        {
            if (effMinX() <= 0.0)
            {
                i--;
            }
            aoLightValueScratchXYNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
            aoLightValueScratchXZNN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
            aoLightValueScratchXZNP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
            aoLightValueScratchXYNP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
            aoBrightnessXYNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
            aoBrightnessXZNN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
            aoBrightnessXZNP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
            aoBrightnessXYNP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
            if (aoGrassXYZNCN || aoGrassXYZNNC)
            {
                aoLightValueScratchXYZNNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k - 1);
                aoBrightnessXYZNNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k - 1);
            }
            else
            {
                aoLightValueScratchXYZNNN = aoLightValueScratchXZNN;
                aoBrightnessXYZNNN = aoBrightnessXZNN;
            }
            if (aoGrassXYZNCP || aoGrassXYZNNC)
            {
                aoLightValueScratchXYZNNP = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k + 1);
                aoBrightnessXYZNNP = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k + 1);
            }
            else
            {
                aoLightValueScratchXYZNNP = aoLightValueScratchXZNP;
                aoBrightnessXYZNNP = aoBrightnessXZNP;
            }
            if (aoGrassXYZNCN || aoGrassXYZNPC)
            {
                aoLightValueScratchXYZNPN = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k - 1);
                aoBrightnessXYZNPN = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k - 1);
            }
            else
            {
                aoLightValueScratchXYZNPN = aoLightValueScratchXZNN;
                aoBrightnessXYZNPN = aoBrightnessXZNN;
            }
            if (aoGrassXYZNCP || aoGrassXYZNPC)
            {
                aoLightValueScratchXYZNPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k + 1);
                aoBrightnessXYZNPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k + 1);
            }
            else
            {
                aoLightValueScratchXYZNPP = aoLightValueScratchXZNP;
                aoBrightnessXYZNPP = aoBrightnessXZNP;
            }
            if (effMinX() <= 0.0)
            {
                i++;
            }
            f29 = (aoLightValueScratchXYNN + aoLightValueScratchXYZNNP + aoLightValueXNeg + aoLightValueScratchXZNP) / 4.0f;
            f8 = (aoLightValueXNeg + aoLightValueScratchXZNP + aoLightValueScratchXYNP + aoLightValueScratchXYZNPP) / 4.0f;
            f15 = (aoLightValueScratchXZNN + aoLightValueXNeg + aoLightValueScratchXYZNPN + aoLightValueScratchXYNP) / 4.0f;
            f22 = (aoLightValueScratchXYZNNN + aoLightValueScratchXYNN + aoLightValueScratchXZNN + aoLightValueXNeg) / 4.0f;
            brightnessTopRight = getAoBrightness(aoBrightnessXYNN, aoBrightnessXYZNNP, aoBrightnessXZNP, i1);
            brightnessTopLeft = getAoBrightness(aoBrightnessXZNP, aoBrightnessXYNP, aoBrightnessXYZNPP, i1);
            brightnessBottomLeft = getAoBrightness(aoBrightnessXZNN, aoBrightnessXYZNPN, aoBrightnessXYNP, i1);
            brightnessBottomRight = getAoBrightness(aoBrightnessXYZNNN, aoBrightnessXYNN, aoBrightnessXZNN, i1);
        }
        else
        {
            f8 = f15 = f22 = f29 = aoLightValueXNeg;
            brightnessTopLeft = brightnessBottomLeft = brightnessBottomRight = brightnessTopRight = i1;
        }
        colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = (flag5 ? f : 1.0f) * 0.6f;
        colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = (flag5 ? f1 : 1.0f) * 0.6f;
        colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = (flag5 ? f2 : 1.0f) * 0.6f;
        colorRedTopLeft *= f8;
        colorGreenTopLeft *= f8;
        colorBlueTopLeft *= f8;
        colorRedBottomLeft *= f15;
        colorGreenBottomLeft *= f15;
        colorBlueBottomLeft *= f15;
        colorRedBottomRight *= f22;
        colorGreenBottomRight *= f22;
        colorBlueBottomRight *= f22;
        colorRedTopRight *= f29;
        colorGreenTopRight *= f29;
        colorBlueTopRight *= f29;
        int i3 = block->getBlockTexture(blockAccess, i, j, k, 4);
        renderNorthFace(block, i, j, k, i3);
        if (fancyGrass && i3 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderNorthFace(block, i, j, k, 38);
        }
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i + 1, j, k, 5))
    {
        float f9;
        float f16;
        float f23;
        float f30;
        if (aoType > 0)
        {
            if (effMaxX() >= 1.0)
            {
                i++;
            }
            aoLightValueScratchXYPN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
            aoLightValueScratchXZPN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
            aoLightValueScratchXZPP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
            aoLightValueScratchXYPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
            aoBrightnessXYPN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
            aoBrightnessXZPN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
            aoBrightnessXZPP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
            aoBrightnessXYPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
            if (aoGrassXYZPNC || aoGrassXYZPCN)
            {
                aoLightValueScratchXYZPNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k - 1);
                aoBrightnessXYZPNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k - 1);
            }
            else
            {
                aoLightValueScratchXYZPNN = aoLightValueScratchXZPN;
                aoBrightnessXYZPNN = aoBrightnessXZPN;
            }
            if (aoGrassXYZPNC || aoGrassXYZPCP)
            {
                aoLightValueScratchXYZPNP = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k + 1);
                aoBrightnessXYZPNP = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k + 1);
            }
            else
            {
                aoLightValueScratchXYZPNP = aoLightValueScratchXZPP;
                aoBrightnessXYZPNP = aoBrightnessXZPP;
            }
            if (aoGrassXYZPPC || aoGrassXYZPCN)
            {
                aoLightValueScratchXYZPPN = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k - 1);
                aoBrightnessXYZPPN = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k - 1);
            }
            else
            {
                aoLightValueScratchXYZPPN = aoLightValueScratchXZPN;
                aoBrightnessXYZPPN = aoBrightnessXZPN;
            }
            if (aoGrassXYZPPC || aoGrassXYZPCP)
            {
                aoLightValueScratchXYZPPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k + 1);
                aoBrightnessXYZPPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k + 1);
            }
            else
            {
                aoLightValueScratchXYZPPP = aoLightValueScratchXZPP;
                aoBrightnessXYZPPP = aoBrightnessXZPP;
            }
            if (effMaxX() >= 1.0)
            {
                i--;
            }
            f9 = (aoLightValueScratchXYPN + aoLightValueScratchXYZPNP + aoLightValueXPos + aoLightValueScratchXZPP) / 4.0f;
            f30 = (aoLightValueXPos + aoLightValueScratchXZPP + aoLightValueScratchXYPP + aoLightValueScratchXYZPPP) / 4.0f;
            f23 = (aoLightValueScratchXZPN + aoLightValueXPos + aoLightValueScratchXYZPPN + aoLightValueScratchXYPP) / 4.0f;
            f16 = (aoLightValueScratchXYZPNN + aoLightValueScratchXYPN + aoLightValueScratchXZPN + aoLightValueXPos) / 4.0f;
            brightnessTopLeft = getAoBrightness(aoBrightnessXYPN, aoBrightnessXYZPNP, aoBrightnessXZPP, l1);
            brightnessTopRight = getAoBrightness(aoBrightnessXZPP, aoBrightnessXYPP, aoBrightnessXYZPPP, l1);
            brightnessBottomRight = getAoBrightness(aoBrightnessXZPN, aoBrightnessXYZPPN, aoBrightnessXYPP, l1);
            brightnessBottomLeft = getAoBrightness(aoBrightnessXYZPNN, aoBrightnessXYPN, aoBrightnessXZPN, l1);
        }
        else
        {
            f9 = f16 = f23 = f30 = aoLightValueXPos;
            brightnessTopLeft = brightnessBottomLeft = brightnessBottomRight = brightnessTopRight = l1;
        }
        colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = (flag6 ? f : 1.0f) * 0.6f;
        colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = (flag6 ? f1 : 1.0f) * 0.6f;
        colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = (flag6 ? f2 : 1.0f) * 0.6f;
        colorRedTopLeft *= f9;
        colorGreenTopLeft *= f9;
        colorBlueTopLeft *= f9;
        colorRedBottomLeft *= f16;
        colorGreenBottomLeft *= f16;
        colorBlueBottomLeft *= f16;
        colorRedBottomRight *= f23;
        colorGreenBottomRight *= f23;
        colorBlueBottomRight *= f23;
        colorRedTopRight *= f30;
        colorGreenTopRight *= f30;
        colorBlueTopRight *= f30;
        int j3 = block->getBlockTexture(blockAccess, i, j, k, 5);
        renderSouthFace(block, i, j, k, j3);
        if (fancyGrass && j3 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderSouthFace(block, i, j, k, 38);
        }
        flag = true;
    }
    enableAO = false;
    return flag;
}

int RenderBlocks::getAoBrightness(int i, int j, int k, int l)
{
    if (util::EnvironmentMode::usesLegacyLighting())
    {
        // The legacy renderers carried the interpolated light
        // in the vertex colour, not in the lightmap.
        return 0xf000f0;
    }
    if (i == 0)
    {
        i = l;
    }
    if (j == 0)
    {
        j = l;
    }
    if (k == 0)
    {
        k = l;
    }
    return ((i + j + k + l) >> 2) & 0xff00ff;
}

int RenderBlocks::mixAoBrightness(int i, int j, int k, int l, double d, double d1, double d2, double d3)
{
    if (util::EnvironmentMode::usesLegacyLighting())
    {
        return 0xf000f0;
    }
    const int i1 = static_cast<int>((i >> 16 & 255) * d + static_cast<double>(j >> 16 & 255) * d1 + static_cast<double>(k >> 16 & 255) * d2 + static_cast<double>(l >> 16 & 255) * d3) & 255;
    const int j1 = static_cast<int>((i & 255) * d + static_cast<double>(j & 255) * d1 + static_cast<double>(k & 255) * d2 + static_cast<double>(l & 255) * d3) & 255;
    return i1 << 16 | j1;
}

bool RenderBlocks::renderBlockMaximumAmbientOcclusion(Block* block, int i, int j, int k, float f, float f1, float f2)
{
    enableAO = true;
    bool flag = false;
    float f3 = 0.0f;
    float f4 = 0.0f;
    float f5 = 0.0f;
    float f6 = 0.0f;
    bool flag1 = true;
    bool flag2;
    bool flag3;
    bool flag4;
    bool flag5;
    int l = block->getMixedBrightnessForBlock(blockAccess, i, j, k);
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(0xf000f0);

    if (block->blockIndexInTexture == 3)
    {
        flag1 = false;
    }
    else if (overrideBlockTexture >= 0)
    {
        flag1 = false;
    }

    int i1;
    float f7;
    float f8;
    float f9;
    float f10;
    float f11;
    int i2;
    int i3;
    int i4;
    int i5;
    int i6;

    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j - 1, k, 0))
    {
        if (effMinY() <= 0.0)
        {
            j--;
        }
        aoBrightnessXYNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
        aoBrightnessYZNN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
        aoBrightnessYZNP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
        aoBrightnessXYPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
        aoLightValueScratchXYNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
        aoLightValueScratchYZNN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
        aoLightValueScratchYZNP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
        aoLightValueScratchXYPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
        flag2 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j - 1, k))];
        flag3 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j - 1, k))];
        flag4 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j - 1, k + 1))];
        flag5 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j - 1, k - 1))];

        if (!flag5 && !flag3)
        {
            aoLightValueScratchXYZNNN = aoLightValueScratchXYNN;
            aoBrightnessXYZNNN = aoBrightnessXYNN;
        }
        else
        {
            aoLightValueScratchXYZNNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k - 1);
            aoBrightnessXYZNNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k - 1);
        }

        if (!flag4 && !flag3)
        {
            aoLightValueScratchXYZNNP = aoLightValueScratchXYNN;
            aoBrightnessXYZNNP = aoBrightnessXYNN;
        }
        else
        {
            aoLightValueScratchXYZNNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k + 1);
            aoBrightnessXYZNNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k + 1);
        }

        if (!flag5 && !flag2)
        {
            aoLightValueScratchXYZPNN = aoLightValueScratchXYPN;
            aoBrightnessXYZPNN = aoBrightnessXYPN;
        }
        else
        {
            aoLightValueScratchXYZPNN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k - 1);
            aoBrightnessXYZPNN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k - 1);
        }

        if (!flag4 && !flag2)
        {
            aoLightValueScratchXYZPNP = aoLightValueScratchXYPN;
            aoBrightnessXYZPNP = aoBrightnessXYPN;
        }
        else
        {
            aoLightValueScratchXYZPNP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k + 1);
            aoBrightnessXYZPNP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k + 1);
        }

        if (effMinY() <= 0.0)
        {
            j++;
        }
        i1 = l;

        if (effMinY() <= 0.0 || !blockAccess->isBlockOpaqueCube(i, j - 1, k))
        {
            i1 = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
        }
        f7 = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
        f3 = (aoLightValueScratchXYZNNP + aoLightValueScratchXYNN + aoLightValueScratchYZNP + f7) / 4.0f;
        f6 = (aoLightValueScratchYZNP + f7 + aoLightValueScratchXYZPNP + aoLightValueScratchXYPN) / 4.0f;
        f5 = (f7 + aoLightValueScratchYZNN + aoLightValueScratchXYPN + aoLightValueScratchXYZPNN) / 4.0f;
        f4 = (aoLightValueScratchXYNN + aoLightValueScratchXYZNNN + f7 + aoLightValueScratchYZNN) / 4.0f;
        brightnessTopLeft = getAoBrightness(aoBrightnessXYZNNP, aoBrightnessXYNN, aoBrightnessYZNP, i1);
        brightnessTopRight = getAoBrightness(aoBrightnessYZNP, aoBrightnessXYZPNP, aoBrightnessXYPN, i1);
        brightnessBottomRight = getAoBrightness(aoBrightnessYZNN, aoBrightnessXYPN, aoBrightnessXYZPNN, i1);
        brightnessBottomLeft = getAoBrightness(aoBrightnessXYNN, aoBrightnessXYZNNN, aoBrightnessYZNN, i1);

        if (flag1)
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = f * 0.5f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = f1 * 0.5f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = f2 * 0.5f;
        }
        else
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = 0.5f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = 0.5f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = 0.5f;
        }
        colorRedTopLeft *= f3;
        colorGreenTopLeft *= f3;
        colorBlueTopLeft *= f3;
        colorRedBottomLeft *= f4;
        colorGreenBottomLeft *= f4;
        colorBlueBottomLeft *= f4;
        colorRedBottomRight *= f5;
        colorGreenBottomRight *= f5;
        colorBlueBottomRight *= f5;
        colorRedTopRight *= f6;
        colorGreenTopRight *= f6;
        colorBlueTopRight *= f6;
        renderBottomFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 0));
        flag = true;
    }

    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j + 1, k, 1))
    {
        if (effMaxY() >= 1.0)
        {
            j++;
        }
        aoBrightnessXYNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
        aoBrightnessXYPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
        aoBrightnessYZPN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
        aoBrightnessYZPP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
        aoLightValueScratchXYNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
        aoLightValueScratchXYPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
        aoLightValueScratchYZPN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
        aoLightValueScratchYZPP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
        flag2 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j + 1, k))];
        flag3 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j + 1, k))];
        flag4 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j + 1, k + 1))];
        flag5 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j + 1, k - 1))];

        if (!flag5 && !flag3)
        {
            aoLightValueScratchXYZNPN = aoLightValueScratchXYNP;
            aoBrightnessXYZNPN = aoBrightnessXYNP;
        }
        else
        {
            aoLightValueScratchXYZNPN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k - 1);
            aoBrightnessXYZNPN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k - 1);
        }

        if (!flag5 && !flag2)
        {
            aoLightValueScratchXYZPPN = aoLightValueScratchXYPP;
            aoBrightnessXYZPPN = aoBrightnessXYPP;
        }
        else
        {
            aoLightValueScratchXYZPPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k - 1);
            aoBrightnessXYZPPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k - 1);
        }

        if (!flag4 && !flag3)
        {
            aoLightValueScratchXYZNPP = aoLightValueScratchXYNP;
            aoBrightnessXYZNPP = aoBrightnessXYNP;
        }
        else
        {
            aoLightValueScratchXYZNPP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k + 1);
            aoBrightnessXYZNPP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k + 1);
        }

        if (!flag4 && !flag2)
        {
            aoLightValueScratchXYZPPP = aoLightValueScratchXYPP;
            aoBrightnessXYZPPP = aoBrightnessXYPP;
        }
        else
        {
            aoLightValueScratchXYZPPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k + 1);
            aoBrightnessXYZPPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k + 1);
        }

        if (effMaxY() >= 1.0)
        {
            j--;
        }
        i1 = l;

        if (effMaxY() >= 1.0 || !blockAccess->isBlockOpaqueCube(i, j + 1, k))
        {
            i1 = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
        }
        f7 = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
        f6 = (aoLightValueScratchXYZNPP + aoLightValueScratchXYNP + aoLightValueScratchYZPP + f7) / 4.0f;
        f3 = (aoLightValueScratchYZPP + f7 + aoLightValueScratchXYZPPP + aoLightValueScratchXYPP) / 4.0f;
        f4 = (f7 + aoLightValueScratchYZPN + aoLightValueScratchXYPP + aoLightValueScratchXYZPPN) / 4.0f;
        f5 = (aoLightValueScratchXYNP + aoLightValueScratchXYZNPN + f7 + aoLightValueScratchYZPN) / 4.0f;
        brightnessTopRight = getAoBrightness(aoBrightnessXYZNPP, aoBrightnessXYNP, aoBrightnessYZPP, i1);
        brightnessTopLeft = getAoBrightness(aoBrightnessYZPP, aoBrightnessXYZPPP, aoBrightnessXYPP, i1);
        brightnessBottomLeft = getAoBrightness(aoBrightnessYZPN, aoBrightnessXYPP, aoBrightnessXYZPPN, i1);
        brightnessBottomRight = getAoBrightness(aoBrightnessXYNP, aoBrightnessXYZNPN, aoBrightnessYZPN, i1);
        colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = f;
        colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = f1;
        colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = f2;
        colorRedTopLeft *= f3;
        colorGreenTopLeft *= f3;
        colorBlueTopLeft *= f3;
        colorRedBottomLeft *= f4;
        colorGreenBottomLeft *= f4;
        colorBlueBottomLeft *= f4;
        colorRedBottomRight *= f5;
        colorGreenBottomRight *= f5;
        colorBlueBottomRight *= f5;
        colorRedTopRight *= f6;
        colorGreenTopRight *= f6;
        colorBlueTopRight *= f6;
        renderTopFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 1));
        flag = true;
    }

    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k - 1, 2))
    {
        if (effMinZ() <= 0.0)
        {
            k--;
        }
        aoLightValueScratchXZNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
        aoLightValueScratchYZNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
        aoLightValueScratchYZPN = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
        aoLightValueScratchXZPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
        aoBrightnessXZNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
        aoBrightnessYZNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
        aoBrightnessYZPN = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
        aoBrightnessXZPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
        flag2 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j, k - 1))];
        flag3 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j, k - 1))];
        flag4 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j + 1, k - 1))];
        flag5 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j - 1, k - 1))];

        if (!flag3 && !flag5)
        {
            aoLightValueScratchXYZNNN = aoLightValueScratchXZNN;
            aoBrightnessXYZNNN = aoBrightnessXZNN;
        }
        else
        {
            aoLightValueScratchXYZNNN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j - 1, k);
            aoBrightnessXYZNNN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j - 1, k);
        }

        if (!flag3 && !flag4)
        {
            aoLightValueScratchXYZNPN = aoLightValueScratchXZNN;
            aoBrightnessXYZNPN = aoBrightnessXZNN;
        }
        else
        {
            aoLightValueScratchXYZNPN = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j + 1, k);
            aoBrightnessXYZNPN = block->getMixedBrightnessForBlock(blockAccess, i - 1, j + 1, k);
        }

        if (!flag2 && !flag5)
        {
            aoLightValueScratchXYZPNN = aoLightValueScratchXZPN;
            aoBrightnessXYZPNN = aoBrightnessXZPN;
        }
        else
        {
            aoLightValueScratchXYZPNN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j - 1, k);
            aoBrightnessXYZPNN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j - 1, k);
        }

        if (!flag2 && !flag4)
        {
            aoLightValueScratchXYZPPN = aoLightValueScratchXZPN;
            aoBrightnessXYZPPN = aoBrightnessXZPN;
        }
        else
        {
            aoLightValueScratchXYZPPN = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j + 1, k);
            aoBrightnessXYZPPN = block->getMixedBrightnessForBlock(blockAccess, i + 1, j + 1, k);
        }

        if (effMinZ() <= 0.0)
        {
            k++;
        }
        i1 = l;

        if (effMinZ() <= 0.0 || !blockAccess->isBlockOpaqueCube(i, j, k - 1))
        {
            i1 = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
        }
        f7 = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
        f8 = (aoLightValueScratchXZNN + aoLightValueScratchXYZNPN + f7 + aoLightValueScratchYZPN) / 4.0f;
        f9 = (f7 + aoLightValueScratchYZPN + aoLightValueScratchXZPN + aoLightValueScratchXYZPPN) / 4.0f;
        f10 = (aoLightValueScratchYZNN + f7 + aoLightValueScratchXYZPNN + aoLightValueScratchXZPN) / 4.0f;
        f11 = (aoLightValueScratchXYZNNN + aoLightValueScratchXZNN + aoLightValueScratchYZNN + f7) / 4.0f;
        f3 = static_cast<float>(f8 * effMaxY() * (1.0 - effMinX()) + f9 * effMinY() * effMinX() + f10 * (1.0 - effMaxY()) * effMinX() + f11 * (1.0 - effMaxY()) * (1.0 - effMinX()));
        f4 = static_cast<float>(f8 * effMaxY() * (1.0 - effMaxX()) + f9 * effMaxY() * effMaxX() + f10 * (1.0 - effMaxY()) * effMaxX() + f11 * (1.0 - effMaxY()) * (1.0 - effMaxX()));
        f5 = static_cast<float>(f8 * effMinY() * (1.0 - effMaxX()) + f9 * effMinY() * effMaxX() + f10 * (1.0 - effMinY()) * effMaxX() + f11 * (1.0 - effMinY()) * (1.0 - effMaxX()));
        f6 = static_cast<float>(f8 * effMinY() * (1.0 - effMinX()) + f9 * effMinY() * effMinX() + f10 * (1.0 - effMinY()) * effMinX() + f11 * (1.0 - effMinY()) * (1.0 - effMinX()));
        i2 = getAoBrightness(aoBrightnessXZNN, aoBrightnessXYZNPN, aoBrightnessYZPN, i1);
        i3 = getAoBrightness(aoBrightnessYZPN, aoBrightnessXZPN, aoBrightnessXYZPPN, i1);
        i4 = getAoBrightness(aoBrightnessYZNN, aoBrightnessXYZPNN, aoBrightnessXZPN, i1);
        i5 = getAoBrightness(aoBrightnessXYZNNN, aoBrightnessXZNN, aoBrightnessYZNN, i1);
        brightnessTopLeft = mixAoBrightness(i2, i3, i4, i5, effMaxY() * (1.0 - effMinX()), effMaxY() * effMinX(), (1.0 - effMaxY()) * effMinX(), (1.0 - effMaxY()) * (1.0 - effMinX()));
        brightnessBottomLeft = mixAoBrightness(i2, i3, i4, i5, effMaxY() * (1.0 - effMaxX()), effMaxY() * effMaxX(), (1.0 - effMaxY()) * effMaxX(), (1.0 - effMaxY()) * (1.0 - effMaxX()));
        brightnessBottomRight = mixAoBrightness(i2, i3, i4, i5, effMinY() * (1.0 - effMaxX()), effMinY() * effMaxX(), (1.0 - effMinY()) * effMaxX(), (1.0 - effMinY()) * (1.0 - effMaxX()));
        brightnessTopRight = mixAoBrightness(i2, i3, i4, i5, effMinY() * (1.0 - effMinX()), effMinY() * effMinX(), (1.0 - effMinY()) * effMinX(), (1.0 - effMinY()) * (1.0 - effMinX()));

        if (flag1)
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = f * 0.8f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = f1 * 0.8f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = f2 * 0.8f;
        }
        else
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = 0.8f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = 0.8f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = 0.8f;
        }
        colorRedTopLeft *= f3;
        colorGreenTopLeft *= f3;
        colorBlueTopLeft *= f3;
        colorRedBottomLeft *= f4;
        colorGreenBottomLeft *= f4;
        colorBlueBottomLeft *= f4;
        colorRedBottomRight *= f5;
        colorGreenBottomRight *= f5;
        colorBlueBottomRight *= f5;
        colorRedTopRight *= f6;
        colorGreenTopRight *= f6;
        colorBlueTopRight *= f6;
        i6 = block->getBlockTexture(blockAccess, i, j, k, 2);
        renderEastFace(block, i, j, k, i6);

        if (fancyGrass && i6 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderEastFace(block, i, j, k, 38);
        }
        flag = true;
    }

    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k + 1, 3))
    {
        if (effMaxZ() >= 1.0)
        {
            k++;
        }
        aoLightValueScratchXZNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
        aoLightValueScratchXZPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
        aoLightValueScratchYZNP = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
        aoLightValueScratchYZPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
        aoBrightnessXZNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
        aoBrightnessXZPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
        aoBrightnessYZNP = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
        aoBrightnessYZPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
        flag2 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j, k + 1))];
        flag3 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j, k + 1))];
        flag4 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j + 1, k + 1))];
        flag5 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i, j - 1, k + 1))];

        if (!flag3 && !flag5)
        {
            aoLightValueScratchXYZNNP = aoLightValueScratchXZNP;
            aoBrightnessXYZNNP = aoBrightnessXZNP;
        }
        else
        {
            aoLightValueScratchXYZNNP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j - 1, k);
            aoBrightnessXYZNNP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j - 1, k);
        }

        if (!flag3 && !flag4)
        {
            aoLightValueScratchXYZNPP = aoLightValueScratchXZNP;
            aoBrightnessXYZNPP = aoBrightnessXZNP;
        }
        else
        {
            aoLightValueScratchXYZNPP = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j + 1, k);
            aoBrightnessXYZNPP = block->getMixedBrightnessForBlock(blockAccess, i - 1, j + 1, k);
        }

        if (!flag2 && !flag5)
        {
            aoLightValueScratchXYZPNP = aoLightValueScratchXZPP;
            aoBrightnessXYZPNP = aoBrightnessXZPP;
        }
        else
        {
            aoLightValueScratchXYZPNP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j - 1, k);
            aoBrightnessXYZPNP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j - 1, k);
        }

        if (!flag2 && !flag4)
        {
            aoLightValueScratchXYZPPP = aoLightValueScratchXZPP;
            aoBrightnessXYZPPP = aoBrightnessXZPP;
        }
        else
        {
            aoLightValueScratchXYZPPP = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j + 1, k);
            aoBrightnessXYZPPP = block->getMixedBrightnessForBlock(blockAccess, i + 1, j + 1, k);
        }

        if (effMaxZ() >= 1.0)
        {
            k--;
        }
        i1 = l;

        if (effMaxZ() >= 1.0 || !blockAccess->isBlockOpaqueCube(i, j, k + 1))
        {
            i1 = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
        }
        f7 = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
        f8 = (aoLightValueScratchXZNP + aoLightValueScratchXYZNPP + f7 + aoLightValueScratchYZPP) / 4.0f;
        f9 = (f7 + aoLightValueScratchYZPP + aoLightValueScratchXZPP + aoLightValueScratchXYZPPP) / 4.0f;
        f10 = (aoLightValueScratchYZNP + f7 + aoLightValueScratchXYZPNP + aoLightValueScratchXZPP) / 4.0f;
        f11 = (aoLightValueScratchXYZNNP + aoLightValueScratchXZNP + aoLightValueScratchYZNP + f7) / 4.0f;
        f3 = static_cast<float>(f8 * effMaxY() * (1.0 - effMinX()) + f9 * effMaxY() * effMinX() + f10 * (1.0 - effMaxY()) * effMinX() + f11 * (1.0 - effMaxY()) * (1.0 - effMinX()));
        f4 = static_cast<float>(f8 * effMinY() * (1.0 - effMinX()) + f9 * effMinY() * effMinX() + f10 * (1.0 - effMinY()) * effMinX() + f11 * (1.0 - effMinY()) * (1.0 - effMinX()));
        f5 = static_cast<float>(f8 * effMinY() * (1.0 - effMaxX()) + f9 * effMinY() * effMaxX() + f10 * (1.0 - effMinY()) * effMaxX() + f11 * (1.0 - effMinY()) * (1.0 - effMaxX()));
        f6 = static_cast<float>(f8 * effMaxY() * (1.0 - effMaxX()) + f9 * effMaxY() * effMaxX() + f10 * (1.0 - effMaxY()) * effMaxX() + f11 * (1.0 - effMaxY()) * (1.0 - effMaxX()));
        i2 = getAoBrightness(aoBrightnessXZNP, aoBrightnessXYZNPP, aoBrightnessYZPP, i1);
        i3 = getAoBrightness(aoBrightnessYZPP, aoBrightnessXZPP, aoBrightnessXYZPPP, i1);
        i4 = getAoBrightness(aoBrightnessYZNP, aoBrightnessXYZPNP, aoBrightnessXZPP, i1);
        i5 = getAoBrightness(aoBrightnessXYZNNP, aoBrightnessXZNP, aoBrightnessYZNP, i1);
        brightnessTopLeft = mixAoBrightness(i2, i5, i4, i3, effMaxY() * (1.0 - effMinX()), (1.0 - effMaxY()) * (1.0 - effMinX()), (1.0 - effMaxY()) * effMinX(), effMaxY() * effMinX());
        brightnessBottomLeft = mixAoBrightness(i2, i5, i4, i3, effMinY() * (1.0 - effMinX()), (1.0 - effMinY()) * (1.0 - effMinX()), (1.0 - effMinY()) * effMinX(), effMinY() * effMinX());
        brightnessBottomRight = mixAoBrightness(i2, i5, i4, i3, effMinY() * (1.0 - effMaxX()), (1.0 - effMinY()) * (1.0 - effMaxX()), (1.0 - effMinY()) * effMaxX(), effMinY() * effMaxX());
        brightnessTopRight = mixAoBrightness(i2, i5, i4, i3, effMaxY() * (1.0 - effMaxX()), (1.0 - effMaxY()) * (1.0 - effMaxX()), (1.0 - effMaxY()) * effMaxX(), effMaxY() * effMaxX());

        if (flag1)
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = f * 0.8f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = f1 * 0.8f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = f2 * 0.8f;
        }
        else
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = 0.8f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = 0.8f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = 0.8f;
        }
        colorRedTopLeft *= f3;
        colorGreenTopLeft *= f3;
        colorBlueTopLeft *= f3;
        colorRedBottomLeft *= f4;
        colorGreenBottomLeft *= f4;
        colorBlueBottomLeft *= f4;
        colorRedBottomRight *= f5;
        colorGreenBottomRight *= f5;
        colorBlueBottomRight *= f5;
        colorRedTopRight *= f6;
        colorGreenTopRight *= f6;
        colorBlueTopRight *= f6;
        i6 = block->getBlockTexture(blockAccess, i, j, k, 3);
        renderWestFace(block, i, j, k, i6);

        if (fancyGrass && i6 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderWestFace(block, i, j, k, 38);
        }
        flag = true;
    }

    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i - 1, j, k, 4))
    {
        if (effMinX() <= 0.0)
        {
            i--;
        }
        aoLightValueScratchXYNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
        aoLightValueScratchXZNN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
        aoLightValueScratchXZNP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
        aoLightValueScratchXYNP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
        aoBrightnessXYNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
        aoBrightnessXZNN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
        aoBrightnessXZNP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
        aoBrightnessXYNP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
        flag2 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j + 1, k))];
        flag3 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j - 1, k))];
        flag4 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j, k - 1))];
        flag5 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i - 1, j, k + 1))];

        if (!flag4 && !flag3)
        {
            aoLightValueScratchXYZNNN = aoLightValueScratchXZNN;
            aoBrightnessXYZNNN = aoBrightnessXZNN;
        }
        else
        {
            aoLightValueScratchXYZNNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k - 1);
            aoBrightnessXYZNNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k - 1);
        }

        if (!flag5 && !flag3)
        {
            aoLightValueScratchXYZNNP = aoLightValueScratchXZNP;
            aoBrightnessXYZNNP = aoBrightnessXZNP;
        }
        else
        {
            aoLightValueScratchXYZNNP = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k + 1);
            aoBrightnessXYZNNP = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k + 1);
        }

        if (!flag4 && !flag2)
        {
            aoLightValueScratchXYZNPN = aoLightValueScratchXZNN;
            aoBrightnessXYZNPN = aoBrightnessXZNN;
        }
        else
        {
            aoLightValueScratchXYZNPN = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k - 1);
            aoBrightnessXYZNPN = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k - 1);
        }

        if (!flag5 && !flag2)
        {
            aoLightValueScratchXYZNPP = aoLightValueScratchXZNP;
            aoBrightnessXYZNPP = aoBrightnessXZNP;
        }
        else
        {
            aoLightValueScratchXYZNPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k + 1);
            aoBrightnessXYZNPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k + 1);
        }

        if (effMinX() <= 0.0)
        {
            i++;
        }
        i1 = l;

        if (effMinX() <= 0.0 || !blockAccess->isBlockOpaqueCube(i - 1, j, k))
        {
            i1 = block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k);
        }
        f7 = block->getAmbientOcclusionLightValue(blockAccess, i - 1, j, k);
        f8 = (aoLightValueScratchXYNN + aoLightValueScratchXYZNNP + f7 + aoLightValueScratchXZNP) / 4.0f;
        f9 = (f7 + aoLightValueScratchXZNP + aoLightValueScratchXYNP + aoLightValueScratchXYZNPP) / 4.0f;
        f10 = (aoLightValueScratchXZNN + f7 + aoLightValueScratchXYZNPN + aoLightValueScratchXYNP) / 4.0f;
        f11 = (aoLightValueScratchXYZNNN + aoLightValueScratchXYNN + aoLightValueScratchXZNN + f7) / 4.0f;
        f3 = static_cast<float>(f9 * effMaxY() * effMaxZ() + f10 * effMaxY() * (1.0 - effMaxZ()) + f11 * (1.0 - effMaxY()) * (1.0 - effMaxZ()) + f8 * (1.0 - effMaxY()) * effMaxZ());
        f4 = static_cast<float>(f9 * effMaxY() * effMinZ() + f10 * effMaxY() * (1.0 - effMinZ()) + f11 * (1.0 - effMaxY()) * (1.0 - effMinZ()) + f8 * (1.0 - effMaxY()) * effMinZ());
        f5 = static_cast<float>(f9 * effMinY() * effMinZ() + f10 * effMinY() * (1.0 - effMinZ()) + f11 * (1.0 - effMinY()) * (1.0 - effMinZ()) + f8 * (1.0 - effMinY()) * effMinZ());
        f6 = static_cast<float>(f9 * effMinY() * effMaxZ() + f10 * effMinY() * (1.0 - effMaxZ()) + f11 * (1.0 - effMinY()) * (1.0 - effMaxZ()) + f8 * (1.0 - effMinY()) * effMaxZ());
        i2 = getAoBrightness(aoBrightnessXYNN, aoBrightnessXYZNNP, aoBrightnessXZNP, i1);
        i3 = getAoBrightness(aoBrightnessXZNP, aoBrightnessXYNP, aoBrightnessXYZNPP, i1);
        i4 = getAoBrightness(aoBrightnessXZNN, aoBrightnessXYZNPN, aoBrightnessXYNP, i1);
        i5 = getAoBrightness(aoBrightnessXYZNNN, aoBrightnessXYNN, aoBrightnessXZNN, i1);
        brightnessTopLeft = mixAoBrightness(i3, i4, i5, i2, effMaxY() * effMaxZ(), effMaxY() * (1.0 - effMaxZ()), (1.0 - effMaxY()) * (1.0 - effMaxZ()), (1.0 - effMaxY()) * effMaxZ());
        brightnessBottomLeft = mixAoBrightness(i3, i4, i5, i2, effMaxY() * effMinZ(), effMaxY() * (1.0 - effMinZ()), (1.0 - effMaxY()) * (1.0 - effMinZ()), (1.0 - effMaxY()) * effMinZ());
        brightnessBottomRight = mixAoBrightness(i3, i4, i5, i2, effMinY() * effMinZ(), effMinY() * (1.0 - effMinZ()), (1.0 - effMinY()) * (1.0 - effMinZ()), (1.0 - effMinY()) * effMinZ());
        brightnessTopRight = mixAoBrightness(i3, i4, i5, i2, effMinY() * effMaxZ(), effMinY() * (1.0 - effMaxZ()), (1.0 - effMinY()) * (1.0 - effMaxZ()), (1.0 - effMinY()) * effMaxZ());

        if (flag1)
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = f * 0.6f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = f1 * 0.6f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = f2 * 0.6f;
        }
        else
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = 0.6f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = 0.6f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = 0.6f;
        }
        colorRedTopLeft *= f3;
        colorGreenTopLeft *= f3;
        colorBlueTopLeft *= f3;
        colorRedBottomLeft *= f4;
        colorGreenBottomLeft *= f4;
        colorBlueBottomLeft *= f4;
        colorRedBottomRight *= f5;
        colorGreenBottomRight *= f5;
        colorBlueBottomRight *= f5;
        colorRedTopRight *= f6;
        colorGreenTopRight *= f6;
        colorBlueTopRight *= f6;
        i6 = block->getBlockTexture(blockAccess, i, j, k, 4);
        renderNorthFace(block, i, j, k, i6);

        if (fancyGrass && i6 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderNorthFace(block, i, j, k, 38);
        }
        flag = true;
    }

    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i + 1, j, k, 5))
    {
        if (effMaxX() >= 1.0)
        {
            i++;
        }
        aoLightValueScratchXYPN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k);
        aoLightValueScratchXZPN = block->getAmbientOcclusionLightValue(blockAccess, i, j, k - 1);
        aoLightValueScratchXZPP = block->getAmbientOcclusionLightValue(blockAccess, i, j, k + 1);
        aoLightValueScratchXYPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k);
        aoBrightnessXYPN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k);
        aoBrightnessXZPN = block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1);
        aoBrightnessXZPP = block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1);
        aoBrightnessXYPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k);
        flag2 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j + 1, k))];
        flag3 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j - 1, k))];
        flag4 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j, k + 1))];
        flag5 = Block::canBlockGrass[static_cast<std::size_t>(blockAccess->getBlockId(i + 1, j, k - 1))];

        if (!flag3 && !flag5)
        {
            aoLightValueScratchXYZPNN = aoLightValueScratchXZPN;
            aoBrightnessXYZPNN = aoBrightnessXZPN;
        }
        else
        {
            aoLightValueScratchXYZPNN = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k - 1);
            aoBrightnessXYZPNN = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k - 1);
        }

        if (!flag3 && !flag4)
        {
            aoLightValueScratchXYZPNP = aoLightValueScratchXZPP;
            aoBrightnessXYZPNP = aoBrightnessXZPP;
        }
        else
        {
            aoLightValueScratchXYZPNP = block->getAmbientOcclusionLightValue(blockAccess, i, j - 1, k + 1);
            aoBrightnessXYZPNP = block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k + 1);
        }

        if (!flag2 && !flag5)
        {
            aoLightValueScratchXYZPPN = aoLightValueScratchXZPN;
            aoBrightnessXYZPPN = aoBrightnessXZPN;
        }
        else
        {
            aoLightValueScratchXYZPPN = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k - 1);
            aoBrightnessXYZPPN = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k - 1);
        }

        if (!flag2 && !flag4)
        {
            aoLightValueScratchXYZPPP = aoLightValueScratchXZPP;
            aoBrightnessXYZPPP = aoBrightnessXZPP;
        }
        else
        {
            aoLightValueScratchXYZPPP = block->getAmbientOcclusionLightValue(blockAccess, i, j + 1, k + 1);
            aoBrightnessXYZPPP = block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k + 1);
        }

        if (effMaxX() >= 1.0)
        {
            i--;
        }
        i1 = l;

        if (effMaxX() >= 1.0 || !blockAccess->isBlockOpaqueCube(i + 1, j, k))
        {
            i1 = block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k);
        }
        f7 = block->getAmbientOcclusionLightValue(blockAccess, i + 1, j, k);
        f8 = (aoLightValueScratchXYPN + aoLightValueScratchXYZPNP + f7 + aoLightValueScratchXZPP) / 4.0f;
        f9 = (aoLightValueScratchXYZPNN + aoLightValueScratchXYPN + aoLightValueScratchXZPN + f7) / 4.0f;
        f10 = (aoLightValueScratchXZPN + f7 + aoLightValueScratchXYZPPN + aoLightValueScratchXYPP) / 4.0f;
        f11 = (f7 + aoLightValueScratchXZPP + aoLightValueScratchXYPP + aoLightValueScratchXYZPPP) / 4.0f;
        f3 = static_cast<float>(f8 * (1.0 - effMinY()) * effMaxZ() + f9 * (1.0 - effMinY()) * (1.0 - effMaxZ()) + f10 * effMinY() * (1.0 - effMaxZ()) + f11 * effMinY() * effMaxZ());
        f4 = static_cast<float>(f8 * (1.0 - effMinY()) * effMinZ() + f9 * (1.0 - effMinY()) * (1.0 - effMinZ()) + f10 * effMinY() * (1.0 - effMinZ()) + f11 * effMinY() * effMinZ());
        f5 = static_cast<float>(f8 * (1.0 - effMaxY()) * effMinZ() + f9 * (1.0 - effMaxY()) * (1.0 - effMinZ()) + f10 * effMaxY() * (1.0 - effMinZ()) + f11 * effMaxY() * effMinZ());
        f6 = static_cast<float>(f8 * (1.0 - effMaxY()) * effMaxZ() + f9 * (1.0 - effMaxY()) * (1.0 - effMaxZ()) + f10 * effMaxY() * (1.0 - effMaxZ()) + f11 * effMaxY() * effMaxZ());
        i2 = getAoBrightness(aoBrightnessXYPN, aoBrightnessXYZPNP, aoBrightnessXZPP, i1);
        i3 = getAoBrightness(aoBrightnessXZPP, aoBrightnessXYPP, aoBrightnessXYZPPP, i1);
        i4 = getAoBrightness(aoBrightnessXZPN, aoBrightnessXYZPPN, aoBrightnessXYPP, i1);
        i5 = getAoBrightness(aoBrightnessXYZPNN, aoBrightnessXYPN, aoBrightnessXZPN, i1);
        brightnessTopLeft = mixAoBrightness(i2, i5, i4, i3, (1.0 - effMinY()) * effMaxZ(), (1.0 - effMinY()) * (1.0 - effMaxZ()), effMinY() * (1.0 - effMaxZ()), effMinY() * effMaxZ());
        brightnessBottomLeft = mixAoBrightness(i2, i5, i4, i3, (1.0 - effMinY()) * effMinZ(), (1.0 - effMinY()) * (1.0 - effMinZ()), effMinY() * (1.0 - effMinZ()), effMinY() * effMinZ());
        brightnessBottomRight = mixAoBrightness(i2, i5, i4, i3, (1.0 - effMaxY()) * effMinZ(), (1.0 - effMaxY()) * (1.0 - effMinZ()), effMaxY() * (1.0 - effMinZ()), effMaxY() * effMinZ());
        brightnessTopRight = mixAoBrightness(i2, i5, i4, i3, (1.0 - effMaxY()) * effMaxZ(), (1.0 - effMaxY()) * (1.0 - effMaxZ()), effMaxY() * (1.0 - effMaxZ()), effMaxY() * effMaxZ());

        if (flag1)
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = f * 0.6f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = f1 * 0.6f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = f2 * 0.6f;
        }
        else
        {
            colorRedTopLeft = colorRedBottomLeft = colorRedBottomRight = colorRedTopRight = 0.6f;
            colorGreenTopLeft = colorGreenBottomLeft = colorGreenBottomRight = colorGreenTopRight = 0.6f;
            colorBlueTopLeft = colorBlueBottomLeft = colorBlueBottomRight = colorBlueTopRight = 0.6f;
        }
        colorRedTopLeft *= f3;
        colorGreenTopLeft *= f3;
        colorBlueTopLeft *= f3;
        colorRedBottomLeft *= f4;
        colorGreenBottomLeft *= f4;
        colorBlueBottomLeft *= f4;
        colorRedBottomRight *= f5;
        colorGreenBottomRight *= f5;
        colorBlueBottomRight *= f5;
        colorRedTopRight *= f6;
        colorGreenTopRight *= f6;
        colorBlueTopRight *= f6;
        i6 = block->getBlockTexture(blockAccess, i, j, k, 5);
        renderSouthFace(block, i, j, k, i6);

        if (fancyGrass && i6 == 3 && overrideBlockTexture < 0)
        {
            colorRedTopLeft *= f;
            colorRedBottomLeft *= f;
            colorRedBottomRight *= f;
            colorRedTopRight *= f;
            colorGreenTopLeft *= f1;
            colorGreenBottomLeft *= f1;
            colorGreenBottomRight *= f1;
            colorGreenTopRight *= f1;
            colorBlueTopLeft *= f2;
            colorBlueBottomLeft *= f2;
            colorBlueBottomRight *= f2;
            colorBlueTopRight *= f2;
            renderSouthFace(block, i, j, k, 38);
        }
        flag = true;
    }
    enableAO = false;
    return flag;
}

bool RenderBlocks::renderStandardBlockWithColorMultiplier(Block* block, int i, int j, int k, float f, float f1, float f2)
{
    enableAO = false;
    Tessellator& tessellator = Tessellator::instance;
    bool flag = false;
    float f3 = 0.5f;
    float f4 = 1.0f;
    float f5 = 0.8f;
    float f6 = 0.6f;
    float f7 = f4 * f;
    float f8 = f4 * f1;
    float f9 = f4 * f2;
    float f10 = f3;
    float f11 = f5;
    float f12 = f6;
    float f13 = f3;
    float f14 = f5;
    float f15 = f6;
    float f16 = f3;
    float f17 = f5;
    float f18 = f6;
    if (block != static_cast<Block*>(Block::grass))
    {
        f10 *= f;
        f11 *= f;
        f12 *= f;
        f13 *= f1;
        f14 *= f1;
        f15 *= f1;
        f16 *= f2;
        f17 *= f2;
        f18 *= f2;
    }
    // b1.7.3 and Pocket Edition carried light in the vertex colour and kept
    // the lightmap at full white. Java's per-vertex lightmap sampling stays on the original path.
    const bool legacy = blockAccess != nullptr && util::EnvironmentMode::usesLegacyLighting();
    const float ownBrightness = legacy ? block->getBlockBrightness(blockAccess, i, j, k) : 1.0f;
    auto faceBrightness = [&](int x, int y, int z)
    {
        return legacy ? block->getBlockBrightness(blockAccess, x, y, z) : 1.0f;
    };
    int l = block->getMixedBrightnessForBlock(blockAccess, i, j, k);
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j - 1, k, 0))
    {
        const float br = faceBrightness(i, j - 1, k);
        tessellator.setBrightness(legacy ? 0xf000f0 : (effMinY() <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k) : l));
        tessellator.setColorOpaque_F(f10 * br, f13 * br, f16 * br);
        renderBottomFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 0));
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j + 1, k, 1))
    {
        float br = faceBrightness(i, j + 1, k);
        if (legacy && effMaxY() < 1.0 && !block->blockMaterial->getIsLiquid())
        {
            br = ownBrightness;
        }
        tessellator.setBrightness(legacy ? 0xf000f0 : (effMaxY() >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k) : l));
        tessellator.setColorOpaque_F(f7 * br, f8 * br, f9 * br);
        renderTopFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 1));
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k - 1, 2))
    {
        float br = faceBrightness(i, j, k - 1);
        if (legacy && effMinZ() > 0.0)
        {
            br = ownBrightness;
        }
        tessellator.setBrightness(legacy ? 0xf000f0 : (effMinZ() <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1) : l));
        tessellator.setColorOpaque_F(f11 * br, f14 * br, f17 * br);
        int i1 = block->getBlockTexture(blockAccess, i, j, k, 2);
        renderEastFace(block, i, j, k, i1);
        if (fancyGrass && i1 == 3 && overrideBlockTexture < 0)
        {
            tessellator.setColorOpaque_F(f11 * br * f, f14 * br * f1, f17 * br * f2);
            renderEastFace(block, i, j, k, 38);
        }
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k + 1, 3))
    {
        float br = faceBrightness(i, j, k + 1);
        if (legacy && effMaxZ() < 1.0)
        {
            br = ownBrightness;
        }
        tessellator.setBrightness(legacy ? 0xf000f0 : (effMaxZ() >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1) : l));
        tessellator.setColorOpaque_F(f11 * br, f14 * br, f17 * br);
        int j1 = block->getBlockTexture(blockAccess, i, j, k, 3);
        renderWestFace(block, i, j, k, j1);
        if (fancyGrass && j1 == 3 && overrideBlockTexture < 0)
        {
            tessellator.setColorOpaque_F(f11 * br * f, f14 * br * f1, f17 * br * f2);
            renderWestFace(block, i, j, k, 38);
        }
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i - 1, j, k, 4))
    {
        float br = faceBrightness(i - 1, j, k);
        if (legacy && effMinX() > 0.0)
        {
            br = ownBrightness;
        }
        tessellator.setBrightness(legacy ? 0xf000f0 : (effMinX() <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k) : l));
        tessellator.setColorOpaque_F(f12 * br, f15 * br, f18 * br);
        int k1 = block->getBlockTexture(blockAccess, i, j, k, 4);
        renderNorthFace(block, i, j, k, k1);
        if (fancyGrass && k1 == 3 && overrideBlockTexture < 0)
        {
            tessellator.setColorOpaque_F(f12 * br * f, f15 * br * f1, f18 * br * f2);
            renderNorthFace(block, i, j, k, 38);
        }
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i + 1, j, k, 5))
    {
        float br = faceBrightness(i + 1, j, k);
        if (legacy && effMaxX() < 1.0)
        {
            br = ownBrightness;
        }
        tessellator.setBrightness(legacy ? 0xf000f0 : (effMaxX() >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k) : l));
        tessellator.setColorOpaque_F(f12 * br, f15 * br, f18 * br);
        int l1 = block->getBlockTexture(blockAccess, i, j, k, 5);
        renderSouthFace(block, i, j, k, l1);
        if (fancyGrass && l1 == 3 && overrideBlockTexture < 0)
        {
            tessellator.setColorOpaque_F(f12 * br * f, f15 * br * f1, f18 * br * f2);
            renderSouthFace(block, i, j, k, 38);
        }
        flag = true;
    }
    return flag;
}

void RenderBlocks::applyConsoleFaceShade(float normalY, bool topFace)
{
    if (!consoleItemShade)
    {
        return;
    }
    int color = topFace ? consoleTopColor : -1;
    if (color < 0 && consoleGrassOverlay)
    {
        color = util::ConsoleColours::GRASS_COMMON;
    }
    if (color < 0)
    {
        color = consoleBlockColor;
    }
    if (color < 0)
    {
        color = 0xffffff;
    }
    const float shade = RenderHelper::guiItemFaceShade(normalY);
    const float red = static_cast<float>(color >> 16 & 0xff) / 255.0f * shade;
    const float green = static_cast<float>(color >> 8 & 0xff) / 255.0f * shade;
    const float blue = static_cast<float>(color & 0xff) / 255.0f * shade;
    Tessellator::instance.setColorOpaque_F(red, green, blue);
}

void RenderBlocks::renderBottomFace(Block* block, double d, double d1, double d2, int i)
{
    (void)block;
    applyConsoleFaceShade(-1.0f, false);
    Tessellator& tessellator = Tessellator::instance;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    double d3 = (static_cast<double>(j) + effMinX() * 16.0) / 256.0;
    double d4 = ((static_cast<double>(j) + effMaxX() * 16.0) - 0.01) / 256.0;
    double d5 = (static_cast<double>(k) + effMinZ() * 16.0) / 256.0;
    double d6 = ((static_cast<double>(k) + effMaxZ() * 16.0) - 0.01) / 256.0;
    if (effMinX() < 0.0 || effMaxX() > 1.0)
    {
        d3 = (static_cast<float>(j) + 0.0f) / 256.0f;
        d4 = (static_cast<float>(j) + 15.99f) / 256.0f;
    }
    if (effMinZ() < 0.0 || effMaxZ() > 1.0)
    {
        d5 = (static_cast<float>(k) + 0.0f) / 256.0f;
        d6 = (static_cast<float>(k) + 15.99f) / 256.0f;
    }
    double d7 = d4;
    double d8 = d3;
    double d9 = d5;
    double d10 = d6;
    if (uvRotateBottom == 2)
    {
        d3 = (static_cast<double>(j) + effMinZ() * 16.0) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMaxX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j) + effMaxZ() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMinX() * 16.0) / 256.0;
        d7 = d4;
        d8 = d3;
        d9 = d5;
        d10 = d6;
        d7 = d3;
        d8 = d4;
        d5 = d6;
        d6 = d9;
    }
    else if (uvRotateBottom == 1)
    {
        d3 = (static_cast<double>(j + 16) - effMaxZ() * 16.0) / 256.0;
        d5 = (static_cast<double>(k) + effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMinZ() * 16.0) / 256.0;
        d6 = (static_cast<double>(k) + effMaxX() * 16.0) / 256.0;
        d7 = d4;
        d8 = d3;
        d9 = d5;
        d10 = d6;
        d3 = d7;
        d4 = d8;
        d9 = d6;
        d10 = d5;
    }
    else if (uvRotateBottom == 3)
    {
        d3 = (static_cast<double>(j + 16) - effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMaxX() * 16.0 - 0.01) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMinZ() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMaxZ() * 16.0 - 0.01) / 256.0;
        d7 = d4;
        d8 = d3;
        d9 = d5;
        d10 = d6;
    }
    double d11 = d + effMinX();
    double d12 = d + effMaxX();
    double d13 = d1 + effMinY();
    double d14 = d2 + effMinZ();
    double d15 = d2 + effMaxZ();
    if (glintOverride)
    {
        d3 = 0.0;
        d4 = 1.0;
        d5 = 0.0;
        d6 = 1.0;
        d7 = 0.0;
        d8 = 1.0;
        d9 = 0.0;
        d10 = 1.0;
    }
    if (enableAO)
    {
        tessellator.setColorOpaque_F(colorRedTopLeft, colorGreenTopLeft, colorBlueTopLeft);
        tessellator.setBrightness(brightnessTopLeft);
        tessellator.addVertexWithUV(d11, d13, d15, d8, d10);
        tessellator.setColorOpaque_F(colorRedBottomLeft, colorGreenBottomLeft, colorBlueBottomLeft);
        tessellator.setBrightness(brightnessBottomLeft);
        tessellator.addVertexWithUV(d11, d13, d14, d3, d5);
        tessellator.setColorOpaque_F(colorRedBottomRight, colorGreenBottomRight, colorBlueBottomRight);
        tessellator.setBrightness(brightnessBottomRight);
        tessellator.addVertexWithUV(d12, d13, d14, d7, d9);
        tessellator.setColorOpaque_F(colorRedTopRight, colorGreenTopRight, colorBlueTopRight);
        tessellator.setBrightness(brightnessTopRight);
        tessellator.addVertexWithUV(d12, d13, d15, d4, d6);
    }
    else
    {
        tessellator.addVertexWithUV(d11, d13, d15, d8, d10);
        tessellator.addVertexWithUV(d11, d13, d14, d3, d5);
        tessellator.addVertexWithUV(d12, d13, d14, d7, d9);
        tessellator.addVertexWithUV(d12, d13, d15, d4, d6);
    }
}

void RenderBlocks::renderTopFace(Block* block, double d, double d1, double d2, int i)
{
    const int savedTopColor = consoleTopColor;
    if (consoleItemShade && consoleTopColor < 0 && block != nullptr && block->blockID == Block::grass->blockID)
    {
        consoleTopColor = util::ConsoleColours::GRASS_COMMON;
    }
    applyConsoleFaceShade(1.0f, true);
    consoleTopColor = savedTopColor;
    Tessellator& tessellator = Tessellator::instance;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    double d3 = (static_cast<double>(j) + effMinX() * 16.0) / 256.0;
    double d4 = ((static_cast<double>(j) + effMaxX() * 16.0) - 0.01) / 256.0;
    double d5 = (static_cast<double>(k) + effMinZ() * 16.0) / 256.0;
    double d6 = ((static_cast<double>(k) + effMaxZ() * 16.0) - 0.01) / 256.0;
    if (effMinX() < 0.0 || effMaxX() > 1.0)
    {
        d3 = (static_cast<float>(j) + 0.0f) / 256.0f;
        d4 = (static_cast<float>(j) + 15.99f) / 256.0f;
    }
    if (effMinZ() < 0.0 || effMaxZ() > 1.0)
    {
        d5 = (static_cast<float>(k) + 0.0f) / 256.0f;
        d6 = (static_cast<float>(k) + 15.99f) / 256.0f;
    }
    double d7 = d4;
    double d8 = d3;
    double d9 = d5;
    double d10 = d6;
    if (uvRotateTop == 1)
    {
        d3 = (static_cast<double>(j) + effMinZ() * 16.0) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMaxX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j) + effMaxZ() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMinX() * 16.0) / 256.0;
        d7 = d4;
        d8 = d3;
        d9 = d5;
        d10 = d6;
        d7 = d3;
        d8 = d4;
        d5 = d6;
        d6 = d9;
    }
    else if (uvRotateTop == 2)
    {
        d3 = (static_cast<double>(j + 16) - effMaxZ() * 16.0) / 256.0;
        d5 = (static_cast<double>(k) + effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMinZ() * 16.0) / 256.0;
        d6 = (static_cast<double>(k) + effMaxX() * 16.0) / 256.0;
        d7 = d4;
        d8 = d3;
        d9 = d5;
        d10 = d6;
        d3 = d7;
        d4 = d8;
        d9 = d6;
        d10 = d5;
    }
    else if (uvRotateTop == 3)
    {
        d3 = (static_cast<double>(j + 16) - effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMaxX() * 16.0 - 0.01) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMinZ() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMaxZ() * 16.0 - 0.01) / 256.0;
        d7 = d4;
        d8 = d3;
        d9 = d5;
        d10 = d6;
    }
    double d11 = d + effMinX();
    double d12 = d + effMaxX();
    double d13 = d1 + effMaxY();
    double d14 = d2 + effMinZ();
    double d15 = d2 + effMaxZ();
    if (glintOverride)
    {
        d3 = 0.0;
        d4 = 1.0;
        d5 = 0.0;
        d6 = 1.0;
        d7 = 0.0;
        d8 = 1.0;
        d9 = 0.0;
        d10 = 1.0;
    }
    if (enableAO)
    {
        tessellator.setColorOpaque_F(colorRedTopLeft, colorGreenTopLeft, colorBlueTopLeft);
        tessellator.setBrightness(brightnessTopLeft);
        tessellator.addVertexWithUV(d12, d13, d15, d4, d6);
        tessellator.setColorOpaque_F(colorRedBottomLeft, colorGreenBottomLeft, colorBlueBottomLeft);
        tessellator.setBrightness(brightnessBottomLeft);
        tessellator.addVertexWithUV(d12, d13, d14, d7, d9);
        tessellator.setColorOpaque_F(colorRedBottomRight, colorGreenBottomRight, colorBlueBottomRight);
        tessellator.setBrightness(brightnessBottomRight);
        tessellator.addVertexWithUV(d11, d13, d14, d3, d5);
        tessellator.setColorOpaque_F(colorRedTopRight, colorGreenTopRight, colorBlueTopRight);
        tessellator.setBrightness(brightnessTopRight);
        tessellator.addVertexWithUV(d11, d13, d15, d8, d10);
    }
    else
    {
        tessellator.addVertexWithUV(d12, d13, d15, d4, d6);
        tessellator.addVertexWithUV(d12, d13, d14, d7, d9);
        tessellator.addVertexWithUV(d11, d13, d14, d3, d5);
        tessellator.addVertexWithUV(d11, d13, d15, d8, d10);
    }
}

void RenderBlocks::renderEastFace(Block* block, double d, double d1, double d2, int i)
{
    (void)block;
    applyConsoleFaceShade(0.0f, false);
    Tessellator& tessellator = Tessellator::instance;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    double d3 = (static_cast<double>(j) + effMinX() * 16.0) / 256.0;
    double d4 = ((static_cast<double>(j) + effMaxX() * 16.0) - 0.01) / 256.0;
    double d5 = (static_cast<double>(k + 16) - effMaxY() * 16.0) / 256.0;
    double d6 = (static_cast<double>(k + 16) - effMinY() * 16.0 - 0.01) / 256.0;
    if (flipTexture)
    {
        double d7 = d3;
        d3 = d4;
        d4 = d7;
    }
    if (effMinX() < 0.0 || effMaxX() > 1.0)
    {
        d3 = (static_cast<float>(j) + 0.0f) / 256.0f;
        d4 = (static_cast<float>(j) + 15.99f) / 256.0f;
    }
    if (effMinY() < 0.0 || effMaxY() > 1.0)
    {
        d5 = (static_cast<float>(k) + 0.0f) / 256.0f;
        d6 = (static_cast<float>(k) + 15.99f) / 256.0f;
    }
    double d8 = d4;
    double d9 = d3;
    double d10 = d5;
    double d11 = d6;
    if (uvRotateEast == 2)
    {
        d3 = (static_cast<double>(j) + effMinY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j) + effMaxY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMaxX() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d8 = d3;
        d9 = d4;
        d5 = d6;
        d6 = d10;
    }
    else if (uvRotateEast == 1)
    {
        d3 = (static_cast<double>(j + 16) - effMaxY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k) + effMaxX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMinY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k) + effMinX() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d3 = d8;
        d4 = d9;
        d10 = d6;
        d11 = d5;
    }
    else if (uvRotateEast == 3)
    {
        d3 = (static_cast<double>(j + 16) - effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMaxX() * 16.0 - 0.01) / 256.0;
        d5 = (static_cast<double>(k) + effMaxY() * 16.0) / 256.0;
        d6 = ((static_cast<double>(k) + effMinY() * 16.0) - 0.01) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
    }
    double d12 = d + effMinX();
    double d13 = d + effMaxX();
    double d14 = d1 + effMinY();
    double d15 = d1 + effMaxY();
    double d16 = d2 + effMinZ();
    if (glintOverride)
    {
        d3 = 0.0;
        d4 = 1.0;
        d5 = 0.0;
        d6 = 1.0;
        d8 = 0.0;
        d9 = 1.0;
        d10 = 0.0;
        d11 = 1.0;
    }
    if (enableAO)
    {
        tessellator.setColorOpaque_F(colorRedTopLeft, colorGreenTopLeft, colorBlueTopLeft);
        tessellator.setBrightness(brightnessTopLeft);
        tessellator.addVertexWithUV(d12, d15, d16, d8, d10);
        tessellator.setColorOpaque_F(colorRedBottomLeft, colorGreenBottomLeft, colorBlueBottomLeft);
        tessellator.setBrightness(brightnessBottomLeft);
        tessellator.addVertexWithUV(d13, d15, d16, d3, d5);
        tessellator.setColorOpaque_F(colorRedBottomRight, colorGreenBottomRight, colorBlueBottomRight);
        tessellator.setBrightness(brightnessBottomRight);
        tessellator.addVertexWithUV(d13, d14, d16, d9, d11);
        tessellator.setColorOpaque_F(colorRedTopRight, colorGreenTopRight, colorBlueTopRight);
        tessellator.setBrightness(brightnessTopRight);
        tessellator.addVertexWithUV(d12, d14, d16, d4, d6);
    }
    else
    {
        tessellator.addVertexWithUV(d12, d15, d16, d8, d10);
        tessellator.addVertexWithUV(d13, d15, d16, d3, d5);
        tessellator.addVertexWithUV(d13, d14, d16, d9, d11);
        tessellator.addVertexWithUV(d12, d14, d16, d4, d6);
    }
}

void RenderBlocks::renderWestFace(Block* block, double d, double d1, double d2, int i)
{
    (void)block;
    applyConsoleFaceShade(0.0f, false);
    Tessellator& tessellator = Tessellator::instance;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    double d3 = (static_cast<double>(j) + effMinX() * 16.0) / 256.0;
    double d4 = ((static_cast<double>(j) + effMaxX() * 16.0) - 0.01) / 256.0;
    double d5 = (static_cast<double>(k + 16) - effMaxY() * 16.0) / 256.0;
    double d6 = (static_cast<double>(k + 16) - effMinY() * 16.0 - 0.01) / 256.0;
    if (flipTexture)
    {
        double d7 = d3;
        d3 = d4;
        d4 = d7;
    }
    if (effMinX() < 0.0 || effMaxX() > 1.0)
    {
        d3 = (static_cast<float>(j) + 0.0f) / 256.0f;
        d4 = (static_cast<float>(j) + 15.99f) / 256.0f;
    }
    if (effMinY() < 0.0 || effMaxY() > 1.0)
    {
        d5 = (static_cast<float>(k) + 0.0f) / 256.0f;
        d6 = (static_cast<float>(k) + 15.99f) / 256.0f;
    }
    double d8 = d4;
    double d9 = d3;
    double d10 = d5;
    double d11 = d6;
    if (uvRotateWest == 1)
    {
        d3 = (static_cast<double>(j) + effMinY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j) + effMaxY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMaxX() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d8 = d3;
        d9 = d4;
        d5 = d6;
        d6 = d10;
    }
    else if (uvRotateWest == 2)
    {
        d3 = (static_cast<double>(j + 16) - effMaxY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k) + effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMinY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k) + effMaxX() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d3 = d8;
        d4 = d9;
        d10 = d6;
        d11 = d5;
    }
    else if (uvRotateWest == 3)
    {
        d3 = (static_cast<double>(j + 16) - effMinX() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMaxX() * 16.0 - 0.01) / 256.0;
        d5 = (static_cast<double>(k) + effMaxY() * 16.0) / 256.0;
        d6 = ((static_cast<double>(k) + effMinY() * 16.0) - 0.01) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
    }
    double d12 = d + effMinX();
    double d13 = d + effMaxX();
    double d14 = d1 + effMinY();
    double d15 = d1 + effMaxY();
    double d16 = d2 + effMaxZ();
    if (glintOverride)
    {
        d3 = 0.0;
        d4 = 1.0;
        d5 = 0.0;
        d6 = 1.0;
        d8 = 0.0;
        d9 = 1.0;
        d10 = 0.0;
        d11 = 1.0;
    }
    if (enableAO)
    {
        tessellator.setColorOpaque_F(colorRedTopLeft, colorGreenTopLeft, colorBlueTopLeft);
        tessellator.setBrightness(brightnessTopLeft);
        tessellator.addVertexWithUV(d12, d15, d16, d3, d5);
        tessellator.setColorOpaque_F(colorRedBottomLeft, colorGreenBottomLeft, colorBlueBottomLeft);
        tessellator.setBrightness(brightnessBottomLeft);
        tessellator.addVertexWithUV(d12, d14, d16, d9, d11);
        tessellator.setColorOpaque_F(colorRedBottomRight, colorGreenBottomRight, colorBlueBottomRight);
        tessellator.setBrightness(brightnessBottomRight);
        tessellator.addVertexWithUV(d13, d14, d16, d4, d6);
        tessellator.setColorOpaque_F(colorRedTopRight, colorGreenTopRight, colorBlueTopRight);
        tessellator.setBrightness(brightnessTopRight);
        tessellator.addVertexWithUV(d13, d15, d16, d8, d10);
    }
    else
    {
        tessellator.addVertexWithUV(d12, d15, d16, d3, d5);
        tessellator.addVertexWithUV(d12, d14, d16, d9, d11);
        tessellator.addVertexWithUV(d13, d14, d16, d4, d6);
        tessellator.addVertexWithUV(d13, d15, d16, d8, d10);
    }
}

void RenderBlocks::renderNorthFace(Block* block, double d, double d1, double d2, int i)
{
    (void)block;
    applyConsoleFaceShade(0.0f, false);
    Tessellator& tessellator = Tessellator::instance;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    double d3 = (static_cast<double>(j) + effMinZ() * 16.0) / 256.0;
    double d4 = ((static_cast<double>(j) + effMaxZ() * 16.0) - 0.01) / 256.0;
    double d5 = (static_cast<double>(k + 16) - effMaxY() * 16.0) / 256.0;
    double d6 = (static_cast<double>(k + 16) - effMinY() * 16.0 - 0.01) / 256.0;
    if (flipTexture)
    {
        double d7 = d3;
        d3 = d4;
        d4 = d7;
    }
    if (effMinZ() < 0.0 || effMaxZ() > 1.0)
    {
        d3 = (static_cast<float>(j) + 0.0f) / 256.0f;
        d4 = (static_cast<float>(j) + 15.99f) / 256.0f;
    }
    if (effMinY() < 0.0 || effMaxY() > 1.0)
    {
        d5 = (static_cast<float>(k) + 0.0f) / 256.0f;
        d6 = (static_cast<float>(k) + 15.99f) / 256.0f;
    }
    double d8 = d4;
    double d9 = d3;
    double d10 = d5;
    double d11 = d6;
    if (uvRotateNorth == 1)
    {
        d3 = (static_cast<double>(j) + effMinY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMaxZ() * 16.0) / 256.0;
        d4 = (static_cast<double>(j) + effMaxY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMinZ() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d8 = d3;
        d9 = d4;
        d5 = d6;
        d6 = d10;
    }
    else if (uvRotateNorth == 2)
    {
        d3 = (static_cast<double>(j + 16) - effMaxY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k) + effMinZ() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMinY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k) + effMaxZ() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d3 = d8;
        d4 = d9;
        d10 = d6;
        d11 = d5;
    }
    else if (uvRotateNorth == 3)
    {
        d3 = (static_cast<double>(j + 16) - effMinZ() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMaxZ() * 16.0 - 0.01) / 256.0;
        d5 = (static_cast<double>(k) + effMaxY() * 16.0) / 256.0;
        d6 = ((static_cast<double>(k) + effMinY() * 16.0) - 0.01) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
    }
    double d12 = d + effMinX();
    double d13 = d1 + effMinY();
    double d14 = d1 + effMaxY();
    double d15 = d2 + effMinZ();
    double d16 = d2 + effMaxZ();
    if (glintOverride)
    {
        d3 = 0.0;
        d4 = 1.0;
        d5 = 0.0;
        d6 = 1.0;
        d8 = 0.0;
        d9 = 1.0;
        d10 = 0.0;
        d11 = 1.0;
    }
    if (enableAO)
    {
        tessellator.setColorOpaque_F(colorRedTopLeft, colorGreenTopLeft, colorBlueTopLeft);
        tessellator.setBrightness(brightnessTopLeft);
        tessellator.addVertexWithUV(d12, d14, d16, d8, d10);
        tessellator.setColorOpaque_F(colorRedBottomLeft, colorGreenBottomLeft, colorBlueBottomLeft);
        tessellator.setBrightness(brightnessBottomLeft);
        tessellator.addVertexWithUV(d12, d14, d15, d3, d5);
        tessellator.setColorOpaque_F(colorRedBottomRight, colorGreenBottomRight, colorBlueBottomRight);
        tessellator.setBrightness(brightnessBottomRight);
        tessellator.addVertexWithUV(d12, d13, d15, d9, d11);
        tessellator.setColorOpaque_F(colorRedTopRight, colorGreenTopRight, colorBlueTopRight);
        tessellator.setBrightness(brightnessTopRight);
        tessellator.addVertexWithUV(d12, d13, d16, d4, d6);
    }
    else
    {
        tessellator.addVertexWithUV(d12, d14, d16, d8, d10);
        tessellator.addVertexWithUV(d12, d14, d15, d3, d5);
        tessellator.addVertexWithUV(d12, d13, d15, d9, d11);
        tessellator.addVertexWithUV(d12, d13, d16, d4, d6);
    }
}

void RenderBlocks::renderSouthFace(Block* block, double d, double d1, double d2, int i)
{
    (void)block;
    applyConsoleFaceShade(0.0f, false);
    Tessellator& tessellator = Tessellator::instance;
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    double d3 = (static_cast<double>(j) + effMinZ() * 16.0) / 256.0;
    double d4 = ((static_cast<double>(j) + effMaxZ() * 16.0) - 0.01) / 256.0;
    double d5 = (static_cast<double>(k + 16) - effMaxY() * 16.0) / 256.0;
    double d6 = (static_cast<double>(k + 16) - effMinY() * 16.0 - 0.01) / 256.0;
    if (flipTexture)
    {
        double d7 = d3;
        d3 = d4;
        d4 = d7;
    }
    if (effMinZ() < 0.0 || effMaxZ() > 1.0)
    {
        d3 = (static_cast<float>(j) + 0.0f) / 256.0f;
        d4 = (static_cast<float>(j) + 15.99f) / 256.0f;
    }
    if (effMinY() < 0.0 || effMaxY() > 1.0)
    {
        d5 = (static_cast<float>(k) + 0.0f) / 256.0f;
        d6 = (static_cast<float>(k) + 15.99f) / 256.0f;
    }
    double d8 = d4;
    double d9 = d3;
    double d10 = d5;
    double d11 = d6;
    if (uvRotateSouth == 2)
    {
        d3 = (static_cast<double>(j) + effMinY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k + 16) - effMinZ() * 16.0) / 256.0;
        d4 = (static_cast<double>(j) + effMaxY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k + 16) - effMaxZ() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d8 = d3;
        d9 = d4;
        d5 = d6;
        d6 = d10;
    }
    else if (uvRotateSouth == 1)
    {
        d3 = (static_cast<double>(j + 16) - effMaxY() * 16.0) / 256.0;
        d5 = (static_cast<double>(k) + effMaxZ() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMinY() * 16.0) / 256.0;
        d6 = (static_cast<double>(k) + effMinZ() * 16.0) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
        d3 = d8;
        d4 = d9;
        d10 = d6;
        d11 = d5;
    }
    else if (uvRotateSouth == 3)
    {
        d3 = (static_cast<double>(j + 16) - effMinZ() * 16.0) / 256.0;
        d4 = (static_cast<double>(j + 16) - effMaxZ() * 16.0 - 0.01) / 256.0;
        d5 = (static_cast<double>(k) + effMaxY() * 16.0) / 256.0;
        d6 = ((static_cast<double>(k) + effMinY() * 16.0) - 0.01) / 256.0;
        d8 = d4;
        d9 = d3;
        d10 = d5;
        d11 = d6;
    }
    double d12 = d + effMaxX();
    double d13 = d1 + effMinY();
    double d14 = d1 + effMaxY();
    double d15 = d2 + effMinZ();
    double d16 = d2 + effMaxZ();
    if (glintOverride)
    {
        d3 = 0.0;
        d4 = 1.0;
        d5 = 0.0;
        d6 = 1.0;
        d8 = 0.0;
        d9 = 1.0;
        d10 = 0.0;
        d11 = 1.0;
    }
    if (enableAO)
    {
        tessellator.setColorOpaque_F(colorRedTopLeft, colorGreenTopLeft, colorBlueTopLeft);
        tessellator.setBrightness(brightnessTopLeft);
        tessellator.addVertexWithUV(d12, d13, d16, d9, d11);
        tessellator.setColorOpaque_F(colorRedBottomLeft, colorGreenBottomLeft, colorBlueBottomLeft);
        tessellator.setBrightness(brightnessBottomLeft);
        tessellator.addVertexWithUV(d12, d13, d15, d4, d6);
        tessellator.setColorOpaque_F(colorRedBottomRight, colorGreenBottomRight, colorBlueBottomRight);
        tessellator.setBrightness(brightnessBottomRight);
        tessellator.addVertexWithUV(d12, d14, d15, d8, d10);
        tessellator.setColorOpaque_F(colorRedTopRight, colorGreenTopRight, colorBlueTopRight);
        tessellator.setBrightness(brightnessTopRight);
        tessellator.addVertexWithUV(d12, d14, d16, d3, d5);
    }
    else
    {
        tessellator.addVertexWithUV(d12, d13, d16, d9, d11);
        tessellator.addVertexWithUV(d12, d13, d15, d4, d6);
        tessellator.addVertexWithUV(d12, d14, d15, d8, d10);
        tessellator.addVertexWithUV(d12, d14, d16, d3, d5);
    }
}

bool RenderBlocks::renderItemIn3d(int i)
{
    return i == 0 || i == 10 || i == 11 || i == 13 || i == 16 || i == 21 || i == 22 || i == 26 || i == 27 || i == 31 || i == 32 || i == 34 || i == 35 || i == 39;
}

void RenderBlocks::renderBlockFallingSand(Block* block, World* world, int i, int j, int k)
{
    float f = 0.5f;
    float f1 = 1.0f;
    float f2 = 0.8f;
    float f3 = 0.6f;
    Tessellator& tessellator = Tessellator::instance;
    tessellator.startDrawingQuads();
    tessellator.setBrightness(block->getMixedBrightnessForBlock(world, i, j, k));
    float f4 = 1.0f;
    float f5 = 1.0f;
    if (f5 < f4)
    {
        f5 = f4;
    }
    tessellator.setColorOpaque_F(f * f5, f * f5, f * f5);
    renderBottomFace(block, -0.5, -0.5, -0.5, block->getBlockTextureFromSide(0));
    f5 = 1.0f;
    if (f5 < f4)
    {
        f5 = f4;
    }
    tessellator.setColorOpaque_F(f1 * f5, f1 * f5, f1 * f5);
    renderTopFace(block, -0.5, -0.5, -0.5, block->getBlockTextureFromSide(1));
    f5 = 1.0f;
    if (f5 < f4)
    {
        f5 = f4;
    }
    tessellator.setColorOpaque_F(f2 * f5, f2 * f5, f2 * f5);
    renderEastFace(block, -0.5, -0.5, -0.5, block->getBlockTextureFromSide(2));
    f5 = 1.0f;
    if (f5 < f4)
    {
        f5 = f4;
    }
    tessellator.setColorOpaque_F(f2 * f5, f2 * f5, f2 * f5);
    renderWestFace(block, -0.5, -0.5, -0.5, block->getBlockTextureFromSide(3));
    f5 = 1.0f;
    if (f5 < f4)
    {
        f5 = f4;
    }
    tessellator.setColorOpaque_F(f3 * f5, f3 * f5, f3 * f5);
    renderNorthFace(block, -0.5, -0.5, -0.5, block->getBlockTextureFromSide(4));
    f5 = 1.0f;
    if (f5 < f4)
    {
        f5 = f4;
    }
    tessellator.setColorOpaque_F(f3 * f5, f3 * f5, f3 * f5);
    renderSouthFace(block, -0.5, -0.5, -0.5, block->getBlockTextureFromSide(5));
    tessellator.draw();
}

void RenderBlocks::renderBlockAsItem(Block* block, int i, float f, float fAlpha)
{
    Tessellator& tessellator = Tessellator::instance;
    enableAO = false;
    bool flag = block->blockID == Block::grass->blockID;
    consoleBlockColor = (consoleItemShade && !flag && useInventoryTint) ? block->getRenderColor(i) : -1;
    if (block == Block::dispenser || block == Block::stoneOvenIdle)
    {
        i = 3;
    }
    float tintR = 1.0f;
    float tintG = 1.0f;
    float tintB = 1.0f;
    if (useInventoryTint && !glintOverride)
    {
        int j = block->getRenderColor(i);
        if (flag)
        {
            j = 0xffffff;
        }
        float f1 = static_cast<float>(j >> 16 & 0xff) / 255.0f;
        float f3 = static_cast<float>(j >> 8 & 0xff) / 255.0f;
        float f7 = static_cast<float>(j & 0xff) / 255.0f;
        tintR = f1 * f;
        tintG = f3 * f;
        tintB = f7 * f;
        glColor4f(tintR, tintG, tintB, fAlpha);
    }
    int k = block->getRenderType();
    setRenderBoundsFromBlock(block);
    if (k == 0 || k == 16 || k == 31 || k == 39 || k == 26)
    {
        if (k == 16)
        {
            i = 1;
        }
        block->setBlockBoundsForItemRender();
        // Beta 1.9-pre3 frame is a full cube, including its container/dropped item.
        if (k == 26 && util::EnvironmentMode::isBetaTerrain())
        {
            block->setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        }
        setRenderBoundsFromBlock(block);
        // Java 1.5.2 RenderBlocks.java:8013 rotates the cube 90 deg about Y
        // before centring it on the origin. Without this every 3D block item
        // is a quarter turn off, which is what made the item frame's back
        // plate (five renderBlockAsItem calls) render rotated.
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(-0.5f, -0.5f, -0.5f);
        // Console GUI cube shading and the grass top tint are applied by
        // the face helpers through applyConsoleFaceShade: top 1.0, sides 0.43,
        // bottom 0.4, with the biome colour on the grass top only.
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, -1.0f, 0.0f);
        renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSideAndMetadata(0, i));
        tessellator.draw();
        if (flag && useInventoryTint && !glintOverride && !pocketHeldGrass)
        {
            int l = block->getRenderColor(i);
            float f4 = static_cast<float>(l >> 16 & 0xff) / 255.0f;
            float f8 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
            float f9 = static_cast<float>(l & 0xff) / 255.0f;
            glColor4f(f4 * f, f8 * f, f9 * f, fAlpha);
        }
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, 1.0f, 0.0f);
        // The console top face keeps the grass biome colour; every other block
        // takes the plain white all six faces use.
        // Console uses the colour table's fixed grass color for the
        // item icon's top face rather than the Java grass colourizer.
        consoleTopColor = (!pocketHeldGrass && consoleItemShade && flag) ? util::ConsoleColours::GRASS_COMMON : -1;
        // Pocket's carried grass tile draws the 12,12 atlas cell on top instead of the
        // grass top, and never applies the grass colourizer to it.
        const int topTexture = pocketHeldGrass ? 12 * 16 + 12 : block->getBlockTextureFromSideAndMetadata(1, i);
        renderTopFace(block, 0.0, 0.0, 0.0, topTexture);
        consoleTopColor = -1;
        tessellator.draw();
        if (flag && useInventoryTint && !glintOverride)
        {
            glColor4f(f, f, f, fAlpha);
        }
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, 0.0f, -1.0f);
        renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSideAndMetadata(2, i));
        if (fancyGrass && consoleItemShade && flag)
        {
            consoleGrassOverlay = true;
            renderEastFace(block, 0.0, 0.0, 0.0, 38);
            consoleGrassOverlay = false;
        }
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, 0.0f, 1.0f);
        renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSideAndMetadata(3, i));
        if (fancyGrass && consoleItemShade && flag)
        {
            consoleGrassOverlay = true;
            renderWestFace(block, 0.0, 0.0, 0.0, 38);
            consoleGrassOverlay = false;
        }
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(-1.0f, 0.0f, 0.0f);
        renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSideAndMetadata(4, i));
        if (fancyGrass && consoleItemShade && flag)
        {
            consoleGrassOverlay = true;
            renderNorthFace(block, 0.0, 0.0, 0.0, 38);
            consoleGrassOverlay = false;
        }
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(1.0f, 0.0f, 0.0f);
        renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSideAndMetadata(5, i));
        if (fancyGrass && consoleItemShade && flag)
        {
            consoleGrassOverlay = true;
            renderSouthFace(block, 0.0, 0.0, 0.0, 38);
            consoleGrassOverlay = false;
        }
        tessellator.draw();
        glTranslatef(0.5f, 0.5f, 0.5f);
        consoleBlockColor = -1;
    }
    else if (k == 1)
    {
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, -1.0f, 0.0f);
        drawCrossedSquares(block, i, -0.5, -0.5, -0.5);
        tessellator.draw();
    }
    else if (k == 19)
    {
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, -1.0f, 0.0f);
        block->setBlockBoundsForItemRender();
        // Java 1.5.2 passes the render bound captured before the mutation.
        renderBlockStemSmall(block, i, renderMaxY, -0.5, -0.5, -0.5);
        tessellator.draw();
    }
    else if (k == 23)
    {
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, -1.0f, 0.0f);
        block->setBlockBoundsForItemRender();
        tessellator.draw();
    }
    else if (k == 13)
    {
        block->setBlockBoundsForItemRender();
        glTranslatef(-0.5f, -0.5f, -0.5f);
        float f2 = 0.0625f;
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, -1.0f, 0.0f);
        renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(0));
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, 1.0f, 0.0f);
        renderTopFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(1));
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, 0.0f, -1.0f);
        tessellator.setTranslationF(0.0f, 0.0f, f2);
        renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(2));
        tessellator.setTranslationF(0.0f, 0.0f, -f2);
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, 0.0f, 1.0f);
        tessellator.setTranslationF(0.0f, 0.0f, -f2);
        renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(3));
        tessellator.setTranslationF(0.0f, 0.0f, f2);
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(-1.0f, 0.0f, 0.0f);
        tessellator.setTranslationF(f2, 0.0f, 0.0f);
        renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(4));
        tessellator.setTranslationF(-f2, 0.0f, 0.0f);
        tessellator.draw();
        tessellator.startDrawingQuads();
        tessellator.setNormal(1.0f, 0.0f, 0.0f);
        tessellator.setTranslationF(-f2, 0.0f, 0.0f);
        renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(5));
        tessellator.setTranslationF(f2, 0.0f, 0.0f);
        tessellator.draw();
        glTranslatef(0.5f, 0.5f, 0.5f);
    }
    else if (k == 22)
    {
        // Java 1.5.2 RenderBlocks.java:7646-7652 rotates the chest 90 deg about Y
        // and centres it on the origin before handing off to the item helper.
        // Dropping this transform left the held and dropped chest rotated a
        // quarter turn and offset out of the hand, which is the position bug.
        // Both callers of this path (ItemRenderer.renderItem and
        // RenderItem.doRenderItem) wrap the call in glPushMatrix/glPopMatrix,
        // so the transform does not leak.
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(-0.5f, -0.5f, -0.5f);
        ChestItemRenderHelper::instance->func_35609_a(block, i, f, fAlpha);
        glEnable(32826);
    }
    else if (k == 6)
    {
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, -1.0f, 0.0f);
        renderBlockCropsImpl(block, i, -0.5, -0.5, -0.5);
        tessellator.draw();
    }
    else if (k == 2)
    {
        tessellator.startDrawingQuads();
        tessellator.setNormal(0.0f, -1.0f, 0.0f);
        renderTorchAtAngle(block, -0.5, -0.5, -0.5, 0.0, 0.0);
        tessellator.draw();
    }
    else if (k == 10)
    {
        for (int i1 = 0; i1 < 2; i1++)
        {
            if (i1 == 0)
            {
                setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 0.5);
            }
            if (i1 == 1)
            {
                setRenderBounds(0.0, 0.0, 0.5, 1.0, 0.5, 1.0);
            }
            glTranslatef(-0.5f, -0.5f, -0.5f);
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, -1.0f, 0.0f);
            renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(0));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 1.0f, 0.0f);
            renderTopFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(1));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 0.0f, -1.0f);
            renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(2));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 0.0f, 1.0f);
            renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(3));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(-1.0f, 0.0f, 0.0f);
            renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(4));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(1.0f, 0.0f, 0.0f);
            renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(5));
            tessellator.draw();
            glTranslatef(0.5f, 0.5f, 0.5f);
        }
    }
    else if (k == 27)
    {
        int j1 = 0;
        glTranslatef(-0.5f, -0.5f, -0.5f);
        tessellator.startDrawingQuads();
        for (int i2 = 0; i2 < 8; i2++)
        {
            int j2 = 0;
            int byte0 = 1;
            if (i2 == 0)
            {
                j2 = 2;
            }
            if (i2 == 1)
            {
                j2 = 3;
            }
            if (i2 == 2)
            {
                j2 = 4;
            }
            if (i2 == 3)
            {
                j2 = 5;
                byte0 = 2;
            }
            if (i2 == 4)
            {
                j2 = 6;
                byte0 = 3;
            }
            if (i2 == 5)
            {
                j2 = 7;
                byte0 = 5;
            }
            if (i2 == 6)
            {
                j2 = 6;
                byte0 = 2;
            }
            if (i2 == 7)
            {
                j2 = 3;
            }
            float f10 = static_cast<float>(j2) / 16.0f;
            float f11 = 1.0f - static_cast<float>(j1) / 16.0f;
            float f12 = 1.0f - static_cast<float>(j1 + byte0) / 16.0f;
            j1 += byte0;
            setRenderBounds(0.5f - f10, f12, 0.5f - f10, 0.5f + f10, f11, 0.5f + f10);
            tessellator.setNormal(0.0f, -1.0f, 0.0f);
            renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(0));
            tessellator.setNormal(0.0f, 1.0f, 0.0f);
            renderTopFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(1));
            tessellator.setNormal(0.0f, 0.0f, -1.0f);
            renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(2));
            tessellator.setNormal(0.0f, 0.0f, 1.0f);
            renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(3));
            tessellator.setNormal(-1.0f, 0.0f, 0.0f);
            renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(4));
            tessellator.setNormal(1.0f, 0.0f, 0.0f);
            renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(5));
        }
        tessellator.draw();
        glTranslatef(0.5f, 0.5f, 0.5f);
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    }
    else if (k == 11)
    {
        for (int k1 = 0; k1 < 4; k1++)
        {
            float f5 = 0.125f;
            if (k1 == 0)
            {
                setRenderBounds(0.5f - f5, 0.0, 0.0, 0.5f + f5, 1.0, f5 * 2.0);
            }
            if (k1 == 1)
            {
                setRenderBounds(0.5f - f5, 0.0, 1.0f - f5 * 2.0, 0.5f + f5, 1.0, 1.0);
            }
            f5 = 0.0625f;
            if (k1 == 2)
            {
                setRenderBounds(0.5f - f5, 1.0f - f5 * 3.0, -f5 * 2.0, 0.5f + f5, 1.0f - f5, 1.0f + f5 * 2.0);
            }
            if (k1 == 3)
            {
                setRenderBounds(0.5f - f5, 0.5f - f5 * 3.0, -f5 * 2.0, 0.5f + f5, 0.5f - f5, 1.0f + f5 * 2.0);
            }
            glTranslatef(-0.5f, -0.5f, -0.5f);
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, -1.0f, 0.0f);
            renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(0));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 1.0f, 0.0f);
            renderTopFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(1));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 0.0f, -1.0f);
            renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(2));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 0.0f, 1.0f);
            renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(3));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(-1.0f, 0.0f, 0.0f);
            renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(4));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(1.0f, 0.0f, 0.0f);
            renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(5));
            tessellator.draw();
            glTranslatef(0.5f, 0.5f, 0.5f);
        }
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    }
    else if (k == 21)
    {
        for (int l1 = 0; l1 < 3; l1++)
        {
            float f6 = 0.0625f;
            if (l1 == 0)
            {
                setRenderBounds(0.5f - f6, 0.3, 0.0, 0.5f + f6, 1.0, f6 * 2.0);
            }
            if (l1 == 1)
            {
                setRenderBounds(0.5f - f6, 0.3, 1.0f - f6 * 2.0, 0.5f + f6, 1.0, 1.0);
            }
            f6 = 0.0625f;
            if (l1 == 2)
            {
                setRenderBounds(0.5f - f6, 0.5, 0.0, 0.5f + f6, 1.0f - f6, 1.0);
            }
            glTranslatef(-0.5f, -0.5f, -0.5f);
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, -1.0f, 0.0f);
            renderBottomFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(0));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 1.0f, 0.0f);
            renderTopFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(1));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 0.0f, -1.0f);
            renderEastFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(2));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 0.0f, 1.0f);
            renderWestFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(3));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(-1.0f, 0.0f, 0.0f);
            renderNorthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(4));
            tessellator.draw();
            tessellator.startDrawingQuads();
            tessellator.setNormal(1.0f, 0.0f, 0.0f);
            renderSouthFace(block, 0.0, 0.0, 0.0, block->getBlockTextureFromSide(5));
            tessellator.draw();
            glTranslatef(0.5f, 0.5f, 0.5f);
        }
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    }
    // Do not let one item's render colour leak into a later draw.
    // The cube branch above resets it for its own exit, the other shapes do not.
    consoleBlockColor = -1;
}

void RenderBlocks::renderTorchAtAngle(Block* block, double d, double d1, double d2, double d3, double d4)
{
    Tessellator& tessellator = Tessellator::instance;
    int i = block->getBlockTextureFromSide(0);
    if (overrideBlockTexture >= 0)
    {
        i = overrideBlockTexture;
    }
    int j = (i & 0xf) << 4;
    int k = i & 0xf0;
    float f = static_cast<float>(j) / 256.0f;
    float f1 = (static_cast<float>(j) + 15.99f) / 256.0f;
    float f2 = static_cast<float>(k) / 256.0f;
    float f3 = (static_cast<float>(k) + 15.99f) / 256.0f;
    double d5 = static_cast<double>(f) + 0.02734375;
    double d6 = static_cast<double>(f2) + 0.0234375;
    double d7 = static_cast<double>(f) + 0.03515625;
    double d8 = static_cast<double>(f2) + 0.03125;
    double d15 = static_cast<double>(f2) + 0.05078125;
    double d16 = static_cast<double>(f2) + 0.05859375;
    d += 0.5;
    d2 += 0.5;
    double d9 = d - 0.5;
    double d10 = d + 0.5;
    double d11 = d2 - 0.5;
    double d12 = d2 + 0.5;
    double d13 = 0.0625;
    double d14 = 0.625;
    tessellator.addVertexWithUV((d + d3 * (1.0 - d14)) - d13, d1 + d14, (d2 + d4 * (1.0 - d14)) - d13, d5, d6);
    tessellator.addVertexWithUV((d + d3 * (1.0 - d14)) - d13, d1 + d14, d2 + d4 * (1.0 - d14) + d13, d5, d8);
    tessellator.addVertexWithUV(d + d3 * (1.0 - d14) + d13, d1 + d14, d2 + d4 * (1.0 - d14) + d13, d7, d8);
    tessellator.addVertexWithUV(d + d3 * (1.0 - d14) + d13, d1 + d14, (d2 + d4 * (1.0 - d14)) - d13, d7, d6);
    // Java 1.5.2 adds the torch base bottom face (absent in the 1.1 port).
    if (!util::EnvironmentMode::usesLegacyLighting())
    {
        tessellator.addVertexWithUV(d + d13 + d3, d1, d2 - d13 + d4, d7, d15);
        tessellator.addVertexWithUV(d + d13 + d3, d1, d2 + d13 + d4, d7, d16);
        tessellator.addVertexWithUV(d - d13 + d3, d1, d2 + d13 + d4, d5, d16);
        tessellator.addVertexWithUV(d - d13 + d3, d1, d2 - d13 + d4, d5, d15);
    }
    tessellator.addVertexWithUV(d - d13, d1 + 1.0, d11, f, f2);
    tessellator.addVertexWithUV((d - d13) + d3, d1 + 0.0, d11 + d4, f, f3);
    tessellator.addVertexWithUV((d - d13) + d3, d1 + 0.0, d12 + d4, f1, f3);
    tessellator.addVertexWithUV(d - d13, d1 + 1.0, d12, f1, f2);
    tessellator.addVertexWithUV(d + d13, d1 + 1.0, d12, f, f2);
    tessellator.addVertexWithUV(d + d3 + d13, d1 + 0.0, d12 + d4, f, f3);
    tessellator.addVertexWithUV(d + d3 + d13, d1 + 0.0, d11 + d4, f1, f3);
    tessellator.addVertexWithUV(d + d13, d1 + 1.0, d11, f1, f2);
    tessellator.addVertexWithUV(d9, d1 + 1.0, d2 + d13, f, f2);
    tessellator.addVertexWithUV(d9 + d3, d1 + 0.0, d2 + d13 + d4, f, f3);
    tessellator.addVertexWithUV(d10 + d3, d1 + 0.0, d2 + d13 + d4, f1, f3);
    tessellator.addVertexWithUV(d10, d1 + 1.0, d2 + d13, f1, f2);
    tessellator.addVertexWithUV(d10, d1 + 1.0, d2 - d13, f, f2);
    tessellator.addVertexWithUV(d10 + d3, d1 + 0.0, (d2 - d13) + d4, f, f3);
    tessellator.addVertexWithUV(d9 + d3, d1 + 0.0, (d2 - d13) + d4, f1, f3);
    tessellator.addVertexWithUV(d9, d1 + 1.0, d2 - d13, f1, f2);
}

void RenderBlocks::renderBlockStemSmall(Block* block, int i, double d, double d1, double d2, double d3)
{
    Tessellator& tessellator = Tessellator::instance;
    int j = block->getBlockTextureFromSideAndMetadata(0, i);
    if (overrideBlockTexture >= 0)
    {
        j = overrideBlockTexture;
    }
    int k = (j & 0xf) << 4;
    int l = j & 0xf0;
    double d4 = static_cast<float>(k) / 256.0f;
    double d5 = (static_cast<float>(k) + 15.99f) / 256.0f;
    double d6 = static_cast<float>(l) / 256.0f;
    double d7 = (static_cast<double>(l) + 15.989999771118164 * d) / 256.0;
    double d8 = (d1 + 0.5) - 0.44999998807907104;
    double d9 = d1 + 0.5 + 0.44999998807907104;
    double d10 = (d3 + 0.5) - 0.44999998807907104;
    double d11 = d3 + 0.5 + 0.44999998807907104;
    tessellator.addVertexWithUV(d8, d2 + d, d10, d4, d6);
    tessellator.addVertexWithUV(d8, d2 + 0.0, d10, d4, d7);
    tessellator.addVertexWithUV(d9, d2 + 0.0, d11, d5, d7);
    tessellator.addVertexWithUV(d9, d2 + d, d11, d5, d6);
    tessellator.addVertexWithUV(d9, d2 + d, d11, d4, d6);
    tessellator.addVertexWithUV(d9, d2 + 0.0, d11, d4, d7);
    tessellator.addVertexWithUV(d8, d2 + 0.0, d10, d5, d7);
    tessellator.addVertexWithUV(d8, d2 + d, d10, d5, d6);
    tessellator.addVertexWithUV(d8, d2 + d, d11, d4, d6);
    tessellator.addVertexWithUV(d8, d2 + 0.0, d11, d4, d7);
    tessellator.addVertexWithUV(d9, d2 + 0.0, d10, d5, d7);
    tessellator.addVertexWithUV(d9, d2 + d, d10, d5, d6);
    tessellator.addVertexWithUV(d9, d2 + d, d10, d4, d6);
    tessellator.addVertexWithUV(d9, d2 + 0.0, d10, d4, d7);
    tessellator.addVertexWithUV(d8, d2 + 0.0, d11, d5, d7);
    tessellator.addVertexWithUV(d8, d2 + d, d11, d5, d6);
}

void RenderBlocks::renderBlockCropsImpl(Block* block, int i, double d, double d1, double d2)
{
    Tessellator& tessellator = Tessellator::instance;
    int j = block->getBlockTextureFromSideAndMetadata(0, i);
    if (overrideBlockTexture >= 0)
    {
        j = overrideBlockTexture;
    }
    int k = (j & 0xf) << 4;
    int l = j & 0xf0;
    double d3 = static_cast<float>(k) / 256.0f;
    double d4 = (static_cast<float>(k) + 15.99f) / 256.0f;
    double d5 = static_cast<float>(l) / 256.0f;
    double d6 = (static_cast<float>(l) + 15.99f) / 256.0f;
    double d7 = (d + 0.5) - 0.25;
    double d8 = d + 0.5 + 0.25;
    double d9 = (d2 + 0.5) - 0.5;
    double d10 = d2 + 0.5 + 0.5;
    tessellator.addVertexWithUV(d7, d1 + 1.0, d9, d3, d5);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d9, d3, d6);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d10, d4, d6);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d10, d4, d5);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d10, d3, d5);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d10, d3, d6);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d9, d4, d6);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d9, d4, d5);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d10, d3, d5);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d10, d3, d6);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d9, d4, d6);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d9, d4, d5);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d9, d3, d5);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d9, d3, d6);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d10, d4, d6);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d10, d4, d5);
    d7 = (d + 0.5) - 0.5;
    d8 = d + 0.5 + 0.5;
    d9 = (d2 + 0.5) - 0.25;
    d10 = d2 + 0.5 + 0.25;
    tessellator.addVertexWithUV(d7, d1 + 1.0, d9, d3, d5);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d9, d3, d6);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d9, d4, d6);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d9, d4, d5);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d9, d3, d5);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d9, d3, d6);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d9, d4, d6);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d9, d4, d5);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d10, d3, d5);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d10, d3, d6);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d10, d4, d6);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d10, d4, d5);
    tessellator.addVertexWithUV(d7, d1 + 1.0, d10, d3, d5);
    tessellator.addVertexWithUV(d7, d1 + 0.0, d10, d3, d6);
    tessellator.addVertexWithUV(d8, d1 + 0.0, d10, d4, d6);
    tessellator.addVertexWithUV(d8, d1 + 1.0, d10, d4, d5);
}

bool RenderBlocks::renderBlockTorch(Block* block, int i, int j, int k)
{
    int l = blockAccess->getBlockMetadata(i, j, k);
    Tessellator& tessellator = Tessellator::instance;
    if (util::EnvironmentMode::usesLegacyLighting())
    {
        // b1.7.3 and Pocket Edition fed the block's own brightness through
        // the vertex colour and left the lightmap at full. Emitting torches were forced to 1.0,
        // so unlit redstone torches fell back to the surrounding light instead of glowing.
        float f = block->getBlockBrightness(blockAccess, i, j, k);
        if (Block::lightValue[static_cast<std::size_t>(block->blockID)] > 0)
        {
            f = 1.0f;
        }
        tessellator.setBrightness(0xf000f0);
        tessellator.setColorOpaque_F(f, f, f);
    }
    else
    {
        tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
        tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
    }
    double d = 0.40000000596046448;
    double d1 = 0.5 - d;
    double d2 = 0.20000000298023224;
    if (l == 1)
    {
        renderTorchAtAngle(block, static_cast<double>(i) - d1, static_cast<double>(j) + d2, static_cast<double>(k), -d, 0.0);
    }
    else if (l == 2)
    {
        renderTorchAtAngle(block, static_cast<double>(i) + d1, static_cast<double>(j) + d2, static_cast<double>(k), d, 0.0);
    }
    else if (l == 3)
    {
        renderTorchAtAngle(block, static_cast<double>(i), static_cast<double>(j) + d2, static_cast<double>(k) - d1, 0.0, -d);
    }
    else if (l == 4)
    {
        renderTorchAtAngle(block, static_cast<double>(i), static_cast<double>(j) + d2, static_cast<double>(k) + d1, 0.0, d);
    }
    else
    {
        renderTorchAtAngle(block, static_cast<double>(i), static_cast<double>(j), static_cast<double>(k), 0.0, 0.0);
    }
    return true;
}

bool RenderBlocks::renderBlockLadder(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = block->getBlockTextureFromSide(0);
    if (overrideBlockTexture >= 0)
    {
        l = overrideBlockTexture;
    }
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f = 1.0f;
    tessellator.setColorOpaque_F(f, f, f);
    float j1 = static_cast<float>((l & 0xf) << 4);
    int i1 = l & 0xf0;
    double d = j1 / 256.0f;
    double d1 = (j1 + 15.99f) / 256.0f;
    double d2 = static_cast<float>(i1) / 256.0f;
    double d3 = (static_cast<float>(i1) + 15.99f) / 256.0f;
    int j2 = blockAccess->getBlockMetadata(i, j, k);
    double d4 = 0.0;
    double d5 = 0.05000000074505806;
    if (j2 == 5)
    {
        tessellator.addVertexWithUV(static_cast<double>(i) + d5, static_cast<double>(j + 1) + d4, static_cast<double>(k + 1) + d4, d, d2);
        tessellator.addVertexWithUV(static_cast<double>(i) + d5, static_cast<double>(j + 0) - d4, static_cast<double>(k + 1) + d4, d, d3);
        tessellator.addVertexWithUV(static_cast<double>(i) + d5, static_cast<double>(j + 0) - d4, static_cast<double>(k + 0) - d4, d1, d3);
        tessellator.addVertexWithUV(static_cast<double>(i) + d5, static_cast<double>(j + 1) + d4, static_cast<double>(k + 0) - d4, d1, d2);
    }
    if (j2 == 4)
    {
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d5, static_cast<double>(j + 0) - d4, static_cast<double>(k + 1) + d4, d1, d3);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d5, static_cast<double>(j + 1) + d4, static_cast<double>(k + 1) + d4, d1, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d5, static_cast<double>(j + 1) + d4, static_cast<double>(k + 0) - d4, d, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d5, static_cast<double>(j + 0) - d4, static_cast<double>(k + 0) - d4, d, d3);
    }
    if (j2 == 3)
    {
        tessellator.addVertexWithUV(static_cast<double>(i + 1) + d4, static_cast<double>(j + 0) - d4, static_cast<double>(k) + d5, d1, d3);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) + d4, static_cast<double>(j + 1) + d4, static_cast<double>(k) + d5, d1, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 0) - d4, static_cast<double>(j + 1) + d4, static_cast<double>(k) + d5, d, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 0) - d4, static_cast<double>(j + 0) - d4, static_cast<double>(k) + d5, d, d3);
    }
    if (j2 == 2)
    {
        tessellator.addVertexWithUV(static_cast<double>(i + 1) + d4, static_cast<double>(j + 1) + d4, static_cast<double>(k + 1) - d5, d, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) + d4, static_cast<double>(j + 0) - d4, static_cast<double>(k + 1) - d5, d, d3);
        tessellator.addVertexWithUV(static_cast<double>(i + 0) - d4, static_cast<double>(j + 0) - d4, static_cast<double>(k + 1) - d5, d1, d3);
        tessellator.addVertexWithUV(static_cast<double>(i + 0) - d4, static_cast<double>(j + 1) + d4, static_cast<double>(k + 1) - d5, d1, d2);
    }
    return true;
}

bool RenderBlocks::renderBlockMinecartTrack(BlockRail* blockrail, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = blockAccess->getBlockMetadata(i, j, k);
    int i1 = blockrail->getBlockTextureFromSideAndMetadata(0, l);
    if (overrideBlockTexture >= 0)
    {
        i1 = overrideBlockTexture;
    }
    if (blockrail->getIsPowered())
    {
        l &= 7;
    }
    tessellator.setBrightness(blockrail->getMixedBrightnessForBlock(blockAccess, i, j, k));
    tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
    int j1 = (i1 & 0xf) << 4;
    int k1 = i1 & 0xf0;
    double d = static_cast<float>(j1) / 256.0f;
    double d1 = (static_cast<float>(j1) + 15.99f) / 256.0f;
    double d2 = static_cast<float>(k1) / 256.0f;
    double d3 = (static_cast<float>(k1) + 15.99f) / 256.0f;
    double d4 = 0.0625;
    double d5 = static_cast<double>(i) + 1.0;
    double d6 = static_cast<double>(i) + 1.0;
    double d7 = static_cast<double>(i) + 0.0;
    double d8 = static_cast<double>(i) + 0.0;
    double d9 = static_cast<double>(k) + 0.0;
    double d10 = static_cast<double>(k) + 1.0;
    double d11 = static_cast<double>(k) + 1.0;
    double d12 = static_cast<double>(k) + 0.0;
    double d13 = static_cast<double>(j) + d4;
    double d14 = static_cast<double>(j) + d4;
    double d15 = static_cast<double>(j) + d4;
    double d16 = static_cast<double>(j) + d4;
    if (l == 1 || l == 2 || l == 3 || l == 7)
    {
        d5 = d8 = static_cast<double>(i) + 1.0;
        d6 = d7 = static_cast<double>(i) + 0.0;
        d9 = d10 = static_cast<double>(k) + 1.0;
        d11 = d12 = static_cast<double>(k) + 0.0;
    }
    else if (l == 8)
    {
        d5 = d6 = static_cast<double>(i) + 0.0;
        d7 = d8 = static_cast<double>(i) + 1.0;
        d9 = d12 = static_cast<double>(k) + 1.0;
        d10 = d11 = static_cast<double>(k) + 0.0;
    }
    else if (l == 9)
    {
        d5 = d8 = static_cast<double>(i) + 0.0;
        d6 = d7 = static_cast<double>(i) + 1.0;
        d9 = d10 = static_cast<double>(k) + 0.0;
        d11 = d12 = static_cast<double>(k) + 1.0;
    }
    if (l == 2 || l == 4)
    {
        d13++;
        d16++;
    }
    else if (l == 3 || l == 5)
    {
        d14++;
        d15++;
    }
    tessellator.addVertexWithUV(d5, d13, d9, d1, d2);
    tessellator.addVertexWithUV(d6, d14, d10, d1, d3);
    tessellator.addVertexWithUV(d7, d15, d11, d, d3);
    tessellator.addVertexWithUV(d8, d16, d12, d, d2);
    tessellator.addVertexWithUV(d8, d16, d12, d, d2);
    tessellator.addVertexWithUV(d7, d15, d11, d, d3);
    tessellator.addVertexWithUV(d6, d14, d10, d1, d3);
    tessellator.addVertexWithUV(d5, d13, d9, d1, d2);
    return true;
}

bool RenderBlocks::renderBlockCrops(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
    renderBlockCropsImpl(block, blockAccess->getBlockMetadata(i, j, k), static_cast<double>(i), static_cast<double>(static_cast<float>(j) - 0.0625f), static_cast<double>(k));
    return true;
}

bool RenderBlocks::renderBlockStem(Block* block, int i, int j, int k)
{
    BlockStem* blockstem = static_cast<BlockStem*>(block);
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(blockstem->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f = 1.0f;
    int l = blockstem->colorMultiplier(blockAccess, i, j, k);
    float f1 = static_cast<float>(l >> 16 & 0xff) / 255.0f;
    float f2 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
    float f3 = static_cast<float>(l & 0xff) / 255.0f;
    if (EntityRenderer::anaglyphEnable)
    {
        float f4 = (f1 * 30.0f + f2 * 59.0f + f3 * 11.0f) / 100.0f;
        float f5 = (f1 * 30.0f + f2 * 70.0f) / 100.0f;
        float f6 = (f1 * 30.0f + f3 * 70.0f) / 100.0f;
        f1 = f4;
        f2 = f5;
        f3 = f6;
    }
    tessellator.setColorOpaque_F(f * f1, f * f2, f * f3);
    blockstem->setBlockBoundsBasedOnState(blockAccess, i, j, k);
    int i1 = blockstem->func_35296_f(blockAccess, i, j, k);
    if (i1 < 0)
    {
        renderBlockStemSmall(blockstem, blockAccess->getBlockMetadata(i, j, k), blockstem->maxY, static_cast<double>(i), static_cast<double>(j), static_cast<double>(k));
    }
    else
    {
        renderBlockStemSmall(blockstem, blockAccess->getBlockMetadata(i, j, k), 0.5, static_cast<double>(i), static_cast<double>(j), static_cast<double>(k));
        renderBlockStemBig(blockstem, blockAccess->getBlockMetadata(i, j, k), i1, blockstem->maxY, static_cast<double>(i), static_cast<double>(j), static_cast<double>(k));
    }
    return true;
}

void RenderBlocks::renderBlockStemBig(Block* block, int i, int j, double d, double d1, double d2, double d3)
{
    Tessellator& tessellator = Tessellator::instance;
    int k = block->getBlockTextureFromSideAndMetadata(0, i) + 16;
    if (overrideBlockTexture >= 0)
    {
        k = overrideBlockTexture;
    }
    int l = (k & 0xf) << 4;
    int i1 = k & 0xf0;
    double d4 = static_cast<float>(l) / 256.0f;
    double d5 = (static_cast<float>(l) + 15.99f) / 256.0f;
    double d6 = static_cast<float>(i1) / 256.0f;
    double d7 = (static_cast<double>(i1) + 15.989999771118164 * d) / 256.0;
    double d8 = (d1 + 0.5) - 0.5;
    double d9 = d1 + 0.5 + 0.5;
    double d10 = (d3 + 0.5) - 0.5;
    double d11 = d3 + 0.5 + 0.5;
    double d12 = d1 + 0.5;
    double d13 = d3 + 0.5;
    if (((j + 1) / 2) % 2 == 1)
    {
        double d14 = d5;
        d5 = d4;
        d4 = d14;
    }
    if (j < 2)
    {
        tessellator.addVertexWithUV(d8, d2 + d, d13, d4, d6);
        tessellator.addVertexWithUV(d8, d2 + 0.0, d13, d4, d7);
        tessellator.addVertexWithUV(d9, d2 + 0.0, d13, d5, d7);
        tessellator.addVertexWithUV(d9, d2 + d, d13, d5, d6);
        tessellator.addVertexWithUV(d9, d2 + d, d13, d5, d6);
        tessellator.addVertexWithUV(d9, d2 + 0.0, d13, d5, d7);
        tessellator.addVertexWithUV(d8, d2 + 0.0, d13, d4, d7);
        tessellator.addVertexWithUV(d8, d2 + d, d13, d4, d6);
    }
    else
    {
        tessellator.addVertexWithUV(d12, d2 + d, d11, d4, d6);
        tessellator.addVertexWithUV(d12, d2 + 0.0, d11, d4, d7);
        tessellator.addVertexWithUV(d12, d2 + 0.0, d10, d5, d7);
        tessellator.addVertexWithUV(d12, d2 + d, d10, d5, d6);
        tessellator.addVertexWithUV(d12, d2 + d, d10, d5, d6);
        tessellator.addVertexWithUV(d12, d2 + 0.0, d10, d5, d7);
        tessellator.addVertexWithUV(d12, d2 + 0.0, d11, d4, d7);
        tessellator.addVertexWithUV(d12, d2 + d, d11, d4, d6);
    }
}

bool RenderBlocks::renderBlockFire(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = block->getBlockTextureFromSide(0);
    if (overrideBlockTexture >= 0)
    {
        l = overrideBlockTexture;
    }
    tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    int i1 = (l & 0xf) << 4;
    int j1 = l & 0xf0;
    double d = static_cast<float>(i1) / 256.0f;
    double d2 = (static_cast<float>(i1) + 15.99f) / 256.0f;
    double d4 = static_cast<float>(j1) / 256.0f;
    double d6 = (static_cast<float>(j1) + 15.99f) / 256.0f;
    float f = 1.4f;
    if (blockAccess->isBlockNormalCube(i, j - 1, k) || Block::fire->canBlockCatchFire(blockAccess, i, j - 1, k))
    {
        double d8 = static_cast<double>(i) + 0.5 + 0.20000000000000001;
        double d9 = (static_cast<double>(i) + 0.5) - 0.20000000000000001;
        double d12 = static_cast<double>(k) + 0.5 + 0.20000000000000001;
        double d14 = (static_cast<double>(k) + 0.5) - 0.20000000000000001;
        double d16 = (static_cast<double>(i) + 0.5) - 0.29999999999999999;
        double d18 = static_cast<double>(i) + 0.5 + 0.29999999999999999;
        double d20 = (static_cast<double>(k) + 0.5) - 0.29999999999999999;
        double d22 = static_cast<double>(k) + 0.5 + 0.29999999999999999;
        tessellator.addVertexWithUV(d16, static_cast<float>(j) + f, k + 1, d2, d4);
        tessellator.addVertexWithUV(d8, j + 0, k + 1, d2, d6);
        tessellator.addVertexWithUV(d8, j + 0, k + 0, d, d6);
        tessellator.addVertexWithUV(d16, static_cast<float>(j) + f, k + 0, d, d4);
        tessellator.addVertexWithUV(d18, static_cast<float>(j) + f, k + 0, d2, d4);
        tessellator.addVertexWithUV(d9, j + 0, k + 0, d2, d6);
        tessellator.addVertexWithUV(d9, j + 0, k + 1, d, d6);
        tessellator.addVertexWithUV(d18, static_cast<float>(j) + f, k + 1, d, d4);
        d = static_cast<float>(i1) / 256.0f;
        d2 = (static_cast<float>(i1) + 15.99f) / 256.0f;
        d4 = static_cast<float>(j1 + 16) / 256.0f;
        d6 = (static_cast<float>(j1) + 15.99f + 16.0f) / 256.0f;
        tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f, d22, d2, d4);
        tessellator.addVertexWithUV(i + 1, j + 0, d14, d2, d6);
        tessellator.addVertexWithUV(i + 0, j + 0, d14, d, d6);
        tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f, d22, d, d4);
        tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f, d20, d2, d4);
        tessellator.addVertexWithUV(i + 0, j + 0, d12, d2, d6);
        tessellator.addVertexWithUV(i + 1, j + 0, d12, d, d6);
        tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f, d20, d, d4);
        d8 = (static_cast<double>(i) + 0.5) - 0.5;
        d9 = static_cast<double>(i) + 0.5 + 0.5;
        d12 = (static_cast<double>(k) + 0.5) - 0.5;
        d14 = static_cast<double>(k) + 0.5 + 0.5;
        d16 = (static_cast<double>(i) + 0.5) - 0.40000000000000002;
        d18 = static_cast<double>(i) + 0.5 + 0.40000000000000002;
        d20 = (static_cast<double>(k) + 0.5) - 0.40000000000000002;
        d22 = static_cast<double>(k) + 0.5 + 0.40000000000000002;
        tessellator.addVertexWithUV(d16, static_cast<float>(j) + f, k + 0, d, d4);
        tessellator.addVertexWithUV(d8, j + 0, k + 0, d, d6);
        tessellator.addVertexWithUV(d8, j + 0, k + 1, d2, d6);
        tessellator.addVertexWithUV(d16, static_cast<float>(j) + f, k + 1, d2, d4);
        tessellator.addVertexWithUV(d18, static_cast<float>(j) + f, k + 1, d, d4);
        tessellator.addVertexWithUV(d9, j + 0, k + 1, d, d6);
        tessellator.addVertexWithUV(d9, j + 0, k + 0, d2, d6);
        tessellator.addVertexWithUV(d18, static_cast<float>(j) + f, k + 0, d2, d4);
        d = static_cast<float>(i1) / 256.0f;
        d2 = (static_cast<float>(i1) + 15.99f) / 256.0f;
        d4 = static_cast<float>(j1) / 256.0f;
        d6 = (static_cast<float>(j1) + 15.99f) / 256.0f;
        tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f, d22, d, d4);
        tessellator.addVertexWithUV(i + 0, j + 0, d14, d, d6);
        tessellator.addVertexWithUV(i + 1, j + 0, d14, d2, d6);
        tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f, d22, d2, d4);
        tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f, d20, d, d4);
        tessellator.addVertexWithUV(i + 1, j + 0, d12, d, d6);
        tessellator.addVertexWithUV(i + 0, j + 0, d12, d2, d6);
        tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f, d20, d2, d4);
    }
    else
    {
        float f2 = 0.2f;
        float f3 = 0.0625f;
        if ((i + j + k & 1) == 1)
        {
            d = static_cast<float>(i1) / 256.0f;
            d2 = (static_cast<float>(i1) + 15.99f) / 256.0f;
            d4 = static_cast<float>(j1 + 16) / 256.0f;
            d6 = (static_cast<float>(j1) + 15.99f + 16.0f) / 256.0f;
        }
        if ((i / 2 + j / 2 + k / 2 & 1) == 1)
        {
            double d10 = d2;
            d2 = d;
            d = d10;
        }
        if (Block::fire->canBlockCatchFire(blockAccess, i - 1, j, k))
        {
            tessellator.addVertexWithUV(static_cast<float>(i) + f2, static_cast<float>(j) + f + f3, k + 1, d2, d4);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, k + 1, d2, d6);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, k + 0, d, d6);
            tessellator.addVertexWithUV(static_cast<float>(i) + f2, static_cast<float>(j) + f + f3, k + 0, d, d4);
            tessellator.addVertexWithUV(static_cast<float>(i) + f2, static_cast<float>(j) + f + f3, k + 0, d, d4);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, k + 0, d, d6);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, k + 1, d2, d6);
            tessellator.addVertexWithUV(static_cast<float>(i) + f2, static_cast<float>(j) + f + f3, k + 1, d2, d4);
        }
        if (Block::fire->canBlockCatchFire(blockAccess, i + 1, j, k))
        {
            tessellator.addVertexWithUV(static_cast<float>(i + 1) - f2, static_cast<float>(j) + f + f3, k + 0, d, d4);
            tessellator.addVertexWithUV((i + 1) - 0, static_cast<float>(j + 0) + f3, k + 0, d, d6);
            tessellator.addVertexWithUV((i + 1) - 0, static_cast<float>(j + 0) + f3, k + 1, d2, d6);
            tessellator.addVertexWithUV(static_cast<float>(i + 1) - f2, static_cast<float>(j) + f + f3, k + 1, d2, d4);
            tessellator.addVertexWithUV(static_cast<float>(i + 1) - f2, static_cast<float>(j) + f + f3, k + 1, d2, d4);
            tessellator.addVertexWithUV((i + 1) - 0, static_cast<float>(j + 0) + f3, k + 1, d2, d6);
            tessellator.addVertexWithUV((i + 1) - 0, static_cast<float>(j + 0) + f3, k + 0, d, d6);
            tessellator.addVertexWithUV(static_cast<float>(i + 1) - f2, static_cast<float>(j) + f + f3, k + 0, d, d4);
        }
        if (Block::fire->canBlockCatchFire(blockAccess, i, j, k - 1))
        {
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f + f3, static_cast<float>(k) + f2, d2, d4);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, k + 0, d2, d6);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j + 0) + f3, k + 0, d, d6);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f + f3, static_cast<float>(k) + f2, d, d4);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f + f3, static_cast<float>(k) + f2, d, d4);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j + 0) + f3, k + 0, d, d6);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, k + 0, d2, d6);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f + f3, static_cast<float>(k) + f2, d2, d4);
        }
        if (Block::fire->canBlockCatchFire(blockAccess, i, j, k + 1))
        {
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f + f3, static_cast<float>(k + 1) - f2, d, d4);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j + 0) + f3, (k + 1) - 0, d, d6);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, (k + 1) - 0, d2, d6);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f + f3, static_cast<float>(k + 1) - f2, d2, d4);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f + f3, static_cast<float>(k + 1) - f2, d2, d4);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 0) + f3, (k + 1) - 0, d2, d6);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j + 0) + f3, (k + 1) - 0, d, d6);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f + f3, static_cast<float>(k + 1) - f2, d, d4);
        }
        if (Block::fire->canBlockCatchFire(blockAccess, i, j + 1, k))
        {
            double d11 = static_cast<double>(i) + 0.5 + 0.5;
            double d13 = (static_cast<double>(i) + 0.5) - 0.5;
            double d15 = static_cast<double>(k) + 0.5 + 0.5;
            double d17 = (static_cast<double>(k) + 0.5) - 0.5;
            double d19 = (static_cast<double>(i) + 0.5) - 0.5;
            double d21 = static_cast<double>(i) + 0.5 + 0.5;
            double d23 = (static_cast<double>(k) + 0.5) - 0.5;
            double d24 = static_cast<double>(k) + 0.5 + 0.5;
            double d1 = static_cast<float>(i1) / 256.0f;
            double d3 = (static_cast<float>(i1) + 15.99f) / 256.0f;
            double d5 = static_cast<float>(j1) / 256.0f;
            double d7 = (static_cast<float>(j1) + 15.99f) / 256.0f;
            j++;
            float f1 = -0.2f;
            if ((i + j + k & 1) == 0)
            {
                tessellator.addVertexWithUV(d19, static_cast<float>(j) + f1, k + 0, d3, d5);
                tessellator.addVertexWithUV(d11, j + 0, k + 0, d3, d7);
                tessellator.addVertexWithUV(d11, j + 0, k + 1, d1, d7);
                tessellator.addVertexWithUV(d19, static_cast<float>(j) + f1, k + 1, d1, d5);
                d1 = static_cast<float>(i1) / 256.0f;
                d3 = (static_cast<float>(i1) + 15.99f) / 256.0f;
                d5 = static_cast<float>(j1 + 16) / 256.0f;
                d7 = (static_cast<float>(j1) + 15.99f + 16.0f) / 256.0f;
                tessellator.addVertexWithUV(d21, static_cast<float>(j) + f1, k + 1, d3, d5);
                tessellator.addVertexWithUV(d13, j + 0, k + 1, d3, d7);
                tessellator.addVertexWithUV(d13, j + 0, k + 0, d1, d7);
                tessellator.addVertexWithUV(d21, static_cast<float>(j) + f1, k + 0, d1, d5);
            }
            else
            {
                tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f1, d24, d3, d5);
                tessellator.addVertexWithUV(i + 0, j + 0, d17, d3, d7);
                tessellator.addVertexWithUV(i + 1, j + 0, d17, d1, d7);
                tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f1, d24, d1, d5);
                d1 = static_cast<float>(i1) / 256.0f;
                d3 = (static_cast<float>(i1) + 15.99f) / 256.0f;
                d5 = static_cast<float>(j1 + 16) / 256.0f;
                d7 = (static_cast<float>(j1) + 15.99f + 16.0f) / 256.0f;
                tessellator.addVertexWithUV(i + 1, static_cast<float>(j) + f1, d23, d3, d5);
                tessellator.addVertexWithUV(i + 1, j + 0, d15, d3, d7);
                tessellator.addVertexWithUV(i + 0, j + 0, d15, d1, d7);
                tessellator.addVertexWithUV(i + 0, static_cast<float>(j) + f1, d23, d1, d5);
            }
        }
    }
    return true;
}

bool RenderBlocks::renderBlockRedstoneWire(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = blockAccess->getBlockMetadata(i, j, k);
    int i1 = block->getBlockTextureFromSideAndMetadata(1, l);
    if (overrideBlockTexture >= 0)
    {
        i1 = overrideBlockTexture;
    }
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f = 1.0f;
    float f1 = static_cast<float>(l) / 15.0f;
    float f2 = f1 * 0.6f + 0.4f;
    if (l == 0)
    {
        f2 = 0.3f;
    }
    float f3 = f1 * f1 * 0.7f - 0.5f;
    float f4 = f1 * f1 * 0.6f - 0.7f;
    if (f3 < 0.0f)
    {
        f3 = 0.0f;
    }
    if (f4 < 0.0f)
    {
        f4 = 0.0f;
    }
    tessellator.setColorOpaque_F(f2, f3, f4);
    int j1 = (i1 & 0xf) << 4;
    int k1 = i1 & 0xf0;
    double d = static_cast<float>(j1) / 256.0f;
    double d2 = (static_cast<float>(j1) + 15.99f) / 256.0f;
    double d4 = static_cast<float>(k1) / 256.0f;
    double d6 = (static_cast<float>(k1) + 15.99f) / 256.0f;
    bool flag = BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i - 1, j, k, 1) || (!blockAccess->isBlockNormalCube(i - 1, j, k) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i - 1, j - 1, k, -1));
    bool flag1 = BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i + 1, j, k, 3) || (!blockAccess->isBlockNormalCube(i + 1, j, k) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i + 1, j - 1, k, -1));
    bool flag2 = BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i, j, k - 1, 2) || (!blockAccess->isBlockNormalCube(i, j, k - 1) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i, j - 1, k - 1, -1));
    bool flag3 = BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i, j, k + 1, 0) || (!blockAccess->isBlockNormalCube(i, j, k + 1) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i, j - 1, k + 1, -1));
    if (!blockAccess->isBlockNormalCube(i, j + 1, k))
    {
        if (blockAccess->isBlockNormalCube(i - 1, j, k) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i - 1, j + 1, k, -1))
        {
            flag = true;
        }
        if (blockAccess->isBlockNormalCube(i + 1, j, k) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i + 1, j + 1, k, -1))
        {
            flag1 = true;
        }
        if (blockAccess->isBlockNormalCube(i, j, k - 1) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i, j + 1, k - 1, -1))
        {
            flag2 = true;
        }
        if (blockAccess->isBlockNormalCube(i, j, k + 1) && BlockRedstoneWire::isPowerProviderOrWire(blockAccess, i, j + 1, k + 1, -1))
        {
            flag3 = true;
        }
    }
    float f5 = static_cast<float>(i) + 0.0f;
    float f6 = static_cast<float>(i) + 1.0f;
    float f7 = static_cast<float>(k) + 0.0f;
    float f8 = static_cast<float>(k) + 1.0f;
    int byte0 = 0;
    if ((flag || flag1) && !flag2 && !flag3)
    {
        byte0 = 1;
    }
    if ((flag2 || flag3) && !flag1 && !flag)
    {
        byte0 = 2;
    }
    if (byte0 != 0)
    {
        d = static_cast<float>(j1 + 16) / 256.0f;
        d2 = (static_cast<float>(j1 + 16) + 15.99f) / 256.0f;
        d4 = static_cast<float>(k1) / 256.0f;
        d6 = (static_cast<float>(k1) + 15.99f) / 256.0f;
    }
    if (byte0 == 0)
    {
        if (!flag)
        {
            f5 += 0.3125f;
        }
        if (!flag)
        {
            d += 0.01953125;
        }
        if (!flag1)
        {
            f6 -= 0.3125f;
        }
        if (!flag1)
        {
            d2 -= 0.01953125;
        }
        if (!flag2)
        {
            f7 += 0.3125f;
        }
        if (!flag2)
        {
            d4 += 0.01953125;
        }
        if (!flag3)
        {
            f8 -= 0.3125f;
        }
        if (!flag3)
        {
            d6 -= 0.01953125;
        }
        tessellator.addVertexWithUV(f6, static_cast<double>(j) + 0.015625, f8, d2, d6);
        tessellator.addVertexWithUV(f6, static_cast<double>(j) + 0.015625, f7, d2, d4);
        tessellator.addVertexWithUV(f5, static_cast<double>(j) + 0.015625, f7, d, d4);
        tessellator.addVertexWithUV(f5, static_cast<double>(j) + 0.015625, f8, d, d6);
    }
    else if (byte0 == 1)
    {
        tessellator.addVertexWithUV(f6, static_cast<double>(j) + 0.015625, f8, d2, d6);
        tessellator.addVertexWithUV(f6, static_cast<double>(j) + 0.015625, f7, d2, d4);
        tessellator.addVertexWithUV(f5, static_cast<double>(j) + 0.015625, f7, d, d4);
        tessellator.addVertexWithUV(f5, static_cast<double>(j) + 0.015625, f8, d, d6);
    }
    else if (byte0 == 2)
    {
        tessellator.addVertexWithUV(f6, static_cast<double>(j) + 0.015625, f8, d2, d6);
        tessellator.addVertexWithUV(f6, static_cast<double>(j) + 0.015625, f7, d, d6);
        tessellator.addVertexWithUV(f5, static_cast<double>(j) + 0.015625, f7, d, d4);
        tessellator.addVertexWithUV(f5, static_cast<double>(j) + 0.015625, f8, d2, d4);
    }
    if (!blockAccess->isBlockNormalCube(i, j + 1, k))
    {
        double d1 = static_cast<float>(j1 + 16) / 256.0f;
        double d3 = (static_cast<float>(j1 + 16) + 15.99f) / 256.0f;
        double d5 = static_cast<float>(k1) / 256.0f;
        double d7 = (static_cast<float>(k1) + 15.99f) / 256.0f;
        if (blockAccess->isBlockNormalCube(i - 1, j, k) && blockAccess->getBlockId(i - 1, j + 1, k) == Block::redstoneWire->blockID)
        {
            tessellator.setColorOpaque_F(f * f2, f * f3, f * f4);
            tessellator.addVertexWithUV(static_cast<double>(i) + 0.015625, static_cast<float>(j + 1) + 0.021875f, k + 1, d3, d5);
            tessellator.addVertexWithUV(static_cast<double>(i) + 0.015625, j + 0, k + 1, d1, d5);
            tessellator.addVertexWithUV(static_cast<double>(i) + 0.015625, j + 0, k + 0, d1, d7);
            tessellator.addVertexWithUV(static_cast<double>(i) + 0.015625, static_cast<float>(j + 1) + 0.021875f, k + 0, d3, d7);
        }
        if (blockAccess->isBlockNormalCube(i + 1, j, k) && blockAccess->getBlockId(i + 1, j + 1, k) == Block::redstoneWire->blockID)
        {
            tessellator.setColorOpaque_F(f * f2, f * f3, f * f4);
            tessellator.addVertexWithUV(static_cast<double>(i + 1) - 0.015625, j + 0, k + 1, d1, d7);
            tessellator.addVertexWithUV(static_cast<double>(i + 1) - 0.015625, static_cast<float>(j + 1) + 0.021875f, k + 1, d3, d7);
            tessellator.addVertexWithUV(static_cast<double>(i + 1) - 0.015625, static_cast<float>(j + 1) + 0.021875f, k + 0, d3, d5);
            tessellator.addVertexWithUV(static_cast<double>(i + 1) - 0.015625, j + 0, k + 0, d1, d5);
        }
        if (blockAccess->isBlockNormalCube(i, j, k - 1) && blockAccess->getBlockId(i, j + 1, k - 1) == Block::redstoneWire->blockID)
        {
            tessellator.setColorOpaque_F(f * f2, f * f3, f * f4);
            tessellator.addVertexWithUV(i + 1, j + 0, static_cast<double>(k) + 0.015625, d1, d7);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j + 1) + 0.021875f, static_cast<double>(k) + 0.015625, d3, d7);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 1) + 0.021875f, static_cast<double>(k) + 0.015625, d3, d5);
            tessellator.addVertexWithUV(i + 0, j + 0, static_cast<double>(k) + 0.015625, d1, d5);
        }
        if (blockAccess->isBlockNormalCube(i, j, k + 1) && blockAccess->getBlockId(i, j + 1, k + 1) == Block::redstoneWire->blockID)
        {
            tessellator.setColorOpaque_F(f * f2, f * f3, f * f4);
            tessellator.addVertexWithUV(i + 1, static_cast<float>(j + 1) + 0.021875f, static_cast<double>(k + 1) - 0.015625, d3, d5);
            tessellator.addVertexWithUV(i + 1, j + 0, static_cast<double>(k + 1) - 0.015625, d1, d5);
            tessellator.addVertexWithUV(i + 0, j + 0, static_cast<double>(k + 1) - 0.015625, d1, d7);
            tessellator.addVertexWithUV(i + 0, static_cast<float>(j + 1) + 0.021875f, static_cast<double>(k + 1) - 0.015625, d3, d7);
        }
    }
    return true;
}

bool RenderBlocks::renderBlockDoor(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    bool flag = false;
    float f = 0.5f;
    float f1 = 1.0f;
    float f2 = 0.8f;
    float f3 = 0.6f;
    int l = block->getMixedBrightnessForBlock(blockAccess, i, j, k);
    tessellator.setBrightness(block->minY <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k) : l);
    tessellator.setColorOpaque_F(f, f, f);
    renderBottomFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 0));
    flag = true;
    tessellator.setBrightness(block->maxY >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k) : l);
    tessellator.setColorOpaque_F(f1, f1, f1);
    renderTopFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 1));
    flag = true;
    tessellator.setBrightness(block->minZ <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1) : l);
    tessellator.setColorOpaque_F(f2, f2, f2);
    int i1 = block->getBlockTexture(blockAccess, i, j, k, 2);
    if (i1 < 0)
    {
        flipTexture = true;
        i1 = -i1;
    }
    renderEastFace(block, i, j, k, i1);
    flag = true;
    flipTexture = false;
    tessellator.setBrightness(block->maxZ >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1) : l);
    tessellator.setColorOpaque_F(f2, f2, f2);
    i1 = block->getBlockTexture(blockAccess, i, j, k, 3);
    if (i1 < 0)
    {
        flipTexture = true;
        i1 = -i1;
    }
    renderWestFace(block, i, j, k, i1);
    flag = true;
    flipTexture = false;
    tessellator.setBrightness(block->minX <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k) : l);
    tessellator.setColorOpaque_F(f3, f3, f3);
    i1 = block->getBlockTexture(blockAccess, i, j, k, 4);
    if (i1 < 0)
    {
        flipTexture = true;
        i1 = -i1;
    }
    renderNorthFace(block, i, j, k, i1);
    flag = true;
    flipTexture = false;
    tessellator.setBrightness(block->maxX >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k) : l);
    tessellator.setColorOpaque_F(f3, f3, f3);
    i1 = block->getBlockTexture(blockAccess, i, j, k, 5);
    if (i1 < 0)
    {
        flipTexture = true;
        i1 = -i1;
    }
    renderSouthFace(block, i, j, k, i1);
    flag = true;
    flipTexture = false;
    return flag;
}

bool RenderBlocks::renderBlockBed(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = blockAccess->getBlockMetadata(i, j, k);
    int i1 = BlockBed::getDirectionFromMetadata(l);
    bool flag = BlockBed::isBlockFootOfBed(l);
    float f = 0.5f;
    float f1 = 1.0f;
    float f2 = 0.8f;
    float f3 = 0.6f;
    float f4 = f1;
    float f5 = f1;
    float f6 = f1;
    float f7 = f;
    float f8 = f2;
    float f9 = f3;
    float f10 = f;
    float f11 = f2;
    float f12 = f3;
    float f13 = f;
    float f14 = f2;
    float f15 = f3;
    int j1 = block->getMixedBrightnessForBlock(blockAccess, i, j, k);
    tessellator.setBrightness(j1);
    tessellator.setColorOpaque_F(f7, f10, f13);
    int k1 = block->getBlockTexture(blockAccess, i, j, k, 0);
    int l1 = (k1 & 0xf) << 4;
    int i2 = k1 & 0xf0;
    double d = static_cast<float>(l1) / 256.0f;
    double d1 = (static_cast<double>(l1 + 16) - 0.01) / 256.0;
    double d2 = static_cast<float>(i2) / 256.0f;
    double d3 = (static_cast<double>(i2 + 16) - 0.01) / 256.0;
    double d4 = static_cast<double>(i) + block->minX;
    double d5 = static_cast<double>(i) + block->maxX;
    double d6 = static_cast<double>(j) + block->minY + 0.1875;
    double d7 = static_cast<double>(k) + block->minZ;
    double d8 = static_cast<double>(k) + block->maxZ;
    tessellator.addVertexWithUV(d4, d6, d8, d, d3);
    tessellator.addVertexWithUV(d4, d6, d7, d, d2);
    tessellator.addVertexWithUV(d5, d6, d7, d1, d2);
    tessellator.addVertexWithUV(d5, d6, d8, d1, d3);
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k));
    tessellator.setColorOpaque_F(f4, f5, f6);
    k1 = block->getBlockTexture(blockAccess, i, j, k, 1);
    l1 = (k1 & 0xf) << 4;
    i2 = k1 & 0xf0;
    d = static_cast<float>(l1) / 256.0f;
    d1 = (static_cast<double>(l1 + 16) - 0.01) / 256.0;
    d2 = static_cast<float>(i2) / 256.0f;
    d3 = (static_cast<double>(i2 + 16) - 0.01) / 256.0;
    d4 = d;
    d5 = d1;
    d6 = d2;
    d7 = d2;
    d8 = d;
    double d9 = d1;
    double d10 = d3;
    double d11 = d3;
    if (i1 == 0)
    {
        d5 = d;
        d6 = d3;
        d8 = d1;
        d11 = d2;
    }
    else if (i1 == 2)
    {
        d4 = d1;
        d7 = d3;
        d9 = d;
        d10 = d2;
    }
    else if (i1 == 3)
    {
        d4 = d1;
        d7 = d3;
        d9 = d;
        d10 = d2;
        d5 = d;
        d6 = d3;
        d8 = d1;
        d11 = d2;
    }
    double d12 = static_cast<double>(i) + block->minX;
    double d13 = static_cast<double>(i) + block->maxX;
    double d14 = static_cast<double>(j) + block->maxY;
    double d15 = static_cast<double>(k) + block->minZ;
    double d16 = static_cast<double>(k) + block->maxZ;
    tessellator.addVertexWithUV(d13, d14, d16, d8, d10);
    tessellator.addVertexWithUV(d13, d14, d15, d4, d6);
    tessellator.addVertexWithUV(d12, d14, d15, d5, d7);
    tessellator.addVertexWithUV(d12, d14, d16, d9, d11);
    k1 = Direction::headInvisibleFace[static_cast<std::size_t>(i1)];
    if (flag)
    {
        k1 = Direction::headInvisibleFace[static_cast<std::size_t>(Direction::footInvisibleFaceRemap[static_cast<std::size_t>(i1)])];
    }
    l1 = 4;
    switch (i1)
    {
        case 0:
            l1 = 5;
            break;

        case 3:
            l1 = 2;
            break;

        case 1:
            l1 = 3;
            break;
    }
    if (k1 != 2 && (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k - 1, 2)))
    {
        tessellator.setBrightness(block->minZ <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1) : j1);
        tessellator.setColorOpaque_F(f8, f11, f14);
        flipTexture = l1 == 2;
        renderEastFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 2));
    }
    if (k1 != 3 && (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k + 1, 3)))
    {
        tessellator.setBrightness(block->maxZ >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1) : j1);
        tessellator.setColorOpaque_F(f8, f11, f14);
        flipTexture = l1 == 3;
        renderWestFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 3));
    }
    if (k1 != 4 && (renderAllFaces || block->shouldSideBeRendered(blockAccess, i - 1, j, k, 4)))
    {
        tessellator.setBrightness(block->minZ <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k) : j1);
        tessellator.setColorOpaque_F(f9, f12, f15);
        flipTexture = l1 == 4;
        renderNorthFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 4));
    }
    if (k1 != 5 && (renderAllFaces || block->shouldSideBeRendered(blockAccess, i + 1, j, k, 5)))
    {
        tessellator.setBrightness(block->maxZ >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k) : j1);
        tessellator.setColorOpaque_F(f9, f12, f15);
        flipTexture = l1 == 5;
        renderSouthFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 5));
    }
    flipTexture = false;
    return true;
}

bool RenderBlocks::renderBlockRepeater(Block* block, int i, int j, int k)
{
    int l = blockAccess->getBlockMetadata(i, j, k);
    int i1 = l & 3;
    int j1 = (l & 0xc) >> 2;
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
    double d = -0.1875;
    bool flag = static_cast<BlockRedstoneRepeater*>(block)->getInputSignal(blockAccess, i, j, k, l) > 0;
    double d1 = 0.0;
    double d2 = 0.0;
    double d3 = 0.0;
    double d4 = 0.0;
    switch (i1)
    {
        case 0:
            d4 = -0.3125;
            d2 = BlockRedstoneRepeater::repeaterTorchOffset[static_cast<std::size_t>(j1)];
            break;

        case 1:
            d3 = 0.3125;
            d1 = -BlockRedstoneRepeater::repeaterTorchOffset[static_cast<std::size_t>(j1)];
            break;

        case 2:
            d4 = 0.3125;
            d2 = -BlockRedstoneRepeater::repeaterTorchOffset[static_cast<std::size_t>(j1)];
            break;

        case 3:
            d3 = -0.3125;
            d1 = BlockRedstoneRepeater::repeaterTorchOffset[static_cast<std::size_t>(j1)];
            break;
    }
    if (!flag)
    {
        renderTorchAtAngle(block, static_cast<double>(i) + d1, static_cast<double>(j) + d, static_cast<double>(k) + d2, 0.0, 0.0);
    }
    else
    {
        // Java 1.5.2: the rear torch is replaced by a flat slab of bedrock
        // texture (the "lit" repeater marker) between y=2/16 and y=4/16.
        setOverrideBlockTexture(Block::bedrock->blockIndexInTexture);
        float f1 = 2.0f;
        float f2 = 14.0f;
        float f3 = 7.0f;
        float f4 = 9.0f;
        if (i1 == 1 || i1 == 3)
        {
            f1 = 7.0f;
            f2 = 9.0f;
            f3 = 2.0f;
            f4 = 14.0f;
        }
        int k1 = Block::bedrock->blockIndexInTexture;
        int l1 = (k1 & 0xf) << 4;
        int i2 = k1 & 0xf0;
        double d5 = (static_cast<float>(l1) + f1) / 16.0f / 16.0f;
        double d6 = (static_cast<float>(i2) + f3) / 16.0f / 16.0f;
        double d7 = (static_cast<float>(l1) + f2) / 16.0f / 16.0f;
        double d8 = (static_cast<float>(i2) + f4) / 16.0f / 16.0f;
        setRenderBounds(static_cast<double>(f1 / 16.0f) + d1, 0.125, static_cast<double>(f3 / 16.0f) + d2, static_cast<double>(f2 / 16.0f) + d1, 0.25, static_cast<double>(f4 / 16.0f) + d2);
        tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(i) + f1 / 16.0f) + d1, static_cast<double>(static_cast<float>(j) + 0.25f), static_cast<double>(static_cast<float>(k) + f3 / 16.0f) + d2, d5, d6);
        tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(i) + f1 / 16.0f) + d1, static_cast<double>(static_cast<float>(j) + 0.25f), static_cast<double>(static_cast<float>(k) + f4 / 16.0f) + d2, d5, d8);
        tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(i) + f2 / 16.0f) + d1, static_cast<double>(static_cast<float>(j) + 0.25f), static_cast<double>(static_cast<float>(k) + f4 / 16.0f) + d2, d7, d8);
        tessellator.addVertexWithUV(static_cast<double>(static_cast<float>(i) + f2 / 16.0f) + d1, static_cast<double>(static_cast<float>(j) + 0.25f), static_cast<double>(static_cast<float>(k) + f3 / 16.0f) + d2, d7, d6);
        renderStandardBlock(block, i, j, k);
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 0.125, 1.0);
        clearOverrideBlockTexture();
    }
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
    renderTorchAtAngle(block, static_cast<double>(i) + d3, static_cast<double>(j) + d, static_cast<double>(k) + d4, 0.0, 0.0);
    // Java 1.5.2 renderBlockRedstoneLogic: the base slab (stone texture below,
    // repeater top texture above) is drawn at 2/16 height.
    renderStandardBlock(block, i, j, k);
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
    int j2 = block->getBlockTextureFromSideAndMetadata(1, l);
    if (overrideBlockTexture >= 0)
    {
        j2 = overrideBlockTexture;
    }
    int k2 = (j2 & 0xf) << 4;
    int l2 = j2 & 0xf0;
    double d9 = static_cast<float>(k2) / 256.0f;
    double d10 = (static_cast<float>(k2) + 15.99f) / 256.0f;
    double d11 = static_cast<float>(l2) / 256.0f;
    double d12 = (static_cast<float>(l2) + 15.99f) / 256.0f;
    double d13 = 0.125;
    double d14 = i + 1;
    double d15 = i + 1;
    double d16 = i + 0;
    double d17 = i + 0;
    double d18 = k + 0;
    double d19 = k + 1;
    double d20 = k + 1;
    double d21 = k + 0;
    double d22 = static_cast<double>(j) + d13;
    if (i1 == 2)
    {
        d14 = d15 = i + 0;
        d16 = d17 = i + 1;
        d18 = d21 = k + 1;
        d19 = d20 = k + 0;
    }
    else if (i1 == 3)
    {
        d14 = d17 = i + 0;
        d15 = d16 = i + 1;
        d18 = d19 = k + 0;
        d20 = d21 = k + 1;
    }
    else if (i1 == 1)
    {
        d14 = d17 = i + 1;
        d15 = d16 = i + 0;
        d18 = d19 = k + 1;
        d20 = d21 = k + 0;
    }
    tessellator.addVertexWithUV(d17, d22, d21, d9, d11);
    tessellator.addVertexWithUV(d16, d22, d20, d9, d12);
    tessellator.addVertexWithUV(d15, d22, d19, d10, d12);
    tessellator.addVertexWithUV(d14, d22, d18, d10, d11);
    uvRotateTop = 0;
    return true;
}

bool RenderBlocks::renderBlockLever(Block* block, int i, int j, int k)
{
    int l = blockAccess->getBlockMetadata(i, j, k);
    int i1 = l & 7;
    bool flag = (l & 8) > 0;
    Tessellator& tessellator = Tessellator::instance;
    bool flag1 = overrideBlockTexture >= 0;
    if (!flag1)
    {
        overrideBlockTexture = Block::cobblestone->blockIndexInTexture;
    }
    float f = 0.25f;
    float f1 = 0.1875f;
    float f2 = 0.1875f;
    if (i1 == 5)
    {
        setRenderBounds(0.5f - f1, 0.0, 0.5f - f, 0.5f + f1, f2, 0.5f + f);
    }
    else if (i1 == 6)
    {
        setRenderBounds(0.5f - f, 0.0, 0.5f - f1, 0.5f + f, f2, 0.5f + f1);
    }
    else if (i1 == 4)
    {
        setRenderBounds(0.5f - f1, 0.5f - f, 1.0f - f2, 0.5f + f1, 0.5f + f, 1.0);
    }
    else if (i1 == 3)
    {
        setRenderBounds(0.5f - f1, 0.5f - f, 0.0, 0.5f + f1, 0.5f + f, f2);
    }
    else if (i1 == 2)
    {
        setRenderBounds(1.0f - f2, 0.5f - f, 0.5f - f1, 1.0, 0.5f + f, 0.5f + f1);
    }
    else if (i1 == 1)
    {
        setRenderBounds(0.0, 0.5f - f, 0.5f - f1, f2, 0.5f + f, 0.5f + f1);
    }
    renderStandardBlock(block, i, j, k);
    if (!flag1)
    {
        overrideBlockTexture = -1;
    }
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f3 = 1.0f;
    if (Block::lightValue[static_cast<std::size_t>(block->blockID)] > 0)
    {
        f3 = 1.0f;
    }
    tessellator.setColorOpaque_F(f3, f3, f3);
    int j1 = block->getBlockTextureFromSide(0);
    if (overrideBlockTexture >= 0)
    {
        j1 = overrideBlockTexture;
    }
    int k1 = (j1 & 0xf) << 4;
    int l1 = j1 & 0xf0;
    float f4 = static_cast<float>(k1) / 256.0f;
    float f5 = (static_cast<float>(k1) + 15.99f) / 256.0f;
    float f6 = static_cast<float>(l1) / 256.0f;
    float f7 = (static_cast<float>(l1) + 15.99f) / 256.0f;
    RevisionEngine::util::Vec3D* avec3d[8];
    float f8 = 0.0625f;
    float f9 = 0.0625f;
    float f10 = 0.625f;
    avec3d[0] = RevisionEngine::util::Vec3D::createVector(-f8, 0.0, -f9);
    avec3d[1] = RevisionEngine::util::Vec3D::createVector(f8, 0.0, -f9);
    avec3d[2] = RevisionEngine::util::Vec3D::createVector(f8, 0.0, f9);
    avec3d[3] = RevisionEngine::util::Vec3D::createVector(-f8, 0.0, f9);
    avec3d[4] = RevisionEngine::util::Vec3D::createVector(-f8, f10, -f9);
    avec3d[5] = RevisionEngine::util::Vec3D::createVector(f8, f10, -f9);
    avec3d[6] = RevisionEngine::util::Vec3D::createVector(f8, f10, f9);
    avec3d[7] = RevisionEngine::util::Vec3D::createVector(-f8, f10, f9);
    for (int i2 = 0; i2 < 8; i2++)
    {
        if (flag)
        {
            avec3d[i2]->zCoord -= 0.0625;
            avec3d[i2]->rotateAroundX(0.6981317f);
        }
        else
        {
            avec3d[i2]->zCoord += 0.0625;
            avec3d[i2]->rotateAroundX(-0.6981317f);
        }
        if (i1 == 6)
        {
            avec3d[i2]->rotateAroundY(1.570796f);
        }
        if (i1 < 5)
        {
            avec3d[i2]->yCoord -= 0.375;
            avec3d[i2]->rotateAroundX(1.570796f);
            if (i1 == 4)
            {
                avec3d[i2]->rotateAroundY(0.0f);
            }
            if (i1 == 3)
            {
                avec3d[i2]->rotateAroundY(3.141593f);
            }
            if (i1 == 2)
            {
                avec3d[i2]->rotateAroundY(1.570796f);
            }
            if (i1 == 1)
            {
                avec3d[i2]->rotateAroundY(-1.570796f);
            }
            avec3d[i2]->xCoord += static_cast<double>(i) + 0.5;
            avec3d[i2]->yCoord += static_cast<float>(j) + 0.5f;
            avec3d[i2]->zCoord += static_cast<double>(k) + 0.5;
        }
        else
        {
            avec3d[i2]->xCoord += static_cast<double>(i) + 0.5;
            avec3d[i2]->yCoord += static_cast<float>(j) + 0.125f;
            avec3d[i2]->zCoord += static_cast<double>(k) + 0.5;
        }
    }

    RevisionEngine::util::Vec3D* vec3d = nullptr;
    RevisionEngine::util::Vec3D* vec3d1 = nullptr;
    RevisionEngine::util::Vec3D* vec3d2 = nullptr;
    RevisionEngine::util::Vec3D* vec3d3 = nullptr;
    for (int j2 = 0; j2 < 6; j2++)
    {
        if (j2 == 0)
        {
            f4 = static_cast<float>(k1 + 7) / 256.0f;
            f5 = (static_cast<float>(k1 + 9) - 0.01f) / 256.0f;
            f6 = static_cast<float>(l1 + 6) / 256.0f;
            f7 = (static_cast<float>(l1 + 8) - 0.01f) / 256.0f;
        }
        else if (j2 == 2)
        {
            f4 = static_cast<float>(k1 + 7) / 256.0f;
            f5 = (static_cast<float>(k1 + 9) - 0.01f) / 256.0f;
            f6 = static_cast<float>(l1 + 6) / 256.0f;
            f7 = (static_cast<float>(l1 + 16) - 0.01f) / 256.0f;
        }
        if (j2 == 0)
        {
            vec3d = avec3d[0];
            vec3d1 = avec3d[1];
            vec3d2 = avec3d[2];
            vec3d3 = avec3d[3];
        }
        else if (j2 == 1)
        {
            vec3d = avec3d[7];
            vec3d1 = avec3d[6];
            vec3d2 = avec3d[5];
            vec3d3 = avec3d[4];
        }
        else if (j2 == 2)
        {
            vec3d = avec3d[1];
            vec3d1 = avec3d[0];
            vec3d2 = avec3d[4];
            vec3d3 = avec3d[5];
        }
        else if (j2 == 3)
        {
            vec3d = avec3d[2];
            vec3d1 = avec3d[1];
            vec3d2 = avec3d[5];
            vec3d3 = avec3d[6];
        }
        else if (j2 == 4)
        {
            vec3d = avec3d[3];
            vec3d1 = avec3d[2];
            vec3d2 = avec3d[6];
            vec3d3 = avec3d[7];
        }
        else if (j2 == 5)
        {
            vec3d = avec3d[0];
            vec3d1 = avec3d[3];
            vec3d2 = avec3d[7];
            vec3d3 = avec3d[4];
        }
        tessellator.addVertexWithUV(vec3d->xCoord, vec3d->yCoord, vec3d->zCoord, f4, f7);
        tessellator.addVertexWithUV(vec3d1->xCoord, vec3d1->yCoord, vec3d1->zCoord, f5, f7);
        tessellator.addVertexWithUV(vec3d2->xCoord, vec3d2->yCoord, vec3d2->zCoord, f5, f6);
        tessellator.addVertexWithUV(vec3d3->xCoord, vec3d3->yCoord, vec3d3->zCoord, f4, f6);
    }

    return true;
}

bool RenderBlocks::renderBlockVine(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = block->getBlockTextureFromSide(0);
    if (overrideBlockTexture >= 0)
    {
        l = overrideBlockTexture;
    }
    float f = 1.0f;
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    int i1 = block->colorMultiplier(blockAccess, i, j, k);
    float f1 = static_cast<float>(i1 >> 16 & 0xff) / 255.0f;
    float da = static_cast<float>(i1 >> 8 & 0xff) / 255.0f;
    float f2 = static_cast<float>(i1 & 0xff) / 255.0f;
    tessellator.setColorOpaque_F(f * f1, f * da, f * f2);
    i1 = (l & 0xf) << 4;
    f1 = static_cast<float>(l & 0xf0);
    double d = static_cast<float>(i1) / 256.0f;
    double d1 = (static_cast<float>(i1) + 15.99f) / 256.0f;
    double d2 = f1 / 256.0f;
    double d3 = (f1 + 15.99f) / 256.0f;
    double d4 = 0.05000000074505806;
    int j1 = blockAccess->getBlockMetadata(i, j, k);
    if ((j1 & 2) != 0)
    {
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 1, k + 1, d, d2);
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 0, k + 1, d, d3);
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 0, k + 0, d1, d3);
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 1, k + 0, d1, d2);
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 1, k + 0, d1, d2);
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 0, k + 0, d1, d3);
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 0, k + 1, d, d3);
        tessellator.addVertexWithUV(static_cast<double>(i) + d4, j + 1, k + 1, d, d2);
    }
    if ((j1 & 8) != 0)
    {
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 0, k + 1, d1, d3);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 1, k + 1, d1, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 1, k + 0, d, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 0, k + 0, d, d3);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 0, k + 0, d, d3);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 1, k + 0, d, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 1, k + 1, d1, d2);
        tessellator.addVertexWithUV(static_cast<double>(i + 1) - d4, j + 0, k + 1, d1, d3);
    }
    if ((j1 & 4) != 0)
    {
        tessellator.addVertexWithUV(i + 1, j + 0, static_cast<double>(k) + d4, d1, d3);
        tessellator.addVertexWithUV(i + 1, j + 1, static_cast<double>(k) + d4, d1, d2);
        tessellator.addVertexWithUV(i + 0, j + 1, static_cast<double>(k) + d4, d, d2);
        tessellator.addVertexWithUV(i + 0, j + 0, static_cast<double>(k) + d4, d, d3);
        tessellator.addVertexWithUV(i + 0, j + 0, static_cast<double>(k) + d4, d, d3);
        tessellator.addVertexWithUV(i + 0, j + 1, static_cast<double>(k) + d4, d, d2);
        tessellator.addVertexWithUV(i + 1, j + 1, static_cast<double>(k) + d4, d1, d2);
        tessellator.addVertexWithUV(i + 1, j + 0, static_cast<double>(k) + d4, d1, d3);
    }
    if ((j1 & 1) != 0)
    {
        tessellator.addVertexWithUV(i + 1, j + 1, static_cast<double>(k + 1) - d4, d, d2);
        tessellator.addVertexWithUV(i + 1, j + 0, static_cast<double>(k + 1) - d4, d, d3);
        tessellator.addVertexWithUV(i + 0, j + 0, static_cast<double>(k + 1) - d4, d1, d3);
        tessellator.addVertexWithUV(i + 0, j + 1, static_cast<double>(k + 1) - d4, d1, d2);
        tessellator.addVertexWithUV(i + 0, j + 1, static_cast<double>(k + 1) - d4, d1, d2);
        tessellator.addVertexWithUV(i + 0, j + 0, static_cast<double>(k + 1) - d4, d1, d3);
        tessellator.addVertexWithUV(i + 1, j + 0, static_cast<double>(k + 1) - d4, d, d3);
        tessellator.addVertexWithUV(i + 1, j + 1, static_cast<double>(k + 1) - d4, d, d2);
    }
    if (blockAccess->isBlockNormalCube(i, j + 1, k))
    {
        tessellator.addVertexWithUV(i + 1, static_cast<double>(j + 1) - d4, k + 0, d, d2);
        tessellator.addVertexWithUV(i + 1, static_cast<double>(j + 1) - d4, k + 1, d, d3);
        tessellator.addVertexWithUV(i + 0, static_cast<double>(j + 1) - d4, k + 1, d1, d3);
        tessellator.addVertexWithUV(i + 0, static_cast<double>(j + 1) - d4, k + 0, d1, d2);
    }
    return true;
}

bool RenderBlocks::renderBlockCactus(Block* block, int i, int j, int k)
{
    int l = block->colorMultiplier(blockAccess, i, j, k);
    float f = static_cast<float>(l >> 16 & 0xff) / 255.0f;
    float f1 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
    float f2 = static_cast<float>(l & 0xff) / 255.0f;
    if (EntityRenderer::anaglyphEnable)
    {
        float f3 = (f * 30.0f + f1 * 59.0f + f2 * 11.0f) / 100.0f;
        float f4 = (f * 30.0f + f1 * 70.0f) / 100.0f;
        float f5 = (f * 30.0f + f2 * 70.0f) / 100.0f;
        f = f3;
        f1 = f4;
        f2 = f5;
    }
    return renderBlockCactusImpl(block, i, j, k, f, f1, f2);
}

bool RenderBlocks::renderBlockCactusImpl(Block* block, int i, int j, int k, float f, float f1, float f2)
{
    Tessellator& tessellator = Tessellator::instance;
    bool flag = false;
    float f3 = 0.5f;
    float f4 = 1.0f;
    float f5 = 0.8f;
    float f6 = 0.6f;
    float f7 = f3 * f;
    float f8 = f4 * f;
    float f9 = f5 * f;
    float f10 = f6 * f;
    float f11 = f3 * f1;
    float f12 = f4 * f1;
    float f13 = f5 * f1;
    float f14 = f6 * f1;
    float f15 = f3 * f2;
    float f16 = f4 * f2;
    float f17 = f5 * f2;
    float f18 = f6 * f2;
    float f19 = 0.0625f;
    int l = block->getMixedBrightnessForBlock(blockAccess, i, j, k);
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j - 1, k, 0))
    {
        tessellator.setBrightness(block->minY <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j - 1, k) : l);
        tessellator.setColorOpaque_F(f7, f11, f15);
        renderBottomFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 0));
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j + 1, k, 1))
    {
        tessellator.setBrightness(block->maxY >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j + 1, k) : l);
        tessellator.setColorOpaque_F(f8, f12, f16);
        renderTopFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 1));
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k - 1, 2))
    {
        tessellator.setBrightness(block->minZ <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k - 1) : l);
        tessellator.setColorOpaque_F(f9, f13, f17);
        tessellator.setTranslationF(0.0f, 0.0f, f19);
        renderEastFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 2));
        tessellator.setTranslationF(0.0f, 0.0f, -f19);
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i, j, k + 1, 3))
    {
        tessellator.setBrightness(block->maxZ >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i, j, k + 1) : l);
        tessellator.setColorOpaque_F(f9, f13, f17);
        tessellator.setTranslationF(0.0f, 0.0f, -f19);
        renderWestFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 3));
        tessellator.setTranslationF(0.0f, 0.0f, f19);
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i - 1, j, k, 4))
    {
        tessellator.setBrightness(block->minX <= 0.0 ? block->getMixedBrightnessForBlock(blockAccess, i - 1, j, k) : l);
        tessellator.setColorOpaque_F(f10, f14, f18);
        tessellator.setTranslationF(f19, 0.0f, 0.0f);
        renderNorthFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 4));
        tessellator.setTranslationF(-f19, 0.0f, 0.0f);
        flag = true;
    }
    if (renderAllFaces || block->shouldSideBeRendered(blockAccess, i + 1, j, k, 5))
    {
        tessellator.setBrightness(block->maxX >= 1.0 ? block->getMixedBrightnessForBlock(blockAccess, i + 1, j, k) : l);
        tessellator.setColorOpaque_F(f10, f14, f18);
        tessellator.setTranslationF(-f19, 0.0f, 0.0f);
        renderSouthFace(block, i, j, k, block->getBlockTexture(blockAccess, i, j, k, 5));
        tessellator.setTranslationF(f19, 0.0f, 0.0f);
        flag = true;
    }
    return flag;
}

bool RenderBlocks::renderBlockPane(BlockPane* blockpane, int i, int j, int k)
{
    int l = blockAccess->getWorldHeight();
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(blockpane->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f = 1.0f;
    int i1 = blockpane->colorMultiplier(blockAccess, i, j, k);
    float f1 = static_cast<float>(i1 >> 16 & 0xff) / 255.0f;
    float f2 = static_cast<float>(i1 >> 8 & 0xff) / 255.0f;
    float f3 = static_cast<float>(i1 & 0xff) / 255.0f;
    if (EntityRenderer::anaglyphEnable)
    {
        float f4 = (f1 * 30.0f + f2 * 59.0f + f3 * 11.0f) / 100.0f;
        float f5 = (f1 * 30.0f + f2 * 70.0f) / 100.0f;
        float f6 = (f1 * 30.0f + f3 * 70.0f) / 100.0f;
        f1 = f4;
        f2 = f5;
        f3 = f6;
    }
    tessellator.setColorOpaque_F(f * f1, f * f2, f * f3);
    int j1 = 0;
    int k1 = 0;
    if (overrideBlockTexture >= 0)
    {
        j1 = overrideBlockTexture;
        k1 = overrideBlockTexture;
    }
    else
    {
        int l1 = blockAccess->getBlockMetadata(i, j, k);
        j1 = blockpane->getBlockTextureFromSideAndMetadata(0, l1);
        k1 = blockpane->getSideTextureIndex();
    }
    int i2 = (j1 & 0xf) << 4;
    int j2 = j1 & 0xf0;
    double d = static_cast<float>(i2) / 256.0f;
    double d1 = (static_cast<float>(i2) + 7.99f) / 256.0f;
    double d2 = (static_cast<float>(i2) + 15.99f) / 256.0f;
    double d3 = static_cast<float>(j2) / 256.0f;
    double d4 = (static_cast<float>(j2) + 15.99f) / 256.0f;
    int k2 = (k1 & 0xf) << 4;
    int l2 = k1 & 0xf0;
    double d5 = static_cast<float>(k2 + 7) / 256.0f;
    double d6 = (static_cast<float>(k2) + 8.99f) / 256.0f;
    double d7 = static_cast<float>(l2) / 256.0f;
    double d8 = static_cast<float>(l2 + 8) / 256.0f;
    double d9 = (static_cast<float>(l2) + 15.99f) / 256.0f;
    double d10 = i;
    double d11 = static_cast<double>(i) + 0.5;
    double d12 = i + 1;
    double d13 = k;
    double d14 = static_cast<double>(k) + 0.5;
    double d15 = k + 1;
    double d16 = (static_cast<double>(i) + 0.5) - 0.0625;
    double d17 = static_cast<double>(i) + 0.5 + 0.0625;
    double d18 = (static_cast<double>(k) + 0.5) - 0.0625;
    double d19 = static_cast<double>(k) + 0.5 + 0.0625;
    bool flag = blockpane->func_35298_d(blockAccess->getBlockId(i, j, k - 1));
    bool flag1 = blockpane->func_35298_d(blockAccess->getBlockId(i, j, k + 1));
    bool flag2 = blockpane->func_35298_d(blockAccess->getBlockId(i - 1, j, k));
    bool flag3 = blockpane->func_35298_d(blockAccess->getBlockId(i + 1, j, k));
    bool flag4 = blockpane->shouldSideBeRendered(blockAccess, i, j + 1, k, 1);
    bool flag5 = blockpane->shouldSideBeRendered(blockAccess, i, j - 1, k, 0);
    if (flag2 && flag3 || !flag2 && !flag3 && !flag && !flag1)
    {
        tessellator.addVertexWithUV(d10, j + 1, d14, d, d3);
        tessellator.addVertexWithUV(d10, j + 0, d14, d, d4);
        tessellator.addVertexWithUV(d12, j + 0, d14, d2, d4);
        tessellator.addVertexWithUV(d12, j + 1, d14, d2, d3);
        tessellator.addVertexWithUV(d12, j + 1, d14, d, d3);
        tessellator.addVertexWithUV(d12, j + 0, d14, d, d4);
        tessellator.addVertexWithUV(d10, j + 0, d14, d2, d4);
        tessellator.addVertexWithUV(d10, j + 1, d14, d2, d3);
        if (flag4)
        {
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d18, d5, d7);
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d18, d5, d9);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d18, d5, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d18, d5, d9);
        }
        else
        {
            if (j < l - 1 && blockAccess->isAirBlock(i - 1, j + 1, k))
            {
                tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d9);
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d9);
                tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d19, d6, d9);
                tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d18, d5, d9);
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
            }
            if (j < l - 1 && blockAccess->isAirBlock(i + 1, j + 1, k))
            {
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d7);
                tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d7);
                tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d19, d6, d7);
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
                tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d18, d5, d7);
            }
        }
        if (flag5)
        {
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d18, d5, d7);
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d18, d5, d9);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d18, d5, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d18, d5, d9);
        }
        else
        {
            if (j > 1 && blockAccess->isAirBlock(i - 1, j - 1, k))
            {
                tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d9);
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d9);
                tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d18, d5, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d19, d6, d9);
                tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d18, d5, d9);
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d8);
            }
            if (j > 1 && blockAccess->isAirBlock(i + 1, j - 1, k))
            {
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d7);
                tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d18, d5, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d7);
                tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d19, d6, d7);
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d8);
                tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d8);
                tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d18, d5, d7);
            }
        }
    }
    else if (flag2 && !flag3)
    {
        tessellator.addVertexWithUV(d10, j + 1, d14, d, d3);
        tessellator.addVertexWithUV(d10, j + 0, d14, d, d4);
        tessellator.addVertexWithUV(d11, j + 0, d14, d1, d4);
        tessellator.addVertexWithUV(d11, j + 1, d14, d1, d3);
        tessellator.addVertexWithUV(d11, j + 1, d14, d, d3);
        tessellator.addVertexWithUV(d11, j + 0, d14, d, d4);
        tessellator.addVertexWithUV(d10, j + 0, d14, d1, d4);
        tessellator.addVertexWithUV(d10, j + 1, d14, d1, d3);
        if (!flag1 && !flag)
        {
            tessellator.addVertexWithUV(d11, j + 1, d19, d5, d7);
            tessellator.addVertexWithUV(d11, j + 0, d19, d5, d9);
            tessellator.addVertexWithUV(d11, j + 0, d18, d6, d9);
            tessellator.addVertexWithUV(d11, j + 1, d18, d6, d7);
            tessellator.addVertexWithUV(d11, j + 1, d18, d5, d7);
            tessellator.addVertexWithUV(d11, j + 0, d18, d5, d9);
            tessellator.addVertexWithUV(d11, j + 0, d19, d6, d9);
            tessellator.addVertexWithUV(d11, j + 1, d19, d6, d7);
        }
        if (flag4 || j < l - 1 && blockAccess->isAirBlock(i - 1, j + 1, k))
        {
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d9);
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d10, static_cast<double>(j + 1) + 0.01, d18, d5, d9);
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
        }
        if (flag5 || j > 1 && blockAccess->isAirBlock(i - 1, j - 1, k))
        {
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d9);
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d18, d5, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d19, d6, d9);
            tessellator.addVertexWithUV(d10, static_cast<double>(j) - 0.01, d18, d5, d9);
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d8);
        }
    }
    else if (!flag2 && flag3)
    {
        tessellator.addVertexWithUV(d11, j + 1, d14, d1, d3);
        tessellator.addVertexWithUV(d11, j + 0, d14, d1, d4);
        tessellator.addVertexWithUV(d12, j + 0, d14, d2, d4);
        tessellator.addVertexWithUV(d12, j + 1, d14, d2, d3);
        tessellator.addVertexWithUV(d12, j + 1, d14, d1, d3);
        tessellator.addVertexWithUV(d12, j + 0, d14, d1, d4);
        tessellator.addVertexWithUV(d11, j + 0, d14, d2, d4);
        tessellator.addVertexWithUV(d11, j + 1, d14, d2, d3);
        if (!flag1 && !flag)
        {
            tessellator.addVertexWithUV(d11, j + 1, d18, d5, d7);
            tessellator.addVertexWithUV(d11, j + 0, d18, d5, d9);
            tessellator.addVertexWithUV(d11, j + 0, d19, d6, d9);
            tessellator.addVertexWithUV(d11, j + 1, d19, d6, d7);
            tessellator.addVertexWithUV(d11, j + 1, d19, d5, d7);
            tessellator.addVertexWithUV(d11, j + 0, d19, d5, d9);
            tessellator.addVertexWithUV(d11, j + 0, d18, d6, d9);
            tessellator.addVertexWithUV(d11, j + 1, d18, d6, d7);
        }
        if (flag4 || j < l - 1 && blockAccess->isAirBlock(i + 1, j + 1, k))
        {
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j + 1) + 0.01, d18, d5, d8);
            tessellator.addVertexWithUV(d12, static_cast<double>(j + 1) + 0.01, d18, d5, d7);
        }
        if (flag5 || j > 1 && blockAccess->isAirBlock(i + 1, j - 1, k))
        {
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d18, d5, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d7);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d19, d6, d7);
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d19, d6, d8);
            tessellator.addVertexWithUV(d11, static_cast<double>(j) - 0.01, d18, d5, d8);
            tessellator.addVertexWithUV(d12, static_cast<double>(j) - 0.01, d18, d5, d7);
        }
    }
    if (flag && flag1 || !flag2 && !flag3 && !flag && !flag1)
    {
        tessellator.addVertexWithUV(d11, j + 1, d15, d, d3);
        tessellator.addVertexWithUV(d11, j + 0, d15, d, d4);
        tessellator.addVertexWithUV(d11, j + 0, d13, d2, d4);
        tessellator.addVertexWithUV(d11, j + 1, d13, d2, d3);
        tessellator.addVertexWithUV(d11, j + 1, d13, d, d3);
        tessellator.addVertexWithUV(d11, j + 0, d13, d, d4);
        tessellator.addVertexWithUV(d11, j + 0, d15, d2, d4);
        tessellator.addVertexWithUV(d11, j + 1, d15, d2, d3);
        if (flag4)
        {
            tessellator.addVertexWithUV(d17, j + 1, d15, d6, d9);
            tessellator.addVertexWithUV(d17, j + 1, d13, d6, d7);
            tessellator.addVertexWithUV(d16, j + 1, d13, d5, d7);
            tessellator.addVertexWithUV(d16, j + 1, d15, d5, d9);
            tessellator.addVertexWithUV(d17, j + 1, d13, d6, d9);
            tessellator.addVertexWithUV(d17, j + 1, d15, d6, d7);
            tessellator.addVertexWithUV(d16, j + 1, d15, d5, d7);
            tessellator.addVertexWithUV(d16, j + 1, d13, d5, d9);
        }
        else
        {
            if (j < l - 1 && blockAccess->isAirBlock(i, j + 1, k - 1))
            {
                tessellator.addVertexWithUV(d16, j + 1, d13, d6, d7);
                tessellator.addVertexWithUV(d16, j + 1, d14, d6, d8);
                tessellator.addVertexWithUV(d17, j + 1, d14, d5, d8);
                tessellator.addVertexWithUV(d17, j + 1, d13, d5, d7);
                tessellator.addVertexWithUV(d16, j + 1, d14, d6, d7);
                tessellator.addVertexWithUV(d16, j + 1, d13, d6, d8);
                tessellator.addVertexWithUV(d17, j + 1, d13, d5, d8);
                tessellator.addVertexWithUV(d17, j + 1, d14, d5, d7);
            }
            if (j < l - 1 && blockAccess->isAirBlock(i, j + 1, k + 1))
            {
                tessellator.addVertexWithUV(d16, j + 1, d14, d5, d8);
                tessellator.addVertexWithUV(d16, j + 1, d15, d5, d9);
                tessellator.addVertexWithUV(d17, j + 1, d15, d6, d9);
                tessellator.addVertexWithUV(d17, j + 1, d14, d6, d8);
                tessellator.addVertexWithUV(d16, j + 1, d15, d5, d8);
                tessellator.addVertexWithUV(d16, j + 1, d14, d5, d9);
                tessellator.addVertexWithUV(d17, j + 1, d14, d6, d9);
                tessellator.addVertexWithUV(d17, j + 1, d15, d6, d8);
            }
        }
        if (flag5)
        {
            tessellator.addVertexWithUV(d17, j, d15, d6, d9);
            tessellator.addVertexWithUV(d17, j, d13, d6, d7);
            tessellator.addVertexWithUV(d16, j, d13, d5, d7);
            tessellator.addVertexWithUV(d16, j, d15, d5, d9);
            tessellator.addVertexWithUV(d17, j, d13, d6, d9);
            tessellator.addVertexWithUV(d17, j, d15, d6, d7);
            tessellator.addVertexWithUV(d16, j, d15, d5, d7);
            tessellator.addVertexWithUV(d16, j, d13, d5, d9);
        }
        else
        {
            if (j > 1 && blockAccess->isAirBlock(i, j - 1, k - 1))
            {
                tessellator.addVertexWithUV(d16, j, d13, d6, d7);
                tessellator.addVertexWithUV(d16, j, d14, d6, d8);
                tessellator.addVertexWithUV(d17, j, d14, d5, d8);
                tessellator.addVertexWithUV(d17, j, d13, d5, d7);
                tessellator.addVertexWithUV(d16, j, d14, d6, d7);
                tessellator.addVertexWithUV(d16, j, d13, d6, d8);
                tessellator.addVertexWithUV(d17, j, d13, d5, d8);
                tessellator.addVertexWithUV(d17, j, d14, d5, d7);
            }
            if (j > 1 && blockAccess->isAirBlock(i, j - 1, k + 1))
            {
                tessellator.addVertexWithUV(d16, j, d14, d5, d8);
                tessellator.addVertexWithUV(d16, j, d15, d5, d9);
                tessellator.addVertexWithUV(d17, j, d15, d6, d9);
                tessellator.addVertexWithUV(d17, j, d14, d6, d8);
                tessellator.addVertexWithUV(d16, j, d15, d5, d8);
                tessellator.addVertexWithUV(d16, j, d14, d5, d9);
                tessellator.addVertexWithUV(d17, j, d14, d6, d9);
                tessellator.addVertexWithUV(d17, j, d15, d6, d8);
            }
        }
    }
    else if (flag && !flag1)
    {
        tessellator.addVertexWithUV(d11, j + 1, d13, d, d3);
        tessellator.addVertexWithUV(d11, j + 0, d13, d, d4);
        tessellator.addVertexWithUV(d11, j + 0, d14, d1, d4);
        tessellator.addVertexWithUV(d11, j + 1, d14, d1, d3);
        tessellator.addVertexWithUV(d11, j + 1, d14, d, d3);
        tessellator.addVertexWithUV(d11, j + 0, d14, d, d4);
        tessellator.addVertexWithUV(d11, j + 0, d13, d1, d4);
        tessellator.addVertexWithUV(d11, j + 1, d13, d1, d3);
        if (!flag3 && !flag2)
        {
            tessellator.addVertexWithUV(d16, j + 1, d14, d5, d7);
            tessellator.addVertexWithUV(d16, j + 0, d14, d5, d9);
            tessellator.addVertexWithUV(d17, j + 0, d14, d6, d9);
            tessellator.addVertexWithUV(d17, j + 1, d14, d6, d7);
            tessellator.addVertexWithUV(d17, j + 1, d14, d5, d7);
            tessellator.addVertexWithUV(d17, j + 0, d14, d5, d9);
            tessellator.addVertexWithUV(d16, j + 0, d14, d6, d9);
            tessellator.addVertexWithUV(d16, j + 1, d14, d6, d7);
        }
        if (flag4 || j < l - 1 && blockAccess->isAirBlock(i, j + 1, k - 1))
        {
            tessellator.addVertexWithUV(d16, j + 1, d13, d6, d7);
            tessellator.addVertexWithUV(d16, j + 1, d14, d6, d8);
            tessellator.addVertexWithUV(d17, j + 1, d14, d5, d8);
            tessellator.addVertexWithUV(d17, j + 1, d13, d5, d7);
            tessellator.addVertexWithUV(d16, j + 1, d14, d6, d7);
            tessellator.addVertexWithUV(d16, j + 1, d13, d6, d8);
            tessellator.addVertexWithUV(d17, j + 1, d13, d5, d8);
            tessellator.addVertexWithUV(d17, j + 1, d14, d5, d7);
        }
        if (flag5 || j > 1 && blockAccess->isAirBlock(i, j - 1, k - 1))
        {
            tessellator.addVertexWithUV(d16, j, d13, d6, d7);
            tessellator.addVertexWithUV(d16, j, d14, d6, d8);
            tessellator.addVertexWithUV(d17, j, d14, d5, d8);
            tessellator.addVertexWithUV(d17, j, d13, d5, d7);
            tessellator.addVertexWithUV(d16, j, d14, d6, d7);
            tessellator.addVertexWithUV(d16, j, d13, d6, d8);
            tessellator.addVertexWithUV(d17, j, d13, d5, d8);
            tessellator.addVertexWithUV(d17, j, d14, d5, d7);
        }
    }
    else if (!flag && flag1)
    {
        tessellator.addVertexWithUV(d11, j + 1, d14, d1, d3);
        tessellator.addVertexWithUV(d11, j + 0, d14, d1, d4);
        tessellator.addVertexWithUV(d11, j + 0, d15, d2, d4);
        tessellator.addVertexWithUV(d11, j + 1, d15, d2, d3);
        tessellator.addVertexWithUV(d11, j + 1, d15, d1, d3);
        tessellator.addVertexWithUV(d11, j + 0, d15, d1, d4);
        tessellator.addVertexWithUV(d11, j + 0, d14, d2, d4);
        tessellator.addVertexWithUV(d11, j + 1, d14, d2, d3);
        if (!flag3 && !flag2)
        {
            tessellator.addVertexWithUV(d17, j + 1, d14, d5, d7);
            tessellator.addVertexWithUV(d17, j + 0, d14, d5, d9);
            tessellator.addVertexWithUV(d16, j + 0, d14, d6, d9);
            tessellator.addVertexWithUV(d16, j + 1, d14, d6, d7);
            tessellator.addVertexWithUV(d16, j + 1, d14, d5, d7);
            tessellator.addVertexWithUV(d16, j + 0, d14, d5, d9);
            tessellator.addVertexWithUV(d17, j + 0, d14, d6, d9);
            tessellator.addVertexWithUV(d17, j + 1, d14, d6, d7);
        }
        if (flag4 || j < l - 1 && blockAccess->isAirBlock(i, j + 1, k + 1))
        {
            tessellator.addVertexWithUV(d16, j + 1, d14, d5, d8);
            tessellator.addVertexWithUV(d16, j + 1, d15, d5, d9);
            tessellator.addVertexWithUV(d17, j + 1, d15, d6, d9);
            tessellator.addVertexWithUV(d17, j + 1, d14, d6, d8);
            tessellator.addVertexWithUV(d16, j + 1, d15, d5, d8);
            tessellator.addVertexWithUV(d16, j + 1, d14, d5, d9);
            tessellator.addVertexWithUV(d17, j + 1, d14, d6, d9);
            tessellator.addVertexWithUV(d17, j + 1, d15, d6, d8);
        }
        if (flag5 || j > 1 && blockAccess->isAirBlock(i, j - 1, k + 1))
        {
            tessellator.addVertexWithUV(d16, j, d14, d5, d8);
            tessellator.addVertexWithUV(d16, j, d15, d5, d9);
            tessellator.addVertexWithUV(d17, j, d15, d6, d9);
            tessellator.addVertexWithUV(d17, j, d14, d6, d8);
            tessellator.addVertexWithUV(d16, j, d15, d5, d8);
            tessellator.addVertexWithUV(d16, j, d14, d5, d9);
            tessellator.addVertexWithUV(d17, j, d14, d6, d9);
            tessellator.addVertexWithUV(d17, j, d15, d6, d8);
        }
    }
    return true;
}

bool RenderBlocks::renderBlockFence(BlockFence* blockfence, int i, int j, int k)
{
    bool flag = false;
    float f = 0.375f;
    float f1 = 0.625f;
    setRenderBounds(f, 0.0f, f, f1, 1.0f, f1);
    renderStandardBlock(blockfence, i, j, k);
    flag = true;
    bool flag1 = false;
    bool flag2 = false;
    if (blockfence->isFenceAt(blockAccess, i - 1, j, k) || blockfence->isFenceAt(blockAccess, i + 1, j, k))
    {
        flag1 = true;
    }
    if (blockfence->isFenceAt(blockAccess, i, j, k - 1) || blockfence->isFenceAt(blockAccess, i, j, k + 1))
    {
        flag2 = true;
    }
    bool flag3 = blockfence->isFenceAt(blockAccess, i - 1, j, k);
    bool flag4 = blockfence->isFenceAt(blockAccess, i + 1, j, k);
    bool flag5 = blockfence->isFenceAt(blockAccess, i, j, k - 1);
    bool flag6 = blockfence->isFenceAt(blockAccess, i, j, k + 1);
    if (!flag1 && !flag2)
    {
        flag1 = true;
    }
    f = 0.4375f;
    f1 = 0.5625f;
    float f2 = 0.75f;
    float f3 = 0.9375f;
    float f4 = flag3 ? 0.0f : f;
    float f5 = flag4 ? 1.0f : f1;
    float f6 = flag5 ? 0.0f : f;
    float f7 = flag6 ? 1.0f : f1;
    if (flag1)
    {
        setRenderBounds(f4, f2, f, f5, f3, f1);
        renderStandardBlock(blockfence, i, j, k);
        flag = true;
    }
    if (flag2)
    {
        setRenderBounds(f, f2, f6, f1, f3, f7);
        renderStandardBlock(blockfence, i, j, k);
        flag = true;
    }
    f2 = 0.375f;
    f3 = 0.5625f;
    if (flag1)
    {
        setRenderBounds(f4, f2, f, f5, f3, f1);
        renderStandardBlock(blockfence, i, j, k);
        flag = true;
    }
    if (flag2)
    {
        setRenderBounds(f, f2, f6, f1, f3, f7);
        renderStandardBlock(blockfence, i, j, k);
        flag = true;
    }
    blockfence->setBlockBoundsBasedOnState(blockAccess, i, j, k);
    return flag;
}

bool RenderBlocks::renderBlockFenceGate(BlockFenceGate* blockfencegate, int i, int j, int k)
{
    bool flag = true;
    int l = blockAccess->getBlockMetadata(i, j, k);
    bool flag1 = BlockFenceGate::isFenceGateOpen(l);
    int i1 = BlockFenceGate::func_35290_f(l);
    float f = 0.375f;
    float f1 = 0.5625f;
    float f2 = 0.75f;
    float f3 = 0.9375f;
    float f4 = 0.3125f;
    float f5 = 1.0f;
    renderAllFaces = true;
    float f6;
    float f7;
    float f8;
    float f9;
    if (i1 != 3 && i1 != 1)
    {
        f6 = 0.0f;
        f7 = 0.125f;
        f8 = 0.4375f;
        f9 = 0.5625f;
        setRenderBounds(f6, f4, f8, f7, f5, f9);
        renderStandardBlock(blockfencegate, i, j, k);
        f6 = 0.875f;
        f7 = 1.0f;
        setRenderBounds(f6, f4, f8, f7, f5, f9);
        renderStandardBlock(blockfencegate, i, j, k);
    }
    else
    {
        uvRotateTop = 1;
        f6 = 0.4375f;
        f7 = 0.5625f;
        f8 = 0.0f;
        f9 = 0.125f;
        setRenderBounds(f6, f4, f8, f7, f5, f9);
        renderStandardBlock(blockfencegate, i, j, k);
        f8 = 0.875f;
        f9 = 1.0f;
        setRenderBounds(f6, f4, f8, f7, f5, f9);
        renderStandardBlock(blockfencegate, i, j, k);
        uvRotateTop = 0;
    }
    if (flag1)
    {
        if (i1 == 2 || i1 == 0)
        {
            uvRotateTop = 1;
        }

        if (i1 == 3)
        {
            setRenderBounds(0.8125, f, 0.0, 0.9375, f3, 0.125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.8125, f, 0.875, 0.9375, f3, 1.0);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.5625, f, 0.0, 0.8125, f1, 0.125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.5625, f, 0.875, 0.8125, f1, 1.0);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.5625, f2, 0.0, 0.8125, f3, 0.125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.5625, f2, 0.875, 0.8125, f3, 1.0);
            renderStandardBlock(blockfencegate, i, j, k);
        }
        else if (i1 == 1)
        {
            setRenderBounds(0.0625, f, 0.0, 0.1875, f3, 0.125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.0625, f, 0.875, 0.1875, f3, 1.0);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.1875, f, 0.0, 0.4375, f1, 0.125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.1875, f, 0.875, 0.4375, f1, 1.0);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.1875, f2, 0.0, 0.4375, f3, 0.125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.1875, f2, 0.875, 0.4375, f3, 1.0);
            renderStandardBlock(blockfencegate, i, j, k);
        }
        else if (i1 == 0)
        {
            setRenderBounds(0.0, f, 0.8125, 0.125, f3, 0.9375);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.875, f, 0.8125, 1.0, f3, 0.9375);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.0, f, 0.5625, 0.125, f1, 0.8125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.875, f, 0.5625, 1.0, f1, 0.8125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.0, f2, 0.5625, 0.125, f3, 0.8125);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.875, f2, 0.5625, 1.0, f3, 0.8125);
            renderStandardBlock(blockfencegate, i, j, k);
        }
        else if (i1 == 2)
        {
            setRenderBounds(0.0, f, 0.0625, 0.125, f3, 0.1875);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.875, f, 0.0625, 1.0, f3, 0.1875);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.0, f, 0.1875, 0.125, f1, 0.4375);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.875, f, 0.1875, 1.0, f1, 0.4375);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.0, f2, 0.1875, 0.125, f3, 0.4375);
            renderStandardBlock(blockfencegate, i, j, k);
            setRenderBounds(0.875, f2, 0.1875, 1.0, f3, 0.4375);
            renderStandardBlock(blockfencegate, i, j, k);
        }
    }
    else if (i1 != 3 && i1 != 1)
    {
        setRenderBounds(0.375, f, 0.4375, 0.5, f3, 0.5625);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.5, f, 0.4375, 0.625, f3, 0.5625);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.625, f, 0.4375, 0.875, f1, 0.5625);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.625, f2, 0.4375, 0.875, f3, 0.5625);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.125, f, 0.4375, 0.375, f1, 0.5625);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.125, f2, 0.4375, 0.375, f3, 0.5625);
        renderStandardBlock(blockfencegate, i, j, k);
    }
    else
    {
        uvRotateTop = 1;
        setRenderBounds(0.4375, f, 0.375, 0.5625, f3, 0.5);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.4375, f, 0.5, 0.5625, f3, 0.625);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.4375, f, 0.625, 0.5625, f1, 0.875);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.4375, f2, 0.625, 0.5625, f3, 0.875);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.4375, f, 0.125, 0.5625, f1, 0.375);
        renderStandardBlock(blockfencegate, i, j, k);
        setRenderBounds(0.4375, f2, 0.125, 0.5625, f3, 0.375);
        renderStandardBlock(blockfencegate, i, j, k);
    }
    renderAllFaces = false;
    uvRotateTop = 0;
    setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
    return flag;
}

bool RenderBlocks::renderBlockLilyPad(Block* block, int i, int j, int k)
{
    Tessellator& tessellator = Tessellator::instance;
    int l = block->blockIndexInTexture;
    if (overrideBlockTexture >= 0)
    {
        l = overrideBlockTexture;
    }
    int i1 = (l & 0xf) << 4;
    int j1 = l & 0xf0;
    float f = 0.015625f;
    double d = static_cast<float>(i1) / 256.0f;
    double d1 = (static_cast<float>(i1) + 15.99f) / 256.0f;
    double d2 = static_cast<float>(j1) / 256.0f;
    double d3 = (static_cast<float>(j1) + 15.99f) / 256.0f;
    std::int64_t l1 = static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(i) * 0x2fc20fu)) ^ static_cast<std::int64_t>(k) * 0x6ebfff5LL ^ static_cast<std::int64_t>(j);
    l1 = l1 * l1 * 0x285b825LL + l1 * 11LL;
    int k1 = static_cast<int>(l1 >> 16 & 3LL);
    tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f1 = static_cast<float>(i) + 0.5f;
    float f2 = static_cast<float>(k) + 0.5f;
    float f3 = static_cast<float>(k1 & 1) * 0.5f * static_cast<float>(1 - ((k1 / 2) % 2) * 2);
    float f4 = static_cast<float>((k1 + 1) & 1) * 0.5f * static_cast<float>(1 - (((k1 + 1) / 2) % 2) * 2);
    tessellator.setColorOpaque_I(block->getBlockColor());
    tessellator.addVertexWithUV((f1 + f3) - f4, static_cast<float>(j) + f, f2 + f3 + f4, d, d2);
    tessellator.addVertexWithUV(f1 + f3 + f4, static_cast<float>(j) + f, (f2 - f3) + f4, d1, d2);
    tessellator.addVertexWithUV((f1 - f3) + f4, static_cast<float>(j) + f, f2 - f3 - f4, d1, d3);
    tessellator.addVertexWithUV(f1 - f3 - f4, static_cast<float>(j) + f, (f2 + f3) - f4, d, d3);
    tessellator.setColorOpaque_I((block->getBlockColor() & 0xfefefe) >> 1);
    tessellator.addVertexWithUV(f1 - f3 - f4, static_cast<float>(j) + f, (f2 + f3) - f4, d, d3);
    tessellator.addVertexWithUV((f1 - f3) + f4, static_cast<float>(j) + f, f2 - f3 - f4, d1, d3);
    tessellator.addVertexWithUV(f1 + f3 + f4, static_cast<float>(j) + f, (f2 - f3) + f4, d1, d2);
    tessellator.addVertexWithUV((f1 + f3) - f4, static_cast<float>(j) + f, f2 + f3 + f4, d, d2);
    return true;
}

bool RenderBlocks::renderBlockCauldron(BlockCauldron* blockcauldron, int i, int j, int k)
{
    renderStandardBlock(blockcauldron, i, j, k);
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(blockcauldron->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f = 1.0f;
    int l = blockcauldron->colorMultiplier(blockAccess, i, j, k);
    float f1 = static_cast<float>(l >> 16 & 0xff) / 255.0f;
    float f2 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
    float f3 = static_cast<float>(l & 0xff) / 255.0f;
    if (EntityRenderer::anaglyphEnable)
    {
        float f4 = (f1 * 30.0f + f2 * 59.0f + f3 * 11.0f) / 100.0f;
        float f5 = (f1 * 30.0f + f2 * 70.0f) / 100.0f;
        float f7 = (f1 * 30.0f + f3 * 70.0f) / 100.0f;
        f1 = f4;
        f2 = f5;
        f3 = f7;
    }
    tessellator.setColorOpaque_F(f * f1, f * f2, f * f3);
    int c = 154;
    float f6 = 0.125f;
    renderSouthFace(blockcauldron, static_cast<double>((static_cast<float>(i) - 1.0f) + f6), static_cast<double>(j), static_cast<double>(k), c);
    renderNorthFace(blockcauldron, static_cast<double>((static_cast<float>(i) + 1.0f) - f6), static_cast<double>(j), static_cast<double>(k), c);
    renderWestFace(blockcauldron, static_cast<double>(i), static_cast<double>(j), static_cast<double>((static_cast<float>(k) - 1.0f) + f6), c);
    renderEastFace(blockcauldron, static_cast<double>(i), static_cast<double>(j), static_cast<double>((static_cast<float>(k) + 1.0f) - f6), c);
    int c1 = 139;
    renderTopFace(blockcauldron, static_cast<double>(i), static_cast<double>((static_cast<float>(j) - 1.0f) + 0.25f), static_cast<double>(k), c1);
    renderBottomFace(blockcauldron, static_cast<double>(i), static_cast<double>((static_cast<float>(j) + 1.0f) - 0.75f), static_cast<double>(k), c1);
    int i1 = blockAccess->getBlockMetadata(i, j, k);
    if (i1 > 0)
    {
        int c2 = 205;
        if (i1 > 3)
        {
            i1 = 3;
        }
        renderTopFace(blockcauldron, static_cast<double>(i), static_cast<double>((static_cast<float>(j) - 1.0f) + (6.0f + static_cast<float>(i1) * 3.0f) / 16.0f), static_cast<double>(k), c2);
    }
    return true;
}

bool RenderBlocks::renderBlockBrewingStand(BlockBrewingStand* blockbrewingstand, int i, int j, int k)
{
    blockbrewingstand->setBlockBounds(0.4375f, 0.0f, 0.4375f, 0.5625f, 0.875f, 0.5625f);
    setRenderBoundsFromBlock(blockbrewingstand);
    renderStandardBlock(blockbrewingstand, i, j, k);
    overrideBlockTexture = 156;
    blockbrewingstand->setBlockBounds(0.5625f, 0.0f, 0.3125f, 0.9375f, 0.125f, 0.6875f);
    setRenderBoundsFromBlock(blockbrewingstand);
    renderStandardBlock(blockbrewingstand, i, j, k);
    blockbrewingstand->setBlockBounds(0.125f, 0.0f, 0.0625f, 0.5f, 0.125f, 0.4375f);
    setRenderBoundsFromBlock(blockbrewingstand);
    renderStandardBlock(blockbrewingstand, i, j, k);
    blockbrewingstand->setBlockBounds(0.125f, 0.0f, 0.5625f, 0.5f, 0.125f, 0.9375f);
    setRenderBoundsFromBlock(blockbrewingstand);
    renderStandardBlock(blockbrewingstand, i, j, k);
    clearOverrideBlockTexture();
    Tessellator& tessellator = Tessellator::instance;
    tessellator.setBrightness(blockbrewingstand->getMixedBrightnessForBlock(blockAccess, i, j, k));
    float f = 1.0f;
    int l = blockbrewingstand->colorMultiplier(blockAccess, i, j, k);
    float f1 = static_cast<float>(l >> 16 & 0xff) / 255.0f;
    float f2 = static_cast<float>(l >> 8 & 0xff) / 255.0f;
    float f3 = static_cast<float>(l & 0xff) / 255.0f;
    if (EntityRenderer::anaglyphEnable)
    {
        float f4 = (f1 * 30.0f + f2 * 59.0f + f3 * 11.0f) / 100.0f;
        float f5 = (f1 * 30.0f + f2 * 70.0f) / 100.0f;
        float f6 = (f1 * 30.0f + f3 * 70.0f) / 100.0f;
        f1 = f4;
        f2 = f5;
        f3 = f6;
    }
    tessellator.setColorOpaque_F(f * f1, f * f2, f * f3);
    int i1 = blockbrewingstand->getBlockTextureFromSideAndMetadata(0, 0);
    if (overrideBlockTexture >= 0)
    {
        i1 = overrideBlockTexture;
    }
    int j1 = (i1 & 0xf) << 4;
    int k1 = i1 & 0xf0;
    double d = static_cast<float>(k1) / 256.0f;
    double d1 = (static_cast<float>(k1) + 15.99f) / 256.0f;
    int l1 = blockAccess->getBlockMetadata(i, j, k);
    for (int i2 = 0; i2 < 3; i2++)
    {
        double d2 = (static_cast<double>(i2) * 3.1415926535897931 * 2.0) / 3.0 + 1.5707963267948966;
        double d3 = (static_cast<float>(j1) + 8.0f) / 256.0f;
        double d4 = (static_cast<float>(j1) + 15.99f) / 256.0f;
        if ((l1 & 1 << i2) != 0)
        {
            d3 = (static_cast<float>(j1) + 7.99f) / 256.0f;
            d4 = (static_cast<float>(j1) + 0.0f) / 256.0f;
        }
        double d5 = static_cast<double>(i) + 0.5;
        double d6 = static_cast<double>(i) + 0.5 + (std::sin(d2) * 8.0) / 16.0;
        double d7 = static_cast<double>(k) + 0.5;
        double d8 = static_cast<double>(k) + 0.5 + (std::cos(d2) * 8.0) / 16.0;
        tessellator.addVertexWithUV(d5, static_cast<double>(j) + 1.0, d7, d3, d);
        tessellator.addVertexWithUV(d5, static_cast<double>(j) + 0.0, d7, d3, d1);
        tessellator.addVertexWithUV(d6, static_cast<double>(j) + 0.0, d8, d4, d1);
        tessellator.addVertexWithUV(d6, static_cast<double>(j) + 1.0, d8, d4, d);
        tessellator.addVertexWithUV(d6, static_cast<double>(j) + 1.0, d8, d4, d);
        tessellator.addVertexWithUV(d6, static_cast<double>(j) + 0.0, d8, d4, d1);
        tessellator.addVertexWithUV(d5, static_cast<double>(j) + 0.0, d7, d3, d1);
        tessellator.addVertexWithUV(d5, static_cast<double>(j) + 1.0, d7, d3, d);
    }

    blockbrewingstand->setBlockBoundsForItemRender();
    return true;
}

bool RenderBlocks::renderBlockEndPortalFrame(Block* block, int i, int j, int k)
{
    int l = blockAccess->getBlockMetadata(i, j, k);
    if (util::EnvironmentMode::isBetaTerrain())
    {
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 1.0, 1.0);
        if (BlockEndPortalFrame::isEnderEyeInserted(l))
        {
            renderStandardBlock(block, i, j, k);
            return true;
        }

        // An empty frame shows only the crossed socket sprite.
        // b1.9-pre3 samples getBlockTextureFromSideAndMetadata(0, 1).
        overrideBlockTexture = block->blockIndexInTexture - 1;
        Tessellator& tessellator = Tessellator::instance;
        tessellator.setBrightness(block->getMixedBrightnessForBlock(blockAccess, i, j, k));
        tessellator.setColorOpaque_F(1.0f, 1.0f, 1.0f);
        // drawCrossedSquares appends to the chunk's already-open tessellator;
        // starting a drawing here would throw "Already tesselating!" during a
        // chunk rebuild (eye insertion or a day/night update).
        drawCrossedSquares(block, l, static_cast<double>(i), static_cast<double>(j), static_cast<double>(k));
        clearOverrideBlockTexture();
        return true;
    }
    int i1 = l & 3;
    if (i1 == 0)
    {
        uvRotateTop = 3;
    }
    else if (i1 == 3)
    {
        uvRotateTop = 1;
    }
    else if (i1 == 1)
    {
        uvRotateTop = 2;
    }
    if (!BlockEndPortalFrame::isEnderEyeInserted(l))
    {
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 0.8125, 1.0);
        renderStandardBlock(block, i, j, k);
        uvRotateTop = 0;
        return true;
    }
    else
    {
        renderAllFaces = true;
        setRenderBounds(0.0, 0.0, 0.0, 1.0, 0.8125, 1.0);
        renderStandardBlock(block, i, j, k);
        overrideBlockTexture = 174;
        setRenderBounds(0.25, 0.8125, 0.25, 0.75, 1.0, 0.75);
        renderStandardBlock(block, i, j, k);
        renderAllFaces = false;
        clearOverrideBlockTexture();
        uvRotateTop = 0;
        return true;
    }
}

bool RenderBlocks::renderBlockDragonEgg(BlockDragonEgg* blockdragonegg, int i, int j, int k)
{
    bool flag = false;
    int l = 0;
    for (int i1 = 0; i1 < 8; i1++)
    {
        int j1 = 0;
        int byte0 = 1;
        if (i1 == 0)
        {
            j1 = 2;
        }
        if (i1 == 1)
        {
            j1 = 3;
        }
        if (i1 == 2)
        {
            j1 = 4;
        }
        if (i1 == 3)
        {
            j1 = 5;
            byte0 = 2;
        }
        if (i1 == 4)
        {
            j1 = 6;
            byte0 = 3;
        }
        if (i1 == 5)
        {
            j1 = 7;
            byte0 = 5;
        }
        if (i1 == 6)
        {
            j1 = 6;
            byte0 = 2;
        }
        if (i1 == 7)
        {
            j1 = 3;
        }
        float f = static_cast<float>(j1) / 16.0f;
        float f1 = 1.0f - static_cast<float>(l) / 16.0f;
        float f2 = 1.0f - static_cast<float>(l + byte0) / 16.0f;
        l += byte0;
        blockdragonegg->setBlockBounds(0.5f - f, f2, 0.5f - f, 0.5f + f, f1, 0.5f + f);
        setRenderBoundsFromBlock(blockdragonegg);
        renderStandardBlock(blockdragonegg, i, j, k);
    }

    flag = true;
    blockdragonegg->setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    return flag;
}

} // namespace RevisionEngine


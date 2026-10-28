#include "renderer/WorldRenderer.h"

#include <algorithm>
#include <cstddef>

#include "platform/GL.h"
#include "block/Block.h"
#include "world/Chunk.h"
#include "world/ChunkCache.h"
#include "entity/Entity.h"
#include "renderer/ICamera.h"
#include "renderer/Render.h"
#include "renderer/RenderBlocks.h"
#include "renderer/Tessellator.h"
#include "tileentity/TileEntity.h"
#include "util/AxisAlignedBB.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

int WorldRenderer::chunksUpdated = 0;
Tessellator* WorldRenderer::tessellator = &Tessellator::instance;

WorldRenderer::WorldRenderer(World* world, std::vector<TileEntity*>* list, int i, int j, int k, int l, int i1) : glRenderList(-1), isInFrustum(false), isVisible(true), isInitialized(false), worldObj(world), tileEntities(list), bytesDrawn(0)
{
    skipRenderPass[0] = false;
    skipRenderPass[1] = false;
    sizeWidth = sizeHeight = sizeDepth = l;
    rendererRadius = RevisionEngine::util::MathHelper::sqrt_float(static_cast<float>(sizeWidth * sizeWidth + sizeHeight * sizeHeight + sizeDepth * sizeDepth)) / 2.0f;
    glRenderList = i1;
    posX = -999;
    setPosition(i, j, k);
    needsUpdate = false;
}

void WorldRenderer::setPosition(int i, int j, int k)
{
    if (i == posX && j == posY && k == posZ)
    {
        return;
    }
    setDontDraw();
    posX = i;
    posY = j;
    posZ = k;
    posXPlus = i + sizeWidth / 2;
    posYPlus = j + sizeHeight / 2;
    posZPlus = k + sizeDepth / 2;
    posXClip = i & 0x3ff;
    posYClip = j;
    posZClip = k & 0x3ff;
    posXMinus = i - posXClip;
    posYMinus = j - posYClip;
    posZMinus = k - posZClip;
    float f = 6.0f;
    rendererBoundingBox = RevisionEngine::util::AxisAlignedBB::getBoundingBox(static_cast<float>(i) - f, static_cast<float>(j) - f, static_cast<float>(k) - f, static_cast<float>(i + sizeWidth) + f, static_cast<float>(j + sizeHeight) + f, static_cast<float>(k + sizeDepth) + f);
    glNewList(static_cast<GLBuint>(glRenderList + 2), 4864);
    Render::renderAABB(*RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<float>(posXClip) - f, static_cast<float>(posYClip) - f, static_cast<float>(posZClip) - f, static_cast<float>(posXClip + sizeWidth) + f, static_cast<float>(posYClip + sizeHeight) + f, static_cast<float>(posZClip + sizeDepth) + f));
    glEndList();
    markDirty();
}

void WorldRenderer::setupGLTranslation()
{
    glTranslatef(static_cast<GLBfloat>(posXClip), static_cast<GLBfloat>(posYClip), static_cast<GLBfloat>(posZClip));
}

void WorldRenderer::updateRenderer()
{
    if (!needsUpdate)
    {
        return;
    }
    chunksUpdated++;
    int i = posX;
    int j = posY;
    int k = posZ;
    int l = posX + sizeWidth;
    int i1 = posY + sizeHeight;
    int j1 = posZ + sizeDepth;
    for (int k1 = 0; k1 < 2; k1++)
    {
        skipRenderPass[k1] = true;
    }
    Chunk::isLit = false;
    std::vector<TileEntity*> hashset;
    for (TileEntity* tileentity : tileEntityRenderers)
    {
        hashset.push_back(tileentity);
    }
    tileEntityRenderers.clear();
    int l1 = 1;
    ChunkCache chunkcache(worldObj, i - l1, j - l1, k - l1, l + l1, i1 + l1, j1 + l1);
    RenderBlocks renderblocks(&chunkcache);
    bytesDrawn = 0;
    int i2 = 0;
    while (true)
    {
        if (i2 >= 2)
        {
            break;
        }
        bool flag = false;
        bool flag1 = false;
        bool flag2 = false;
        for (int j2 = j; j2 < i1; j2++)
        {
            for (int k2 = k; k2 < j1; k2++)
            {
                for (int l2 = i; l2 < l; l2++)
                {
                    int i3 = chunkcache.getBlockId(l2, j2, k2);
                    if (i3 <= 0)
                    {
                        continue;
                    }
                    if (!flag2)
                    {
                        flag2 = true;
                        glNewList(static_cast<GLBuint>(glRenderList + i2), 4864);
                        glPushMatrix();
                        setupGLTranslation();
                        float f = 1.000001f;
                        glTranslatef(static_cast<GLBfloat>(-sizeDepth) / 2.0f, static_cast<GLBfloat>(-sizeHeight) / 2.0f, static_cast<GLBfloat>(-sizeDepth) / 2.0f);
                        glScalef(f, f, f);
                        glTranslatef(static_cast<GLBfloat>(sizeDepth) / 2.0f, static_cast<GLBfloat>(sizeHeight) / 2.0f, static_cast<GLBfloat>(sizeDepth) / 2.0f);
                        tessellator->startDrawingQuads();
                        tessellator->setTranslationD(-posX, -posY, -posZ);
                    }
                    if (i2 == 0 && Block::isBlockContainer[static_cast<std::size_t>(i3)])
                    {
                        TileEntity* tileentity = chunkcache.getBlockTileEntity(l2, j2, k2);
                        if (tileentity != nullptr)
                        {
                            tileEntityRenderers.push_back(tileentity);
                        }
                    }
                    Block* block = Block::blocksList[static_cast<std::size_t>(i3)];
                    int j3 = block->getRenderBlockPass();
                    if (i2 == 0 && renderblocks.renderLightOnBlock(l2, j2, k2, i2))
                    {
                        flag1 = true;
                    }
                    if (j3 != i2)
                    {
                        flag = true;
                        continue;
                    }
                    if (j3 == i2)
                    {
                        flag1 |= renderblocks.renderBlockByRenderType(block, l2, j2, k2);
                    }
                }
            }
        }
        if (flag2)
        {
            bytesDrawn += tessellator->draw();
            glPopMatrix();
            glEndList();
            tessellator->setTranslationD(0.0, 0.0, 0.0);
        }
        else
        {
            flag1 = false;
        }
        if (flag1)
        {
            skipRenderPass[i2] = false;
        }
        if (!flag)
        {
            break;
        }
        i2++;
    }
    std::vector<TileEntity*> hashset1;
    for (TileEntity* tileentity : tileEntityRenderers)
    {
        if (std::find(hashset.begin(), hashset.end(), tileentity) == hashset.end())
        {
            hashset1.push_back(tileentity);
        }
    }
    for (TileEntity* tileentity : hashset1)
    {
        if (std::find(tileEntities->begin(), tileEntities->end(), tileentity) == tileEntities->end())
        {
            tileEntities->push_back(tileentity);
        }
    }
    for (TileEntity* tileentity : hashset)
    {
        if (std::find(tileEntityRenderers.begin(), tileEntityRenderers.end(), tileentity) == tileEntityRenderers.end())
        {
            auto it = std::find(tileEntities->begin(), tileEntities->end(), tileentity);
            if (it != tileEntities->end())
            {
                tileEntities->erase(it);
            }
        }
    }
    isChunkLit = Chunk::isLit;
    isInitialized = true;
}

float WorldRenderer::distanceToEntitySquared(Entity* entity)
{
    float f = static_cast<float>(entity->posX - static_cast<double>(posXPlus));
    float f1 = static_cast<float>(entity->posY - static_cast<double>(posYPlus));
    float f2 = static_cast<float>(entity->posZ - static_cast<double>(posZPlus));
    return f * f + f1 * f1 + f2 * f2;
}

void WorldRenderer::setDontDraw()
{
    for (int i = 0; i < 2; i++)
    {
        skipRenderPass[i] = true;
    }
    isInFrustum = false;
    isInitialized = false;
}

void WorldRenderer::stopRendering()
{
    setDontDraw();
    worldObj = nullptr;
}

int WorldRenderer::getGLCallListForPass(int i)
{
    if (!isInFrustum)
    {
        return -1;
    }
    if (!skipRenderPass[i])
    {
        return glRenderList + i;
    }
    return -1;
}

void WorldRenderer::updateInFrustrum(ICamera* icamera)
{
    isInFrustum = icamera->isBoundingBoxInFrustum(*rendererBoundingBox);
    if (!isInFrustum)
    {
        isVisible = true;
    }
}

void WorldRenderer::callOcclusionQueryList()
{
    glCallList(static_cast<GLBuint>(glRenderList + 2));
}

bool WorldRenderer::skipAllRenderPasses()
{
    if (!isInitialized)
    {
        return false;
    }
    return skipRenderPass[0] && skipRenderPass[1];
}

void WorldRenderer::markDirty()
{
    needsUpdate = true;
    isVisible = true;
}

} // namespace RevisionEngine


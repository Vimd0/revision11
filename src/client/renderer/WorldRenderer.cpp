#include "client/renderer/WorldRenderer.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <utility>

#include "platform/GL.h"
#include "world/level/block/Block.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCache.h"
#include "world/level/World.h"
#include "world/entity/Entity.h"
#include "client/renderer/culling/ICamera.h"
#include "client/renderer/Render.h"
#include "client/renderer/RenderBlocks.h"
#include "client/renderer/Tessellator.h"
#include "world/level/block/entity/TileEntity.h"
#include "world/phys/AxisAlignedBB.h"
#include "client/GameSettings.h"
#include "util/MathHelper.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

int WorldRenderer::chunksUpdated = 0;
Tessellator* WorldRenderer::tessellator = &Tessellator::instance;

namespace
{
// Face order used by the visibility graph: -Y, +Y, -Z, +Z, -X, +X.
constexpr int FaceDX[6] = {0, 0, 0, 0, -1, 1};
constexpr int FaceDY[6] = {-1, 1, 0, 0, 0, 0};
constexpr int FaceDZ[6] = {0, 0, -1, 1, 0, 0};

typedef std::unordered_map<std::uint64_t, std::pair<unsigned char, unsigned short>> VisibilityCache;

VisibilityCache& visibilityCache()
{
    static VisibilityCache cache;
    return cache;
}

std::uint64_t sectionVisibilityKey(int x, int y, int z)
{
    // 21 bits per axis: exact for every coordinate a world can address,
    // with no hashing collisions between neighbouring sections.
    const std::uint64_t ux = static_cast<std::uint32_t>(x) & 0x1fffffu;
    const std::uint64_t uy = static_cast<std::uint32_t>(y) & 0x1fffffu;
    const std::uint64_t uz = static_cast<std::uint32_t>(z) & 0x1fffffu;
    return (ux << 42) | (uy << 21) | uz;
}
} // namespace

WorldRenderer::WorldRenderer(World* world, std::vector<TileEntity*>* list, int i, int j, int k, int l, int i1) : glRenderList(-1), isInFrustum(false), isVisibleByCulling(true), visibilityReady(false), visibilityConnections(0), visibilityFaces(0), isVisible(true), isInitialized(false), worldObj(world), tileEntities(list), bytesDrawn(0)
{
    skipRenderPass[0] = false;
    skipRenderPass[1] = false;
    sizeWidth = sizeHeight = sizeDepth = l;
    rendererRadius = RevisionEngine::util::MathHelper::sqrt_float(static_cast<float>(sizeWidth * sizeWidth + sizeHeight * sizeHeight + sizeDepth * sizeDepth)) / 2.0f;
    glRenderList = i1;
    for (int face = 0; face < 6; face++)
    {
        neighbourIndex[face] = -1;
    }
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
    visibilityReady = false;
    visibilityConnections = 0;
    visibilityFaces = 0;
    seedCacheX = -1;
    const auto cached = visibilityCache().find(sectionVisibilityKey(i, j, k));
    if (cached != visibilityCache().end())
    {
        // This section was walked before, either by another renderer slot or
        // by this one at an earlier ring position. Reuse the graph until the
        // chunk rebuild (which recomputes and re-stores it).
        visibilityFaces = cached->second.first;
        visibilityConnections = cached->second.second;
        visibilityReady = true;
    }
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
    const RevisionEngine::client::Minecraft* minecraft = RevisionEngine::client::Minecraft::theMinecraft;
    const bool advancedOpengl = minecraft != nullptr && minecraft->gameSettings != nullptr && minecraft->gameSettings->advancedOpengl;
    if (advancedOpengl || visibilityReady)
    {
        computeVisibilityGraph();
    }
    isInitialized = true;
}

int WorldRenderer::facePairIndex(int a, int b)
{
    if (a > b)
    {
        const int swap = a;
        a = b;
        b = swap;
    }
    return 5 * a - (a * (a - 1)) / 2 + (b - a - 1);
}

void WorldRenderer::computeVisibilityGraph()
{
    visibilityConnections = 0;
    visibilityFaces = 0;
    visibilityReady = false;
    seedCacheX = -1;
    if (worldObj == nullptr)
    {
        return;
    }

    constexpr int Size = 16;
    constexpr int Volume = Size * Size * Size;
    bool opaque[Volume];
    unsigned short component[Volume];
    std::fill(component, component + Volume, static_cast<unsigned short>(0));

    Chunk* chunk = worldObj->getChunkFromChunkCoords(posX >> 4, posZ >> 4);
    if (chunk == nullptr || chunk->blocks == nullptr)
    {
        return;
    }
    const int xShift = worldObj->xShift;
    const int heightShift = worldObj->heightShift;
    const int baseX = posX & 15;
    const int baseZ = posZ & 15;
    for (int y = 0; y < Size; y++)
    {
        // Renderer sections above (or below) the world are empty air.
        const int worldY = posY + y;
        const bool insideWorld = worldY >= 0 && worldY < worldObj->worldHeight;
        for (int z = 0; z < Size; z++)
        {
            for (int x = 0; x < Size; x++)
            {
                int id = 0;
                if (insideWorld)
                {
                    id = chunk->blocks[static_cast<std::size_t>(((baseX + x) << xShift) | ((baseZ + z) << heightShift) | worldY)] & 0xff;
                }
                opaque[(y * Size + z) * Size + x] = id > 0 && Block::opaqueCubeLookup[static_cast<std::size_t>(id)];
            }
        }
    }

    int stack[Volume];
    unsigned short componentId = 0;
    for (int start = 0; start < Volume; start++)
    {
        if (opaque[start] || component[start] != 0)
        {
            continue;
        }
        componentId++;
        unsigned short faces = 0;
        int top = 0;
        stack[top++] = start;
        component[start] = componentId;
        while (top > 0)
        {
            const int cell = stack[--top];
            const int cy = cell / (Size * Size);
            const int cz = (cell / Size) % Size;
            const int cx = cell % Size;
            for (int face = 0; face < 6; face++)
            {
                const int nx = cx + FaceDX[face];
                const int ny = cy + FaceDY[face];
                const int nz = cz + FaceDZ[face];
                if (nx < 0 || nx >= Size || ny < 0 || ny >= Size || nz < 0 || nz >= Size)
                {
                    faces |= static_cast<unsigned short>(1u << face);
                    continue;
                }
                const int next = (ny * Size + nz) * Size + nx;
                if (opaque[next] || component[next] != 0)
                {
                    continue;
                }
                component[next] = componentId;
                stack[top++] = next;
            }
        }
        visibilityFaces |= static_cast<unsigned char>(faces & 0x3f);
        // Only faces reached by the same air pocket are connected.
        for (int a = 0; a < 6; a++)
        {
            if ((faces & (1u << a)) == 0)
            {
                continue;
            }
            for (int b = a + 1; b < 6; b++)
            {
                if ((faces & (1u << b)) != 0)
                {
                    visibilityConnections |= static_cast<unsigned short>(1u << facePairIndex(a, b));
                }
            }
        }
    }
    visibilityReady = true;
    VisibilityCache& cache = visibilityCache();
    if (cache.size() < 65536)
    {
        cache[sectionVisibilityKey(posX, posY, posZ)] = std::make_pair(visibilityFaces, visibilityConnections);
    }
}

void WorldRenderer::invalidateVisibilityGraph(int i, int j, int k, int l, int i1, int j1)
{
    VisibilityCache& cache = visibilityCache();
    for (int x = i & ~15; x <= l; x += 16)
    {
        for (int y = j & ~15; y <= i1; y += 16)
        {
            for (int z = k & ~15; z <= j1; z += 16)
            {
                cache.erase(sectionVisibilityKey(x, y, z));
            }
        }
    }
}

void WorldRenderer::clearVisibilityGraphCache()
{
    visibilityCache().clear();
}

bool WorldRenderer::canSeeThrough(int fromFace, int toFace) const
{
    if (!visibilityReady || fromFace < 0 || fromFace >= 6 || toFace < 0 || toFace >= 6 || fromFace == toFace)
    {
        return false;
    }
    return (visibilityConnections & (1u << facePairIndex(fromFace, toFace))) != 0;
}

bool WorldRenderer::faceIsOpen(int face) const
{
    return visibilityReady && face >= 0 && face < 6 && ((visibilityFaces >> face) & 1u) != 0;
}

unsigned char WorldRenderer::openFacesAt(int x, int y, int z) const
{
    constexpr int Size = 16;
    constexpr int Volume = Size * Size * Size;

    // No graph yet.
    if (!visibilityReady || worldObj == nullptr || x < 0 || x >= Size || y < 0 || y >= Size || z < 0 || z >= Size)
    {
        return 0x3f;
    }

    // Direct chunk reads.
    Chunk* chunk = worldObj->getChunkFromChunkCoords(posX >> 4, posZ >> 4);
    if (chunk == nullptr || chunk->blocks == nullptr)
    {
        return 0x3f;
    }
    const int xShift = worldObj->xShift;
    const int heightShift = worldObj->heightShift;
    const int baseX = posX & 15;
    const int baseZ = posZ & 15;
    const auto opaqueAt = [this, chunk, xShift, heightShift, baseX, baseZ](int lx, int ly, int lz)
    {
        const int worldY = posY + ly;
        if (worldY < 0 || worldY >= worldObj->worldHeight)
        {
            return false;
        }
        const int id = chunk->blocks[static_cast<std::size_t>(((baseX + lx) << xShift) | ((baseZ + lz) << heightShift) | worldY)] & 0xff;
        return id > 0 && Block::opaqueCubeLookup[static_cast<std::size_t>(id)];
    };
    if (seedCacheX == x && seedCacheY == y && seedCacheZ == z)
    {
        return seedCacheFaces;
    }
    if (opaqueAt(x, y, z))
    {
        seedCacheX = x;
        seedCacheY = y;
        seedCacheZ = z;
        seedCacheFaces = 0;
        return 0;
    }

    bool visited[Volume] = {};
    int stack[Volume];
    int top = 0;
    unsigned char faces = 0;
    const int start = (y * Size + z) * Size + x;
    visited[start] = true;
    stack[top++] = start;
    while (top > 0)
    {
        const int cell = stack[--top];
        const int cz = (cell / Size) % Size;
        const int cy = cell / (Size * Size);
        const int cx = cell % Size;
        for (int face = 0; face < 6; face++)
        {
            const int nx = cx + FaceDX[face];
            const int ny = cy + FaceDY[face];
            const int nz = cz + FaceDZ[face];
            if (nx < 0 || nx >= Size || ny < 0 || ny >= Size || nz < 0 || nz >= Size)
            {
                faces |= static_cast<unsigned char>(1u << face);
                continue;
            }
            if (opaqueAt(nx, ny, nz))
            {
                continue;
            }
            const int next = (ny * Size + nz) * Size + nx;
            if (visited[next])
            {
                continue;
            }
            visited[next] = true;
            stack[top++] = next;
        }
    }
    seedCacheX = x;
    seedCacheY = y;
    seedCacheZ = z;
    seedCacheFaces = faces;
    return faces;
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


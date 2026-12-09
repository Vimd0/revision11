#pragma once

#include <vector>

namespace RevisionEngine::util
{
class AxisAlignedBB;
}

namespace RevisionEngine
{

class Entity;
class ICamera;
class RenderBlocks;
class Tessellator;
class TileEntity;
class World;

// Holds the compiled display lists and the visibility state of one 16x16x16 world section.
class WorldRenderer
{
public:
    World* worldObj;
    int posX;
    int posY;
    int posZ;
    int sizeWidth;
    int sizeHeight;
    int sizeDepth;
    int posXMinus;
    int posYMinus;
    int posZMinus;
    int posXClip;
    int posYClip;
    int posZClip;
    bool isInFrustum;
    bool isVisibleByCulling;
    bool visibilityReady;
    unsigned short visibilityConnections;
    unsigned char visibilityFaces;
    bool skipRenderPass[2];
    int posXPlus;
    int posYPlus;
    int posZPlus;
    float rendererRadius;
    bool needsUpdate;
    RevisionEngine::util::AxisAlignedBB* rendererBoundingBox;
    int chunkIndex;
    int neighbourIndex[6];
    bool isVisible;
    bool isWaitingOnOcclusionQuery;
    int glOcclusionQuery;
    bool isChunkLit;
    std::vector<TileEntity*> tileEntityRenderers;
    int bytesDrawn;

    WorldRenderer(World* world, std::vector<TileEntity*>* list, int i, int j, int k, int l, int i1);

    void setPosition(int i, int j, int k);
    void updateRenderer();
    float distanceToEntitySquared(Entity* entity);
    void setDontDraw();
    void stopRendering();
    int getGLCallListForPass(int i);
    void updateInFrustrum(ICamera* icamera);
    void computeVisibilityGraph();
    static void invalidateVisibilityGraph(int i, int j, int k, int l, int i1, int j1);
    static void clearVisibilityGraphCache();
    bool canSeeThrough(int fromFace, int toFace) const;
    bool faceIsOpen(int face) const;
    unsigned char openFacesAt(int x, int y, int z) const;
    void callOcclusionQueryList();
    bool skipAllRenderPasses();
    void markDirty();

    static int chunksUpdated;

private:
    void setupGLTranslation();
    static int facePairIndex(int a, int b);

    mutable int seedCacheX = -1;
    mutable int seedCacheY = -1;
    mutable int seedCacheZ = -1;
    mutable unsigned char seedCacheFaces = 0;

    int glRenderList;
    static Tessellator* tessellator;
    std::vector<TileEntity*>* tileEntities;
    bool isInitialized;
};

} // namespace RevisionEngine

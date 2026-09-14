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
    bool skipRenderPass[2];
    int posXPlus;
    int posYPlus;
    int posZPlus;
    float rendererRadius;
    bool needsUpdate;
    RevisionEngine::util::AxisAlignedBB* rendererBoundingBox;
    int chunkIndex;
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
    void callOcclusionQueryList();
    bool skipAllRenderPasses();
    void markDirty();

    static int chunksUpdated;

private:
    void setupGLTranslation();

    int glRenderList;
    static Tessellator* tessellator;
    std::vector<TileEntity*>* tileEntities;
    bool isInitialized;
};

} // namespace RevisionEngine

#pragma once

#include "platform/GLTypes.h"
#include "world/level/IWorldAccess.h"
#include "client/renderer/RenderList.h"

#include <array>
#include <string>
#include <vector>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine::util
{
class AxisAlignedBB;
class MovingObjectPosition;
class Vec3D;
}

namespace RevisionEngine
{

class Entity;
class EntityFX;
class EntityLiving;
class EntityPlayer;
class ICamera;
class ItemStack;
class RenderBlocks;
class RenderEngine;
class TileEntity;
class World;
class WorldRenderer;

// Draws the world: sky, clouds, chunks and entities. It also tracks the sections that need an update.
class RenderGlobal : public IWorldAccess
{
public:
    std::vector<TileEntity*> tileEntities;
    float damagePartialTime;
    int frustrumCheckOffset;

    RenderGlobal(client::Minecraft* minecraft, RevisionEngine::RenderEngine* renderengine);

    void changeWorld(World* world);
    void loadRenderers();
    int sortAndRender(EntityLiving* entityliving, int i, double d);
    void renderAllRenderLists(int i, double d);
    void updateClouds();
    void renderSky(float f);
    void renderClouds(float f);
    bool func_27307_a(double d, double d1, double d2, float f);
    void renderCloudsFancy(float f);
    bool updateRenderers(EntityLiving* entityliving, bool flag);
    void drawBlockBreaking(EntityPlayer* entityplayer, RevisionEngine::util::MovingObjectPosition* movingobjectposition, int i, ItemStack* itemstack, float f);
    void drawSelectionBox(EntityPlayer* entityplayer, RevisionEngine::util::MovingObjectPosition* movingobjectposition, int i, ItemStack* itemstack, float f);
    void markBlocksForUpdate(int i, int j, int k, int l, int i1, int j1);
    void markBlockAndNeighborsNeedsUpdate(int i, int j, int k) override;
    void markBlockRangeNeedsUpdate(int i, int j, int k, int l, int i1, int j1) override;
    void updateAllRenderers() override;
    void clipRenderersByFrustrum(ICamera* icamera, float f);
    void renderEntities(RevisionEngine::util::Vec3D* vec3d, ICamera* icamera, float f);
    void playRecord(const std::string& s, const std::string& displayName, int i, int j, int k) override;
    void playSound(const std::string& s, double d, double d1, double d2, float f, float f1) override;
    void spawnParticle(const std::string& s, double d, double d1, double d2, double d3, double d4, double d5) override;
    void spawnFootprint(double d, double d1, double d2, float yaw, float alpha) override;
    EntityFX* func_40193_b(const std::string& s, double d, double d1, double d2, double d3, double d4, double d5);
    void obtainEntitySkin(Entity* entity) override;
    void releaseEntitySkin(Entity* entity) override;
    void doNothingWithTileEntity(int i, int j, int k, TileEntity* tileentity) override;
    void takePicture(class EntityCamera* camera) override;
    void playAuxSFX(EntityPlayer* entityplayer, int i, int j, int k, int l, int i1) override;
    std::string getDebugInfoRenders();
    std::string getDebugInfoEntities();

private:
    void renderStars(float baseSize, float spread);
    void markRenderersForNewPosition(int i, int j, int k);
    void computeCullingVisibility(EntityLiving* viewer);
    void checkOcclusionQueryResult(int i, int j);
    int renderSortedRenderers(int i, int j, int k, double d);
    void drawOutlinedBoundingBox(const RevisionEngine::util::AxisAlignedBB& axisalignedbb);

    World* worldObj;
    RenderEngine* renderEngine;
    std::vector<WorldRenderer*> worldRenderersToUpdate;
    std::vector<WorldRenderer*> sortedWorldRenderers;
    std::vector<WorldRenderer*> worldRenderers;
    int renderChunksWide;
    int renderChunksTall;
    int renderChunksDeep;
    int glRenderListBase;
    client::Minecraft* mc;
    RenderBlocks* globalRenderBlocks;
    RevisionEngine::platform::GLIntBuffer glOcclusionQueryBase;
    bool occlusionEnabled;
    int cloudOffsetX;
    int starGLCallList;
    int betaStarGLCallList;
    int glSkyList;
    int glSkyList2;
    int glSkyPocketList;
    int minBlockX;
    int minBlockY;
    int minBlockZ;
    int maxBlockX;
    int maxBlockY;
    int maxBlockZ;
    int renderDistance;
    int renderEntitiesStartupCounter;
    int countEntitiesTotal;
    int countEntitiesRendered;
    int countEntitiesHidden;
    RevisionEngine::platform::GLIntBuffer occlusionResult;
    int renderersLoaded;
    int renderersBeingClipped;
    int renderersBeingOccluded;
    int renderersBeingRendered;
    int renderersSkippingRenderPass;
    int dummyRenderInt;
    int worldRenderersCheckIndex;
    std::vector<WorldRenderer*> glRenderLists;
    std::array<RenderList, 4> allRenderLists;
    double prevSortX;
    double prevSortY;
    double prevSortZ;

    struct CullStep
    {
        WorldRenderer* renderer;
        int entryFace;
        int steps;
    };
    std::vector<CullStep> cullQueue;
    std::vector<unsigned char> cullSeen;

    bool cullValid = false;
    bool cullRestricting = false;
    int cullSectionX = 0;
    int cullSectionY = 0;
    int cullSectionZ = 0;
    int cullingRevision = 0;
    int cullRevision = -1;
    void clearCullingRestriction();
};

} // namespace RevisionEngine


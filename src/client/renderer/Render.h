#pragma once

#include <string>

namespace RevisionEngine::util
{
class AxisAlignedBB;
}

namespace RevisionEngine
{

class Block;
class Entity;
class FontRenderer;
class ModelBase;
class RenderBlocks;
class RenderManager;
class World;

// Base renderer with the fire overlay, the shadow pass and the shared render-manager helpers.
class Render
{
public:
    Render();
    virtual ~Render() = default;

    virtual void doRender(Entity* entity, double d, double d1, double d2, float f, float f1) = 0;

    void setRenderManager(RenderManager* rendermanager);
    void doRenderShadowAndFire(Entity* entity, double d, double d1, double d2, float f, float f1);
    static void renderAABB(const RevisionEngine::util::AxisAlignedBB& axisalignedbb);

protected:
    void loadTexture(const std::string& s);
    bool loadDownloadableImageTexture(const std::string& s, const std::string* s1);
    FontRenderer* getFontRendererFromRenderManager();

    RenderManager* renderManager;
    ModelBase* modelBase;
    RenderBlocks* renderBlocks;
    float shadowSize;
    float shadowOpaque;

private:
    void renderEntityOnFire(Entity* entity, double d, double d1, double d2, float f);
    void renderEntityOnFirePocket(Entity* entity, double d, double d1, double d2);
    void renderShadow(Entity* entity, double d, double d1, double d2, float f, float f1);
    World* getWorldFromRenderManager();
    void renderShadowOnBlock(Block* block, double d, double d1, double d2, int i, int j, int k, float f, float f1, double d3, double d4, double d5);
};

} // namespace RevisionEngine


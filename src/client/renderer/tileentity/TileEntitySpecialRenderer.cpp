#include "client/renderer/tileentity/TileEntitySpecialRenderer.h"

#include "client/gui/FontRenderer.h"
#include "client/renderer/RenderEngine.h"
#include "client/renderer/tileentity/TileEntityRenderer.h"

namespace RevisionEngine
{

TileEntitySpecialRenderer::TileEntitySpecialRenderer() : tileEntityRenderer(nullptr)
{
}

void TileEntitySpecialRenderer::bindTextureByName(const std::string& s)
{
    RenderEngine* renderengine = tileEntityRenderer->renderEngine;
    if (renderengine != nullptr)
    {
        renderengine->bindTexture(renderengine->getTexture(s));
    }
}

void TileEntitySpecialRenderer::setTileEntityRenderer(TileEntityRenderer* tileentityrenderer)
{
    tileEntityRenderer = tileentityrenderer;
}

void TileEntitySpecialRenderer::func_31069_a(World* world)
{
    (void)world;
}

FontRenderer* TileEntitySpecialRenderer::getFontRenderer()
{
    return tileEntityRenderer->getFontRenderer();
}

} // namespace RevisionEngine


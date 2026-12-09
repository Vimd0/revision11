#include "client/renderer/ptexture/TextureFX.h"

#include "client/renderer/RenderEngine.h"

#include "platform/GL.h"

namespace RevisionEngine
{

TextureFX::TextureFX(int i) : imageData{}, iconIndex(i), anaglyphEnabled(false), textureId(0), tileSize(1), tileImage(0)
{
}

void TextureFX::onTick()
{
}

void TextureFX::bindImage(RenderEngine* renderengine)
{
    if (tileImage == 0)
    {
        renderengine->bindTexture(renderengine->getTexture("/terrain.png"));
    }
    else if (tileImage == 1)
    {
        renderengine->bindTexture(renderengine->getTexture("/gui/items.png"));
    }
}

} // namespace RevisionEngine

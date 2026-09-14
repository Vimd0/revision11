#include "renderer/TextureFX.h"

#include "renderer/RenderEngine.h"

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
        glBindTexture(3553, renderengine->getTexture("/terrain.png"));
    }
    else if (tileImage == 1)
    {
        glBindTexture(3553, renderengine->getTexture("/gui/items.png"));
    }
}

} // namespace RevisionEngine

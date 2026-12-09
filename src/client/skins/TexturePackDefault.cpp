#include "client/skins/TexturePackDefault.h"

#include "client/Minecraft.h"
#include "client/renderer/RenderEngine.h"

#include "platform/GL.h"

#include <memory>

namespace RevisionEngine
{

TexturePackDefault::TexturePackDefault() : texturePackName(-1), texturePackThumbnail()
{
    texturePackFileName = "Default";
    firstDescriptionLine = "The default look of Minecraft";
    std::shared_ptr<std::vector<unsigned char>> data = RevisionEngine::TexturePackBase::readResource("/pack.png");
    if (data != nullptr)
    {
        texturePackThumbnail = ImageData::load(data->data(), data->size());
    }
}

void TexturePackDefault::func_6484_b(client::Minecraft* minecraft)
{
    if (texturePackThumbnail != nullptr)
    {
        minecraft->renderEngine->deleteTexture(texturePackName);
    }
    closeTexturePackFile();
}

void TexturePackDefault::bindThumbnailTexture(client::Minecraft* minecraft)
{
    if (texturePackThumbnail != nullptr && texturePackName < 0)
    {
        texturePackName = minecraft->renderEngine->allocateAndSetupTexture(texturePackThumbnail);
    }
    if (texturePackThumbnail != nullptr)
    {
        minecraft->renderEngine->bindTexture(texturePackName);
    }
    else
    {
        minecraft->renderEngine->bindTexture(minecraft->renderEngine->getTexture("/gui/unknown_pack.png"));
    }
}

} // namespace RevisionEngine

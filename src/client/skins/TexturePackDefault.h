#pragma once

#include "util/ImageData.h"
#include "client/skins/TexturePackBase.h"

namespace RevisionEngine
{

// The built-in default texture pack.
class TexturePackDefault : public TexturePackBase
{
public:
    TexturePackDefault();

    void func_6484_b(client::Minecraft* minecraft) override;
    void bindThumbnailTexture(client::Minecraft* minecraft) override;

private:
    int texturePackName;
    std::shared_ptr<ImageData> texturePackThumbnail;
};

} // namespace RevisionEngine

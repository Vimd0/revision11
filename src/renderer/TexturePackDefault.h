#pragma once

#include "common/ImageData.h"
#include "renderer/TexturePackBase.h"

namespace RevisionEngine
{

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

#pragma once

#include "common/ImageData.h"
#include "renderer/TexturePackBase.h"
#include "common/ZipFile.h"

#include <filesystem>
#include <memory>
#include <string>

namespace RevisionEngine
{

class TexturePackCustom : public TexturePackBase
{
public:
    explicit TexturePackCustom(const std::filesystem::path& file);

    void func_6485_a(client::Minecraft* minecraft) override;
    void func_6484_b(client::Minecraft* minecraft) override;
    void bindThumbnailTexture(client::Minecraft* minecraft) override;
    void func_6482_a() override;
    void closeTexturePackFile() override;
    std::shared_ptr<std::vector<unsigned char>> getResourceAsStream(const std::string& s) override;

private:
    static std::string truncateString(const std::string& s);

    std::unique_ptr<ZipFile> texturePackZipFile;
    int texturePackName;
    std::shared_ptr<ImageData> texturePackThumbnail;
    std::string texturePackFile;
};

} // namespace RevisionEngine

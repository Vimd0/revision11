#pragma once

#include <memory>
#include <string>
#include <vector>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

// Base class for built-in and custom texture packs.
class TexturePackBase
{
public:
    std::string texturePackFileName;
    std::string firstDescriptionLine;
    std::string secondDescriptionLine;
    std::string texturePackID;

    TexturePackBase();
    virtual ~TexturePackBase() = default;

    TexturePackBase(const TexturePackBase&) = delete;
    TexturePackBase& operator=(const TexturePackBase&) = delete;

    virtual void func_6482_a();
    virtual void closeTexturePackFile();
    virtual void func_6485_a(client::Minecraft* minecraft);
    virtual void func_6484_b(client::Minecraft* minecraft);
    virtual void bindThumbnailTexture(client::Minecraft* minecraft);

    // (TexturePackBase.class).getResourceAsStream(s): returns the resource's
    // bytes from the resource root, or nullptr when absent.
    virtual std::shared_ptr<std::vector<unsigned char>> getResourceAsStream(const std::string& s);

    // Shared helper for reading a resource from the resource root.
    static std::shared_ptr<std::vector<unsigned char>> readResource(const std::string& resource);
};

} // namespace RevisionEngine

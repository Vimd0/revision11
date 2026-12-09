#include "client/skins/TexturePackBase.h"

#include "locale/StringTranslate.h"

#include <cstdio>
#include <iterator>

namespace RevisionEngine
{

TexturePackBase::TexturePackBase() : texturePackFileName(), firstDescriptionLine(), secondDescriptionLine(), texturePackID()
{
}

void TexturePackBase::func_6482_a()
{
}

void TexturePackBase::closeTexturePackFile()
{
}

void TexturePackBase::func_6485_a(client::Minecraft*)
{
}

void TexturePackBase::func_6484_b(client::Minecraft*)
{
}

void TexturePackBase::bindThumbnailTexture(client::Minecraft*)
{
}

std::shared_ptr<std::vector<unsigned char>> TexturePackBase::getResourceAsStream(const std::string& s)
{
    return readResource(s);
}

std::shared_ptr<std::vector<unsigned char>> TexturePackBase::readResource(const std::string& resource)
{
    const std::string path = StringTranslate::resourcePath(resource);
    std::FILE* file = std::fopen(path.c_str(), "rb");
    if (file == nullptr)
    {
        return nullptr;
    }
    std::fseek(file, 0, SEEK_END);
    const long length = std::ftell(file);
    std::fseek(file, 0, SEEK_SET);
    if (length < 0)
    {
        std::fclose(file);
        return nullptr;
    }
    std::shared_ptr<std::vector<unsigned char>> data = std::make_shared<std::vector<unsigned char>>(static_cast<std::size_t>(length));
    if (length > 0)
    {
        const std::size_t read = std::fread(data->data(), 1, static_cast<std::size_t>(length), file);
        if (read != static_cast<std::size_t>(length))
        {
            std::fclose(file);
            return nullptr;
        }
    }
    std::fclose(file);
    return data;
}

} // namespace RevisionEngine

#include "client/skins/TexturePackCustom.h"

#include "client/Minecraft.h"
#include "client/renderer/RenderEngine.h"
#include "locale/StringTranslate.h"

#include "platform/GL.h"

namespace RevisionEngine
{

TexturePackCustom::TexturePackCustom(const std::filesystem::path& file) : texturePackZipFile(), texturePackName(-1), texturePackThumbnail(), texturePackFile(file.string())
{
    texturePackFileName = file.filename().string();
}

std::string TexturePackCustom::truncateString(const std::string& s)
{
    if (s.length() > 34)
    {
        return s.substr(0, 34);
    }
    return s;
}

void TexturePackCustom::func_6485_a(client::Minecraft*)
{
    std::unique_ptr<ZipFile> zipfile = std::make_unique<ZipFile>(texturePackFile);
    if (!zipfile->isOpen())
    {
        return;
    }

    const ZipEntry* packTxt = zipfile->getEntry("pack.txt");
    if (packTxt != nullptr)
    {
        std::shared_ptr<std::vector<unsigned char>> data = zipfile->getInputStream(*packTxt);
        if (data != nullptr)
        {
            std::string text(data->begin(), data->end());
            std::size_t firstLine = text.find('\n');
            firstDescriptionLine = truncateString(text.substr(0, firstLine));
            std::size_t rest = firstLine == std::string::npos ? std::string::npos : firstLine + 1;
            std::size_t secondLine = rest == std::string::npos ? std::string::npos : text.find('\n', rest);
            secondDescriptionLine = truncateString(text.substr(rest, secondLine == std::string::npos ? std::string::npos : secondLine - rest));
        }
    }

    const ZipEntry* packPng = zipfile->getEntry("pack.png");
    if (packPng != nullptr)
    {
        std::shared_ptr<std::vector<unsigned char>> data = zipfile->getInputStream(*packPng);
        if (data != nullptr)
        {
            texturePackThumbnail = ImageData::load(data->data(), data->size());
        }
    }
}

void TexturePackCustom::func_6484_b(client::Minecraft* minecraft)
{
    if (texturePackThumbnail != nullptr)
    {
        minecraft->renderEngine->deleteTexture(texturePackName);
    }
    closeTexturePackFile();
}

void TexturePackCustom::bindThumbnailTexture(client::Minecraft* minecraft)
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

void TexturePackCustom::func_6482_a()
{
    texturePackZipFile = std::make_unique<ZipFile>(texturePackFile);
}

void TexturePackCustom::closeTexturePackFile()
{
    texturePackZipFile.reset();
}

std::shared_ptr<std::vector<unsigned char>> TexturePackCustom::getResourceAsStream(const std::string& s)
{
    if (texturePackZipFile != nullptr && texturePackZipFile->isOpen() && !s.empty())
    {
        const std::string name = s[0] == '/' ? s.substr(1) : s;
        const ZipEntry* zipentry = texturePackZipFile->getEntry(name);
        if (zipentry != nullptr)
        {
            return texturePackZipFile->getInputStream(*zipentry);
        }
    }
    return TexturePackBase::getResourceAsStream(s);
}

} // namespace RevisionEngine

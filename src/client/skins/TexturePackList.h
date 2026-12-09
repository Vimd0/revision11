#pragma once

#include "client/skins/TexturePackBase.h"
#include "client/skins/TexturePackCustom.h"
#include "client/skins/TexturePackDefault.h"

#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

// Finds texture packs and tracks the selected one.
class TexturePackList
{
public:
    TexturePackList(client::Minecraft* minecraft, const std::filesystem::path& file);

    bool setTexturePack(TexturePackBase* texturepackbase);
    void updateAvaliableTexturePacks();
    std::vector<TexturePackBase*> availableTexturePacks() const;

    // Directory packs are loaded from (Minecraft.getAppDir("texturepacks")).
    std::filesystem::path texturePackDirPath() const { return texturePackDir; }

    TexturePackBase* selectedTexturePack;

private:
    std::vector<TexturePackBase*> availableTexturePacks_;
    TexturePackDefault* defaultTexturePack;
    std::map<std::string, TexturePackCustom*> field_6538_d;
    client::Minecraft* mc;
    std::filesystem::path texturePackDir;
    std::string currentTexturePack;
};

} // namespace RevisionEngine

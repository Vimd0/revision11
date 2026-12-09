#include "client/skins/TexturePackList.h"

#include "client/Minecraft.h"
#include "client/GameSettings.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <system_error>

namespace RevisionEngine
{

namespace
{

std::string toLower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
    {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

std::int64_t fileLastModifiedMillis(const std::filesystem::path& path)
{
    std::error_code ec;
    const std::filesystem::file_time_type ft = std::filesystem::last_write_time(path, ec);
    if (ec)
    {
        return 0;
    }
    // std::filesystem::file_time_type::clock has no to_time_t on MSVC, so
    // convert via the system clock (portable across compilers).
    const auto sysTime = std::chrono::time_point_cast<std::chrono::system_clock::duration>( ft - std::filesystem::file_time_type::clock::now() + std::chrono::system_clock::now());
    return std::chrono::duration_cast<std::chrono::milliseconds>(sysTime.time_since_epoch()).count();
}

} // namespace

TexturePackList::TexturePackList(client::Minecraft* minecraft, const std::filesystem::path& file) : selectedTexturePack(nullptr), availableTexturePacks_(), defaultTexturePack(new TexturePackDefault()), field_6538_d(), mc(minecraft), texturePackDir(file / "texturepacks"), currentTexturePack()
{
    std::error_code ec;
    if (!std::filesystem::exists(texturePackDir, ec) || ec)
    {
        std::filesystem::create_directories(texturePackDir, ec);
    }
    currentTexturePack = minecraft->gameSettings->skin;
    updateAvaliableTexturePacks();
    selectedTexturePack->func_6482_a();
}

bool TexturePackList::setTexturePack(TexturePackBase* texturepackbase)
{
    if (texturepackbase == selectedTexturePack)
    {
        return false;
    }
    selectedTexturePack->closeTexturePackFile();
    currentTexturePack = texturepackbase->texturePackFileName;
    selectedTexturePack = texturepackbase;
    mc->gameSettings->skin = currentTexturePack;
    mc->gameSettings->saveOptions();
    selectedTexturePack->func_6482_a();
    return true;
}

void TexturePackList::updateAvaliableTexturePacks()
{
    std::vector<TexturePackBase*> arraylist;
    selectedTexturePack = nullptr;
    arraylist.push_back(defaultTexturePack);
    std::error_code ec;
    if (std::filesystem::exists(texturePackDir, ec) && !ec && std::filesystem::is_directory(texturePackDir, ec) && !ec)
    {
        std::filesystem::directory_iterator it(texturePackDir, ec);
        std::filesystem::directory_iterator end;
        for (; !ec && it != end; it.increment(ec))
        {
            const std::filesystem::directory_entry& entry = *it;
            const std::filesystem::path file = entry.path();
            if (!entry.is_regular_file(ec) || ec)
            {
                continue;
            }
            if (toLower(file.filename().string()).size() < 4 ||
                toLower(file.filename().string()).substr(toLower(file.filename().string()).size() - 4) != ".zip")
            {
                continue;
            }
            std::error_code sizeEc;
            const std::uintmax_t length = std::filesystem::file_size(file, sizeEc);
            const std::string s = file.filename().string() + ":" + std::to_string(length) + ":" + std::to_string(fileLastModifiedMillis(file));
            if (field_6538_d.find(s) == field_6538_d.end())
            {
                TexturePackCustom* texturepackcustom = new TexturePackCustom(file);
                texturepackcustom->texturePackID = s;
                field_6538_d[s] = texturepackcustom;
                texturepackcustom->func_6485_a(mc);
            }
            TexturePackBase* texturepackbase1 = field_6538_d[s];
            if (texturepackbase1->texturePackFileName == currentTexturePack)
            {
                selectedTexturePack = texturepackbase1;
            }
            arraylist.push_back(texturepackbase1);
        }
    }
    if (selectedTexturePack == nullptr)
    {
        selectedTexturePack = defaultTexturePack;
    }

    std::vector<TexturePackBase*> kept = arraylist;
    std::vector<TexturePackBase*> stale;
    for (TexturePackBase* texturepackbase : availableTexturePacks_)
    {
        if (std::find(kept.begin(), kept.end(), texturepackbase) == kept.end())
        {
            stale.push_back(texturepackbase);
        }
    }
    for (TexturePackBase* texturepackbase : stale)
    {
        texturepackbase->func_6484_b(mc);
        field_6538_d.erase(texturepackbase->texturePackID);
    }
    availableTexturePacks_ = std::move(arraylist);
}

std::vector<TexturePackBase*> TexturePackList::availableTexturePacks() const
{
    return availableTexturePacks_;
}

} // namespace RevisionEngine

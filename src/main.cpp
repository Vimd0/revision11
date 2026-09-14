#include "client/Minecraft.h"
#include "world/BiomeGenBase.h"
#include "block/Block.h"
#include "entity/EnumCreatureType.h"
#include "entity/Entity.h"
#include "entity/EntityFireball.h"
#include "entity/EntityPlayer.h"
#include "item/Item.h"
#include "common/StringTranslate.h"
#include "world/World.h"
#include "util/GameSettings.h"
#include "util/KeyBinding.h"

#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <exception>
#include <filesystem>
#include <string>

#ifndef _WIN32
#error "main.cpp is a Windows entry point"
#endif
#include <windows.h>

using RevisionEngine::client::Minecraft;

namespace
{

std::string findResourceRoot(const char* argv0)
{
    std::filesystem::path dir = std::filesystem::absolute(argv0).parent_path();
    for (int i = 0; i < 8; ++i)
    {
        const std::filesystem::path candidate = dir / "resource";
        if (std::filesystem::is_directory(candidate))
        {
            return candidate.string();
        }
        if (dir == dir.parent_path())
        {
            break;
        }
        dir = dir.parent_path();
    }
    return "resource";
}

int runGame([[maybe_unused]] int argc, char* argv[])
{
    RevisionEngine::StringTranslate::setResourceRoot(findResourceRoot(argv[0]));

    RevisionEngine::Block::initializeBlocks();
    RevisionEngine::Item::initializeItems();
    RevisionEngine::BiomeGenBase::initializeBiomes();
    RevisionEngine::EnumCreatureType::initializeTypes();

    Minecraft mc;
    if (!mc.init(854, 480, "Revision11"))
    {
        std::fprintf(stderr, "Failed to initialize the engine.\n");
        return 1;
    }

    {
        char wbuf[512] = {};
        if (GetEnvironmentVariableA("REV11_PLAY_WORLD", wbuf, sizeof(wbuf)) > 0 && wbuf[0] != '\0')
        {
            mc.startWorld(wbuf, wbuf, nullptr);
        }
    }

    unsigned long long frameCount = 0;
    const bool walkMode = []()
    {
        char wbuf[64] = {};
        return GetEnvironmentVariableA("REV11_WALK", wbuf, sizeof(wbuf)) > 0 && wbuf[0] == '1';
    }

();

    const DWORD exitAfterMs = []()
    {
        char buf[32] = {};
        if (GetEnvironmentVariableA("REV11_EXIT_MS", buf, sizeof(buf)) > 0)
        {
            return static_cast<DWORD>(std::strtoul(buf, nullptr, 10));
        }
        return static_cast<DWORD>(0u);
    }
();
    const DWORD startMs = GetTickCount();
    while (mc.running())
    {
        if (walkMode && mc.thePlayer != nullptr && mc.gameSettings != nullptr && mc.gameSettings->keyBindForward != nullptr)
        {
            mc.gameSettings->keyBindForward->pressed = true;
        }
        if (!mc.tick())
        {
            break;
        }
        mc.render(mc.getRenderPartialTicks());
        ++frameCount;
        if (exitAfterMs != 0 && GetTickCount() - startMs >= exitAfterMs)
        {
            break;
        }
    }
    mc.stop();
    std::printf("Exited cleanly after %llu frames.\n", frameCount);
    return 0;
}

int guardedRun(int argc, char* argv[])
{
    try
    {
        return runGame(argc, argv);
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "=== C++ EXCEPTION === what(): %s\n", e.what());
        return 2;
    }
    catch (...)
    {
        std::fprintf(stderr, "=== C++ EXCEPTION === (non-std exception)\n");
        return 2;
    }
}

} // namespace

int main(int argc, char* argv[])
{
    return guardedRun(argc, argv);
}
#include "client/Minecraft.h"
#include "block/Block.h"
#include "entity/EnumCreatureType.h"
#include "item/Item.h"
#include "world/BiomeGenBase.h"
#include "common/StringTranslate.h"
#include "platform/AppPlatform.h"
#include "client/TouchInputHarness.h"

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#elif defined(__linux__) || defined(__ANDROID__)
#include <execinfo.h>
#elif defined(__APPLE__)
#include <execinfo.h>
#include <mach-o/dyld.h>
#endif

using RevisionEngine::client::Minecraft;

namespace
{

bool isProjectRoot(const std::filesystem::path& dir)
{
    std::error_code ec;
    return std::filesystem::is_directory(dir / "src", ec) && std::filesystem::is_directory(dir / "platform", ec);
}

std::string findResourceRoot(const char* argv0)
{
    const std::filesystem::path exeDir = std::filesystem::absolute(argv0).parent_path();

    // The bundled "resource" folder ships next to the executable.
    {
        const std::filesystem::path candidate = exeDir / "resource";
        if (std::filesystem::is_directory(candidate))
        {
            return candidate.string();
        }
    }

    for (std::filesystem::path dir = exeDir;;)
    {
        const std::filesystem::path parent = dir.parent_path();
        if (parent == dir || parent.empty())
        {
            break;
        }
        dir = parent;

        const std::filesystem::path candidate = dir / "resource";
        if (std::filesystem::is_directory(candidate))
        {
            return candidate.string();
        }
        if (isProjectRoot(dir))
        {
            break;
        }
    }

    // Returning an empty string signals "not found": the caller shows a native error dialog and exits.
    return std::string();
}

int runGame([[maybe_unused]] int argc, char* argv[])
{
    std::vector<std::string> resourceRoots;

    const std::string bundledRoot = findResourceRoot(argv[0]);
    if (bundledRoot.empty())
    {
        RevisionEngine::platform::showErrorDialog("Revision11", "The required bundled resources were either removed or are missing.\n\n" "The \"resource\" folder could not be found next to the executable.\n\n" "Please restore the bundled resource folder (reinstall Revision11 from a trusted copy) and try again.");
        return 1;
    }
    resourceRoots.push_back(bundledRoot);

    const std::filesystem::path gameResources = RevisionEngine::platform::gameResourcesDir();
    if (!std::filesystem::is_directory(gameResources))
    {
        RevisionEngine::platform::showErrorDialog("Revision11", "Resource folder is missing.\n\n" "The game assets folder could not be found or created:\n    " + gameResources.string() + "\n\n" "Did you follow the obtaining resources steps to get the required game assets?");
        return 1;
    }
    resourceRoots.push_back(gameResources.string());

    RevisionEngine::StringTranslate::setResourceRoots(resourceRoots);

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

    unsigned long long frameCount = 0;
    while (mc.running())
    {
        if (!mc.tick())
        {
            break;
        }
        mc.render(mc.getRenderPartialTicks());
        ++frameCount;
    }
    mc.stop();
    std::printf("Exited cleanly after %llu frames.\n", frameCount);
    return 0;
}

void printStackTrace()
{
#ifdef _WIN32
    using SymInitFn = BOOL(WINAPI*)(HANDLE, LPCSTR, BOOL);
    using SymFromAddrFn = BOOL(WINAPI*)(HANDLE, DWORD64, DWORD64*, void*);
    using SymCleanupFn = BOOL(WINAPI*)(HANDLE);
    struct TmpSymbolInfo
    {
        ULONG SizeOfStruct;
        ULONG MaxNameLen;
        ULONG64 Reserved;
        ULONG64 Index;
        ULONG64 Size;
        ULONG64 ModBase;
        ULONG Flags;
        ULONG64 Value;
        ULONG64 Address;
        ULONG Register;
        ULONG Scope;
        ULONG Tag;
        ULONG NameLen;
        CHAR Name[1];
    };
    HMODULE dbg = LoadLibraryA("dbghelp.dll");
    if (dbg == nullptr)
    {
        std::fprintf(stderr, "  (dbghelp.dll unavailable)\n");
        return;
    }
    auto symSetOptions = reinterpret_cast<DWORD(WINAPI*)(DWORD)>(GetProcAddress(dbg, "SymSetOptions"));
    auto symInit = reinterpret_cast<SymInitFn>(GetProcAddress(dbg, "SymInitialize"));
    auto symLoadModule = reinterpret_cast<DWORD64(WINAPI*)(HANDLE, HANDLE, LPCSTR, PCSTR, DWORD64, DWORD, void*, DWORD)>(GetProcAddress(dbg, "SymLoadModule64"));
    auto symFromAddr = reinterpret_cast<SymFromAddrFn>(GetProcAddress(dbg, "SymFromAddr"));
    auto symCleanup = reinterpret_cast<SymCleanupFn>(GetProcAddress(dbg, "SymCleanup"));
    void* frames[64] = {};
    const USHORT n = RtlCaptureStackBackTrace(0, 64, frames, nullptr);
    HANDLE h = GetCurrentProcess();
    bool ready = symSetOptions != nullptr && symInit != nullptr && symFromAddr != nullptr && symLoadModule != nullptr;
    if (ready)
    {
        symSetOptions(0x00000002 | 0x00000004 | 0x00000010 | 0x00000200 | 0x00000008);
        if (symInit(h, nullptr, TRUE))
        {
            char exePath[MAX_PATH] = {};
            if (GetModuleFileNameA(nullptr, exePath, MAX_PATH) != 0)
            {
                symLoadModule(h, nullptr, exePath, nullptr,
                    static_cast<DWORD64>(reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr))), 0, nullptr, 0);
            }
        }
        else
        {
            ready = false;
        }
    }
    if (ready)
    {
        char* nameBuf = static_cast<char*>(malloc(sizeof(TmpSymbolInfo) + 1024));
        if (nameBuf != nullptr)
        {
            for (USHORT i = 0; i < n; ++i)
            {
                HMODULE mod = nullptr;
                GetModuleHandleExA(0x00000004 | 0x00000002, reinterpret_cast<LPCSTR>(frames[i]), &mod);
                const DWORD64 off = reinterpret_cast<DWORD64>(frames[i]) - static_cast<DWORD64>(reinterpret_cast<uintptr_t>(mod));
                TmpSymbolInfo* sym = reinterpret_cast<TmpSymbolInfo*>(nameBuf);
                sym->SizeOfStruct = sizeof(TmpSymbolInfo);
                sym->MaxNameLen = 1023;
                DWORD64 disp = 0;
                if (symFromAddr(h, reinterpret_cast<DWORD64>(frames[i]), &disp, sym) && sym->Name[0] != '\0')
                {
                    std::fprintf(stderr, "  #%u %s+0x%llx (mod+0x%llx)\n", i, sym->Name, (unsigned long long)disp, (unsigned long long)off);
                }
                else
                {
                    std::fprintf(stderr, "  #%u <unresolved> mod+0x%llx\n", i, (unsigned long long)off);
                }
            }
            free(nameBuf);
        }
        if (symCleanup != nullptr)
        {
            symCleanup(h);
        }
    }
#elif defined(__linux__) || defined(__APPLE__) || defined(__ANDROID__)
    void* frames[64] = {};
    const int n = backtrace(frames, 64);
    if (n <= 0)
    {
        std::fprintf(stderr, "  (backtrace unavailable)\n");
        return;
    }
    backtrace_symbols_fd(frames, n, 2);
#else
    std::fprintf(stderr, "  (stack traces are not supported on this platform)\n");
#endif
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
        printStackTrace();
        return 2;
    }
    catch (...)
    {
        std::fprintf(stderr, "=== C++ EXCEPTION === (non-std exception)\n");
        printStackTrace();
        return 2;
    }
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc > 1 && std::string(argv[1]) == "--touch-harness")
    {
        return RevisionEngine::client::TouchInputHarness::run();
    }
    return guardedRun(argc, argv);
}
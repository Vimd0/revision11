#include "client/Minecraft.h"
#include "world/level/block/Block.h"
#include "world/entity/EnumCreatureType.h"
#include "world/item/Item.h"
#include "world/level/biome/BiomeGenBase.h"
#include "locale/StringTranslate.h"
#include "platform/AppPlatform.h"
#include "client/player/input/touchscreen/TouchInputHarness.h"

#if defined(__ANDROID__)
#include "AndroidNative.h"

#include <dlfcn.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
#include <unwind.h>
#endif

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <thread>
#include <exception>
#include <filesystem>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#elif defined(__linux__) && !defined(__ANDROID__)
#include <execinfo.h>
#elif defined(__APPLE__)
#include <execinfo.h>
#include <mach-o/dyld.h>
#endif

#include "util/WorldPreloadState.h"

using RevisionEngine::client::Minecraft;

namespace
{

#if defined(__ANDROID__)
// Bumped by runGame's frame loop and read by the hang watchdog defined further
// down; it is declared here because runGame comes first in this file.
std::atomic<unsigned long long> frameHeartbeat{0};
void startHangWatchdog();
#endif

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

#if defined(__ANDROID__)
// The player-supplied game assets (terrain, fonts, sounds) are recognizable by
// the files the renderer loads first. A folder that only holds the bundled
// menu resources is incomplete and would crash the engine during startup.
bool isCompleteGameAssetRoot(const std::filesystem::path& dir)
{
    std::error_code ec;
    return std::filesystem::is_directory(dir, ec) &&
        std::filesystem::is_regular_file(dir / "terrain.png", ec) &&
        std::filesystem::is_regular_file(dir / "font" / "default.png", ec);
}
#endif

int runGame([[maybe_unused]] int argc, char* argv[])
{
    std::vector<std::string> resourceRoots;

#if defined(__ANDROID__)
    // The APK carries the menu/language resources as an asset tree; the platform
    // unpacks it into app-private storage so the filesystem-based loaders can
    // read it. It is unpacked beside, never into, the AppData resource folder,
    // so an extracted tree can never make missing game assets look present.
    const std::filesystem::path bundledResources = RevisionEngine::platform::android::ensureBundledResources();
    if (bundledResources.empty())
    {
        RevisionEngine::platform::showErrorDialog("Revision11", "The required bundled resources were either removed or are missing.\n\n" "The \"resource\" folder stored inside the APK could not be unpacked into:\n    " + RevisionEngine::platform::android::internalFilesDir().string() + "\n\n" "Please reinstall Revision11 from a trusted copy and try again.");
        RevisionEngine::platform::android::terminateApplication(1);
    }
    resourceRoots.push_back(bundledResources.string());
#else
    const std::string bundledRoot = findResourceRoot(argv[0]);
    if (bundledRoot.empty())
    {
        RevisionEngine::platform::showErrorDialog("Revision11", "The required bundled resources were either removed or are missing.\n\n" "The \"resource\" folder could not be found next to the executable.\n\n" "Please restore the bundled resource folder (reinstall Revision11 from a trusted copy) and try again.");
        return 1;
    }
    resourceRoots.push_back(bundledRoot);
#endif

    const std::filesystem::path gameResources = RevisionEngine::platform::gameResourcesDir();
#if defined(__ANDROID__)
    // AppData resource folder first, then the private files folder (reachable
    // with `adb push` on debuggable builds). The player may provide the assets in either place.
    std::vector<std::filesystem::path> assetCandidates{gameResources};
    const std::filesystem::path internalResources = RevisionEngine::platform::android::internalFilesDir() / "resource";
    if (internalResources != gameResources)
    {
        assetCandidates.push_back(internalResources);
    }

    std::filesystem::path gameAssetRoot;
    for (const std::filesystem::path& candidate : assetCandidates)
    {
        if (isCompleteGameAssetRoot(candidate))
        {
            gameAssetRoot = candidate;
            break;
        }
    }
    if (gameAssetRoot.empty())
    {
        RevisionEngine::platform::showErrorDialog("Revision11", "Resource folder is missing.\n\n" "The game assets folder could not be found or is incomplete:\n    " + gameResources.string() + "\n\n" "Copy the full \"resource\" folder (the one that contains terrain.png and font/) into:\n    " + RevisionEngine::platform::appDataDir().string() + "\n\n" "On a computer that folder is Android/data/com.vimdo.revision11/files.");
        RevisionEngine::platform::android::terminateApplication(1);
    }
    resourceRoots.push_back(gameAssetRoot.string());
#else
    if (!std::filesystem::is_directory(gameResources))
    {
        RevisionEngine::platform::showErrorDialog("Revision11", "Resource folder is missing.\n\n" "The game assets folder could not be found or created:\n    " + gameResources.string() + "\n\n" "Did you follow the obtaining resources steps to get the required game assets?");
        return 1;
    }
    resourceRoots.push_back(gameResources.string());
#endif

    RevisionEngine::StringTranslate::setResourceRoots(resourceRoots);

    RevisionEngine::Block::initializeBlocks();
    RevisionEngine::Item::initializeItems();
    RevisionEngine::BiomeGenBase::initializeBiomes();
    RevisionEngine::EnumCreatureType::initializeTypes();

    Minecraft mc;
    if (!mc.init(854, 480, "Revision11"))
    {
        std::fprintf(stderr, "Failed to initialize the engine.\n");
#if defined(__ANDROID__)
        RevisionEngine::platform::showErrorDialog("Revision11", "Revision11 could not start its renderer.\n\n" "The game assets are incomplete or this device did not provide a usable OpenGL ES 1.1 context. Check the resource folder that contains terrain.png and font/, then launch the game again.");
        RevisionEngine::platform::android::terminateApplication(1);
#endif
        return 1;
    }

    unsigned long long frameCount = 0;
    auto lastHeartbeat = std::chrono::steady_clock::now();
    while (mc.running())
    {
        if (!mc.tick())
        {
            break;
        }
        mc.render(mc.getRenderPartialTicks());
        ++frameCount;
#if defined(__ANDROID__)
        // Feeds the hang watchdog above; a stalled value is what makes it dump.
        frameHeartbeat.fetch_add(1, std::memory_order_relaxed);
#endif
        // Logcat-visible heartbeat. If a device freezes, the last [loop] line
        // and the [world] milestone before it say which phase stopped.
        const auto now = std::chrono::steady_clock::now();
        if (now - lastHeartbeat >= std::chrono::seconds(5))
        {
            lastHeartbeat = now;
            RevisionEngine::platform::logMessage("[loop] alive frames=%llu\n", frameCount);
        }
    }
    mc.stop();
    REV11_LOG_DEBUG("Exited cleanly after %llu frames.\n", frameCount);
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
#elif (defined(__linux__) && !defined(__ANDROID__)) || defined(__APPLE__)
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

#if defined(__ANDROID__)
// Native crash log.
char crashLogPath[512] = {};
char crashAlternateStack[64 * 1024] = {};
constexpr int kCrashMaxFrames = 64;
constexpr int kCrashSkipFrames = 2;

char* crashAppendText(char* out, const char* text)
{
    while (*text != '\0')
    {
        *out++ = *text++;
    }
    return out;
}

char* crashAppendUnsigned(char* out, unsigned long long value)
{
    char digits[20];
    int count = 0;
    do
    {
        digits[count++] = static_cast<char>('0' + (value % 10));
        value /= 10;
    } while (value != 0);
    while (count > 0)
    {
        *out++ = digits[--count];
    }
    return out;
}

char* crashAppendHex(char* out, unsigned long long value)
{
    static const char digits[] = "0123456789abcdef";
    *out++ = '0';
    *out++ = 'x';
    for (int shift = 60; shift >= 0; shift -= 4)
    {
        *out++ = digits[(value >> shift) & 0xf];
    }
    return out;
}

void crashWrite(int fd, const char* text)
{
    char buffer[384];
    const char* end = crashAppendText(buffer, text);
    ::write(fd, buffer, static_cast<std::size_t>(end - buffer));
}

struct CrashUnwindState
{
    int fd;
    int frames;
    int skip;
};

_Unwind_Reason_Code crashUnwindFrame(_Unwind_Context* context, void* argument)
{
    CrashUnwindState* state = static_cast<CrashUnwindState*>(argument);
    const std::uintptr_t pc = static_cast<std::uintptr_t>(_Unwind_GetIP(context));
    if (pc == 0)
    {
        return _URC_END_OF_STACK;
    }
    // The first frames belong to this handler's own unwinder plumbing.
    if (state->skip > 0)
    {
        --state->skip;
        return _URC_NO_REASON;
    }
    char line[384];
    char* end = crashAppendText(line, "  #");
    end = crashAppendUnsigned(end, static_cast<unsigned long long>(state->frames));
    end = crashAppendText(end, " ");
    end = crashAppendHex(end, static_cast<unsigned long long>(pc));
    Dl_info info;
    if (::dladdr(reinterpret_cast<void*>(pc), &info) != 0 && info.dli_fname != nullptr)
    {
        const char* module = std::strrchr(info.dli_fname, '/');
        module = module != nullptr ? module + 1 : info.dli_fname;
        const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(info.dli_fbase);
        end = crashAppendText(end, " ");
        end = crashAppendText(end, module);
        end = crashAppendText(end, "+");
        end = crashAppendHex(end, static_cast<unsigned long long>(pc - base));
        if (info.dli_sname != nullptr)
        {
            end = crashAppendText(end, " ");
            end = crashAppendText(end, info.dli_sname);
        }
    }
    end = crashAppendText(end, "\n");
    ::write(state->fd, line, static_cast<std::size_t>(end - line));
    ++state->frames;
    return state->frames >= kCrashMaxFrames ? _URC_END_OF_STACK : _URC_NO_REASON;
}

void crashHandler(int signalNumber, siginfo_t* info, void* context)
{
    (void)context;
    const int fd = ::open(crashLogPath, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0666);
    if (fd >= 0)
    {
        const char* name = "SIGUNKNOWN";
        bool hasAddress = false;
        switch (signalNumber)
        {
        case SIGSEGV: name = "SIGSEGV"; hasAddress = true; break;
        case SIGBUS: name = "SIGBUS"; hasAddress = true; break;
        case SIGILL: name = "SIGILL"; hasAddress = true; break;
        case SIGFPE: name = "SIGFPE"; hasAddress = true; break;
        case SIGABRT: name = "SIGABRT"; break;
        default: break;
        }
        char header[192];
        char* end = crashAppendText(header, "=== NATIVE CRASH === ");
        end = crashAppendText(end, name);
        end = crashAppendText(end, " (signal ");
        end = crashAppendUnsigned(end, static_cast<unsigned long long>(signalNumber));
        end = crashAppendText(end, ")");
        if (hasAddress && info != nullptr)
        {
            end = crashAppendText(end, " fault address ");
            end = crashAppendHex(end, reinterpret_cast<std::uintptr_t>(info->si_addr));
        }
        end = crashAppendText(end, "\n");
        ::write(fd, header, static_cast<std::size_t>(end - header));

        CrashUnwindState state{fd, 0, kCrashSkipFrames};
        _Unwind_Backtrace(crashUnwindFrame, &state);
        if (state.frames == 0)
        {
            crashWrite(fd, "  (the unwinder produced no frames)\n");
        }
        crashWrite(fd, "=== END NATIVE CRASH ===\n");
        ::close(fd);
    }
    // Put the default disposition back before re-raising, so the fault is not
    // swallowed a second time and Android's debuggerd still writes a tombstone.
    ::signal(signalNumber, SIG_DFL);
    ::raise(signalNumber);
}

void installCrashHandler()
{
    const std::string pathText = (RevisionEngine::platform::appDataDir() / "revision11.log").string();
    if (pathText.empty() || pathText.size() + 1 > sizeof(crashLogPath))
    {
        return;
    }
    std::memcpy(crashLogPath, pathText.c_str(), pathText.size() + 1);

    // Start this launch's file empty, exactly like the first logMessage does,
    // so a fault before any engine line cannot append to a previous session.
    std::error_code ec;
    std::filesystem::remove(pathText, ec);

    // A stack overflow leaves no room to run a handler on the faulting stack;
    // the alternate stack keeps that case diagnosable too.
    stack_t alternateStack = {};
    alternateStack.ss_sp = crashAlternateStack;
    alternateStack.ss_size = sizeof(crashAlternateStack);
    alternateStack.ss_flags = 0;
    ::sigaltstack(&alternateStack, nullptr);

    struct sigaction action = {};
    action.sa_sigaction = crashHandler;
    // SA_RESETHAND is the safety net: if the handler itself faults, the second
    // signal takes the default action instead of looping inside the handler.
    action.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_RESETHAND;
    ::sigemptyset(&action.sa_mask);
    const int handled[] = {SIGSEGV, SIGABRT, SIGBUS, SIGILL, SIGFPE};
    for (int signalNumber : handled)
    {
        ::sigaction(signalNumber, &action, nullptr);
    }

    // Started last: it needs the alternate stack above and the log path.
    startHangWatchdog();
}

// Hang watchdog.
std::atomic<bool> hangWatchdogRunning{false};
std::atomic<unsigned long long> hangDumpsWritten{0};
pthread_t mainGameThread{};
int mainGameThreadId = 0;
constexpr int kHangQuietSeconds = 20;
constexpr int kHangMaxDumps = 3;

void hangDumpHandler(int, siginfo_t*, void*)
{
    // Bumped even if the write below fails: the watchdog only needs to know
    // whether the poked thread entered this handler at all.
    hangDumpsWritten.fetch_add(1, std::memory_order_relaxed);
    const int fd = ::open(crashLogPath, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0666);
    if (fd < 0)
    {
        return;
    }
    char header[192];
    char* end = crashAppendText(header, "=== MAIN THREAD STUCK === no game frame for ~");
    end = crashAppendUnsigned(end, static_cast<unsigned long long>(kHangQuietSeconds));
    end = crashAppendText(end, " s, heartbeat=");
    end = crashAppendUnsigned(end, frameHeartbeat.load(std::memory_order_relaxed));
    end = crashAppendText(end, "\n");
    ::write(fd, header, static_cast<std::size_t>(end - header));

    CrashUnwindState state{fd, 0, 1};
    _Unwind_Backtrace(crashUnwindFrame, &state);
    if (state.frames == 0)
    {
        crashWrite(fd, "  (the unwinder produced no frames)\n");
    }
    crashWrite(fd, "=== END MAIN THREAD STUCK ===\n");
    ::close(fd);
}

// Runs on the watchdog thread, so it may use the ordinary library: it is not a
// signal handler. Called only when the poked thread never entered its handler,
// which means it is parked in the kernel or has SIGUSR1 masked; the kernel's own
// view of the thread then points at the call that never returns.
void writeHangFallback(unsigned long long heartbeat, int killResult)
{
    std::ofstream log(crashLogPath, std::ios::app);
    if (!log)
    {
        return;
    }
    log << "=== MAIN THREAD DID NOT TAKE THE SIGNAL === heartbeat=" << heartbeat
        << " tid=" << mainGameThreadId << " kill=" << killResult << "\n";
    const char* leaves[] = {"stat", "wchan", "syscall", "stack"};
    const char* labels[] = {"state", "waiting in", "syscall", "kernel stack"};
    for (int i = 0; i < 4; ++i)
    {
        char path[128] = {};
        std::snprintf(path, sizeof(path), "/proc/self/task/%d/%s", mainGameThreadId, leaves[i]);
        std::ifstream in(path);
        std::string line;
        log << "  " << labels[i] << ": ";
        if (std::getline(in, line) && !line.empty())
        {
            log << line;
        }
        else
        {
            log << "(unreadable)";
        }
        log << "\n";
    }
    log << "=== END MAIN THREAD DID NOT TAKE THE SIGNAL ===\n";
}

void hangWatchdogBody()
{
    unsigned long long lastSeen = frameHeartbeat.load(std::memory_order_relaxed);
    int quietSeconds = 0;
    int dumps = 0;
    while (hangWatchdogRunning.load())
    {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        if (RevisionEngine::util::worldPreloadActive.load(std::memory_order_relaxed))
        {
            // Preloading is long on a phone but it is progress, so it must not
            // consume one of the three dumps.
            lastSeen = frameHeartbeat.load(std::memory_order_relaxed);
            quietSeconds = 0;
            continue;
        }
        const unsigned long long now = frameHeartbeat.load(std::memory_order_relaxed);
        if (now != lastSeen)
        {
            lastSeen = now;
            quietSeconds = 0;
            dumps = 0;
            continue;
        }
        quietSeconds += 2;
        // Three dumps per stall episode, spaced apart, are enough to show
        // whether the main thread is parked in the same place every time.
        if (quietSeconds >= kHangQuietSeconds && dumps < kHangMaxDumps)
        {
            ++dumps;
            quietSeconds = 0;
            const unsigned long long written = hangDumpsWritten.load(std::memory_order_relaxed);
            const int killResult = ::pthread_kill(mainGameThread, SIGUSR1);
            std::this_thread::sleep_for(std::chrono::seconds(2));
            if (hangDumpsWritten.load(std::memory_order_relaxed) == written)
            {
                // The directed signal never landed, which means that thread has
                // it masked. ITIMER_PROF is charged to whichever thread burns
                // the CPU, so it reaches a spinning thread that ignores signals aimed at it directly.
                struct itimerval timer = {};
                timer.it_value.tv_usec = 20000;
                ::setitimer(ITIMER_PROF, &timer, nullptr);
                std::this_thread::sleep_for(std::chrono::seconds(2));
                struct itimerval disarm = {};
                ::setitimer(ITIMER_PROF, &disarm, nullptr);
            }
            if (hangDumpsWritten.load(std::memory_order_relaxed) == written)
            {
                writeHangFallback(now, killResult);
            }
        }
    }
}

void startHangWatchdog()
{
    mainGameThread = ::pthread_self();
    mainGameThreadId = ::pthread_gettid_np(mainGameThread);
    struct sigaction action = {};
    action.sa_sigaction = hangDumpHandler;
    // SA_ONSTACK matters here too: a stack-overflow hang has no room left on the
    // main thread's own stack.
    action.sa_flags = SA_SIGINFO | SA_ONSTACK;
    ::sigemptyset(&action.sa_mask);
    ::sigaction(SIGUSR1, &action, nullptr);
    // SIGPROF is the fallback vector, armed through ITIMER_PROF by the watchdog.
    ::sigaction(SIGPROF, &action, nullptr);

    // This thread can start with signals masked, which is exactly what made the
    // first freeze dump nothing; unblock both vectors so a poke is delivered.
    sigset_t toUnblock = {};
    ::sigemptyset(&toUnblock);
    ::sigaddset(&toUnblock, SIGUSR1);
    ::sigaddset(&toUnblock, SIGPROF);
    ::pthread_sigmask(SIG_UNBLOCK, &toUnblock, nullptr);
    hangWatchdogRunning.store(true);
    std::thread(hangWatchdogBody).detach();
}
#endif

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
#if defined(__ANDROID__)
        RevisionEngine::platform::showErrorDialog("Revision11", std::string("Revision11 stopped because of an unexpected error.\n\n") + e.what());
        RevisionEngine::platform::android::terminateApplication(2);
#endif
        return 2;
    }
    catch (...)
    {
        std::fprintf(stderr, "=== C++ EXCEPTION === (non-std exception)\n");
        printStackTrace();
#if defined(__ANDROID__)
        RevisionEngine::platform::showErrorDialog("Revision11", "Revision11 stopped because of an unexpected error.");
        RevisionEngine::platform::android::terminateApplication(2);
#endif
        return 2;
    }
}

} // namespace

#if defined(__ANDROID__)
extern "C" int SDL_main(int argc, char* argv[])
#else
int main(int argc, char* argv[])
#endif
{
#if defined(__ANDROID__)
    // Installed before anything else runs, so a fault in startup or world
    // loading is recorded in revision11.log as well as in the tombstone.
    installCrashHandler();
#endif
    if (argc > 1 && std::string(argv[1]) == "--touch-harness")
    {
        return RevisionEngine::client::TouchInputHarness::run();
    }
    return guardedRun(argc, argv);
}
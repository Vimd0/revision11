#include "network/command/CommandDebug.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "util/Profiler.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace RevisionEngine
{

namespace
{

std::int64_t systemMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

// CommandDebug.getWittyComment.
const char* getWittyComment()
{
    static const char* const comments[] = {
        "Shiny numbers!", "Am I not running fast enough? :(", "I'm working as hard as I can!",
        "Will I ever be good enough for you? :(", "Speedy. Zoooooom!", "Hello world",
        "40% better than a crash report.", "Now with extra numbers", "Now with less numbers",
        "Now with the same numbers", "You should add flames to things, it makes them go faster!",
        "Do you feel the need for... optimization?", "*cracks redstone whip*",
        "Maybe if you treated it better then it'll have more motivation to work faster! Poor server."
    };
    const std::int64_t nanos = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
    return comments[static_cast<std::size_t>(nanos % static_cast<std::int64_t>(std::size(comments)))];
}

std::string formatTimestamp(std::int64_t millisSinceEpoch)
{
    const std::time_t time = static_cast<std::time_t>(millisSinceEpoch / 1000);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &time);
#else
    localtime_r(&time, &local);
#endif
    std::ostringstream out;
    out << std::put_time(&local, "%Y-%m-%d_%H.%M.%S");
    return out.str();
}

} // namespace

std::string CommandDebug::getCommandName() const
{
    return "debug";
}

int CommandDebug::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandDebug::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.debug.usage");
}

int CommandDebug::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        client::Minecraft* mc = client::Minecraft::theMinecraft;

        if (args[0] == "start")
        {
            notifyAdmins(isender, "commands.debug.start");
            mc->setEnableProfiling(true);
            startTime = systemMillis();
            startTicks = mc->getTickCounter();
            return 1;
        }

        if (args[0] == "stop")
        {
            if (!util::Profiler::profilingEnabled)
            {
                throw CommandException("commands.debug.notStarted");
            }
            const std::int64_t endMs = systemMillis();
            const int endTicks = mc->getTickCounter();
            const std::int64_t durationMs = endMs - startTime;
            const int tickSpan = endTicks - startTicks;
            saveProfilerResults(isender, durationMs, tickSpan);
            mc->setEnableProfiling(false);
            std::ostringstream seconds;
            seconds << std::fixed << std::setprecision(1) << (static_cast<float>(durationMs) / 1000.0f);
            notifyAdmins(isender, "commands.debug.stop", { seconds.str(), std::to_string(tickSpan) });
            return 1;
        }
    }

    throw WrongUsageException("commands.debug.usage");
}

void CommandDebug::saveProfilerResults(ICommandSender*, std::int64_t durationMs, int tickSpan)
{
    const std::filesystem::path debugDir =
        std::filesystem::path(client::Minecraft::theMinecraft->dataDir) / "debug";
    std::error_code ec;
    std::filesystem::create_directories(debugDir, ec);

    const std::filesystem::path file =
        debugDir / ("profile-results-" + formatTimestamp(systemMillis()) + ".txt");

    std::ofstream out(file, std::ios::trunc);
    if (!out.is_open())
    {
        return;
    }
    out << getProfilerResults(durationMs, tickSpan);
}

std::string CommandDebug::getProfilerResults(std::int64_t durationMs, int tickSpan)
{
    std::ostringstream out;
    out << "---- Minecraft Profiler Results ----\n";
    out << "// " << getWittyComment() << "\n\n";
    out << "Time span: " << durationMs << " ms\n";
    out << "Tick span: " << tickSpan << " ticks\n";
    out << "// This is approximately ";
    if (durationMs > 0)
    {
        out << std::fixed << std::setprecision(2)
            << (static_cast<float>(tickSpan) / (static_cast<float>(durationMs) / 1000.0f));
    }
    else
    {
        out << "0.00";
    }
    out << " ticks per second. It should be " << 20 << " ticks per second\n\n";
    out << "--- BEGIN PROFILE DUMP ---\n\n";
    std::string text = out.str();
    getProfileDump(0, "root", text);
    text += "--- END PROFILE DUMP ---\n\n";
    return text;
}

void CommandDebug::getProfileDump(int indent, const std::string& section, std::string& out)
{
    // Java calls theProfiler.getProfilingData(section); each call also decays
    // the accumulated data (x999/1000), so the dump walks the tree like Java.
    std::vector<util::ProfilerResult> results = util::Profiler::getProfilingData(section);
    if (results.size() < 3)
    {
        return;
    }
    for (std::size_t i = 1; i < results.size(); ++i)
    {
        const util::ProfilerResult& result = results[i];
        std::ostringstream head;
        head << '[' << std::setw(2) << std::setfill('0') << indent << "] ";
        out += head.str();
        out.append(static_cast<std::size_t>(indent), ' ');
        out += result.name;
        out += " - ";
        std::ostringstream pct;
        pct << std::fixed << std::setprecision(2) << result.sectionPercentage;
        out += pct.str();
        out += "/";
        std::ostringstream gpct;
        gpct << std::fixed << std::setprecision(2) << result.globalPercentage;
        out += gpct.str();
        out += "\n";

        if (result.name != "unspecified")
        {
            getProfileDump(indent + 1, section + "." + result.name, out);
        }
    }
}

std::vector<std::string> CommandDebug::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return CommandBase::getListOfStringsMatchingLastWord(args, { "start", "stop" });
    }
    return {};
}

} // namespace RevisionEngine

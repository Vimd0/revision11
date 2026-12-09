#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /debug.
class CommandDebug : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

private:
    std::int64_t startTime = 0;
    int startTicks = 0;

    void saveProfilerResults(ICommandSender* isender, std::int64_t durationMs, int tickSpan);
    std::string getProfilerResults(std::int64_t durationMs, int tickSpan);
    void getProfileDump(int indent, const std::string& section, std::string& out);
};

} // namespace RevisionEngine

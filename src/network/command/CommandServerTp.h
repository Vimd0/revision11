#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /tp.
class CommandServerTp : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "tp";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

    int isUsernameIndex(const std::vector<std::string>& args, int i) const override
    {
        (void)args;
        return i == 0 ? 0 : -1;
    }

private:
    static double parseCoordinate(ICommandSender* isender, double current, const std::string& s, double minimum, double maximum);
};

} // namespace RevisionEngine

#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Custom command. /tick <on|off>: suspend or resume the world simulation
// (entity AI, mob movement, block and tile-entity updates, weather and the day/night clock).
class CommandTick : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "tick";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;

    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine

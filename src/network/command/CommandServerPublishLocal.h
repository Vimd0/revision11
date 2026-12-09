#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /publish.
class CommandServerPublishLocal : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "publish";
    }

    int getRequiredPermissionLevel() const override
    {
        return 4;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine

#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /seed.
class CommandShowSeed : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "seed";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine

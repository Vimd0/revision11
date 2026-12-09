#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /testfor.
class CommandServerTestFor : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    int isUsernameIndex(const std::vector<std::string>& args, int i) const override;
};

} // namespace RevisionEngine

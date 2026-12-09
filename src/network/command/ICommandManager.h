#pragma once

#include "network/command/ICommandSender.h"

#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class ICommand;

// Interface for looking up and running registered commands.
class ICommandManager
{
public:
    virtual ~ICommandManager() = default;

    // Runs `line` (with or without the leading '/'), returns commands executed.
    virtual int executeCommand(ICommandSender* isender, const std::string& line) = 0;

    // Tab completion candidates for a partial line; only commands isender can use.
    virtual std::vector<std::string> getPossibleCommands(ICommandSender* isender, const std::string& text) = 0;

    // All commands isender may use.
    virtual std::vector<ICommand*> getPossibleCommands(ICommandSender* isender) = 0;

    // Name -> command map including aliases.
    virtual const std::map<std::string, ICommand*>& getCommands() const = 0;
};

} // namespace RevisionEngine

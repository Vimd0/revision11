#pragma once

#include "network/command/ICommandSender.h"

#include <string>

namespace RevisionEngine
{

struct ServerCommand
{
    std::string command;
    ICommandSender* sender;

    ServerCommand(const std::string& cmd, ICommandSender* isender) : command(cmd), sender(isender)
    {
    }
};

} // namespace RevisionEngine

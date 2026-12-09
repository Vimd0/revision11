#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

class CommandServerSaveAll : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "save-all";
    }

    int getRequiredPermissionLevel() const override
    {
        return 4;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

class CommandServerSaveOn : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "save-on";
    }

    int getRequiredPermissionLevel() const override
    {
        return 4;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

class CommandServerSaveOff : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "save-off";
    }

    int getRequiredPermissionLevel() const override
    {
        return 4;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

class CommandServerStop : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "stop";
    }

    int getRequiredPermissionLevel() const override
    {
        return 4;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine

#pragma once

#include "network/command/CommandBase.h"

namespace RevisionEngine
{

// Implements /weather.
class CommandWeather : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "weather";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

// Implements /toggledownfall.
class CommandToggleDownfall : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "toggledownfall";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine

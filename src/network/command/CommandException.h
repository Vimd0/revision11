#pragma once

#include <stdexcept>
#include <string>
#include <vector>

namespace RevisionEngine
{

class CommandException : public std::runtime_error
{
public:
    explicit CommandException(const std::string& messageKey) : std::runtime_error(messageKey)
    {
    }

    CommandException(const std::string& messageKey, std::vector<std::string> args) : std::runtime_error(messageKey), formatArgs(std::move(args))
    {
    }

    const std::vector<std::string>& getFormatArgs() const
    {
        return formatArgs;
    }

    bool isUsageError() const
    {
        return usageError;
    }

protected:
    bool usageError = false;
    std::vector<std::string> formatArgs;
};

class WrongUsageException : public CommandException
{
public:
    explicit WrongUsageException(const std::string& messageKey) : CommandException(messageKey)
    {
        usageError = true;
    }

    WrongUsageException(const std::string& messageKey, std::vector<std::string> args) : CommandException(messageKey, std::move(args))
    {
        usageError = true;
    }
};

} // namespace RevisionEngine

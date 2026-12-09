#pragma once

#include "network/command/CommandBase.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class ICommandSender;

// Implements /op.
class CommandServerOp : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

// Implements /deop.
class CommandServerDeop : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

// Implements /ban.
class CommandServerBan : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    bool canCommandSenderUseCommand(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

// Implements /ban-ip.
class CommandServerBanIp : public CommandBase
{
public:
    // CommandServerBanIp.IPv4Pattern.
    static bool matchesIpv4Pattern(const std::string& s);

    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    bool canCommandSenderUseCommand(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

protected:
    // CommandServerBanIp.banIP.
    void banIp(ICommandSender* isender, const std::string& ip, const std::string& reason);
};

// Implements /banlist.
class CommandServerBanlist : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    bool canCommandSenderUseCommand(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

// Implements /pardon.
class CommandServerPardon : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    bool canCommandSenderUseCommand(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

// Implements /pardon-ip.
class CommandServerPardonIp : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    bool canCommandSenderUseCommand(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

// Implements /whitelist.
class CommandServerWhitelist : public CommandBase
{
public:
    std::string getCommandName() const override;
    int getRequiredPermissionLevel() const override;
    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;
};

} // namespace RevisionEngine

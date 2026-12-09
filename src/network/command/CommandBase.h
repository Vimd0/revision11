#pragma once

#include "network/command/CommandException.h"
#include "network/command/ICommand.h"
#include "network/command/ICommandSender.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace RevisionEngine
{

class EntityPlayer;

class CommandBase : public ICommand
{
public:
    // Java CommandBase default is level 4 (full op); commands override.
    // (Not part of the ICommand interface — CommandBase-level helper.)
    virtual int getRequiredPermissionLevel() const
    {
        return 4;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    bool canCommandSenderUseCommand(ICommandSender* isender) const override;

    // args excludes the command name itself. Returns the number of executions.
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override = 0;

    static int parseInt(ICommandSender* isender, const std::string& s);
    static int parseIntWithMin(ICommandSender* isender, const std::string& s, int minimum);
    static int parseIntBounded(ICommandSender* isender, const std::string& s, int minimum, int maximum);
    static double parseDouble(ICommandSender* isender, const std::string& s);
    static double parseDoubleBounded(ICommandSender* isender, const std::string& s, double minimum, double maximum);
    static std::int64_t parseLong(ICommandSender* isender, const std::string& s);

    static std::vector<std::string> getListOfStringsMatchingLastWord(const std::vector<std::string>& args, const std::vector<std::string>& options);
    static std::vector<std::string> getListOfStringsMatchingLastWord(const std::vector<std::string>& args, std::initializer_list<const char*> options);
    static bool doesStringStartWith(const std::string& s, const std::string& s1);
    static std::string joinNiceString(const std::vector<std::string>& parts);

    // Tab-completion convenience: match the last word of args against options.
    static bool isUsernameIndex(const std::vector<std::string>& args, int i)
    {
        (void)args;
        (void)i;
        return false;
    }

    static void notifyAdmins(ICommandSender* isender, const std::string& key, const std::vector<std::string>& formatArgs = {}, int notifyFlags = 0);
    static void setAdminNotifier(std::function<void(ICommandSender*, const std::string&, int)> notifier);

    // Translates a command feedback key with %s substitution (client side).
    static std::string translate(const std::string& key, const std::vector<std::string>& formatArgs = {});

    // Resolves a username argument to a player entity; throws PlayerNotFound-like
    // CommandException when the player is not connected.
    static EntityPlayer* resolvePlayer(ICommandSender* isender, const std::string& name);
    static EntityPlayer* getSenderAsPlayer(ICommandSender* isender);

    // Installed by Minecraft: matches host + LAN clients by username.
    static void setPlayerResolver(std::function<EntityPlayer*(const std::string&)> resolver);

private:
    static std::function<void(ICommandSender*, const std::string&, int)> adminNotifier;
    static std::function<EntityPlayer*(const std::string&)> playerResolver;
};

} // namespace RevisionEngine

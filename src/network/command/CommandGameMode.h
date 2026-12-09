#pragma once

#include "network/command/CommandBase.h"

#include <string>

namespace RevisionEngine
{

enum class EnumGameType
{
    SURVIVAL = 0,
    CREATIVE = 1
};

// Implements /gamemode.
class CommandGameMode : public CommandBase
{
public:
    std::string getCommandName() const override
    {
        return "gamemode";
    }

    int getRequiredPermissionLevel() const override
    {
        return 2;
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;
    std::vector<std::string> addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args) override;

    int isUsernameIndex(const std::vector<std::string>& args, int i) const override
    {
        (void)args;
        return i == 1 ? 0 : -1;
    }

protected:
    void applyGameType(EntityPlayer* player, EnumGameType gameType);
    static void configurePlayerCapabilities(EntityPlayer* player, EnumGameType gameType);
    EnumGameType getGameModeFromCommand(ICommandSender* isender, const std::string& s) const;

    static bool equalsIgnoreCase(const std::string& a, const std::string& b);
    std::string gameModeName(EnumGameType gameType) const;
};

// Implements /defaultgamemode.
class CommandDefaultGameMode : public CommandGameMode
{
public:
    std::string getCommandName() const override
    {
        return "defaultgamemode";
    }

    std::string getCommandUsage(ICommandSender* isender) const override;
    int processCommand(ICommandSender* isender, const std::vector<std::string>& args) override;

protected:
    // Default game mode changes WorldInfo's game type (persisted with the world).
    void setGameType(EnumGameType gameType);};

} // namespace RevisionEngine

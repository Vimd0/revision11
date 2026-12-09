#include "network/command/CommandServerAdmin.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "network/command/CommandHandler.h"
#include "network/command/CommandServerEmote.h"
#include "world/entity/player/EntityPlayer.h"
#include "server/LanServerManager.h"
#include "network/NetServerHandler.h"
#include "server/ServerConfigurationManager.h"

#include <map>
#include <regex>

namespace RevisionEngine
{

namespace
{

const std::regex& ipv4Pattern()
{
    static const std::regex pattern("^([01]?\\d\\d?|2[0-4]\\d|25[0-5])\\.([01]?\\d\\d?|2[0-4]\\d|25[0-5])" "\\.([01]?\\d\\d?|2[0-4]\\d|25[0-5])\\.([01]?\\d\\d?|2[0-4]\\d|25[0-5])$");
    return pattern;
}

ServerConfigurationManager* getConfigurationManager()
{
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    return mc != nullptr ? mc->getConfigurationManager() : nullptr;
}

// CommandServerBan's resolve of an online player: null when not connected
// (unlike CommandBase.resolvePlayer, which throws).
EntityPlayer* findOnlinePlayer(const std::string& name)
{
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    return mc != nullptr ? mc->findPlayerByName(name) : nullptr;
}

// Kicks every connected client whose remote address matches ip; returns their
// names (Java ServerConfigurationManager.getPlayerList(ip)).
std::vector<std::string> kickClientsByIp(const std::string& ip)
{
    std::vector<std::string> names;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->getLanServer() != nullptr)
    {
        mc->getLanServer()->forEachHandler([&](NetServerHandler* handler) {
            if (handler->getRemoteIp() == ip)
            {
                names.push_back(handler->getUsername());
                handler->kickPlayerFromServer("You have been IP banned.");
            }
        });
    }
    return names;
}

} // namespace

std::string CommandServerOp::getCommandName() const
{
    return "op";
}

int CommandServerOp::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerOp::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.op.usage");
}

int CommandServerOp::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() == 1 && !args[0].empty())
    {
        ServerConfigurationManager* config = getConfigurationManager();
        if (config == nullptr)
        {
            throw CommandException("commands.generic.exception");
        }
        config->addOp(args[0]);
        notifyAdmins(isender, "commands.op.success", { args[0] });
        return 1;
    }
    throw WrongUsageException("commands.op.usage");
}

std::vector<std::string> CommandServerOp::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() != 1)
    {
        return {};
    }
    // Java offers online usernames that are not yet ops.
    ServerConfigurationManager* config = getConfigurationManager();
    std::vector<std::string> options;
    for (const std::string& name : CommandServerEmote::gatherConnectedPlayerNames())
    {
        if ((config == nullptr || !config->areCommandsAllowed(name)) && CommandBase::doesStringStartWith(args[0], name))
        {
            options.push_back(name);
        }
    }
    return CommandBase::getListOfStringsMatchingLastWord(args, options);
}

std::string CommandServerDeop::getCommandName() const
{
    return "deop";
}

int CommandServerDeop::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerDeop::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.deop.usage");
}

int CommandServerDeop::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() == 1 && !args[0].empty())
    {
        ServerConfigurationManager* config = getConfigurationManager();
        if (config == nullptr)
        {
            throw CommandException("commands.generic.exception");
        }
        config->removeOp(args[0]);
        notifyAdmins(isender, "commands.deop.success", { args[0] });
        return 1;
    }
    throw WrongUsageException("commands.deop.usage");
}

std::vector<std::string> CommandServerDeop::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() != 1)
    {
        return {};
    }
    ServerConfigurationManager* config = getConfigurationManager();
    if (config == nullptr)
    {
        return {};
    }
    return CommandBase::getListOfStringsMatchingLastWord(
        args, std::vector<std::string>(config->getOps().begin(), config->getOps().end()));
}

std::string CommandServerBan::getCommandName() const
{
    return "ban";
}

int CommandServerBan::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerBan::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.ban.usage");
}

bool CommandServerBan::canCommandSenderUseCommand(ICommandSender* isender) const
{
    ServerConfigurationManager* config = getConfigurationManager();
    return config != nullptr && config->getBannedPlayers().isListActive()
        && CommandBase::canCommandSenderUseCommand(isender);
}

int CommandServerBan::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() >= 1 && !args[0].empty())
    {
        ServerConfigurationManager* config = getConfigurationManager();
        if (config == nullptr)
        {
            throw CommandException("commands.generic.exception");
        }
        BanEntry entry(args[0]);
        entry.setBannedBy(isender->getCommandSenderName());
        if (args.size() >= 2)
        {
            entry.setBanReason(CommandHandler::joinNiceString({ args.begin() + 1, args.end() }));
        }
        config->getBannedPlayers().put(new BanEntry(entry));

        EntityPlayer* player = findOnlinePlayer(args[0]);
        if (player != nullptr)
        {
            client::Minecraft* mc = client::Minecraft::theMinecraft;
            // findOnlinePlayer also matches the host's own name, and
            // getLanServer() is null whenever the host is not sharing.
            // sibling /banip and /kick-by-ip paths both guard this.
            if (mc != nullptr && mc->getLanServer() != nullptr)
            {
                mc->getLanServer()->forEachHandler([&](NetServerHandler* handler)
                {
                    if (handler->getUsername() == player->username)
                    {
                        handler->kickPlayerFromServer("You are banned from this server.");
                    }
                });
            }
        }
        notifyAdmins(isender, "commands.ban.success", { args[0] });
        return 1;
    }
    throw WrongUsageException("commands.ban.usage");
}

std::vector<std::string> CommandServerBan::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() >= 1)
    {
        return CommandBase::getListOfStringsMatchingLastWord(args, CommandServerEmote::gatherConnectedPlayerNames());
    }
    return {};
}

bool CommandServerBanIp::matchesIpv4Pattern(const std::string& s)
{
    return std::regex_match(s, ipv4Pattern());
}

std::string CommandServerBanIp::getCommandName() const
{
    return "ban-ip";
}

int CommandServerBanIp::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerBanIp::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.banip.usage");
}

bool CommandServerBanIp::canCommandSenderUseCommand(ICommandSender* isender) const
{
    ServerConfigurationManager* config = getConfigurationManager();
    return config != nullptr && config->getBannedIPs().isListActive() && CommandBase::canCommandSenderUseCommand(isender);
}

int CommandServerBanIp::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() >= 1 && args[0].size() > 1)
    {
        std::string reason;
        if (args.size() >= 2)
        {
            reason = CommandHandler::joinNiceString({ args.begin() + 1, args.end() });
        }

        if (matchesIpv4Pattern(args[0]))
        {
            banIp(isender, args[0], reason);
        }
        else
        {
            EntityPlayer* player = findOnlinePlayer(args[0]);
            if (player == nullptr)
            {
                throw CommandException("commands.banip.invalid");
            }
            // EntityPlayerMP.getPlayerIP(): the connection's remote address.
            std::string ip;
            client::Minecraft* mc = client::Minecraft::theMinecraft;
            if (mc != nullptr && mc->getLanServer() != nullptr)
            {
                mc->getLanServer()->forEachHandler([&](NetServerHandler* handler)
                {
                    if (handler->getUsername() == player->username)
                    {
                        ip = handler->getRemoteIp();
                    }
                });
            }
            if (ip.empty())
            {
                throw CommandException("commands.banip.invalid");
            }
            banIp(isender, ip, reason);
        }
        return 1;
    }
    throw WrongUsageException("commands.banip.usage");
}

void CommandServerBanIp::banIp(ICommandSender* isender, const std::string& ip, const std::string& reason)
{
    ServerConfigurationManager* config = getConfigurationManager();
    if (config == nullptr)
    {
        throw CommandException("commands.generic.exception");
    }
    BanEntry entry(ip);
    entry.setBannedBy(isender->getCommandSenderName());
    if (!reason.empty())
    {
        entry.setBanReason(reason);
    }
    config->getBannedIPs().put(new BanEntry(entry));

    const std::vector<std::string> kicked = kickClientsByIp(ip);
    if (kicked.empty())
    {
        notifyAdmins(isender, "commands.banip.success", { ip });
    }
    else
    {
        notifyAdmins(isender, "commands.banip.success.players", { ip, CommandBase::joinNiceString(kicked) });
    }
}

std::vector<std::string> CommandServerBanIp::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return CommandBase::getListOfStringsMatchingLastWord(args, CommandServerEmote::gatherConnectedPlayerNames());
    }
    return {};
}

std::string CommandServerBanlist::getCommandName() const
{
    return "banlist";
}

int CommandServerBanlist::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerBanlist::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.banlist.usage");
}

bool CommandServerBanlist::canCommandSenderUseCommand(ICommandSender* isender) const
{
    ServerConfigurationManager* config = getConfigurationManager();
    return config != nullptr && (config->getBannedIPs().isListActive() || config->getBannedPlayers().isListActive()) && CommandBase::canCommandSenderUseCommand(isender);
}

int CommandServerBanlist::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    ServerConfigurationManager* config = getConfigurationManager();
    if (config == nullptr)
    {
        throw CommandException("commands.generic.exception");
    }
    if (args.size() >= 1 && args[0] == "ips")
    {
        const std::map<std::string, BanEntry*>& ips = config->getBannedIPs().getBannedList();
        isender->sendChatToPlayer(CommandBase::translate("commands.banlist.ips", { std::to_string(ips.size()) }));
        std::vector<std::string> keys;
        for (const auto& item : ips)
        {
            keys.push_back(item.first);
        }
        isender->sendChatToPlayer(CommandBase::joinNiceString(keys));
        return 1;
    }
    const std::map<std::string, BanEntry*>& players = config->getBannedPlayers().getBannedList();
    isender->sendChatToPlayer(CommandBase::translate("commands.banlist.players", { std::to_string(players.size()) }));
    std::vector<std::string> keys;
    for (const auto& item : players)
    {
        keys.push_back(item.first);
    }
    isender->sendChatToPlayer(CommandBase::joinNiceString(keys));
    return 1;
}

std::vector<std::string> CommandServerBanlist::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return CommandBase::getListOfStringsMatchingLastWord(args, { "players", "ips" });
    }
    return {};
}

std::string CommandServerPardon::getCommandName() const
{
    return "pardon";
}

int CommandServerPardon::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerPardon::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.unban.usage");
}

bool CommandServerPardon::canCommandSenderUseCommand(ICommandSender* isender) const
{
    ServerConfigurationManager* config = getConfigurationManager();
    return config != nullptr && config->getBannedPlayers().isListActive() && CommandBase::canCommandSenderUseCommand(isender);
}

int CommandServerPardon::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() == 1 && !args[0].empty())
    {
        ServerConfigurationManager* config = getConfigurationManager();
        if (config == nullptr)
        {
            throw CommandException("commands.generic.exception");
        }
        config->getBannedPlayers().remove(args[0]);
        notifyAdmins(isender, "commands.unban.success", { args[0] });
        return 1;
    }
    throw WrongUsageException("commands.unban.usage");
}

std::vector<std::string> CommandServerPardon::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() != 1)
    {
        return {};
    }
    ServerConfigurationManager* config = getConfigurationManager();
    if (config == nullptr)
    {
        return {};
    }
    std::vector<std::string> keys;
    for (const auto& item : config->getBannedPlayers().getBannedList())
    {
        keys.push_back(item.first);
    }
    return CommandBase::getListOfStringsMatchingLastWord(args, keys);
}

std::string CommandServerPardonIp::getCommandName() const
{
    return "pardon-ip";
}

int CommandServerPardonIp::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerPardonIp::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.unbanip.usage");
}

bool CommandServerPardonIp::canCommandSenderUseCommand(ICommandSender* isender) const
{
    ServerConfigurationManager* config = getConfigurationManager();
    return config != nullptr && config->getBannedIPs().isListActive() && CommandBase::canCommandSenderUseCommand(isender);
}

int CommandServerPardonIp::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() == 1 && args[0].size() > 1)
    {
        if (CommandServerBanIp::matchesIpv4Pattern(args[0]))
        {
            ServerConfigurationManager* config = getConfigurationManager();
            if (config == nullptr)
            {
                throw CommandException("commands.generic.exception");
            }
            config->getBannedIPs().remove(args[0]);
            notifyAdmins(isender, "commands.unbanip.success", { args[0] });
            return 1;
        }
        throw CommandException("commands.unbanip.invalid");
    }
    throw WrongUsageException("commands.unbanip.usage");
}

std::vector<std::string> CommandServerPardonIp::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() != 1)
    {
        return {};
    }
    ServerConfigurationManager* config = getConfigurationManager();
    if (config == nullptr)
    {
        return {};
    }
    std::vector<std::string> keys;
    for (const auto& item : config->getBannedIPs().getBannedList())
    {
        keys.push_back(item.first);
    }
    return CommandBase::getListOfStringsMatchingLastWord(args, keys);
}

std::string CommandServerWhitelist::getCommandName() const
{
    return "whitelist";
}

int CommandServerWhitelist::getRequiredPermissionLevel() const
{
    return 3;
}

std::string CommandServerWhitelist::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.whitelist.usage");
}

int CommandServerWhitelist::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    ServerConfigurationManager* config = getConfigurationManager();
    if (config == nullptr)
    {
        throw CommandException("commands.generic.exception");
    }
    if (args.size() >= 1)
    {
        if (args[0] == "on")
        {
            config->setWhiteListEnabled(true);
            notifyAdmins(isender, "commands.whitelist.enabled");
            return 1;
        }
        if (args[0] == "off")
        {
            config->setWhiteListEnabled(false);
            notifyAdmins(isender, "commands.whitelist.disabled");
            return 1;
        }
        if (args[0] == "list")
        {
            isender->sendChatToPlayer(CommandBase::translate("commands.whitelist.list", { std::to_string(config->getWhiteListedPlayers().size()), std::to_string(config->getAvailablePlayerDat().size()) }));
            isender->sendChatToPlayer(CommandBase::joinNiceString(std::vector<std::string>(config->getWhiteListedPlayers().begin(), config->getWhiteListedPlayers().end())));
            return 1;
        }
        if (args[0] == "add")
        {
            if (args.size() < 2)
            {
                throw WrongUsageException("commands.whitelist.add.usage");
            }
            config->addToWhiteList(args[1]);
            notifyAdmins(isender, "commands.whitelist.add.success", { args[1] });
            return 1;
        }
        if (args[0] == "remove")
        {
            if (args.size() < 2)
            {
                throw WrongUsageException("commands.whitelist.remove.usage");
            }
            config->removeFromWhiteList(args[1]);
            notifyAdmins(isender, "commands.whitelist.remove.success", { args[1] });
            return 1;
        }
        if (args[0] == "reload")
        {
            config->loadWhiteList();
            notifyAdmins(isender, "commands.whitelist.reloaded");
            return 1;
        }
    }
    throw WrongUsageException("commands.whitelist.usage");
}

std::vector<std::string> CommandServerWhitelist::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return CommandBase::getListOfStringsMatchingLastWord(
            args, { "on", "off", "list", "add", "remove", "reload" });
    }
    if (args.size() == 2)
    {
        ServerConfigurationManager* config = getConfigurationManager();
        if (config == nullptr)
        {
            return {};
        }
        if (args[0] == "add")
        {
            // Java: available player dats not already whitelisted.
            std::vector<std::string> options;
            for (const std::string& name : config->getAvailablePlayerDat())
            {
                if (CommandBase::doesStringStartWith(args[1], name)
                    && config->getWhiteListedPlayers().count(name) == 0)
                {
                    options.push_back(name);
                }
            }
            return CommandBase::getListOfStringsMatchingLastWord(args, options);
        }
        if (args[0] == "remove")
        {
            return CommandBase::getListOfStringsMatchingLastWord(
                args, std::vector<std::string>(config->getWhiteListedPlayers().begin(),
                           config->getWhiteListedPlayers().end()));
        }
    }
    return {};
}

} // namespace RevisionEngine

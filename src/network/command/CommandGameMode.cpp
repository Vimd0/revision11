#include "network/command/CommandGameMode.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "locale/StringTranslate.h"
#include "world/entity/player/EntityOtherPlayerMP.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "client/gamemode/PlayerControllerCreative.h"
#include "client/gamemode/PlayerControllerSP.h"
#include "network/packet/Packet70Bed.h"
#include "server/LanServerManager.h"
#include "network/NetServerHandler.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

#include <cctype>

namespace RevisionEngine
{

std::string CommandGameMode::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.gamemode.usage");
}

int CommandGameMode::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty())
    {
        throw WrongUsageException("commands.gamemode.usage");
    }

    EnumGameType gameType = getGameModeFromCommand(isender, args[0]);
    EntityPlayer* player = args.size() >= 2 ? CommandBase::resolvePlayer(isender, args[1]) : CommandBase::getSenderAsPlayer(isender);
    applyGameType(player, gameType);
    player->fallDistance = 0.0f;

    const std::string modeName = CommandBase::translate(std::string("gameMode.") + gameModeName(gameType));
    if (player != isender)
    {
        // Java passes notify flag 1: the [sender: msg] admin broadcast still
        // goes out, but the plain echo back to the sender is suppressed.
        notifyAdmins(isender, "commands.gamemode.success.other", { player->username, modeName }, 1);
    }
    else
    {
        notifyAdmins(isender, "commands.gamemode.success.self", { modeName }, 1);
    }
    return 1;
}

void CommandGameMode::applyGameType(EntityPlayer* player, EnumGameType gameType)
{
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || player == nullptr)
    {
        return;
    }

    // MinecraftServer.setGameType (1.5.2): persist the game type on the world
    // info of the world the player is in, and keep the host's loaded world in
    // sync too (Java loops over every world server; here there are at most two).
    if (player->getEntityWorld() != nullptr && player->getEntityWorld()->getWorldInfo() != nullptr)
    {
        player->getEntityWorld()->getWorldInfo()->setGameType(static_cast<int>(gameType));
    }
    if (mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr &&
        player->getEntityWorld() != mc->theWorld)
    {
        mc->theWorld->getWorldInfo()->setGameType(static_cast<int>(gameType));
    }

    // ItemInWorldManager.setGameType (1.5.2): configurePlayerCapabilities plus
    // sendPlayerAbilities. The port models the game type with the active
    // PlayerController subclass, so the host player also gets a controller swap
    // (creative instant-break/reach behaviour rides on it).
    if (mc->playerController != nullptr && player == mc->thePlayer)
    {
        delete mc->playerController;
        mc->playerController = gameType == EnumGameType::CREATIVE ? static_cast<PlayerController*>(new PlayerControllerCreative(mc)) : static_cast<PlayerController*>(new PlayerControllerSP(mc));
        mc->playerController->onWorldChange(mc->theWorld);
    }
    configurePlayerCapabilities(player, gameType);
    player->sendPlayerAbilities();

    if (player == mc->thePlayer)
    {
        player->addChatMessage("gameMode.changed");
    }
    else if (LanServerManager* lanServer = mc->getLanServer(); lanServer != nullptr && lanServer->isRunning())
    {
        lanServer->forEachHandler([player, gameType](NetServerHandler* handler)
            {
                if (handler != nullptr && static_cast<EntityPlayer*>(handler->getPlayerEntity()) == player)
                {
                    Packet70Bed* packet = new Packet70Bed();
                    packet->bedState = 3;
                    packet->gameMode = static_cast<int>(gameType);
                    handler->sendPacket(packet);
                }
            });
    }
}

void CommandGameMode::configurePlayerCapabilities(EntityPlayer* player, EnumGameType gameType)
{
    PlayerCapabilities* capabilities = player->capabilities;
    if (capabilities == nullptr)
    {
        return;
    }
    if (gameType == EnumGameType::CREATIVE)
    {
        capabilities->allowFlying = true;
        capabilities->depleteBuckets = true; // isCreativeMode
        capabilities->disableDamage = true;
    }
    else
    {
        capabilities->allowFlying = false;
        capabilities->depleteBuckets = false;
        capabilities->disableDamage = false;
        capabilities->isFlying = false;
    }
    // Adventure mode not present, so block editing is never restricted and allowEdit is always on.
    capabilities->allowEdit = true;
}

EnumGameType CommandGameMode::getGameModeFromCommand(ICommandSender* isender, const std::string& s) const
{
    if (equalsIgnoreCase(s, "survival") || equalsIgnoreCase(s, "s"))
    {
        return EnumGameType::SURVIVAL;
    }
    if (equalsIgnoreCase(s, "creative") || equalsIgnoreCase(s, "c"))
    {
        return EnumGameType::CREATIVE;
    }
    int id = parseIntBounded(isender, s, 0, 1);
    return static_cast<EnumGameType>(id);
}

std::vector<std::string> CommandGameMode::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, { "survival", "creative" });
    }
    return {};
}

bool CommandGameMode::equalsIgnoreCase(const std::string& a, const std::string& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); i++)
    {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
        {
            return false;
        }
    }
    return true;
}

std::string CommandGameMode::gameModeName(EnumGameType gameType) const
{
    switch (gameType)
    {
        case EnumGameType::CREATIVE:
            return "creative";
        case EnumGameType::SURVIVAL:
        default:
            return "survival";
    }
}

std::string CommandDefaultGameMode::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.defaultgamemode.usage");
}

int CommandDefaultGameMode::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty())
    {
        throw WrongUsageException("commands.defaultgamemode.usage");
    }

    EnumGameType gameType = getGameModeFromCommand(isender, args[0]);
    setGameType(gameType);
    const std::string modeName = CommandBase::translate(std::string("gameMode.") + gameModeName(gameType));
    notifyAdmins(isender, "commands.defaultgamemode.success", { modeName });
    return 1;
}

void CommandDefaultGameMode::setGameType(EnumGameType gameType)
{
    // MinecraftServer.setGameType (1.5.2): write the game type into every
    // world's WorldInfo so it persists (and becomes the default for new joins).
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr)
    {
        mc->theWorld->getWorldInfo()->setGameType(static_cast<int>(gameType));
    }
}

} // namespace RevisionEngine

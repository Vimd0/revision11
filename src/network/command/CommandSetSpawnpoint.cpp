#include "network/command/CommandSetSpawnpoint.h"

#include "network/command/CommandException.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/chunk/ChunkCoordinates.h"

namespace RevisionEngine
{

std::string CommandSetSpawnpoint::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.spawnpoint.usage");
}

int CommandSetSpawnpoint::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    EntityPlayer* player = args.empty() ? CommandBase::getSenderAsPlayer(isender) : CommandBase::resolvePlayer(isender, args[0]);
    if (player == nullptr)
    {
        throw CommandException("commands.generic.player.notFound");
    }

    if (args.size() == 4)
    {
        const int x = parseIntBounded(isender, args[1], -30000000, 30000000);
        const int y = parseIntBounded(isender, args[2], 0, 256);
        const int z = parseIntBounded(isender, args[3], -30000000, 30000000);
        player->setPlayerSpawnCoordinate(new ChunkCoordinates(x, y, z));
        notifyAdmins(isender, "commands.spawnpoint.success", { player->username, std::to_string(x), std::to_string(y), std::to_string(z) });
        return 1;
    }

    if (args.size() > 1)
    {
        throw WrongUsageException("commands.spawnpoint.usage");
    }

    ChunkCoordinates coords(static_cast<int>(player->posX), static_cast<int>(player->posY), static_cast<int>(player->posZ));
    player->setPlayerSpawnCoordinate(new ChunkCoordinates(coords));
    notifyAdmins(isender, "commands.spawnpoint.success", { player->username, std::to_string(coords.posX), std::to_string(coords.posY), std::to_string(coords.posZ) });
    return 1;
}

} // namespace RevisionEngine

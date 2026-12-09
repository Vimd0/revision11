#include "network/command/CommandServerTp.h"

#include "network/command/CommandException.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"

namespace RevisionEngine
{

std::string CommandServerTp::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.tp.usage");
}

int CommandServerTp::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty())
    {
        throw WrongUsageException("commands.tp.usage");
    }

    EntityPlayer* target = nullptr;
    std::size_t coordOffset = 0;

    if (args.size() != 2 && args.size() != 4)
    {
        target = CommandBase::getSenderAsPlayer(isender);
    }
    else
    {
        target = CommandBase::resolvePlayer(isender, args[0]);
        coordOffset = 1;
    }

    if (args.size() == 1 || args.size() == 2)
    {
        // Teleport to another player.
        EntityPlayer* other = CommandBase::resolvePlayer(isender, args[args.size() - 1]);
        target->setPosition(other->posX, other->posY, other->posZ);
        target->rotationYaw = other->rotationYaw;
        target->rotationPitch = other->rotationPitch;
        notifyAdmins(isender, "commands.tp.success", { target->username, other->username });
        return 1;
    }

    // args.size() == 3 (relative to sender) or 4 (args[0] = player).
    const std::size_t base = coordOffset;
    double x = parseCoordinate(isender, target->posX, args[base], -30000000.0, 30000000.0);
    double y = parseCoordinate(isender, target->posY, args[base + 1], 0.0, 0.0);
    double z = parseCoordinate(isender, target->posZ, args[base + 2], -30000000.0, 30000000.0);

    target->setPosition(x, y, z);
    target->motionX = 0.0;
    target->motionY = 0.0;
    target->motionZ = 0.0;
    notifyAdmins(isender, "commands.tp.success.coordinates", { target->username, std::to_string(x), std::to_string(y), std::to_string(z) });
    return 1;
}

double CommandServerTp::parseCoordinate(ICommandSender* isender, double current, const std::string& s, double minimum, double maximum)
{
    bool relative = !s.empty() && s[0] == '~';
    double value = relative ? current : 0.0;

    std::string number = relative ? s.substr(1) : s;
    if (!relative || !number.empty())
    {
        value += parseDouble(isender, number);
        // Java adds 0.5 to plain integer coordinates so the player lands centered.
        if (!relative && number.find('.') == std::string::npos)
        {
            value += 0.5;
        }
    }

    if (minimum != 0.0 || maximum != 0.0)
    {
        if (value < minimum)
        {
            throw CommandException("commands.generic.double.tooSmall", { std::to_string(value), std::to_string(minimum) });
        }
        if (value > maximum)
        {
            throw CommandException("commands.generic.double.tooBig", { std::to_string(value), std::to_string(maximum) });
        }
    }
    return value;
}

std::vector<std::string> CommandServerTp::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>&)
{
    return {};
}

} // namespace RevisionEngine

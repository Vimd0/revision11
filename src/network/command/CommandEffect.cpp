#include "network/command/CommandEffect.h"

#include "network/command/CommandException.h"
#include "network/command/CommandServerEmote.h"
#include "locale/StatCollector.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"

#include <cctype>

namespace RevisionEngine
{

std::string CommandEffect::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.effect.usage");
}

int CommandEffect::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        throw WrongUsageException("commands.effect.usage");
    }

    EntityPlayer* player = CommandBase::resolvePlayer(isender, args[0]);
    const int potionId = parseIntWithMin(isender, args[1], 1);

    if (potionId < 0 || potionId >= static_cast<int>(Potion::potionTypes.size()) || Potion::potionTypes[potionId] == nullptr)
    {
        throw CommandException("commands.effect.notFound", { std::to_string(potionId) });
    }

    Potion* potion = Potion::potionTypes[potionId];
    int duration = 600;
    int seconds = 30;
    int amplifier = 0;

    if (args.size() >= 3)
    {
        seconds = parseIntBounded(isender, args[2], 0, 1000000);
        if (potion->isInstant())
        {
            duration = seconds;
        }
        else
        {
            duration = seconds * 20;
        }
    }
    else if (potion->isInstant())
    {
        duration = 1;
    }

    if (args.size() >= 4)
    {
        amplifier = parseIntBounded(isender, args[3], 0, 255);
    }

    if (seconds == 0)
    {
        if (!player->isPotionActive(potion))
        {
            throw CommandException("commands.effect.failure.notActive",
                { StatCollector::translateToLocal(potion->getName()), player->username });
        }
        player->removePotionEffect(potionId);
        notifyAdmins(isender, "commands.effect.success.removed",
            { StatCollector::translateToLocal(potion->getName()), player->username });
        return 1;
    }

    PotionEffect effect(potionId, duration, amplifier);
    player->addPotionEffect(new PotionEffect(effect));
    notifyAdmins(isender, "commands.effect.success", { StatCollector::translateToLocal(effect.getEffectName()), std::to_string(potionId), std::to_string(amplifier), player->username, std::to_string(seconds) });
    return 1;
}

std::vector<std::string> CommandEffect::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    // Java 1.5.2: only the username slot (arg 0) completes.
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, CommandServerEmote::gatherConnectedPlayerNames());
    }
    return {};
}

} // namespace RevisionEngine

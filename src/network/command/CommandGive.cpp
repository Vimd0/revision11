#include "network/command/CommandGive.h"

#include "network/command/CommandException.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

std::string CommandGive::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.give.usage");
}

int CommandGive::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        throw WrongUsageException("commands.give.usage");
    }

    EntityPlayer* player = CommandBase::resolvePlayer(isender, args[0]);
    int itemId = parseIntWithMin(isender, args[1], 1);

    if (itemId < 0 || itemId >= static_cast<int>(Item::itemsList.size()) || Item::itemsList[itemId] == nullptr)
    {
        throw CommandException("commands.give.notFound", { std::to_string(itemId) });
    }

    int count = 1;
    if (args.size() >= 3)
    {
        count = parseIntBounded(isender, args[2], 1, 64);
    }

    int damage = 0;
    if (args.size() >= 4)
    {
        damage = parseInt(isender, args[3]);
    }

    ItemStack* stack = new ItemStack(itemId, count, damage);
    player->dropPlayerItem(stack); // spawns an EntityItem the player picks up
    notifyAdmins(isender, "commands.give.success", { Item::itemsList[itemId]->getItemDisplayName(stack), std::to_string(itemId), std::to_string(count), player->username });
    return 1;
}

} // namespace RevisionEngine

#include "network/command/CommandClearInventory.h"

#include "network/command/CommandException.h"
#include "network/command/CommandServerEmote.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

namespace
{

int clearInventory(InventoryPlayer* inventory, int itemId, int itemDamage)
{
    int removed = 0;
    for (int i = 0; i < 36; ++i)
    {
        ItemStack* stack = inventory->mainInventory[i];
        if (stack != nullptr && (itemId <= -1 || stack->itemID == itemId) && (itemDamage <= -1 || stack->getItemDamage() == itemDamage))
        {
            removed += stack->stackSize;
            delete stack;
            inventory->mainInventory[i] = nullptr;
        }
    }
    for (int i = 0; i < 4; ++i)
    {
        ItemStack* stack = inventory->armorInventory[i];
        if (stack != nullptr && (itemId <= -1 || stack->itemID == itemId) && (itemDamage <= -1 || stack->getItemDamage() == itemDamage))
        {
            removed += stack->stackSize;
            delete stack;
            inventory->armorInventory[i] = nullptr;
        }
    }
    if (removed > 0)
    {
        inventory->onInventoryChanged();
    }
    return removed;
}

} // namespace

std::string CommandClearInventory::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.clear.usage");
}

int CommandClearInventory::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    EntityPlayer* player = args.empty() ? CommandBase::getSenderAsPlayer(isender) : CommandBase::resolvePlayer(isender, args[0]);
    const int itemId = args.size() >= 2 ? parseIntWithMin(isender, args[1], 1) : -1;
    const int itemDamage = args.size() >= 3 ? parseIntWithMin(isender, args[2], 0) : -1;

    const int removed = clearInventory(player->inventory, itemId, itemDamage);
    if (removed == 0)
    {
        throw CommandException("commands.clear.failure", { player->username });
    }
    notifyAdmins(isender, "commands.clear.success", { player->username, std::to_string(removed) });
    return 1;
}

std::vector<std::string> CommandClearInventory::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    // Java 1.5.2: only the username slot (arg 0) completes.
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, CommandServerEmote::gatherConnectedPlayerNames());
    }
    return {};
}

} // namespace RevisionEngine

#include "network/command/CommandEnchant.h"

#include "network/command/CommandException.h"
#include "network/command/CommandServerEmote.h"
#include "world/item/enchantment/Enchantment.h"
#include "world/item/enchantment/EnumEnchantmentType.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"

namespace RevisionEngine
{

std::string CommandEnchant::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.enchant.usage");
}

int CommandEnchant::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.size() < 2)
    {
        throw WrongUsageException("commands.enchant.usage");
    }

    EntityPlayer* player = CommandBase::resolvePlayer(isender, args[0]);
    const int enchantmentId = parseIntBounded(isender, args[1], 0, static_cast<int>(Enchantment::enchantmentsList.size()) - 1);
    int level = 1;

    ItemStack* itemstack = player->getCurrentEquippedItem();
    if (itemstack == nullptr)
    {
        notifyAdmins(isender, "commands.enchant.noItem");
        return 1;
    }

    Enchantment* enchantment = Enchantment::enchantmentsList[enchantmentId];
    if (enchantment == nullptr)
    {
        throw CommandException("commands.enchant.notFound", { std::to_string(enchantmentId) });
    }

    if (itemstack->getItem() == nullptr || !enumEnchantmentTypeCanEnchantItem(enchantment->type, *itemstack->getItem()))
    {
        notifyAdmins(isender, "commands.enchant.cantEnchant");
        return 1;
    }

    if (args.size() >= 3)
    {
        level = parseIntBounded(isender, args[2], enchantment->getMinLevel(), enchantment->getMaxLevel());
    }

    if (itemstack->hasTagCompound())
    {
        nbt::NBTTagList* nbttaglist = itemstack->getEnchantmentTagList();
        if (nbttaglist != nullptr)
        {
            for (int i = 0; i < nbttaglist->tagCount(); ++i)
            {
                nbt::NBTTagCompound* tag = static_cast<nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
                const short existingId = tag->getShort("id");
                if (existingId < 0 || existingId >= static_cast<int>(Enchantment::enchantmentsList.size()) ||
                    Enchantment::enchantmentsList[existingId] == nullptr)
                {
                    continue;
                }
                Enchantment* other = Enchantment::enchantmentsList[existingId];
                if (!other->canApplyTogether(*enchantment))
                {
                    notifyAdmins(isender, "commands.enchant.cantCombine", { enchantment->getTranslatedName(level), other->getTranslatedName(tag->getShort("lvl")) });
                    return 1;
                }
            }
        }
    }

    itemstack->addEnchantment(enchantment, level);
    notifyAdmins(isender, "commands.enchant.success");
    return 1;
}

std::vector<std::string> CommandEnchant::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    // Java 1.5.2: only the username slot (arg 0) completes.
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, CommandServerEmote::gatherConnectedPlayerNames());
    }
    return {};
}

} // namespace RevisionEngine

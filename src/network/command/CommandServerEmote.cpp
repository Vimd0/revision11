#include "network/command/CommandServerEmote.h"

#include "client/Minecraft.h"
#include "network/command/CommandBase.h"
#include "network/command/CommandException.h"
#include "network/command/CommandHandler.h"
#include "network/command/PlayerSelector.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"

namespace RevisionEngine
{

std::string CommandServerEmote::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.me.usage");
}

int CommandServerEmote::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty())
    {
        throw WrongUsageException("commands.me.usage");
    }

    // Java: the emote itself is permission level 0, but selector tokens inside
    // the message resolve only when the sender passes
    // canCommandSenderUseCommand(1, "me"); otherwise every token stays a literal word.
    const bool selectorAllowed = isender->canCommandSenderUseCommand(1, "me");

    std::string words;
    bool matched = false;
    for (const std::string& word : args)
    {
        if (!words.empty())
        {
            words += ' ';
        }
        if (selectorAllowed && PlayerSelector::hasArguments(word))
        {
            const std::string names = PlayerSelector::matchPlayersAsString(isender, word);
            if (!names.empty())
            {
                words += names;
                matched = true;
                continue;
            }
            if (PlayerSelector::matchesMultiplePlayers(word))
            {
                // Java: matchPlayersAsString returning null for an
                // always-multi selector means "no players found".
                throw CommandException("commands.generic.player.notFound");
            }
            matched = true;
            continue;
        }
        words += word;
    }
    if (!matched)
    {
        // Java: WrongUsageException("commands.generic.selector.notFound").
        throw CommandException("commands.generic.selector.notFound");
    }

    client::Minecraft::theMinecraft->broadcastChatMessage("* " + isender->getCommandSenderName() + " " + words);
    return 1;
}

std::vector<std::string> CommandServerEmote::addTabCompletionOptions(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)isender;
    return CommandBase::getListOfStringsMatchingLastWord(args, gatherConnectedPlayerNames());
}

std::vector<std::string> CommandServerEmote::gatherConnectedPlayerNames()
{
    std::vector<std::string> names;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr)
    {
        for (EntityPlayer* player : mc->theWorld->playerEntities)
        {
            if (player != nullptr && !player->username.empty())
            {
                names.push_back(player->username);
            }
        }
    }
    return names;
}

} // namespace RevisionEngine

#include "network/command/CommandDifficulty.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "locale/StatCollector.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

#include <cctype>

namespace RevisionEngine
{

namespace
{

const char* const difficulties[] = { "options.difficulty.peaceful", "options.difficulty.easy", "options.difficulty.normal", "options.difficulty.hard" };

} // namespace

std::string CommandDifficulty::getCommandUsage(ICommandSender*) const
{
    return CommandBase::translate("commands.difficulty.usage");
}

int CommandDifficulty::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    if (args.empty())
    {
        throw WrongUsageException("commands.difficulty.usage");
    }

    const int difficulty = getDifficultyForName(isender, args[0]);

    // MinecraftServer.setDifficultyForAllWorlds (1.5.2): hardcore forces hard,
    // otherwise the setting applies with hostile spawns gated on difficulty > 0.
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr)
    {
        mc->theWorld->difficultySetting = mc->theWorld->getWorldInfo()->isHardcoreModeEnabled() ? 3 : difficulty;
        mc->theWorld->setAllowedMobSpawns(mc->theWorld->difficultySetting > 0, true);
    }

    const std::string difficultyName = StatCollector::translateToLocal(difficulties[difficulty]);
    notifyAdmins(isender, "commands.difficulty.success", { difficultyName });
    return 1;
}

int CommandDifficulty::getDifficultyForName(ICommandSender* isender, const std::string& s) const
{
    auto equalsIgnoreCase = [](const std::string& a, const std::string& b)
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
    };

    if (equalsIgnoreCase(s, "peaceful") || equalsIgnoreCase(s, "p"))
    {
        return 0;
    }
    if (equalsIgnoreCase(s, "easy") || equalsIgnoreCase(s, "e"))
    {
        return 1;
    }
    if (equalsIgnoreCase(s, "normal") || equalsIgnoreCase(s, "n"))
    {
        return 2;
    }
    if (equalsIgnoreCase(s, "hard") || equalsIgnoreCase(s, "h"))
    {
        return 3;
    }
    return parseIntBounded(isender, s, 0, 3);
}

std::vector<std::string> CommandDifficulty::addTabCompletionOptions(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() == 1)
    {
        return getListOfStringsMatchingLastWord(args, { "peaceful", "easy", "normal", "hard" });
    }
    return {};
}

} // namespace RevisionEngine

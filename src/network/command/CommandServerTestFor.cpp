#include "network/command/CommandServerTestFor.h"

#include "network/command/CommandException.h"

namespace RevisionEngine
{

std::string CommandServerTestFor::getCommandName() const
{
    return "testfor";
}

int CommandServerTestFor::getRequiredPermissionLevel() const
{
    return 2;
}

int CommandServerTestFor::processCommand(ICommandSender*, const std::vector<std::string>& args)
{
    if (args.size() != 1)
    {
        throw WrongUsageException("commands.testfor.usage");
    }
    // Java: else if (!(par1ICommandSender instanceof TileEntityCommandBlock))
    // throw new CommandException("commands.testfor.failed").
    // 1.1 has no command blocks, so every sender fails like a plain player would.
    throw CommandException("commands.testfor.failed");
}

int CommandServerTestFor::isUsernameIndex(const std::vector<std::string>& args, int i) const
{
    (void)args;
    // Java: par2 == 0 (the single argument is a username).
    return i == 0 ? 1 : -1;
}

} // namespace RevisionEngine

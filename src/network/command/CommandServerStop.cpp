#include "network/command/CommandServerSave.h"

#include "client/Minecraft.h"
#include "server/LanServerManager.h"

namespace RevisionEngine
{

int CommandServerStop::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    // On the integrated host, "stop" ends the LAN session
    // (Java's dedicated server shutdown); the client stays in the world.
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->getLanServer() != nullptr && mc->getLanServer()->isRunning())
    {
        notifyAdmins(isender, "commands.stop.start");
        mc->getLanServer()->terminate();
    }
    return 1;
}

} // namespace RevisionEngine

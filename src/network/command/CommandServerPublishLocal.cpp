#include "network/command/CommandServerPublishLocal.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

int CommandServerPublishLocal::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr)
    {
        notifyAdmins(isender, "commands.publish.failed");
        return 1;
    }

    // MinecraftServer.shareToLAN(EnumGameType.SURVIVAL, false).
    std::string address;
    if (!mc->isIntegratedServerRunning())
    {
        address = mc->shareToLAN("survival", false);
    }
    if (!address.empty())
    {
        notifyAdmins(isender, "commands.publish.started", { address });
    }
    else
    {
        notifyAdmins(isender, "commands.publish.failed");
    }
    return 1;
}

} // namespace RevisionEngine

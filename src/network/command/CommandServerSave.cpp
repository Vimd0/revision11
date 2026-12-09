#include "network/command/CommandServerSave.h"

#include "client/Minecraft.h"
#include "server/LanServerManager.h"
#include "network/NetServerHandler.h"
#include "world/level/World.h"

namespace RevisionEngine
{

int CommandServerSaveAll::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->theWorld == nullptr)
    {
        return 0;
    }
    isender->sendChatToPlayer(translate("commands.save.start"));
    mc->theWorld->saveWorld(false, nullptr);
    notifyAdmins(isender, "commands.save.success");
    return 1;
}

int CommandServerSaveOn::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr)
    {
        mc->theWorld->setLevelSaving(false); // canNotSave = false → autosave on
        notifyAdmins(isender, "commands.save.enabled");
    }
    return 1;
}

int CommandServerSaveOff::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc != nullptr && mc->theWorld != nullptr)
    {
        mc->theWorld->setLevelSaving(true); // canNotSave = true → autosave off
        notifyAdmins(isender, "commands.save.disabled");
    }
    return 1;
}

} // namespace RevisionEngine

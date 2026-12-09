#include "network/command/CommandServerList.h"

#include "client/Minecraft.h"
#include "network/command/CommandException.h"
#include "network/command/CommandHandler.h"
#include "world/entity/player/EntityPlayer.h"
#include "server/LanServerManager.h"
#include "network/NetServerHandler.h"

namespace RevisionEngine
{

int CommandServerList::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr)
    {
        return 0;
    }

    std::vector<std::string> names;
    if (mc->thePlayer != nullptr)
    {
        names.push_back(mc->thePlayer->username);
    }
    if (mc->getLanServer() != nullptr && mc->getLanServer()->isRunning())
    {
        mc->getLanServer()->forEachHandler([&names](NetServerHandler* handler)
            {
                if (handler->isInWorld())
                {
                    names.push_back(handler->getUsername());
                }
            }
        );
    }

    isender->sendChatToPlayer(translate("commands.players.list", { std::to_string(names.size()), "8" }));
    isender->sendChatToPlayer(CommandBase::joinNiceString(names));
    return 1;
}

} // namespace RevisionEngine

#include "command/ServerCommandManager.h"

#include "command/CommandClearInventory.h"
#include "command/CommandDifficulty.h"
#include "command/CommandEffect.h"
#include "command/CommandEnchant.h"
#include "command/CommandGameMode.h"
#include "command/CommandGameRule.h"
#include "command/CommandDebug.h"
#include "command/CommandGive.h"
#include "command/CommandHelp.h"
#include "command/CommandKill.h"
#include "command/CommandServerAdmin.h"
#include "command/CommandServerEmote.h" // includes CommandServerSay
#include "command/CommandServerTestFor.h"
#include "command/CommandServerKick.h"
#include "command/CommandServerList.h"
#include "command/CommandServerMessage.h"
#include "command/CommandServerPublishLocal.h"
#include "command/CommandServerSave.h" // includes CommandServerStop
#include "command/CommandServerTp.h"
#include "command/CommandSetSpawnpoint.h"
#include "command/CommandShowSeed.h"
#include "command/CommandTick.h"
#include "command/CommandTime.h"
#include "command/CommandWeather.h" // includes CommandToggleDownfall
#include "command/CommandXP.h"

namespace RevisionEngine
{

ServerCommandManager::ServerCommandManager()
{
    // Registration order of net.minecraft.src.ServerCommandManager (1.5.2)
    registerCommand(new CommandTime());
    registerCommand(new CommandGameMode());
    registerCommand(new CommandDifficulty());
    registerCommand(new CommandDefaultGameMode());
    registerCommand(new CommandKill());
    registerCommand(new CommandToggleDownfall());
    registerCommand(new CommandWeather());
    registerCommand(new CommandXP());
    registerCommand(new CommandServerTp());
    registerCommand(new CommandGive());
    registerCommand(new CommandEffect());
    registerCommand(new CommandEnchant());
    registerCommand(new CommandServerEmote());
    registerCommand(new CommandShowSeed());
    registerCommand(new CommandHelp());
    registerCommand(new CommandDebug());
    registerCommand(new CommandServerMessage());
    registerCommand(new CommandServerSay());
    registerCommand(new CommandSetSpawnpoint());
    registerCommand(new CommandGameRule());
    registerCommand(new CommandClearInventory());
    registerCommand(new CommandServerTestFor());
    registerCommand(new CommandServerOp());
    registerCommand(new CommandServerDeop());
    registerCommand(new CommandServerStop());
    registerCommand(new CommandServerSaveAll());
    registerCommand(new CommandServerSaveOff());
    registerCommand(new CommandServerSaveOn());
    registerCommand(new CommandServerBanIp());
    registerCommand(new CommandServerPardonIp());
    registerCommand(new CommandServerBan());
    registerCommand(new CommandServerBanlist());
    registerCommand(new CommandServerPardon());
    registerCommand(new CommandServerKick());
    registerCommand(new CommandServerList());
    registerCommand(new CommandServerWhitelist());
    registerCommand(new CommandServerPublishLocal());

    // Custom
    registerCommand(new CommandTick());
}

} // namespace RevisionEngine

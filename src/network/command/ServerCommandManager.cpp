#include "network/command/ServerCommandManager.h"

#include "network/command/CommandClearInventory.h"
#include "network/command/CommandDifficulty.h"
#include "network/command/CommandEffect.h"
#include "network/command/CommandEnchant.h"
#include "network/command/CommandGameMode.h"
#include "network/command/CommandGameRule.h"
#include "network/command/CommandDebug.h"
#include "network/command/CommandGive.h"
#include "network/command/CommandHelp.h"
#include "network/command/CommandKill.h"
#include "network/command/CommandServerAdmin.h"
#include "network/command/CommandServerEmote.h" // includes CommandServerSay
#include "network/command/CommandServerTestFor.h"
#include "network/command/CommandServerKick.h"
#include "network/command/CommandServerList.h"
#include "network/command/CommandServerMessage.h"
#include "network/command/CommandServerPublishLocal.h"
#include "network/command/CommandServerSave.h" // includes CommandServerStop
#include "network/command/CommandServerTp.h"
#include "network/command/CommandSetSpawnpoint.h"
#include "network/command/CommandShowSeed.h"
#include "network/command/CommandTick.h"
#include "network/command/CommandTime.h"
#include "network/command/CommandWeather.h" // includes CommandToggleDownfall
#include "network/command/CommandXP.h"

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

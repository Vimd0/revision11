#include "command/CommandKill.h"

#include "entity/DamageSource.h"
#include "entity/EntityPlayer.h"

namespace RevisionEngine
{

int CommandKill::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    EntityPlayer* player = CommandBase::getSenderAsPlayer(isender);
    player->attackEntityFrom(DamageSource::outOfWorld, 1000);
    isender->sendChatToPlayer("Ouch. That looks like it hurt.");
    return 1;
}

} // namespace RevisionEngine

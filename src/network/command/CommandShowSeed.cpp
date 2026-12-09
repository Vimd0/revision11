#include "network/command/CommandShowSeed.h"

#include "client/Minecraft.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

namespace RevisionEngine
{

int CommandShowSeed::processCommand(ICommandSender* isender, const std::vector<std::string>& args)
{
    (void)args;
    client::Minecraft* mc = client::Minecraft::theMinecraft;
    if (mc == nullptr || mc->theWorld == nullptr || mc->theWorld->getWorldInfo() == nullptr)
    {
        return 0;
    }
    const std::int64_t seed = mc->theWorld->getWorldInfo()->getRandomSeed();
    isender->sendChatToPlayer("Seed: " + std::to_string(seed));
    return 1;
}

} // namespace RevisionEngine

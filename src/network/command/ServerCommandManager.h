#pragma once

#include "network/command/CommandHandler.h"

namespace RevisionEngine
{

class ServerCommandManager : public CommandHandler
{
public:
    ServerCommandManager();

    static ServerCommandManager* getInstance()
    {
        return instance;
    }

    static void setInstance(ServerCommandManager* manager)
    {
        instance = manager;
    }

private:
    inline static ServerCommandManager* instance = nullptr;
};

} // namespace RevisionEngine

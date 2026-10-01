#include "gui/ThreadConnectToServer.h"

#include "client/Minecraft.h"
#include "common/Session.h"
#include "gui/GuiConnecting.h"
#include "network/NetClientHandler.h"
#include "network/Packet2Handshake.h"

#include <cstdio>
#include <exception>
#include <thread>
#include <utility>

namespace RevisionEngine
{

ThreadConnectToServer::ThreadConnectToServer(client::Minecraft* minecraft, const std::string& s, int i, std::shared_ptr<GuiConnectingState> state) : mc(minecraft), hostName(s), port(i), state(std::move(state))
{
}

void ThreadConnectToServer::start()
{
    client::Minecraft* m = mc;
    std::string host = hostName;
    int portNumber = port;
    std::shared_ptr<GuiConnectingState> stateCopy = state;
    std::thread([m, host, portNumber, stateCopy]()
    {
        try
        {
            std::fprintf(stderr, "[cli] connecting to %s:%d\n", host.c_str(), portNumber);
            NetClientHandler* handler = new NetClientHandler(m, host, portNumber);
            std::fprintf(stderr, "[cli] socket connected\n");
            {
                std::lock_guard<std::mutex> lock(stateCopy->mutex);
                if (stateCopy->cancelled)
                {
                    stateCopy->handler = nullptr;
                    delete handler;
                    return;
                }
                stateCopy->handler = handler;
            }
            handler->addToSendQueue(new Packet2Handshake(m->session->username));
        }
        catch (const std::exception& exception)
        {
            std::fprintf(stderr, "[cli] connect failed: %s\n", exception.what());
            std::lock_guard<std::mutex> lock(stateCopy->mutex);
            if (stateCopy->cancelled)
            {
                return;
            }
            stateCopy->hasError = true;
            stateCopy->error = exception.what();
        }
    }).detach();
    delete this;
}

} // namespace RevisionEngine
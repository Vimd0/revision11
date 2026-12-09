#include "network/NetworkManager.h"

#include "network/DataStream.h"
#include "network/NetHandler.h"
#include "network/packet/Packet.h"
#include "network/Socket.h"

#include <chrono>
#include <stdexcept>
#include <thread>

namespace RevisionEngine
{

std::mutex NetworkManager::threadSyncObject;
int NetworkManager::numReadThreads = 0;
int NetworkManager::numWriteThreads = 0;
int NetworkManager::field_28145_d[256] = {};
int NetworkManager::field_28144_e[256] = {};

NetworkManager::NetworkManager(std::unique_ptr<Socket> socket, const std::string& name, NetHandler* nethandler) : networkSocket(std::move(socket)), netHandler(nethandler), isRunning(false), isServerTerminating(false), isTerminating(false), timeSinceLastRead(0), sendQueueByteLength(0), chunkDataSendCounter(0), field_20100_w(50), name(name)
{
    if (networkSocket)
    {
        networkSocket->setTimeout(0);
        networkSocket->setTrafficClass(24);
    }
    inputBuffer = new DataInputBuffer([this](std::uint8_t* buffer, std::size_t length) -> std::size_t
    {
        Socket* sock = networkSocket.get();
        if (sock == nullptr || !sock->isOpen())
        {
            return 0;
        }
        return sock->read(buffer, length);
    });
    isRunning = true;
    readThread = std::thread([this]() { readThreadRun(); });
    writeThread = std::thread([this]() { writeThreadRun(); });
}

NetworkManager::~NetworkManager()
{
    if (networkSocket)
    {
        networkSocket->close();
    }
    isRunning = false;
    isServerTerminating = true;
    if (readThread.joinable())
    {
        readThread.join();
    }
    if (writeThread.joinable())
    {
        writeThread.join();
    }
    // Before touching any member: this thread captures `this`.
    if (shutdownThread.joinable())
    {
        shutdownThread.join();
    }
    delete inputBuffer;
    inputBuffer = nullptr;
    for (Packet* packet : readPackets)
    {
        delete packet;
    }
    readPackets.clear();
    for (Packet* packet : dataPackets)
    {
        delete packet;
    }
    dataPackets.clear();
    for (Packet* packet : chunkDataPackets)
    {
        delete packet;
    }
    chunkDataPackets.clear();
}

void NetworkManager::readThreadRun()
{
    {
        std::lock_guard<std::mutex> lock(threadSyncObject);
        ++numReadThreads;
    }
    try
    {
        while (isRunning && !isServerTerminating)
        {
            while (readPacket())
            {
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    }
    catch (...)
    {
    }
    {
        std::lock_guard<std::mutex> lock(threadSyncObject);
        --numReadThreads;
    }
}

void NetworkManager::writeThreadRun()
{
    {
        std::lock_guard<std::mutex> lock(threadSyncObject);
        ++numWriteThreads;
    }
    try
    {
        while (isRunning)
        {
            while (sendPacket())
            {
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    }
    catch (...)
    {
    }
    {
        std::lock_guard<std::mutex> lock(threadSyncObject);
        --numWriteThreads;
    }
}

void NetworkManager::addToSendQueue(Packet* packet)
{
    if (isServerTerminating)
    {
        delete packet;
        return;
    }
    std::lock_guard<std::mutex> lock(sendQueueLock);
    sendQueueByteLength += packet->getPacketSize() + 1;
    if (packet->isChunkDataPacket)
    {
        chunkDataPackets.push_back(packet);
    }
    else
    {
        dataPackets.push_back(packet);
    }
}

bool NetworkManager::sendPacket()
{
    bool flag = false;
    try
    {
        for (int drain = 0; drain < 25; ++drain)
        {
            Packet* packet;
            {
                std::lock_guard<std::mutex> lock(sendQueueLock);
                if (dataPackets.empty() ||
                    (chunkDataSendCounter != 0 &&
                     currentTimeMillis() - dataPackets.front()->creationTimeMillis < static_cast<long long>(chunkDataSendCounter)))
                {
                    packet = nullptr;
                }
                else
                {
                    packet = dataPackets.front();
                    dataPackets.erase(dataPackets.begin());
                    sendQueueByteLength -= packet->getPacketSize() + 1;
                }
            }
            if (packet == nullptr)
            {
                break;
            }
            DataOutputBuffer out;
            Packet::writePacket(packet, out);
            if (networkSocket)
            {
                networkSocket->write(out.getData().data(), out.getData().size());
            }
            field_28144_e[packet->getPacketId()] += packet->getPacketSize() + 1;
            delete packet;
            flag = true;
        }
        if (field_20100_w-- <= 0 && !chunkDataPackets.empty() && (chunkDataSendCounter == 0 || currentTimeMillis() - chunkDataPackets.front()->creationTimeMillis >= static_cast<long long>(chunkDataSendCounter)))
        {
            Packet* packet1;
            {
                std::lock_guard<std::mutex> lock(sendQueueLock);
                packet1 = chunkDataPackets.front();
                chunkDataPackets.erase(chunkDataPackets.begin());
                sendQueueByteLength -= packet1->getPacketSize() + 1;
            }
            DataOutputBuffer out;
            Packet::writePacket(packet1, out);
            if (networkSocket)
            {
                networkSocket->write(out.getData().data(), out.getData().size());
            }
            field_28144_e[packet1->getPacketId()] += packet1->getPacketSize() + 1;
            field_20100_w = 0;
            delete packet1;
            flag = true;
        }
    }
    catch (const std::exception&)
    {
        if (!isTerminating)
        {
            onNetworkError("send failed");
        }
        return false;
    }
    return flag;
}

bool NetworkManager::readPacket()
{
    bool flag = false;
    try
    {
        Packet* packet = Packet::readPacket(*inputBuffer, netHandler->isServerHandler());
        if (packet != nullptr)
        {
            field_28145_d[packet->getPacketId()] += packet->getPacketSize() + 1;
            {
                std::lock_guard<std::mutex> lock(readPacketsLock);
                readPackets.push_back(packet);
            }
            flag = true;
        }
        else if (isTerminating)
        {
            return false;
        }
        else
        {
            onNetworkError("disconnect.endOfStream");
        }
    }
    catch (const std::exception&)
    {
        if (!isTerminating)
        {
            onNetworkError("read failed");
        }
        return false;
    }
    return flag;
}

void NetworkManager::onNetworkError(const std::string& message)
{
    if (message.compare(0, 11, "disconnect.") == 0)
    {
        networkShutdown(message, {});
    }
    else
    {
        networkShutdown("disconnect.genericReason", {"Internal exception: " + message});
    }
}

void NetworkManager::networkShutdown(const std::string& s, const std::vector<std::string>& arguments)
{
    if (!isRunning)
    {
        return;
    }
    isTerminating = true;
    terminationReason = s;
    terminationArguments = arguments;
    isRunning = false;
    if (networkSocket)
    {
        networkSocket->close();
    }
}

void NetworkManager::processReadPackets()
{
    {
        std::lock_guard<std::mutex> lock(sendQueueLock);
        if (sendQueueByteLength > 0x100000)
        {
            networkShutdown("disconnect.overflow", {});
        }
    }
    bool hadPackets = false;
    {
        std::lock_guard<std::mutex> lock(readPacketsLock);
        hadPackets = !readPackets.empty();
    }
    if (!hadPackets)
    {
        const long long now = currentTimeMillis();
        if (timeSinceLastRead == 0)
        {
            timeSinceLastRead = now;
        }
        else if (now - timeSinceLastRead >= 12000)
        {
            timeSinceLastRead = now;
            networkShutdown("disconnect.timeout", {});
        }
    }
    else
    {
        timeSinceLastRead = 0;
    }
    for (int i = 1000; i-- >= 0;)
    {
        Packet* packet = nullptr;
        {
            std::lock_guard<std::mutex> lock(readPacketsLock);
            if (readPackets.empty())
            {
                break;
            }
            packet = readPackets.front();
            readPackets.erase(readPackets.begin());
        }
        if (netHandler->canProcessPacket(packet))
        {
            packet->processPacket(netHandler);
        }
        else
        {
            // Dropped before dispatch. It is still deleted below, and the
            // handler decides whether this is worth disconnecting over.
        }
        delete packet;
    }
    bool readQueueEmpty = true;
    if (isTerminating)
    {
        {
            std::lock_guard<std::mutex> lock(readPacketsLock);
            readQueueEmpty = readPackets.empty();
        }
        if (readQueueEmpty)
        {
            netHandler->handleErrorMessage(terminationReason, terminationArguments);
        }
    }
}

void NetworkManager::serverShutdown()
{
    if (isServerTerminating)
    {
        return;
    }
    isServerTerminating = true;
    if (shutdownThread.joinable())
    {
        shutdownThread.join();
    }
    shutdownThread = std::thread([this]()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        if (isRunning)
        {
            networkShutdown("disconnect.closed", {});
        }
    });
}

bool NetworkManager::isRunningInternal() const
{
    return isRunning;
}

bool NetworkManager::getIsTerminating() const
{
    return isTerminating;
}

} // namespace RevisionEngine
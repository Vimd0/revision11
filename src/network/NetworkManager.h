#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace RevisionEngine
{

class NetHandler;
class Packet;
class Socket;

class NetworkManager
{
public:
    static std::mutex threadSyncObject;
    static int numReadThreads;
    static int numWriteThreads;
    static int field_28145_d[256];
    static int field_28144_e[256];

    NetworkManager(std::unique_ptr<Socket> socket, const std::string& name, NetHandler* nethandler);
    ~NetworkManager();

    NetworkManager(const NetworkManager&) = delete;
    NetworkManager& operator=(const NetworkManager&) = delete;

    void addToSendQueue(Packet* packet);
    void processReadPackets();
    void networkShutdown(const std::string& s, const std::vector<std::string>& arguments);
    void serverShutdown();

    bool isRunningInternal() const;
    bool getIsTerminating() const;

private:
    void readThreadRun();
    void writeThreadRun();
    bool readPacket();
    bool sendPacket();
    void onNetworkError(const std::string& message);

    std::unique_ptr<Socket> networkSocket;
    std::mutex sendQueueLock;
    std::mutex readPacketsLock;
    NetHandler* netHandler;
    std::vector<Packet*> readPackets;
    std::vector<Packet*> dataPackets;
    std::vector<Packet*> chunkDataPackets;
    std::thread readThread;
    std::thread writeThread;
    std::thread shutdownThread;
    std::atomic<bool> isRunning;
    std::atomic<bool> isServerTerminating;
    std::atomic<bool> isTerminating;
    bool isConnecting;
    std::string terminationReason;
    std::vector<std::string> terminationArguments;
    long long timeSinceLastRead;
    int sendQueueByteLength;
    int chunkDataSendCounter;
    int field_20100_w;
    std::string name;
    class DataInputBuffer* inputBuffer;
};

} // namespace RevisionEngine
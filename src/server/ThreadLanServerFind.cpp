#include "server/ThreadLanServerFind.h"

#include "server/LanServerList.h"

#include <atomic>
#include <cstring>
#include <mutex>
#include <thread>

#include <WinSock2.h>
#include <ws2tcpip.h>

namespace RevisionEngine
{

namespace
{

std::mutex findMutex;
std::thread findThread;
SOCKET findSocket = INVALID_SOCKET;
std::atomic<bool> findStop;
std::atomic<bool> findRunning;

const char* const MULTICAST_GROUP = "224.0.2.60";
const unsigned short MULTICAST_PORT = 4445;

void runFindThread()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        findRunning = false;
        return;
    }
    const SOCKET sock = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET)
    {
        findRunning = false;
        WSACleanup();
        return;
    }
    {
        std::lock_guard<std::mutex> guard(findMutex);
        findSocket = sock;
    }

    sockaddr_in local;
    std::memset(&local, 0, sizeof(local));
    local.sin_family = AF_INET;
    local.sin_addr.s_addr = htonl(INADDR_ANY);
    local.sin_port = 0;
    if (::bind(sock, reinterpret_cast<const sockaddr*>(&local), sizeof(local)) == SOCKET_ERROR)
    {
        std::lock_guard<std::mutex> guard(findMutex);
        findSocket = INVALID_SOCKET;
        ::closesocket(sock);
        findRunning = false;
        WSACleanup();
        return;
    }

    const int ttl = 1;
    ::setsockopt(sock, IPPROTO_IP, IP_MULTICAST_TTL, reinterpret_cast<const char*>(&ttl), sizeof(ttl));
    const BOOL loopback = TRUE;
    ::setsockopt(sock, IPPROTO_IP, IP_MULTICAST_LOOP, reinterpret_cast<const char*>(&loopback), sizeof(loopback));
    const BOOL broadcast = TRUE;
    ::setsockopt(sock, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&broadcast), sizeof(broadcast));

    // Vanilla sends a 128-byte datagram whose contents are ignored.
    const char pingPayload[128] = {};
    sockaddr_in multicastTarget;
    std::memset(&multicastTarget, 0, sizeof(multicastTarget));
    multicastTarget.sin_family = AF_INET;
    multicastTarget.sin_port = htons(MULTICAST_PORT);
    inet_pton(AF_INET, MULTICAST_GROUP, &multicastTarget.sin_addr);

    sockaddr_in broadcastTarget = multicastTarget;
    broadcastTarget.sin_addr.s_addr = htonl(INADDR_BROADCAST);

    int pingCountdown = 0;
    char buffer[1024];
    while (!findStop)
    {
        if (--pingCountdown <= 0)
        {
            pingCountdown = 15;
            ::sendto(sock, pingPayload, static_cast<int>(sizeof(pingPayload)), 0, reinterpret_cast<const sockaddr*>(&multicastTarget), sizeof(multicastTarget));
            ::sendto(sock, pingPayload, static_cast<int>(sizeof(pingPayload)), 0, reinterpret_cast<const sockaddr*>(&broadcastTarget), sizeof(broadcastTarget));
        }

        // Wait briefly rather than blocking in recvfrom so the ping cadence is
        // kept even when nothing is arriving, and so stop() is responsive.
        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(sock, &readSet);
        timeval wait;
        wait.tv_sec = 0;
        wait.tv_usec = 100000;
        const int ready = ::select(0, &readSet, nullptr, nullptr, &wait);
        if (ready == SOCKET_ERROR)
        {
            break;
        }
        if (ready == 0)
        {
            continue;
        }

        sockaddr_in from;
        std::memset(&from, 0, sizeof(from));
        int fromLength = static_cast<int>(sizeof(from));
        const int received = ::recvfrom(sock, buffer, static_cast<int>(sizeof(buffer)), 0, reinterpret_cast<sockaddr*>(&from), &fromLength);
        if (received == SOCKET_ERROR)
        {
            if (WSAGetLastError() == WSAETIMEDOUT || WSAGetLastError() == WSAEWOULDBLOCK)
            {
                continue;
            }
            break;
        }
        // Ignore our own 128-byte discovery ping coming back to us.
        if (received == static_cast<int>(sizeof(pingPayload))
            && std::memcmp(buffer, pingPayload, sizeof(pingPayload)) == 0)
        {
            continue;
        }
        char host[INET_ADDRSTRLEN] = {0};
        inet_ntop(AF_INET, &from.sin_addr, host, INET_ADDRSTRLEN);
        LanServerList::getInstance().handleBroadcast(std::string(buffer, static_cast<std::size_t>(received)), host);
    }

    std::lock_guard<std::mutex> guard(findMutex);
    findSocket = INVALID_SOCKET;
    ::closesocket(sock);
    findRunning = false;
    WSACleanup();
}

} // namespace

void ThreadLanServerFind::start()
{
    std::lock_guard<std::mutex> guard(findMutex);
    if (findRunning || findThread.joinable())
    {
        return;
    }
    findStop = false;
    findRunning = true;
    findThread = std::thread(runFindThread);
}

void ThreadLanServerFind::stop()
{
    findStop = true;
    {
        std::lock_guard<std::mutex> guard(findMutex);
        if (findSocket != INVALID_SOCKET)
        {
            ::closesocket(findSocket);
            findSocket = INVALID_SOCKET;
        }
    }
    if (findThread.joinable())
    {
        findThread.join();
    }
    std::lock_guard<std::mutex> guard(findMutex);
    findRunning = false;
}

bool ThreadLanServerFind::isRunning()
{
    return findRunning;
}

} // namespace RevisionEngine
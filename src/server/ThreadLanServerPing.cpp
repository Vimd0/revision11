#include "server/ThreadLanServerPing.h"

#include <atomic>
#include <chrono>
#include <cstring>
#include <mutex>
#include <thread>

#include <WinSock2.h>
#include <ws2tcpip.h>

namespace RevisionEngine
{

namespace
{

std::mutex pingMutex;
std::thread pingThread;
std::string pingMotd;
std::string pingAddress;
std::atomic<bool> pingStop;

void runPingThread()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        return;
    }

    std::string motd;
    std::string address;
    {
        std::lock_guard<std::mutex> guard(pingMutex);
        motd = pingMotd;
        address = pingAddress;
    }
    const std::string payload = ThreadLanServerPing::getPingResponse(motd, address);

    // Announce socket: periodic multicast so a passively listening client sees
    // the game. This alone is not enough - see the responder below.
    const SOCKET announceSocket = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (announceSocket == INVALID_SOCKET)
    {
        WSACleanup();
        return;
    }

    const int ttl = 1;
    ::setsockopt(announceSocket, IPPROTO_IP, IP_MULTICAST_TTL, reinterpret_cast<const char*>(&ttl), sizeof(ttl));

    sockaddr_in destination;
    std::memset(&destination, 0, sizeof(destination));
    destination.sin_family = AF_INET;
    destination.sin_port = htons(4445);
    inet_pton(AF_INET, "224.0.2.60", &destination.sin_addr);

    const SOCKET responderSocket = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    bool responderReady = false;
    if (responderSocket != INVALID_SOCKET)
    {
        const BOOL reuse = TRUE;
        ::setsockopt(responderSocket, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));

        sockaddr_in local;
        std::memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_addr.s_addr = htonl(INADDR_ANY);
        local.sin_port = htons(4445);
        if (::bind(responderSocket, reinterpret_cast<const sockaddr*>(&local), sizeof(local)) != SOCKET_ERROR)
        {
            ip_mreq membership;
            std::memset(&membership, 0, sizeof(membership));
            inet_pton(AF_INET, "224.0.2.60", &membership.imr_multiaddr);
            membership.imr_interface.s_addr = htonl(INADDR_ANY);
            ::setsockopt(responderSocket, IPPROTO_IP, IP_ADD_MEMBERSHIP, reinterpret_cast<const char*>(&membership), sizeof(membership));
            responderReady = true;
        }
    }

    int announceCountdown = 0;
    while (!pingStop)
    {
        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(announceSocket, &readSet);
        int highest = static_cast<int>(announceSocket);
        if (responderReady)
        {
            FD_SET(responderSocket, &readSet);
            if (static_cast<int>(responderSocket) > highest)
            {
                highest = static_cast<int>(responderSocket);
            }
        }

        timeval timeout;
        timeout.tv_sec = 0;
        timeout.tv_usec = 100000;
        const int ready = ::select(highest + 1, &readSet, nullptr, nullptr, &timeout);
        if (ready == SOCKET_ERROR)
        {
            break;
        }

        if (responderReady && FD_ISSET(responderSocket, &readSet))
        {
            char buffer[1024];
            sockaddr_in from;
            std::memset(&from, 0, sizeof(from));
            int fromLength = static_cast<int>(sizeof(from));
            const int received = ::recvfrom(responderSocket, buffer, static_cast<int>(sizeof(buffer)), 0,
                reinterpret_cast<sockaddr*>(&from), &fromLength);
            if (received > 0)
            {
                // Answer the querier's own address:port so the reply is routed
                // directly instead of depending on multicast delivery.
                ::sendto(responderSocket, payload.c_str(), static_cast<int>(payload.size()), 0, reinterpret_cast<const sockaddr*>(&from), sizeof(from));
            }
        }

        if (--announceCountdown <= 0)
        {
            announceCountdown = 15;
            ::sendto(announceSocket, payload.c_str(), static_cast<int>(payload.size()), 0, reinterpret_cast<const sockaddr*>(&destination), sizeof(destination));
        }
    }

    if (responderSocket != INVALID_SOCKET)
    {
        ::closesocket(responderSocket);
    }
    ::closesocket(announceSocket);
    WSACleanup();
}

} // namespace

void ThreadLanServerPing::start(const std::string& motd, const std::string& address)
{
    std::lock_guard<std::mutex> guard(pingMutex);
    if (pingThread.joinable())
    {
        return;
    }
    pingMotd = motd;
    pingAddress = address;
    pingStop = false;
    pingThread = std::thread(runPingThread);
}

void ThreadLanServerPing::stop()
{
    pingStop = true;
    if (pingThread.joinable())
    {
        pingThread.join();
    }
    std::lock_guard<std::mutex> guard(pingMutex);
    pingMotd.clear();
    pingAddress.clear();
}

std::string ThreadLanServerPing::getPingResponse(const std::string& motd, const std::string& address)
{
    return "[MOTD]" + motd + "[/MOTD]" + "[AD]" + address + "[/AD]";
}

std::string ThreadLanServerPing::getMotdFromPingResponse(const std::string& response)
{
    const std::size_t start = response.find("[MOTD]");
    if (start == std::string::npos)
    {
        return "missing motd";
    }
    const std::size_t end = response.find("[/MOTD]", start + 6);
    if (end == std::string::npos || end < start)
    {
        return "missing motd";
    }
    return response.substr(start + 6, end - start - 6);
}

std::string ThreadLanServerPing::getAdFromPingResponse(const std::string& response)
{
    const std::size_t start = response.find("[AD]");
    if (start == std::string::npos)
    {
        return "missing ad";
    }
    const std::size_t end = response.find("[/AD]", start + 4);
    if (end == std::string::npos || end < start)
    {
        return "missing ad";
    }
    return response.substr(start + 4, end - start - 4);
}

} // namespace RevisionEngine
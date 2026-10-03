#include "network/SocketCompat.h"

#include <stdexcept>
#include <string>

#if !defined(_WIN32)
#  include <ctime>
#endif

namespace RevisionEngine::net
{

void ensureSocketLibrary()
{
#if defined(_WIN32)
    static WSADATA wsaData;
    static bool initialized = false;
    if (!initialized)
    {
        const int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
        if (result != 0)
        {
            throw std::runtime_error("Failed to initialize Winsock: " + std::to_string(result));
        }
        initialized = true;
    }
#endif
}

void releaseSocketLibrary()
{
#if defined(_WIN32)
    WSACleanup();
#endif
}

int lastSocketError()
{
#if defined(_WIN32)
    return WSAGetLastError();
#else
    return errno;
#endif
}

bool errorIsInterrupted()
{
#if defined(_WIN32)
    return lastSocketError() == WSAEINTR;
#else
    return lastSocketError() == EINTR;
#endif
}

void closeSocketHandle(SocketHandle handle)
{
#if defined(_WIN32)
    ::closesocket(handle);
#else
    ::close(handle);
#endif
}

void setReuseAddress(SocketHandle handle, bool enable)
{
#if defined(_WIN32)
    const BOOL reuse = enable ? TRUE : FALSE;
    ::setsockopt(handle, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
#else
    const int reuse = enable ? 1 : 0;
    ::setsockopt(handle, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));
#endif
}

void setBroadcast(SocketHandle handle, bool enable)
{
#if defined(_WIN32)
    const BOOL broadcast = enable ? TRUE : FALSE;
    ::setsockopt(handle, SOL_SOCKET, SO_BROADCAST,
        reinterpret_cast<const char*>(&broadcast), sizeof(broadcast));
#else
    const int broadcast = enable ? 1 : 0;
    ::setsockopt(handle, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&broadcast), sizeof(broadcast));
#endif
}

void setMulticastTtl(SocketHandle handle, int ttl)
{
    ::setsockopt(handle, IPPROTO_IP, IP_MULTICAST_TTL,
        reinterpret_cast<const char*>(&ttl), sizeof(ttl));
}

void setMulticastLoop(SocketHandle handle, bool enable)
{
#if defined(_WIN32)
    // Winsock takes a DWORD for IP_MULTICAST_LOOP, not a BOOL or u_char.
    const DWORD loop = enable ? 1u : 0u;
    ::setsockopt(handle, IPPROTO_IP, IP_MULTICAST_LOOP, reinterpret_cast<const char*>(&loop), sizeof(loop));
#else
    const unsigned char loop = enable ? 1u : 0u;
    ::setsockopt(handle, IPPROTO_IP, IP_MULTICAST_LOOP, reinterpret_cast<const char*>(&loop), sizeof(loop));
#endif
}

void setReceiveTimeout(SocketHandle handle, std::int32_t millis)
{
#if defined(_WIN32)
    const DWORD timeout = static_cast<DWORD>(millis);
    ::setsockopt(handle, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
#else
    timeval timeout;
    timeout.tv_sec = millis / 1000;
    timeout.tv_usec = (millis % 1000) * 1000;
    ::setsockopt(handle, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
#endif
}

void setSendTimeout(SocketHandle handle, std::int32_t millis)
{
#if defined(_WIN32)
    const DWORD timeout = static_cast<DWORD>(millis);
    ::setsockopt(handle, SOL_SOCKET, SO_SNDTIMEO,
        reinterpret_cast<const char*>(&timeout), sizeof(timeout));
#else
    timeval timeout;
    timeout.tv_sec = millis / 1000;
    timeout.tv_usec = (millis % 1000) * 1000;
    ::setsockopt(handle, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
#endif
}

void sleepMillis(int millis)
{
    if (millis <= 0)
    {
        return;
    }
#if defined(_WIN32)
    ::Sleep(static_cast<DWORD>(millis));
#else
    timespec request;
    request.tv_sec = millis / 1000;
    request.tv_nsec = static_cast<long>(millis % 1000) * 1000000L;
    ::nanosleep(&request, nullptr);
#endif
}

} // namespace RevisionEngine::net
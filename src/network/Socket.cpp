#include "network/Socket.h"

#include <winsock2.h>
#include <ws2tcpip.h>

#include <stdexcept>

namespace RevisionEngine
{

namespace
{

void ensureWinsock()
{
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
}

} // namespace

Socket::Socket() : socketHandle(0), open(false), listening(false)
{
}

Socket::~Socket()
{
    close();
}

Socket::Socket(Socket&& other) noexcept : socketHandle(other.socketHandle), open(other.open), listening(other.listening)
{
    other.socketHandle = 0;
    other.open = false;
    other.listening = false;
}

Socket& Socket::operator=(Socket&& other) noexcept
{
    if (this != &other)
    {
        close();
        socketHandle = other.socketHandle;
        open = other.open;
        listening = other.listening;
        other.socketHandle = 0;
        other.open = false;
        other.listening = false;
    }
    return *this;
}

void Socket::connect(const std::string& host, unsigned short port)
{
    ensureWinsock();

    addrinfo hints;
    std::memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    addrinfo* result = nullptr;
    const std::string portString = std::to_string(port);
    const int error = getaddrinfo(host.c_str(), portString.c_str(), &hints, &result);
    if (error != 0)
    {
        throw std::runtime_error("Failed to resolve host \"" + host + "\": " + std::to_string(error));
    }

    SOCKET sock = INVALID_SOCKET;
    int lastError = 0;
    for (int attempt = 0; attempt < 4; ++attempt)
    {
        sock = INVALID_SOCKET;
        lastError = 0;
        for (addrinfo* ai = result; ai != nullptr; ai = ai->ai_next)
        {
            sock = ::socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
            if (sock == INVALID_SOCKET)
            {
                lastError = WSAGetLastError();
                break;
            }
            if (::connect(sock, ai->ai_addr, static_cast<int>(ai->ai_addrlen)) == SOCKET_ERROR)
            {
                lastError = WSAGetLastError();
                closesocket(sock);
                sock = INVALID_SOCKET;
                continue;
            }
            break;
        }
        if (sock != INVALID_SOCKET)
        {
            break;
        }
        // A just-listening socket can refuse the first connect while the host
        // finishes binding; retry briefly before surfacing the failure.
        if (attempt < 3)
        {
            ::Sleep(400);
        }
    }
    freeaddrinfo(result);

    if (sock == INVALID_SOCKET)
    {
        throw std::runtime_error("Unable to connect to \"" + host + "\" port " + std::to_string(port) + " (error " + std::to_string(lastError) + ")");
    }
    socketHandle = static_cast<std::uintptr_t>(sock);
    open = true;
}

void Socket::listen(unsigned short port)
{
    ensureWinsock();
    if (open || listening)
    {
        throw std::runtime_error("Socket is already in use");
    }

    SOCKET sock = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET)
    {
        throw std::runtime_error("Failed to create listening socket");
    }

    const BOOL reuse = TRUE;
    ::setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));

    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (::bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR)
    {
        const int error = WSAGetLastError();
        ::closesocket(sock);
        throw std::runtime_error("Failed to bind LAN server socket (error " + std::to_string(error) + ")");
    }
    if (::listen(sock, 4) == SOCKET_ERROR)
    {
        const int error = WSAGetLastError();
        ::closesocket(sock);
        throw std::runtime_error("Failed to listen on LAN server socket (error " + std::to_string(error) + ")");
    }

    socketHandle = static_cast<std::uintptr_t>(sock);
    listening = true;
}

std::unique_ptr<Socket> Socket::accept()
{
    if (!listening)
    {
        return nullptr;
    }
    sockaddr_in client;
    for (;;)
    {
        std::memset(&client, 0, sizeof(client));
        int length = static_cast<int>(sizeof(client));
        const SOCKET connected = ::accept(static_cast<SOCKET>(socketHandle),
            reinterpret_cast<sockaddr*>(&client), &length);
        if (connected != INVALID_SOCKET)
        {
            std::unique_ptr<Socket> result = std::make_unique<Socket>();
            result->socketHandle = static_cast<std::uintptr_t>(connected);
            result->open = true;
            return result;
        }
        if (WSAGetLastError() != WSAEINTR)
        {
            return nullptr;
        }
    }
}

unsigned short Socket::getLocalPort() const
{
    if (!open && !listening)
    {
        return 0;
    }
    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    int length = static_cast<int>(sizeof(addr));
    if (::getsockname(static_cast<SOCKET>(socketHandle), reinterpret_cast<sockaddr*>(&addr), &length) == SOCKET_ERROR)
    {
        return 0;
    }
    return ntohs(addr.sin_port);
}

std::string Socket::getRemoteAddress() const
{
    if (!open)
    {
        return {};
    }
    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    int length = static_cast<int>(sizeof(addr));
    if (::getpeername(static_cast<SOCKET>(socketHandle), reinterpret_cast<sockaddr*>(&addr), &length) == SOCKET_ERROR)
    {
        return {};
    }
    char buffer[INET_ADDRSTRLEN] = {};
    if (::inet_ntop(AF_INET, &addr.sin_addr, buffer, sizeof(buffer)) == nullptr)
    {
        return {};
    }
    return buffer;
}

void Socket::setTimeout(int millis)
{
    if (!open)
    {
        return;
    }
    const DWORD timeout = static_cast<DWORD>(millis);
    ::setsockopt(static_cast<SOCKET>(socketHandle), SOL_SOCKET, SO_RCVTIMEO,
        reinterpret_cast<const char*>(&timeout), sizeof(timeout));
}

void Socket::setTrafficClass(int value)
{
    if (!open)
    {
        return;
    }
    const int v = value;
    ::setsockopt(static_cast<SOCKET>(socketHandle), IPPROTO_IP, IP_TOS,
        reinterpret_cast<const char*>(&v), sizeof(v));
}

std::size_t Socket::read(std::uint8_t* buffer, std::size_t length)
{
    if (!open)
    {
        return 0;
    }
    const int received = ::recv(static_cast<SOCKET>(socketHandle),
        reinterpret_cast<char*>(buffer), static_cast<int>(length), 0);
    if (received <= 0)
    {
        return 0;
    }
    return static_cast<std::size_t>(received);
}

void Socket::write(const std::uint8_t* buffer, std::size_t length)
{
    if (!open)
    {
        throw std::runtime_error("Socket is not open");
    }
    std::size_t sent = 0;
    while (sent < length)
    {
        const int result = ::send(static_cast<SOCKET>(socketHandle),
            reinterpret_cast<const char*>(buffer + sent), static_cast<int>(length - sent), 0);
        if (result == SOCKET_ERROR)
        {
            throw std::runtime_error("Failed to write to socket");
        }
        sent += static_cast<std::size_t>(result);
    }
}

void Socket::close()
{
    if (open || listening)
    {
        ::shutdown(static_cast<SOCKET>(socketHandle), SD_BOTH);
        ::closesocket(static_cast<SOCKET>(socketHandle));
        socketHandle = 0;
        open = false;
        listening = false;
    }
}

bool Socket::isOpen() const
{
    return open;
}

} // namespace RevisionEngine
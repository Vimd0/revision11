#include "network/Socket.h"

#include "network/SocketCompat.h"

#include <cstring>
#include <stdexcept>

namespace RevisionEngine
{

namespace
{

using net::kInvalidSocket;
using net::kSocketError;
using net::SocketHandle;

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
    net::ensureSocketLibrary();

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

    SocketHandle sock = kInvalidSocket;
    int lastError = 0;
    for (int attempt = 0; attempt < 4; ++attempt)
    {
        sock = kInvalidSocket;
        lastError = 0;
        for (addrinfo* ai = result; ai != nullptr; ai = ai->ai_next)
        {
            sock = ::socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
            if (sock == kInvalidSocket)
            {
                lastError = net::lastSocketError();
                break;
            }
            if (::connect(sock, ai->ai_addr, static_cast<int>(ai->ai_addrlen)) == kSocketError)
            {
                lastError = net::lastSocketError();
                net::closeSocketHandle(sock);
                sock = kInvalidSocket;
                continue;
            }
            break;
        }
        if (sock != kInvalidSocket)
        {
            break;
        }
        // A just-listening socket can refuse the first connect while the host
        // finishes binding; retry briefly before surfacing the failure.
        if (attempt < 3)
        {
            net::sleepMillis(400);
        }
    }
    freeaddrinfo(result);

    if (sock == kInvalidSocket)
    {
        throw std::runtime_error("Unable to connect to \"" + host + "\" port " + std::to_string(port) + " (error " + std::to_string(lastError) + ")");
    }
    socketHandle = static_cast<std::uintptr_t>(sock);
    open = true;
}

void Socket::listen(unsigned short port)
{
    net::ensureSocketLibrary();
    if (open || listening)
    {
        throw std::runtime_error("Socket is already in use");
    }

    SocketHandle sock = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == kInvalidSocket)
    {
        throw std::runtime_error("Failed to create listening socket");
    }

    net::setReuseAddress(sock, true);

    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (::bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == kSocketError)
    {
        const int error = net::lastSocketError();
        net::closeSocketHandle(sock);
        throw std::runtime_error("Failed to bind LAN server socket (error " + std::to_string(error) + ")");
    }
    if (::listen(sock, 4) == kSocketError)
    {
        const int error = net::lastSocketError();
        net::closeSocketHandle(sock);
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
        socklen_t length = static_cast<socklen_t>(sizeof(client));
        const SocketHandle connected = ::accept(static_cast<SocketHandle>(socketHandle), reinterpret_cast<sockaddr*>(&client), &length);
        if (connected != kInvalidSocket)
        {
            std::unique_ptr<Socket> result = std::make_unique<Socket>();
            result->socketHandle = static_cast<std::uintptr_t>(connected);
            result->open = true;
            return result;
        }
        if (!net::errorIsInterrupted())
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
    socklen_t length = static_cast<socklen_t>(sizeof(addr));
    if (::getsockname(static_cast<SocketHandle>(socketHandle), reinterpret_cast<sockaddr*>(&addr), &length) == kSocketError)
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
    socklen_t length = static_cast<socklen_t>(sizeof(addr));
    if (::getpeername(static_cast<SocketHandle>(socketHandle), reinterpret_cast<sockaddr*>(&addr), &length) == kSocketError)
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
    net::setReceiveTimeout(static_cast<SocketHandle>(socketHandle), static_cast<std::int32_t>(millis));
    net::setSendTimeout(static_cast<SocketHandle>(socketHandle), static_cast<std::int32_t>(millis));
}

void Socket::setTrafficClass(int value)
{
    if (!open)
    {
        return;
    }
    const int v = value;
    ::setsockopt(static_cast<SocketHandle>(socketHandle), IPPROTO_IP, IP_TOS, reinterpret_cast<const char*>(&v), sizeof(v));
}

std::size_t Socket::read(std::uint8_t* buffer, std::size_t length)
{
    if (!open)
    {
        return 0;
    }
    const int received = ::recv(static_cast<SocketHandle>(socketHandle), reinterpret_cast<char*>(buffer), static_cast<int>(length), 0);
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
        const int result = ::send(static_cast<SocketHandle>(socketHandle), reinterpret_cast<const char*>(buffer + sent), static_cast<int>(length - sent), 0);
        if (result == kSocketError)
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
#if defined(_WIN32)
        ::shutdown(static_cast<SocketHandle>(socketHandle), SD_BOTH);
#else
        ::shutdown(static_cast<SocketHandle>(socketHandle), SHUT_RDWR);
#endif
        net::closeSocketHandle(static_cast<SocketHandle>(socketHandle));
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
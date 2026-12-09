#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace RevisionEngine
{

// Thin cross-platform TCP socket wrapper.
class Socket
{
public:
    Socket();
    ~Socket();

    Socket(Socket&& other) noexcept;
    Socket& operator=(Socket&& other) noexcept;
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    void connect(const std::string& host, unsigned short port);
    void listen(unsigned short port);

    std::unique_ptr<Socket> accept();

    unsigned short getLocalPort() const;
    std::string getRemoteAddress() const;

    void setTimeout(int millis);
    void setTrafficClass(int value);

    std::size_t read(std::uint8_t* buffer, std::size_t length);
    void write(const std::uint8_t* buffer, std::size_t length);

    void close();
    bool isOpen() const;
    bool isListening() const
    {
        return listening;
    }

private:
    std::uintptr_t socketHandle;
    bool open;
    bool listening;
};

} // namespace RevisionEngine
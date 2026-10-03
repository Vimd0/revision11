#pragma once

#include <cstddef>
#include <cstdint>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <cerrno>
#include <ctime>
#endif

namespace RevisionEngine::net
{

#if defined(_WIN32)
using SocketHandle = SOCKET;
constexpr SocketHandle kInvalidSocket = INVALID_SOCKET;
constexpr int kSocketError = SOCKET_ERROR;
#else
using SocketHandle = int;
constexpr SocketHandle kInvalidSocket = -1;
constexpr int kSocketError = -1;
#endif

// Non-blocking read on a UDP socket: the LAN discovery threads poll with
// select(), so a timeout is an expected outcome rather than a failure.
#if defined(_WIN32)
constexpr int kTimedOutError = WSAETIMEDOUT;
constexpr int kWouldBlockError = WSAEWOULDBLOCK;
#else
constexpr int kTimedOutError = EAGAIN;
constexpr int kWouldBlockError = EWOULDBLOCK;
#endif

// Resets the socket library exactly once per process. A no-op on POSIX,
// where the kernel provides the stack. Throws std::runtime_error on failure,
// matching the behaviour Socket::connect previously relied on.
void ensureSocketLibrary();

// Counterpart to ensureSocketLibrary() for the LAN discovery threads, which
// bracket a UDP multicast session. WSACleanup() on Windows, no-op on POSIX.
void releaseSocketLibrary();

// Last error for the calling thread, normalised across the two families.
int lastSocketError();

// True when lastSocketError() indicates the operation was interrupted and is
// therefore worth retrying (accept() in Socket::accept).
bool errorIsInterrupted();

void closeSocketHandle(SocketHandle handle);

// Socket-option boolean. Winsock's setsockopt takes a pointer to a BOOL,
// POSIX's takes a pointer to int.
void setReuseAddress(SocketHandle handle, bool enable);
void setBroadcast(SocketHandle handle, bool enable);
void setReceiveTimeout(SocketHandle handle, std::int32_t millis);
void setSendTimeout(SocketHandle handle, std::int32_t millis);

// Multicast options used by the LAN discovery threads. Note IP_MULTICAST_LOOP
// takes a DWORD on Winsock but an unsigned char on POSIX.
void setMulticastTtl(SocketHandle handle, int ttl);
void setMulticastLoop(SocketHandle handle, bool enable);

// Cross-platform sleep used to space out connect() retries.
void sleepMillis(int millis);

} // namespace RevisionEngine::net
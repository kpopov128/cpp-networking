#pragma once

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#endif

namespace networking
{

#ifdef _WIN32

using SocketHandle = SOCKET;
using SocketAddressLength = int;

inline constexpr SocketHandle InvalidSocket = INVALID_SOCKET;
inline constexpr int SocketError = SOCKET_ERROR;
inline constexpr int SendFlags = 0;

#else

using SocketHandle = int;
using SocketAddressLength = socklen_t;

inline constexpr SocketHandle InvalidSocket = -1;
inline constexpr int SocketError = -1;
inline constexpr int SendFlags = MSG_NOSIGNAL;

#endif

struct SocketOptions
{
    bool reuseAddress{false};
};

int GetLastSocketError() noexcept;
void CloseSocket(SocketHandle socket) noexcept;
void ShutdownSocket(SocketHandle socket) noexcept;
void SetSocketOption(SocketHandle socket, int level, int option, int value);

}

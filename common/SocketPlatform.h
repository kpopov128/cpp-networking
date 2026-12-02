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

#include <system_error>
#include <string>

namespace networking
{

#ifdef _WIN32

using SocketHandle = SOCKET;
using SocketAddressLength = int;

inline constexpr SocketHandle InvalidSocket = INVALID_SOCKET;
inline constexpr int SocketError = SOCKET_ERROR;
inline constexpr int SendFlags = 0;

inline int GetLastSocketError() noexcept
{
    return WSAGetLastError();
}

inline void CloseSocket(SocketHandle socket) noexcept
{
    closesocket(socket);
}

inline void ShutdownSocket(SocketHandle socket) noexcept
{
    shutdown(socket, SD_BOTH);
}

inline int ConfigureServerSocket(SocketHandle socket)
{
    return 0;
}

inline void SetSocketOption(SocketHandle socket, const int level, const int option, const int value)
{
    if (setsockopt(socket, level, option, reinterpret_cast<const char*>(&value), sizeof(value)) == SocketError)
        throw std::system_error(GetLastSocketError(), std::system_category(), "Failed to change socket option: " + std::to_string(option));
}

#else

using SocketHandle = int;
using SocketAddressLength = socklen_t;

inline constexpr SocketHandle InvalidSocket = -1;
inline constexpr int SocketError = -1;
inline constexpr int SendFlags = MSG_NOSIGNAL;

inline int ConfigureServerSocket(SocketHandle socket)
{
    const int enabled = 1;
    return setsockopt(socket, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));
}

inline int GetLastSocketError() noexcept
{
    return errno;
}

inline void CloseSocket(SocketHandle socket) noexcept
{
    close(socket);
}


inline void ShutdownSocket(SocketHandle socket) noexcept
{
    shutdown(socket, SHUT_RDWR);
}

inline void SetSocketOption(SocketHandle socket, const int level, const int option, const int value)
{
    if (setsockopt(socket, level, option, &value, sizeof(value)) == SocketError)
        throw std::system_error(GetLastSocketError(), std::system_category(), "Failed to change socket option: " + std::to_string(option));
}

#endif // #ifdef _WIN32

}

#include "common/SocketPlatform.h"

#include <system_error>
#include <string>

namespace networking
{

int GetLastSocketError() noexcept
{
    return WSAGetLastError();
}

void CloseSocket(SocketHandle socket) noexcept
{
    closesocket(socket);
}

void ShutdownSocket(SocketHandle socket) noexcept
{
    shutdown(socket, SD_BOTH);
}

int ConfigureServerSocket(SocketHandle socket)
{
    return 0;
}

void SetSocketOption(SocketHandle socket, const int level, const int option, const int value)
{
    if (setsockopt(socket, level, option, reinterpret_cast<const char*>(&value), sizeof(value)) == SocketError)
        throw std::system_error(GetLastSocketError(), std::system_category(), "Failed to change socket option: " + std::to_string(option));
}

}

#include "common/SocketPlatform.h"

#include <system_error>
#include <string>

namespace networking
{

int GetLastSocketError() noexcept
{
    return errno;
}

void CloseSocket(SocketHandle socket) noexcept
{
    close(socket);
}


void ShutdownSocket(SocketHandle socket) noexcept
{
    shutdown(socket, SHUT_RDWR);
}

void SetSocketOption(SocketHandle socket, const int level, const int option, const int value)
{
    if (setsockopt(socket, level, option, &value, sizeof(value)) == SocketError)
        throw std::system_error(GetLastSocketError(), std::system_category(), "Failed to change socket option: " + std::to_string(option));
}

}

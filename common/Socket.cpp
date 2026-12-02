#include "common/Socket.h"

#include <stdexcept>
#include <system_error>

namespace networking
{

Socket::Socket(const int addressFamily, const int socketType, const int protocol)
{
    socketHandle = socket(addressFamily, socketType, protocol);

    if (socketHandle == InvalidSocket)
	{
        throw std::system_error(GetLastSocketError(), std::system_category(), "Failed to create socket!");
	}
}

Socket::~Socket()
{
	Close();
}

Socket::Socket(Socket&& b) noexcept
	: socketHandle{b.socketHandle}
{
    b.socketHandle = InvalidSocket;
}

Socket& Socket::operator=(Socket&& b) noexcept
{
	if (this == &b)
		return *this;

	Close();

	socketHandle = b.socketHandle;
    b.socketHandle = InvalidSocket;

	return *this;
}

void Socket::Bind(const std::string& ipAddress, uint16_t port)
{
	sockaddr_in serverAddress{};

    const auto addressResult = inet_pton(AF_INET, ipAddress.c_str(), &serverAddress.sin_addr);

	if (addressResult != 1)
	{
		throw std::invalid_argument("Invalid IPv4 address: " + ipAddress);
	}

	serverAddress.sin_port = htons(port);
	serverAddress.sin_family = AF_INET;

    if (bind(socketHandle, reinterpret_cast<const sockaddr*>(&serverAddress), sizeof(serverAddress)) == SocketError)
	{
        throw std::system_error(GetLastSocketError(), std::system_category(), "bind() failed");
	}
}

void Socket::Close() noexcept
{
    if (socketHandle != InvalidSocket)
	{
        CloseSocket(socketHandle);
        socketHandle = InvalidSocket;
	}
}

void Socket::ConfigureSocket(const SocketOptions& socketOptions)
{
    SetSocketOption(socketHandle, SOL_SOCKET, SO_REUSEADDR, socketOptions.reuseAddress);
}

}

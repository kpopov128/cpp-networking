#pragma once

#include "common/SocketPlatform.h"

#include <string>

namespace networking
{

struct SocketOptions
{
    bool reuseAddress{false};
};

class Socket
{
protected:
    Socket(const int addressFamily, const int socketType, const int protocol);
    explicit Socket(SocketHandle socket) : socketHandle{socket} {}
    Socket(Socket&& b) noexcept;
    Socket(const Socket& b) = delete;

    void Configure(const SocketOptions& socketOptions);

public:
    virtual ~Socket();

	Socket& operator=(const Socket& b) = delete;
	Socket& operator=(Socket&& b) noexcept;

	void Bind(const std::string& ipAddress, uint16_t port);
    void Close() noexcept;

protected:
    SocketHandle socketHandle{InvalidSocket};
};

}

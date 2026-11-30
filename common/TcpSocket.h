#pragma once

#include "Socket.h"

namespace networking
{

class TcpSocket : public Socket
{
public:
    TcpSocket() : Socket(AF_INET, SOCK_STREAM, IPPROTO_TCP) {}
    explicit TcpSocket(SocketHandle socket) : Socket(std::move(socket)) {}
    TcpSocket Accept();
    void ConfigureServerSocket();

    void Connect(const std::string& ipAddress, uint16_t port);
    void Listen(int backlog = SOMAXCONN);
    void Shutdown() noexcept;

    int Send(const void* data, int size);
    void SendAll(const void* data, int size);

    int Recv(void* buffer, int size);
    bool RecvAll(void* buffer, int size);
private:

};

}

#pragma once

#include "common/tcp/TcpSocket.h"
#include "common/utils/Thread.h"

#include <functional>

namespace networking
{

class ClientConnection
{
public:
    ClientConnection(TcpSocket&& socket, std::function<void(const std::thread::id)>&& disconnectedCb);

    ~ClientConnection() { Stop(); }

    ClientConnection(const ClientConnection&) = delete;
    ClientConnection(ClientConnection&&) = delete;

    ClientConnection& operator=(const ClientConnection&) = delete;
    ClientConnection& operator=(ClientConnection&&) = delete;

    std::thread::id GetThreadId() const noexcept { return clientThread.GetId(); }

    void Stop() { clientSocket.Shutdown(); }

private:
    void HandleConnection();

private:
    TcpSocket clientSocket;
    std::function<void(const std::thread::id)> clientDisconnectedCb;
    Thread clientThread;
};

} // namespace networking

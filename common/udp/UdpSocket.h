#pragma once

#include "common/Socket.h"

namespace networking
{

class UdpSocket : public Socket
{
public:
    struct ReceiveResult
    {
        std::string senderIpAddress;
        int receivedSize{0};
        uint16_t senderPort{0};
    };

public:
    UdpSocket() : Socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP) {}

    void SendTo(const void* data, int size, const std::string& ipAddress, uint16_t port);

    ReceiveResult RecvFrom(void* buffer, int size);
};

}

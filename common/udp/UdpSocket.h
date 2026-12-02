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

    void JoinMulticastGroup(const std::string& groupAddress, const std::string& interfaceAddress = "0.0.0.0");
    void LeaveMulticastGroup(const std::string& groupAddress, const std::string& interfaceAddress = "0.0.0.0");

private:
    void ChangeMulticastMembership(const std::string& groupAddress, const std::string& interfaceAddress, int operation);
};

}

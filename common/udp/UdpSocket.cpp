#include "common/udp/UdpSocket.h"

#include <stdexcept>
#include <system_error>

namespace networking
{

void UdpSocket::Configure(const UdpSocketOptions& socketOptions)
{
    if (socketOptions.multicastTTL < 0 || socketOptions.multicastTTL > 255)
        throw std::invalid_argument("Invalid socket option multicastTTL accepted values are in the interval [0,255] ->" + std::to_string(socketOptions.multicastTTL));

    Socket::Configure(socketOptions);

    SetSocketOption(socketHandle, IPPROTO_IP, IP_MULTICAST_TTL, socketOptions.multicastTTL);
    SetSocketOption(socketHandle, IPPROTO_IP, IP_MULTICAST_LOOP, socketOptions.multicastLoop);
    SetSocketOption(socketHandle, SOL_SOCKET, SO_BROADCAST, socketOptions.broadcast);
}

void UdpSocket::SendTo(const void* data, int size, const std::string& ipAddress, uint16_t port)
{
    if (size < 0)
        throw std::invalid_argument("Invalid send buffer size");

    if (data == nullptr && size > 0)
        throw std::invalid_argument("Invalid send buffer data");

    sockaddr_in destinationAddress{};

    const auto addressResult = inet_pton(AF_INET, ipAddress.c_str(), &destinationAddress.sin_addr);

    if (addressResult != 1)
        throw std::invalid_argument("Invalid IPv4 address: " + ipAddress);

    destinationAddress.sin_port = htons(port);
    destinationAddress.sin_family = AF_INET;

    const auto sendResult = sendto(socketHandle, static_cast<const char*>(data), size, 0, reinterpret_cast<const sockaddr*>(&destinationAddress), sizeof(destinationAddress));

    if (sendResult == SocketError)
        throw std::system_error(GetLastSocketError(), std::system_category(), "sendto() failed!");
}

UdpSocket::ReceiveResult UdpSocket::RecvFrom(void* buffer, int size)
{
    if (size <= 0)
        throw std::invalid_argument("Invalid receive buffer size");

    if (buffer == nullptr)
        throw std::invalid_argument("Invalid receive buffer");

    sockaddr_in senderAddress{};
    SocketAddressLength addressSize = sizeof(senderAddress);

    ReceiveResult receiveRes;

    receiveRes.receivedSize = recvfrom(socketHandle, static_cast<char*>(buffer), size, 0, reinterpret_cast<sockaddr*>(&senderAddress), &addressSize);

    if (receiveRes.receivedSize == SocketError)
        throw std::system_error(GetLastSocketError(), std::system_category(), "recvfrom() failed");

    char ipBuffer[INET_ADDRSTRLEN]{};

    if (inet_ntop(AF_INET, &senderAddress.sin_addr, ipBuffer, sizeof(ipBuffer)) == nullptr)
        throw std::system_error(GetLastSocketError(), std::system_category(), "inet_ntop() failed");

    receiveRes.senderIpAddress = ipBuffer;
    receiveRes.senderPort = ntohs(senderAddress.sin_port);

    return receiveRes;
}

void UdpSocket::JoinMulticastGroup(const std::string& groupAddress, const std::string& interfaceAddress)
{
    ChangeMulticastMembership(groupAddress, interfaceAddress, IP_ADD_MEMBERSHIP);
}

void UdpSocket::LeaveMulticastGroup(const std::string& groupAddress, const std::string& interfaceAddress)
{
    ChangeMulticastMembership(groupAddress, interfaceAddress, IP_DROP_MEMBERSHIP);
}

void UdpSocket::ChangeMulticastMembership(const std::string& groupAddress, const std::string& interfaceAddress, int operation)
{
    ip_mreq mreq{};

    if (inet_pton(AF_INET, groupAddress.c_str(), &mreq.imr_multiaddr) != 1)
        throw std::invalid_argument("Invalid multicast group IPv4 address: " + groupAddress);

    if (inet_pton(AF_INET, interfaceAddress.c_str(), &mreq.imr_interface) != 1)
        throw std::invalid_argument("Invalid multicast interface IPv4 address: " + interfaceAddress);

    if (setsockopt(socketHandle, IPPROTO_IP, operation, reinterpret_cast<const char*>(&mreq), sizeof(mreq)) == SocketError)
        throw std::system_error(GetLastSocketError(), std::system_category(), "Failed to change multicast membership: " + groupAddress);
}

}

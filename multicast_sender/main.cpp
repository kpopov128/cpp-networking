#include "common/NetworkRuntime.h"
#include "common/udp/UdpSocket.h"

#include <iostream>
#include <string>

int main()
{
    using namespace networking;

    NetworkRuntime netRuntime;

    UdpSocket udpSender;
    UdpSocketOptions socketOptions;

    udpSender.Configure(socketOptions);

    while (true)
    {
        std::cout << "Enter the multicast message: ";
        std::string message;

        if (!std::getline(std::cin, message) || message == "exit")
            break;

        udpSender.SendTo(message.data(), message.size(), "239.255.0.1", 9001);
    }

    return 0;
}

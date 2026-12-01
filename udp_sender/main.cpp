#include "common/NetworkRuntime.h"
#include "common/udp/UdpSocket.h"

#include <iostream>
#include <string>

int main()
{
    using namespace networking;

    NetworkRuntime netRuntime;

    UdpSocket udpSender;

    while (true)
    {
        std::cout << "Enter the message for the client: ";
        std::string message;

        if (!std::getline(std::cin, message) || message == "exit")
            break;

        udpSender.SendTo(message.data(), message.size(), "127.0.0.1", 9001);
    }

    return 0;
}

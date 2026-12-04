#include "common/NetworkRuntime.h"
#include "common/udp/UdpSocket.h"

#include <iostream>
#include <string>

int main()
{
    using namespace networking;

    NetworkRuntime netRuntime;

    UdpSocket sender;

    UdpSocketOptions options;
    options.broadcast = true;
    sender.Configure(options);

    while (true)
    {
        std::cout << "Enter the broadcast message: ";
        std::string message;

        if (!std::getline(std::cin, message) || message == "exit")
            break;

        sender.SendTo(message.data(), message.size(), "255.255.255.255", 9002);
    }

    return 0;
}

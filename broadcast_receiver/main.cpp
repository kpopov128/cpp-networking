#include "common/NetworkRuntime.h"
#include "common/udp/UdpSocket.h"

#include <iostream>
#include <string>

int main()
{
    using namespace networking;

    NetworkRuntime netRuntime;

    UdpSocket udpReceiver;

    UdpSocketOptions options;
    options.reuseAddress = true;
    udpReceiver.Configure(options);

    udpReceiver.Bind("0.0.0.0", 9002);

    char receiveBuffer[1024];

    while (true)
    {
        auto receiveResult = udpReceiver.RecvFrom(receiveBuffer, sizeof(receiveBuffer));

        std::string str(receiveBuffer, receiveResult.receivedSize);

        std::cout << "Received: " << str <<  std::endl;
        std::cout << "Sender address: " << receiveResult.senderIpAddress << " : " << receiveResult.senderPort << std::endl;
    }

    return 0;
}

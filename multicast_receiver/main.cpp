#include "common/NetworkRuntime.h"
#include "common/udp/UdpSocket.h"

#include <iostream>
#include <string>

int main()
{
    using namespace networking;

    NetworkRuntime netRuntime;

    UdpSocket udpReceiver;

    SocketOptions socketOptions;
    socketOptions.reuseAddress = true;

    udpReceiver.ConfigureSocket(socketOptions);
    udpReceiver.Bind("0.0.0.0", 9001);
    udpReceiver.JoinMulticastGroup("239.255.0.1", "0.0.0.0");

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

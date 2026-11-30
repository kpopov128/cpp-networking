#pragma once

#include <string>
#include <string_view>
#include <optional>

namespace networking
{
class TcpSocket;

namespace protocol
{

    void SendMessage(TcpSocket& socket, std::string_view message);
    std::optional<std::string> ReceiveMessage(TcpSocket& socket);

}}

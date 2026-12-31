#include "messages/messages.h"
#include "socket/socket.h"
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

std::ostream& operator<<(std::ostream& os, const Message2& message)
{
    return os << std::format(
               "len: {}, type: {}, payload: {}",
               message.payload.size(),
               static_cast<std::underlying_type_t<MessageType>>(message.type),
               std::string { message.payload.begin(), message.payload.end() });
}

Message2 read_message(const SocketOperator& client_socket)
{
    std::vector<uint8_t> payload_len_bytes = client_socket.read(4);
    int* payload_len = reinterpret_cast<int*>(const_cast<uint8_t*>(payload_len_bytes.data()));
    *payload_len = ntohl(*payload_len);

    MessageType type;
    std::vector<uint8_t> msg_type = client_socket.read(1);
    switch (msg_type[0]) {
    case 'c': // create a topic
        type = MessageType::CreateTopic;
        break;
    case 'p': // publish
        type = MessageType::Publish;
        break;
    case 's': // subscribe
        type = MessageType::Subscribe;
        break;
    case 'x': // connection closed
        throw SocketConnClosed("handle_message");
        break;
    default:
        client_socket.read(*payload_len); // drain
        throw std::runtime_error("unknwon type: " + std::string { static_cast<char>(msg_type[0]) });
        break;
    };

    std::vector<uint8_t> payload = client_socket.read(*payload_len);
    return {
        .type = type,
        .payload = payload,
        .sender = WeakSocket { client_socket.get() }
    };
}

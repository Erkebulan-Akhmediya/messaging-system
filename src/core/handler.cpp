#include "handler/handler.h"
#include "socket/socket.h"
#include <cerrno>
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
#include <unordered_map>
#include <vector>

std::ostream& operator<<(std::ostream& os, const Message& message)
{
    return os << std::format(
               "len: {}, type: {}, payload: {}",
               message.payload.size(),
               static_cast<std::underlying_type_t<MessageType>>(message.type),
               message.payload);
}

Message read_message(const Socket& client_socket)
{
    std::string payload_len_str = client_socket.read(4);
    int* payload_len = reinterpret_cast<int*>(const_cast<char*>(payload_len_str.c_str()));
    *payload_len = ntohl(*payload_len);

    MessageType type;
    std::string msg_type = client_socket.read(1);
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
        throw std::runtime_error("unknwon type: " + std::string { msg_type[0] });
        break;
    };

    std::string payload = client_socket.read(*payload_len);
    return { .type = type, .payload = payload };
}

std::pmr::unordered_map<std::string, std::vector<int>> topicRegistry;

void handle_create_topic_message(const std::string& payload)
{
    const std::string& topic = payload; // simply refering to payload as topic makes more sense
    if (topicRegistry.contains(topic)) // TODO: let a client know that the topic already exists
        return;
    std::cout << "adding a topic to the registry: " << topic << '\n';
    topicRegistry[topic] = {};
}

void handle_publish_message(const std::string& payload) { }

void handle_subscribe_message(const std::string& payload) { }

void handle_message(const Message& message)
{
    switch (message.type) {
    case MessageType::CreateTopic:
        handle_create_topic_message(message.payload);
        break;
    case MessageType::Publish:
        handle_publish_message(message.payload);
        break;
    case MessageType::Subscribe:
        handle_subscribe_message(message.payload);
        break;
    }
}

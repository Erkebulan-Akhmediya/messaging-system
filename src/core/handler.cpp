#include "handler/handler.h"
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

Message read_message(const SocketOperator& client_socket)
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
        .payload = std::string(payload.begin(), payload.end()),
        .sender = WeakSocket2 { client_socket.get() }
    };
}

std::pmr::unordered_map<std::string, std::vector<WeakSocket2>> topic_registry;

void handle_create_topic_message(const std::string& payload)
{
    const std::string& topic = payload; // simply refering to payload as topic makes more sense
    if (topic_registry.contains(topic)) // TODO: let a client know that the topic already exists
        return;
    std::cout << "adding a new topic: " << topic << '\n';
    topic_registry[topic] = std::vector<WeakSocket2> {};
}

void handle_publish_message(const std::string& payload)
{
    uint32_t topic_name_len = *reinterpret_cast<const uint32_t*>(payload.data());
    topic_name_len = ntohl(topic_name_len);
    std::string topic_name = payload.substr(4, topic_name_len);
    if (!topic_registry.contains(topic_name)) {
        throw std::runtime_error("no such topic: " + topic_name);
    }
    std::string out_payload = payload.substr(4 + topic_name_len);
    std::cout << "publishing a message: " << out_payload << '\n';
    for (const WeakSocket2& subscriber : topic_registry[topic_name]) {
        uint32_t out_payload_len = static_cast<uint32_t>(out_payload.size());
        out_payload_len = htonl(out_payload_len);
        uint8_t* out_payload_len_bytes = reinterpret_cast<uint8_t*>(&out_payload_len);
        subscriber.write({ out_payload_len_bytes, out_payload_len_bytes + 4 });
        subscriber.write({ out_payload.begin(), out_payload.end() });
    }
}

void handle_subscribe_message(WeakSocket2 subscriber, const std::string& payload)
{
    const std::string& topic_name = payload;
    if (!topic_registry.contains(topic_name)) {
        throw std::runtime_error("no such topic: " + topic_name);
    }
    topic_registry[topic_name].push_back(subscriber);
}

void handle_unsubscribe_message(const std::string& payload) { }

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
        handle_subscribe_message(message.sender, message.payload);
        break;
    case MessageType::Unsubscribe:
        handle_unsubscribe_message(message.payload);
        break;
    }
}

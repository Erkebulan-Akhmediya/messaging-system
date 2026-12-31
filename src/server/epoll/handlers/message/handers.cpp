#include "handler/handler.h"
#include "handlers.h"
#include "socket/socket.h"
#include <cstdint>
#include <netinet/in.h>
#include <string>
#include <unordered_map>
#include <vector>

MessageHandler::~MessageHandler() = default;

using Topic = std::string;

std::unordered_map<Topic, std::vector<WeakSocket>> g_topic_registry;

void CreateTopicHandler::handle(const Message2& message) const
{
    Topic topic { message.payload.begin(), message.payload.end() };
    g_topic_registry.insert({ topic, {} });
}

void PublishHandler::handle(const Message2& message) const
{
    uint32_t topic_len = *reinterpret_cast<const uint32_t*>(message.payload.data());
    topic_len = ntohl(topic_len);
    Topic topic {
        message.payload.data() + 4,
        message.payload.data() + 4 + topic_len
    };

    std::vector<uint8_t> msg_txt_bytes {
        message.payload.begin() + 4 + topic_len,
        message.payload.end()
    };

    std::vector<WeakSocket>& subscribers = g_topic_registry.at(topic);
    for (WeakSocket subscriber : subscribers) {
        subscriber.write(msg_txt_bytes);
    }
}

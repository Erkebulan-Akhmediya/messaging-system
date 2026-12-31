#include "handlers.h"
#include "messages/messages.h"
#include "socket/socket.h"
#include <cstdint>
#include <format>
#include <iostream>
#include <netinet/in.h>
#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

MessageHandler::~MessageHandler() = default;

using Topic = std::string;
using Subscribers = std::unordered_set<int>;

std::unordered_map<Topic, Subscribers> g_topic_registry;

void CreateTopicHandler::handle(const Message2& message) const
{
    Topic topic { message.payload.begin(), message.payload.end() };
    g_topic_registry.emplace(topic, Subscribers {});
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

    Subscribers& subscribers = g_topic_registry.at(topic);
    for (WeakSocket subscriber : subscribers | std::ranges::views::transform([](int s) { return WeakSocket { s }; })) {
        try {
            subscriber.write(msg_txt_bytes);
        } catch (const std::exception& e) {
            std::string msg_txt { msg_txt_bytes.begin(), msg_txt_bytes.end() };
            std::cerr << std::format(
                "failed to send to a subscriber ({}) the message ({}): ",
                subscriber.get(),
                msg_txt);
            std::cerr << e.what() << '\n';
        }
    }
}

void SubscribeHandler::handle(const Message2& message) const
{
    Topic topic { message.payload.begin(), message.payload.end() };
    g_topic_registry.at(topic).insert(message.sender.get());
}

void UnsubscribeHandler::handle(const Message2& message) const
{
    Topic topic { message.payload.begin(), message.payload.end() };
    g_topic_registry.at(topic).erase(message.sender.get());
}

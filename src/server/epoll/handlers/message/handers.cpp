#include "handler/handler.h"
#include "handlers.h"
#include "socket/socket.h"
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

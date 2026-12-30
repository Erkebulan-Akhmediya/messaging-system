#pragma once

#include "handler/handler.h"
#include "handlers.h"
#include <string>
#include <unordered_map>

class MessageDispatcher {
public:
    void dispatch(MessageType type, const std::string& message);
    void register_handler(MessageType type, MessageHandler&& handler);

private:
    std::unordered_map<MessageType, MessageHandler> m_handler_registry;
};

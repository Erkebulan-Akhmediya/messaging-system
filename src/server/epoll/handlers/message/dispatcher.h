#pragma once

#include "handler/handler.h"
#include "handlers.h"
#include <unordered_map>

class MessageDispatcher {
public:
    void dispatch(const Message2& message) const;
    void register_handler(MessageType type, MessageHandler& handler);

private:
    std::unordered_map<MessageType, MessageHandler&> m_handler_registry;
};

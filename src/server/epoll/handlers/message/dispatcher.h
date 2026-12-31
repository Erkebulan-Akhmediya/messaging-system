#pragma once

#include "handlers.h"
#include "messages/messages.h"
#include <unordered_map>

class MessageDispatcher {
public:
    void dispatch(const Message& message) const;
    void register_handler(MessageType type, const MessageHandler& handler);

private:
    std::unordered_map<MessageType, const MessageHandler&> m_handler_registry;
};

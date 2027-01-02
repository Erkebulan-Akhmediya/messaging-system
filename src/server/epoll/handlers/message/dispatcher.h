#pragma once

#include "handlers.h"
#include "messages/messages.h"
#include <memory>
#include <unordered_map>

class MessageDispatcher {
public:
    void dispatch(const Message& message) const;
    void register_handler(MessageType type, std::unique_ptr<const MessageHandler> handler);

private:
    std::unordered_map<MessageType, std::unique_ptr<const MessageHandler>> m_handler_registry;
};

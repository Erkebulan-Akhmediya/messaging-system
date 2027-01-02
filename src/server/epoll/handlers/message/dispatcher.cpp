#include "dispatcher.h"
#include "handlers.h"
#include "messages/messages.h"

void MessageDispatcher::dispatch(const Message& message) const
{
    m_handler_registry.at(message.type)->handle(message);
}

void MessageDispatcher::register_handler(MessageType type, std::unique_ptr<const MessageHandler> handler)
{
    m_handler_registry.insert({ type, std::move(handler) });
}

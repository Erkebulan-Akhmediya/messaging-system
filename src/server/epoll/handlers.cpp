#include "handlers.h"
#include "server.h"

void Dispatcher::dispatch(EventType type, const EventPayload& payload)
{
    m_handler_registry.at(type).handle(payload);
}

void Dispatcher::register_handler(EventType type, const Handler& handler)
{
    m_handler_registry.insert({ type, handler });
}

#include "dispatcher.h"
#include "events/events.h"
#include <memory>
#include <utility>

void EventDispatcher::dispatch(Event::Type type, const Event::Payload& payload)
{
    m_handler_registry.at(type)->handle(payload);
}

void EventDispatcher::register_handler(Event::Type type, std::unique_ptr<Event::Handler> handler)
{
    m_handler_registry.insert({ type, std::move(handler) });
}

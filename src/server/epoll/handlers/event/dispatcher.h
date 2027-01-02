#pragma once

#include "events/events.h"
#include <memory>
#include <unordered_map>

class EventDispatcher : public Event::Dispatcher {
public:
    void dispatch(Event::Type type, const Event::Payload& payload) override;

    void register_handler(Event::Type type, std::unique_ptr<Event::Handler> handler) override;

private:
    std::unordered_map<Event::Type, std::unique_ptr<const Event::Handler>> m_handler_registry;
};

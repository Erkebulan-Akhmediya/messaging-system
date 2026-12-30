#pragma once

#include "events/events.h"
#include <unordered_map>

class EventDispatcher : public Event::Dispatcher {
public:
    void dispatch(Event::Type type, const Event::Payload& payload) override;

    void register_handler(Event::Type type, const Event::Handler& handler) override;

private:
    std::unordered_map<Event::Type, const Event::Handler&> m_handler_registry;
};

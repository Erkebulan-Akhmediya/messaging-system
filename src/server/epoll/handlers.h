#pragma once

#include "events/events.h"
#include <unordered_map>

class Dispatcher : public EventDispatcher {
public:
    void dispatch(EventType type, const EventPayload& payload) override;

    void register_handler(EventType type, const Handler& handler) override;

private:
    std::unordered_map<EventType, const Handler&> m_handler_registry;
};

class InputHandler : public Handler {
public:
    void handle(const EventPayload& payload) const override;
};

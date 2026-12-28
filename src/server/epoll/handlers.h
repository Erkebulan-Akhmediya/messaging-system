#pragma once

#include "server.h"
#include <unordered_map>

enum class EventType {
    NewConnection,
    Input,
};

struct Handler {
    virtual void handle(const EventPayload& payload) const;
    virtual ~Handler();
};

class Dispatcher {
public:
    void dispatch(EventType type, const EventPayload& payload);

    void register_handler(EventType type, const Handler& handler);

private:
    std::unordered_map<EventType, const Handler&> m_handler_registry;
};

class InputHandler : public Handler {
public:
    void handle(const EventPayload& payload) const override;
};

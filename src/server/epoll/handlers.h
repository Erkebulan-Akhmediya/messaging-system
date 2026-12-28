#pragma once

#include "server.h"
#include <unordered_map>

enum class EventType {
    NewConnection,
    Input,
};

struct Handler {
    virtual void handle(const EventPayload& payload);
    virtual ~Handler();
};

class Dispatcher {
public:
    void dispatch(EventType type, const EventPayload& payload);

    void register_handler(const Handler& handler);

private:
    std::unordered_map<EventType, const Handler&> handler_registry;
};

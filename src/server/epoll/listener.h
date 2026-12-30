#pragma once

#include "events/events.h"
#include "socket/socket.h"

class Listener : public EventEmitter {
public:
    Listener(int port);

    Listener(const Listener&) = delete;
    Listener operator=(const Listener&) = delete;

    std::pair<EventType, EventPayload> emit() override;

private:
    const int m_port;
    const UniqueSocket m_socket;
};

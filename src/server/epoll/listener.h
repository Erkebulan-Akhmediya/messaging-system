#pragma once

#include "events/events.h"
#include "socket/socket.h"

class Listener : public Event::Emitter {
public:
    Listener(int port);

    Listener(const Listener&) = delete;
    Listener operator=(const Listener&) = delete;

    std::pair<Event::Type, Event::Payload> emit() override;

private:
    const int m_port;
    const UniqueSocket m_socket;
};

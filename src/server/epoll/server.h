#pragma once

#include "epoll.h"
#include "events/events.h"
#include "handlers/event/dispatcher.h"
#include "handlers/message/dispatcher.h"
#include "listener.h"
#include <sys/epoll.h>

class Server2 {
public:
    Server2(int port);

    Server2(const Server2&) = delete;
    Server2 operator=(const Server2&) = delete;

    // TODO: maybe add move constructor
    Server2(Server2&&) = delete;

    void run();

private:
    Epoll m_epoll;
    Listener m_listener;

    MessageDispatcher m_message_dispatcher;
    EventDispatcher m_event_dispatcher;

    Event::Loop m_event_loop;
};

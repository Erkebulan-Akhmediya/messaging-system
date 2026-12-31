#pragma once

#include "epoll.h"
#include "events/events.h"
#include "handlers/event/dispatcher.h"
#include "handlers/message/dispatcher.h"
#include "listener.h"

class Server {
public:
    Server(int port);

    Server(const Server&) = delete;
    Server operator=(const Server&) = delete;

    // TODO: maybe add move constructor
    Server(Server&&) = delete;

    void run();

private:
    Epoll m_epoll;
    Listener m_listener;

    MessageDispatcher m_message_dispatcher;
    EventDispatcher m_event_dispatcher;

    Event::Loop m_event_loop;
};

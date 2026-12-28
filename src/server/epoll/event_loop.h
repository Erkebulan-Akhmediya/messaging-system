#pragma once

#include "epoll.h"
#include "handlers.h"
#include "listener.h"

class EventLoop {
public:
    EventLoop(
        const IListener& listener,
        Epoll&& epoll,
        Dispatcher&& dispatcher);

    void run();

private:
    const IListener& m_listener;
    Epoll m_epoll;
    Dispatcher m_dispatcher;

    void listen();
    void poll();
};

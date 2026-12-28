#pragma once

#include "handlers.h"
#include "listener.h"

class EventLoop {
public:
    EventLoop(IListener&& listener, Dispatcher&& dispatcher);

    void run();

private:
    IListener m_listener;
    Dispatcher m_dispatcher;

    void listen();
};

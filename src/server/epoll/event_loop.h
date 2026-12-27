#pragma once

#include "listener.h"
#include <thread>

class EventLoop {
public:
    EventLoop(IListener&& listener);

    void run();

private:
    std::jthread listener_thread;
};

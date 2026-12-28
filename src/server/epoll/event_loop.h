#pragma once

#include "event_emitter.h"
#include "handlers.h"
#include <vector>

class EventLoop {
public:
    EventLoop(
        Dispatcher&& dispatcher,
        std::vector<EventEmitter*>&& event_emitters);

    void run();

private:
    Dispatcher m_dispatcher;

    std::vector<EventEmitter*> event_emitters;

    void listen(EventEmitter& emitter);
};

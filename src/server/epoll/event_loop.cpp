#include "event_loop.h"
#include "event_emitter.h"
#include "handlers.h"
#include <sys/epoll.h>
#include <thread>
#include <vector>

EventLoop::EventLoop(
    Dispatcher&& dispatcher,
    std::vector<EventEmitter*>&& event_emitter)
    : m_dispatcher(std::move(dispatcher))
    , event_emitters(event_emitter)
{
}

void EventLoop::run()
{
    std::vector<std::jthread> listeners;
    for (const auto& emitter : event_emitters) {
        std::jthread listener { &EventLoop::listen, this, emitter };
        listeners.push_back(std::move(listener));
    }
    while (true) { }
}

void EventLoop::listen(EventEmitter& emitter)
{
    while (true) {
        const auto& [type, payload] = emitter.emit();
        m_dispatcher.dispatch(type, payload);
    }
}

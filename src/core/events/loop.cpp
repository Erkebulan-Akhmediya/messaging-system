#include "events/events.h"
#include <sys/epoll.h>
#include <thread>
#include <vector>

EventLoop::EventLoop(
    EventDispatcher& dispatcher,
    std::vector<EventEmitter*>&& event_emitters)
    : m_dispatcher(dispatcher)
    , m_event_emitters(event_emitters)
{
}

void EventLoop::run()
{
    std::vector<std::jthread> listeners;
    for (EventEmitter* emitter : m_event_emitters) {
        std::jthread listener { &EventLoop::listen, this, std::ref(*emitter) };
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

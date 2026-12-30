#include "events/events.h"
#include <sys/epoll.h>
#include <thread>
#include <vector>

namespace Event {

Loop::Loop(
    Dispatcher& dispatcher,
    std::vector<Emitter*>&& event_emitters)
    : m_dispatcher(dispatcher)
    , m_event_emitters(event_emitters)
{
}

void Loop::run()
{
    std::vector<std::jthread> listeners;
    for (Emitter* emitter : m_event_emitters) {
        std::jthread listener { &Loop::listen, this, std::ref(*emitter) };
        listeners.push_back(std::move(listener));
    }
    while (true) { }
}

void Loop::listen(Emitter& emitter)
{
    while (true) {
        const auto& [type, payload] = emitter.emit();
        m_dispatcher.dispatch(type, payload);
    }
}

}

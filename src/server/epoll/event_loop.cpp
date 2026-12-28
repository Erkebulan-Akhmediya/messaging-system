#include "event_loop.h"
#include "handlers.h"
#include "listener.h"
#include "server.h"
#include <sys/epoll.h>
#include <vector>

EventLoop::EventLoop(
    const IListener& listener,
    Epoll&& epoll,
    Dispatcher&& dispatcher)
    : m_listener(listener)
    , m_epoll(std::move(epoll))
    , m_dispatcher(std::move(dispatcher))
{
}

void EventLoop::listen()
{
    while (true) {
        int client_socket_fd = m_listener.listen();
        EventPayload payload(client_socket_fd);
        m_dispatcher.dispatch(EventType::NewConnection, payload);
    }
}

void EventLoop::poll()
{
    while (true) {
        std::vector<epoll_event> events = m_epoll.wait();
        for (const auto& event : events) {
            EventPayload& payload = *reinterpret_cast<EventPayload*>(event.data.ptr);
            m_dispatcher.dispatch(EventType::Input, payload);
        }
    }
}

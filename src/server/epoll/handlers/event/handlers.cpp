#include "handlers.h"

NewConnHandler::NewConnHandler(const Epoll& epoll)
    : m_epoll(epoll)
{
}

void NewConnHandler::handle(const Event::Payload& payload) const
{
    epoll_event event {
        .events = EPOLLIN,
        .data {
            .ptr = reinterpret_cast<void*>(const_cast<Event::Payload*>(&payload)),
        },
    };
    m_epoll.add(payload.fd, &event);
}

#include "epoll.h"
#include "events/events.h"
#include <cerrno>
#include <cstring>
#include <format>
#include <stdexcept>
#include <sys/epoll.h>
#include <unistd.h>
#include <utility>
#include <vector>

Epoll::Epoll()
{
    m_epoll_fd = epoll_create(10);
    if (m_epoll_fd == -1) {
        throw std::runtime_error(std::strerror(errno));
    }
}

Epoll::~Epoll()
{
    if (m_epoll_fd == -1)
        return;
    close(m_epoll_fd);
}

Epoll::Epoll(Epoll&& other)
    : m_epoll_fd(std::exchange(other.m_epoll_fd, -1))
{
}

std::pair<Event::Type, Event::Payload> Epoll::emit()
{
    static std::vector<epoll_event> events = wait();
    static std::vector<epoll_event>::iterator event_to_emit = events.begin();
    if (event_to_emit == events.end()) {
        events = wait();
        event_to_emit = events.begin();
    }
    Event::Payload payload = *reinterpret_cast<Event::Payload*>(event_to_emit->data.ptr);
    event_to_emit++;
    return { Event::Type::Input, payload };
}

void Epoll::add(int fd, epoll_event* event) const
{
    ctl(EPOLL_CTL_ADD, fd, event);
}

void Epoll::mod(int fd, epoll_event* event) const
{
    ctl(EPOLL_CTL_MOD, fd, event);
}

void Epoll::del(int fd) const
{
    ctl(EPOLL_CTL_DEL, fd, nullptr);
}

void Epoll::ctl(int op, int fd, epoll_event* event) const
{
    int res = epoll_ctl(m_epoll_fd, op, fd, event);
    if (res != 0) {
        throw std::runtime_error(std::format("epoll_ctl: {}", std::strerror(errno)));
    }
}

std::vector<epoll_event> Epoll::wait() const
{
    constexpr int max_events = 100;
    std::vector<epoll_event> events(max_events);
    int event_count = epoll_wait(m_epoll_fd, events.data(), events.size(), -1);
    if (event_count == -1) {
        throw std::runtime_error(std::format("epoll_wait: {}", std::strerror(errno)));
    }
    events.resize(event_count);
    return events;
}

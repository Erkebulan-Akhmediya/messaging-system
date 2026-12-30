#pragma once

#include "events/events.h"
#include <sys/epoll.h>
#include <utility>
#include <vector>

class Epoll : public Event::Emitter {
public:
    Epoll();
    ~Epoll();

    Epoll(const Epoll&) = delete;
    Epoll operator=(const Epoll&) = delete;

    Epoll(Epoll&&);

    std::pair<Event::Type, Event::Payload> emit() override;

    std::vector<epoll_event> wait();
    void add(int fd, epoll_event* event);
    void mod(int fd, epoll_event* event);
    void del(int fd);

private:
    int m_epoll_fd;

    void ctl(int op, int fd, epoll_event* event);
};

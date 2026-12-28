#pragma once

#include <sys/epoll.h>
#include <vector>

class Epoll {
public:
    Epoll();
    ~Epoll();

    Epoll(const Epoll&) = delete;
    Epoll operator=(const Epoll&) = delete;

    Epoll(Epoll&&);

    // TODO: change the wait function to return std::vector<EventPayload>
    // or any collection of some wrapper around event_payload
    // so that the clients are not exposed to the internals (epoll_event)
    std::vector<epoll_event> wait();
    void add(int fd, epoll_event* event);
    void mod(int fd, epoll_event* event);
    void del(int fd);

private:
    void ctl(int op, int fd, epoll_event* event);
    int m_epoll_fd;
};

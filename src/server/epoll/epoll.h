#pragma once

#include <sys/epoll.h>

class Epoll {
public:
    Epoll();
    ~Epoll();

    Epoll(const Epoll&) = delete;
    Epoll operator=(const Epoll&) = delete;

    Epoll(Epoll&&);

    int wait(epoll_event* buf, int buf_size);
    void add(int fd, epoll_event* event);
    void mod(int fd, epoll_event* event);
    void del(int fd);

private:
    void ctl(int op, int fd, epoll_event* event);
    int m_epoll_fd;
};

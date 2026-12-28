#include "epoll.h"
#include <cerrno>
#include <cstring>
#include <format>
#include <stdexcept>
#include <sys/epoll.h>
#include <unistd.h>
#include <utility>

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

void Epoll::add(int fd, epoll_event* event)
{
    ctl(EPOLL_CTL_ADD, fd, event);
}

void Epoll::mod(int fd, epoll_event* event)
{
    ctl(EPOLL_CTL_MOD, fd, event);
}

void Epoll::del(int fd)
{
    ctl(EPOLL_CTL_DEL, fd, nullptr);
}

void Epoll::ctl(int op, int fd, epoll_event* event)
{
    int res = epoll_ctl(m_epoll_fd, op, fd, event);
    if (res != 0) {
        throw std::runtime_error(std::format("epoll_ctl: {}", std::strerror(errno)));
    }
}

int Epoll::wait(epoll_event* buf, int buf_size)
{
    int event_count = epoll_wait(m_epoll_fd, buf, buf_size, -1);
    if (event_count == -1) {
        throw std::runtime_error(std::format("epoll_wait: {}", std::strerror(errno)));
    }
    return event_count;
}

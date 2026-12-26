#include "socket/socket.h"
#include <cstring>
#include <unistd.h>
#include <utility>

SocketOwner::SocketOwner(int socket_fd)
    : m_socket_fd(socket_fd)
{
}

SocketOwner::~SocketOwner()
{
    reset();
}

SocketOwner::SocketOwner(SocketOwner&& other)
    : m_socket_fd(other.release())
{
}

int SocketOwner::get() const
{
    return m_socket_fd;
}

void SocketOwner::reset()
{
    if (m_socket_fd == -1)
        return;
    close(m_socket_fd);
    m_socket_fd = -1;
}

void SocketOwner::reset(int new_socket_fd)
{
    reset();
    m_socket_fd = new_socket_fd;
}

int SocketOwner::release()
{
    return std::exchange(m_socket_fd, -1);
}

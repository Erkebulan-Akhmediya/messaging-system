#include "socket.h"
#include <unistd.h>

Socket::Socket(int fd)
    : m_fd(fd)
{
}

Socket::~Socket()
{
    close(m_fd);
}

int Socket::get() const
{
    return m_fd;
}

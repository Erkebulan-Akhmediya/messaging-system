#include "socket/socket.h"

SocketWrapper::SocketWrapper(int socket_fd)
    : m_socket_fd(socket_fd)
{
}

int SocketWrapper::get() const
{
    return m_socket_fd;
}

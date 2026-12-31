#include "socket/socket.h"
#include <functional>

size_t SocketWrapper::hash(const SocketWrapper& socket)
{
    return std::hash<int> {}(socket.m_socket_fd);
}

SocketWrapper::SocketWrapper(int socket_fd)
    : m_socket_fd(socket_fd)
{
}

int SocketWrapper::get() const
{
    return m_socket_fd;
}

bool SocketWrapper::operator==(const SocketWrapper& other)
{
    return m_socket_fd == other.m_socket_fd;
}

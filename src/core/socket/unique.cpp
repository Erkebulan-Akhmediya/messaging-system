#include "socket/socket.h"
#include <sys/socket.h>

UniqueSocket::UniqueSocket()
    : SocketWrapper(::socket(AF_INET, SOCK_STREAM, 0))
    , SocketOwner(m_socket_fd)
    , SocketOperator(m_socket_fd)
{
}

UniqueSocket::UniqueSocket(int socket_fd)
    : SocketWrapper(socket_fd)
    , SocketOwner(socket_fd)
    , SocketOperator(socket_fd)
{
}

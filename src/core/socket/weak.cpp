#include "socket/socket.h"
#include <sys/socket.h>

WeakSocket::WeakSocket()
    : SocketWrapper(::socket(AF_INET, SOCK_STREAM, 0))
    , SocketOperator(m_socket_fd)
{
}

WeakSocket::WeakSocket(int socket_fd)
    : SocketWrapper(socket_fd)
    , SocketOperator(socket_fd)
{
}

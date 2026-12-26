#include "socket/socket.h"
#include <sys/socket.h>

WeakSocket2::WeakSocket2()
    : SocketWrapper(::socket(AF_INET, SOCK_STREAM, 0))
    , SocketOperator(m_socket_fd)
{
}

WeakSocket2::WeakSocket2(int socket_fd)
    : SocketWrapper(socket_fd)
    , SocketOperator(socket_fd)
{
}

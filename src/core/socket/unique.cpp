#include "socket/socket.h"
#include <sys/socket.h>

UniqueSocket::UniqueSocket()
    : SocketOwner(::socket(AF_INET, SOCK_STREAM, 0))
    , SocketOperator(get())
{
}

UniqueSocket::UniqueSocket(int socket_fd)
    : SocketOwner(socket_fd)
    , SocketOperator(socket_fd)
{
}

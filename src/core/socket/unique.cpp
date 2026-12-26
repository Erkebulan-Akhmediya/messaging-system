#include "socket/socket.h"

UniqueSocket::UniqueSocket(int socket_fd)
    : SocketOwner(socket_fd)
    , SocketOperator(socket_fd)
{
}

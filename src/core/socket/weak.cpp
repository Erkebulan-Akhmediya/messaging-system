#include "socket/socket.h"
#include <sys/socket.h>

WeakSocket2::WeakSocket2()
    : SocketOperator(::socket(AF_INET, SOCK_STREAM, 0))
{
}

WeakSocket2::WeakSocket2(int socket_fd)
    : SocketOperator(socket_fd)
{
}

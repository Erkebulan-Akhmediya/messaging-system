#include "socket/socket.h"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <netinet/in.h>
#include <stdexcept>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

SocketConnClosed::SocketConnClosed(const std::string& msg)
    : std::runtime_error(msg)
{
}

#include "socket/socket.h"
#include <string>

SocketConnClosed::SocketConnClosed(const std::string& msg)
    : std::runtime_error(msg)
{
}

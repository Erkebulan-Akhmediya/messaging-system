#pragma once

#include "socket/socket.h"
#include <string>

struct Message {
    char type;
    std::string payload;
};

void handle_message(const Socket& client_socket);

Message read_message(const Socket& client_socket);

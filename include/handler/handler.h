#pragma once

#include "socket/socket.h"
#include <ostream>
#include <string>

enum class MessageType : char {
    Publish = 'p',
    Subscribe = 's',
    CreateTopic = 'c',
};

struct Message {
    MessageType type;
    std::string payload;
};

std::ostream& operator<<(std::ostream& os, const Message& message);

Message read_message(const Socket& client_socket);

void handle_message(const Message& message);

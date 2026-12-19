#pragma once

#include "socket/socket.h"
#include <string>

enum class MessageType {
    Publish,
    Subscribe,
    CreateTopic,
};

struct Message {
    MessageType type;
    std::string payload;
};

Message read_message(const Socket& client_socket);

void handle_message(const Message& message);

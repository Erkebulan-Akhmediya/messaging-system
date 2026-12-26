#pragma once

#include "socket/socket.h"
#include <ostream>
#include <string>

enum class MessageType : char {
    Publish = 'p',
    Subscribe = 's',
    Unsubscribe = 'u',
    CreateTopic = 'c',
};

struct Message {
    MessageType type;
    std::string payload;
    WeakSocket2 sender;
};

std::ostream& operator<<(std::ostream& os, const Message& message);

Message read_message(const SocketOperator& client_socket);

void handle_message(const Message& message);

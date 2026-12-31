#pragma once

#include "socket/socket.h"
#include <cstdint>
#include <ostream>
#include <vector>

enum class MessageType : char {
    Publish = 'p',
    Subscribe = 's',
    Unsubscribe = 'u',
    CreateTopic = 'c',
};

struct Message {
    MessageType type;
    std::vector<uint8_t> payload;
    WeakSocket sender;
};

std::ostream& operator<<(std::ostream& os, const Message& message);

Message read_message(const SocketOperator& client_socket);

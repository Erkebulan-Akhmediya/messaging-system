#pragma once

#include <string>

struct EventPayload {
    int fd;
    std::string msg;

    explicit EventPayload(int new_fd)
        : fd(new_fd)
    {
    }

    explicit EventPayload(int new_fd, const std::string& new_msg)
        : fd(new_fd)
        , msg(new_msg)
    {
    }
};

enum class EventType {
    NewConnection,
    Input,
};

#pragma once

#include "epoll.h"
#include <string>
#include <sys/epoll.h>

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

class Server {
public:
    Server();
    ~Server();

    Server(const Server&) = delete;
    Server operator=(const Server&) = delete;
    Server(Server&&) = delete;

    void listen(int port);

    void wait_events();

private:
    void handle_event(const epoll_event& event);

    void handle_input_event(const EventPayload& payload);

    void handle_output_event(const EventPayload& payload);

    void handle_close_event(const EventPayload& payload);

    Epoll m_epoll;
};

#pragma once

#include "epoll.h"
#include "events/events.h"
#include <sys/epoll.h>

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

    void handle_input_event(const Event::Payload& payload);

    void handle_output_event(const Event::Payload& payload);

    void handle_close_event(const Event::Payload& payload);

    Epoll m_epoll;
};

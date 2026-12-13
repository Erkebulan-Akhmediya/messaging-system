#include "server.h"
#include "handler/handler.h"
#include "socket/socket.h"
#include <array>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <sys/epoll.h>
#include <unistd.h>

Server::Server()
{
    m_epoll_fd = epoll_create(10);
    if (m_epoll_fd == -1) {
        throw std::runtime_error(std::strerror(errno));
    }
}

Server::~Server()
{
    close(m_epoll_fd);
}

void Server::listen(int port)
{
    Socket server_socket;
    server_socket.bind(port);
    server_socket.listen();

    while (true) {
        Socket client_socket = server_socket.accept();
        int client_fd = client_socket.get();
        client_socket.reset();
        epoll_event event {
            .events = EPOLLIN,
            .data { .ptr = new EventPayload(client_fd) },
        };
        int res = epoll_ctl(m_epoll_fd, EPOLL_CTL_ADD, client_fd, &event);
        if (res != 0) {
            std::perror("epoll_ctl");
            continue;
        }
    }
}

void Server::wait_events()
{
    const int max_events = 10;
    std::array<epoll_event, max_events> events;
    while (true) {
        int event_count = epoll_wait(m_epoll_fd, events.data(), events.size(), -1);
        if (event_count == -1) {
            std::perror("epoll_wait");
            continue;
        }
        for (int i = 0; i < event_count; ++i) {
            try {
                handle_event(events[i]);
            } catch (const std::exception& e) {
                std::cerr << "handle_event: " << e.what() << '\n';
            }
        }
    }
}

void Server::handle_event(const epoll_event& event)
{
    EventPayload& payload = *reinterpret_cast<EventPayload*>(event.data.ptr);
    try {
        if ((event.events & EPOLLIN) == EPOLLIN) {
            handle_input_event(payload);
        }
        if ((event.events & EPOLLOUT) == EPOLLOUT) {
            handle_output_event(payload);
        }
    } catch (const SocketConnClosed& e) {
        handle_close_event(payload);
    }
}

void Server::handle_input_event(const EventPayload& payload)
{
    Message message = read_message(WeakSocket { payload.fd });
    std::string msg = std::format("len: {}, type: {}, payload: {}", message.payload.size(), message.type, message.payload);
    std::cout << msg << '\n';

    epoll_event event = { .events = EPOLLOUT };
    event.data.ptr = new EventPayload(payload.fd, msg);
    int res = epoll_ctl(m_epoll_fd, EPOLL_CTL_MOD, payload.fd, &event);
    if (res == -1) {
        throw std::runtime_error(std::strerror(errno));
    }
}

void Server::handle_output_event(const EventPayload& payload)
{
    WeakSocket { payload.fd }.write(payload.msg);

    epoll_event event = { .events = EPOLLIN };
    event.data.ptr = new EventPayload(payload.fd);
    int res = epoll_ctl(m_epoll_fd, EPOLL_CTL_MOD, payload.fd, &event);
    if (res == -1) {
        throw std::runtime_error(std::strerror(errno));
    }
}

void Server::handle_close_event(const EventPayload& payload)
{
    epoll_ctl(m_epoll_fd, EPOLL_CTL_DEL, payload.fd, nullptr);
}

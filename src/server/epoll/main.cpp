#include "handler/handler.h"
#include "socket/socket.h"
#include <array>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sys/epoll.h>
#include <thread>
#include <unistd.h>

struct EventPayload {
    int fd;
    std::string msg;

    EventPayload(int new_fd)
        : fd(new_fd)
    {
    }

    EventPayload(int new_fd, const std::string& new_msg)
        : fd(new_fd)
        , msg(new_msg)
    {
    }
};

void handle_input_event(int epoll_fd, const epoll_event& event, const WeakSocket& client_socket, const EventPayload& payload)
{
    Message message = read_message(client_socket);
    std::string msg = std::format("len: {}, type: {}, payload: {}", message.payload.size(), message.type, message.payload);
    std::cout << msg << '\n';

    epoll_event event_upd = { .events = EPOLLOUT };
    event_upd.data.ptr = new EventPayload(payload.fd, msg);
    int res = epoll_ctl(epoll_fd, EPOLL_CTL_MOD, client_socket.get(), &event_upd);
    if (res == -1) {
        throw std::runtime_error(std::strerror(errno));
    }
}

void handle_output_event(int epoll_fd, const epoll_event& event, const WeakSocket& client_socket, const EventPayload& payload)
{
    client_socket.write(payload.msg);

    epoll_event event_upd = { .events = EPOLLIN };
    event_upd.data.ptr = new EventPayload(payload.fd);
    int res = epoll_ctl(epoll_fd, EPOLL_CTL_MOD, client_socket.get(), &event_upd);
    if (res == -1) {
        throw std::runtime_error(std::strerror(errno));
    }
}

void handle_close_event(int epoll_fd, const epoll_event& event, const WeakSocket& client_socket, const EventPayload& payload)
{
    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_socket.get(), nullptr);
}

void handle_event(int epoll_fd, const epoll_event& event)
{
    EventPayload& payload = *reinterpret_cast<EventPayload*>(event.data.ptr);
    try {
        WeakSocket client_socket = payload.fd;
        if ((event.events & EPOLLIN) == EPOLLIN) {
            handle_input_event(epoll_fd, event, client_socket, payload);
        }
        if ((event.events & EPOLLOUT) == EPOLLOUT) {
            handle_output_event(epoll_fd, event, client_socket, payload);
        }
    } catch (const SocketConnClosed& e) {
        handle_close_event(epoll_fd, event, payload.fd, payload);
    }
}

void wait_event(int epoll_fd)
{
    const int max_events = 10;
    std::array<epoll_event, max_events> events;
    while (true) {
        try {
            int event_count = epoll_wait(epoll_fd, events.data(), events.size(), -1);
            if (event_count == -1) {
                std::perror("epoll_wait");
                continue;
            }
            for (int i = 0; i < event_count; ++i) {
                try {
                    const epoll_event event = events[i];
                    handle_event(epoll_fd, event);
                } catch (const std::exception& e) {
                    std::cerr << e.what() << '\n';
                }
            }
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
    }
}

void wait_conn(int port, int epoll_fd)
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
        int res = epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &event);
        if (res != 0) {
            std::perror("epoll_ctl");
            continue;
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cout << "usage: <path/to/bin> <port>\n";
        return 0;
    }
    char* port_str = argv[1];
    if (strcmp(port_str, "0") == 0) {
        std::cout << "port cannot be zero\n";
        return 0;
    }
    int port = std::atoi(port_str);
    if (port == 0) {
        std::perror("atoi");
        return 1;
    }

    int epoll_fd = epoll_create(10);
    if (epoll_fd == -1) {
        std::perror("epoll_create");
        return 1;
    }
    std::thread controller(wait_conn, port, epoll_fd);
    std::thread service(wait_event, epoll_fd);
    controller.join();
    service.join();
    close(epoll_fd);
}

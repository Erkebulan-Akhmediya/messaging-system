#include "server.h"
#include "epoll.h"
#include "events/events.h"
#include "handler/handler.h"
#include "handlers/event/dispatcher.h"
#include "handlers/event/handlers.h"
#include "handlers/message/dispatcher.h"
#include "handlers/message/handlers.h"
#include "listener.h"
#include "socket/socket.h"
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <exception>
#include <iostream>
#include <sys/epoll.h>
#include <unistd.h>
#include <vector>

Server::Server()
    : m_epoll()
{
}

Server::~Server() { }

void Server::listen(int port)
{
    UniqueSocket server_socket;
    server_socket.bind(port);
    server_socket.listen();

    while (true) {
        try {
            int client_socket_fd = server_socket.accept();
            std::cout << "a client connected\n";
            epoll_event event {
                .events = EPOLLIN,
                .data { .ptr = new Event::Payload(client_socket_fd) },
            };
            m_epoll.add(client_socket_fd, &event);
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
    }
}

void Server::wait_events()
{
    while (true) {
        try {
            std::vector<epoll_event> events = m_epoll.wait();
            for (const auto& event : events) {
                try {
                    handle_event(event);
                } catch (const std::exception& e) {
                    std::cerr << "handle_event: " << e.what() << '\n';
                }
            }
        } catch (const std::exception& e) {
            std::cerr << e.what() << '\n';
        }
    }
}

void Server::handle_event(const epoll_event& event)
{
    Event::Payload& payload = *reinterpret_cast<Event::Payload*>(event.data.ptr);
    try {
        if ((event.events & EPOLLIN) == EPOLLIN) {
            handle_input_event(payload);
        }
    } catch (const SocketConnClosed& e) {
        handle_close_event(payload);
    }
}

void Server::handle_input_event(const Event::Payload& payload)
{
    Message message = read_message(WeakSocket { payload.fd });
    std::cout << message << '\n';

    handle_message(message);
}

void Server::handle_close_event(const Event::Payload& payload)
{
    m_epoll.del(payload.fd);
}

/* --- Server 2 --- */

Server2::Server2(int port)
    : m_epoll {}
    , m_listener { port }
    , m_message_dispatcher {}
    , m_event_dispatcher {}
    , m_event_loop { m_event_dispatcher, { &m_epoll, &m_listener } }
{
    m_message_dispatcher.register_handler(MessageType::CreateTopic, CreateTopicHandler {});
    m_message_dispatcher.register_handler(MessageType::Publish, PublishHandler {});
    m_message_dispatcher.register_handler(MessageType::Subscribe, SubscribeHandler {});
    m_message_dispatcher.register_handler(MessageType::Unsubscribe, UnsubscribeHandler {});

    m_event_dispatcher.register_handler(Event::Type::NewConnection, NewConnHandler { m_epoll });
    m_event_dispatcher.register_handler(Event::Type::Input, InputHandler { m_message_dispatcher });
}

void Server2::run()
{
    m_event_loop.run();
}

#include "server.h"
#include "epoll.h"
#include "events/events.h"
#include "handler/handler.h"
#include "handlers/event/dispatcher.h"
#include "handlers/event/handlers.h"
#include "handlers/message/dispatcher.h"
#include "handlers/message/handlers.h"
#include "listener.h"
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <sys/epoll.h>
#include <unistd.h>
#include <vector>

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

#include "server.h"
#include "epoll.h"
#include "events/events.h"
#include "handlers/event/dispatcher.h"
#include "handlers/event/handlers.h"
#include "handlers/message/dispatcher.h"
#include "handlers/message/handlers.h"
#include "listener.h"
#include "messages/messages.h"
#include <memory>
#include <vector>

Server::Server(int port)
    : m_epoll {}
    , m_listener { port }
    , m_message_dispatcher {}
    , m_event_dispatcher {}
    , m_event_loop { m_event_dispatcher, { &m_epoll, &m_listener } }
{
    std::unique_ptr<CreateTopicHandler> create_topic_handler = std::make_unique<CreateTopicHandler>();
    std::unique_ptr<PublishHandler> publish_handler = std::make_unique<PublishHandler>();
    std::unique_ptr<SubscribeHandler> subscribe_handler = std::make_unique<SubscribeHandler>();
    std::unique_ptr<UnsubscribeHandler> unsubscribe_handler = std::make_unique<UnsubscribeHandler>();

    m_message_dispatcher.register_handler(MessageType::CreateTopic, std::move(create_topic_handler));
    m_message_dispatcher.register_handler(MessageType::Publish, std::move(publish_handler));
    m_message_dispatcher.register_handler(MessageType::Subscribe, std::move(subscribe_handler));
    m_message_dispatcher.register_handler(MessageType::Unsubscribe, std::move(unsubscribe_handler));

    std::unique_ptr<NewConnHandler> new_conn_handler = std::make_unique<NewConnHandler>(m_epoll);
    std::unique_ptr<InputHandler> input_handler = std::make_unique<InputHandler>(m_message_dispatcher);

    m_event_dispatcher.register_handler(Event::Type::NewConnection, std::move(new_conn_handler));
    m_event_dispatcher.register_handler(Event::Type::Input, std::move(input_handler));
}

void Server::run()
{
    m_event_loop.run();
}

#include "listener.h"
#include "events/events.h"

Listener::Listener(int port)
    : m_port(port)
    , m_socket()
{
    m_socket.bind(port);
    m_socket.listen();
}

std::pair<Event::Type, Event::Payload> Listener::emit()
{
    return { Event::Type::NewConnection, Event::Payload { m_socket.accept() } };
}

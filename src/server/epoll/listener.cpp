#include "listener.h"
#include "event.h"

Listener::Listener(int port)
    : m_port(port)
    , m_socket()
{
    m_socket.bind(port);
    m_socket.listen();
}

std::pair<EventType, EventPayload> Listener::emit()
{
    return { EventType::NewConnection, EventPayload { m_socket.accept() } };
}

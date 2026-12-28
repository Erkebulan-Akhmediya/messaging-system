#include "listener.h"

IListener::IListener() = default;
IListener::~IListener() = default;

Listener::Listener(int port)
    : m_port(port)
    , m_socket()
{
    m_socket.bind(port);
    m_socket.listen();
}

int Listener::listen() const
{
    return m_socket.accept();
}

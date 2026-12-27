#include "listener.h"

Listener::Listener(int port)
    : m_port(port)
    , m_socket()
{
    m_socket.bind(port);
    m_socket.listen();
}

int Listener::listen()
{
    return m_socket.accept();
}

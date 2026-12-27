#pragma once

#include "socket/socket.h"

struct IListener {
    virtual int listen();
};

class Listener : public IListener {
public:
    Listener(int port);

    virtual int listen();

private:
    const int m_port;
    const UniqueSocket m_socket;
};

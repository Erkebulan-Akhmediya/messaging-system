#pragma once

#include "socket/socket.h"

struct IListener {

    IListener();

    IListener(const IListener&) = delete;
    IListener operator=(const IListener&) = delete;

    virtual int listen() const = 0;

    virtual ~IListener() = 0;
};

class Listener : public IListener {
public:
    Listener(int port);

    int listen() const override;

private:
    const int m_port;
    const UniqueSocket m_socket;
};

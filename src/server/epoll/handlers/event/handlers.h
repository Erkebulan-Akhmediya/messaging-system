#pragma once

#include "../../epoll.h"
#include "../message/dispatcher.h"
#include "events/events.h"

class NewConnHandler : public Event::Handler {
public:
    NewConnHandler(const Epoll& epoll);

    void handle(const Event::Payload& payload) const override;

private:
    const Epoll& m_epoll;
};

class InputHandler : public Event::Handler {
public:
    InputHandler(const MessageDispatcher& dispatcher);

    void handle(const Event::Payload& payload) const override;

private:
    const MessageDispatcher& m_dispatcher;
};

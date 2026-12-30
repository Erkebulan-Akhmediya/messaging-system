#pragma once

#include <string>
#include <vector>

struct EventPayload {
    int fd;
    std::string msg;

    explicit EventPayload(int new_fd)
        : fd(new_fd)
    {
    }

    explicit EventPayload(int new_fd, const std::string& new_msg)
        : fd(new_fd)
        , msg(new_msg)
    {
    }
};

enum class EventType {
    NewConnection,
    Input,
};

struct EventEmitter {

    EventEmitter() = default;

    EventEmitter(const EventEmitter&) = delete;
    EventEmitter operator=(const EventEmitter&) = delete;

    virtual std::pair<EventType, EventPayload> emit() = 0;
    virtual ~EventEmitter() = 0;
};

struct Handler {
    virtual void handle(const EventPayload& payload) const = 0;
    virtual ~Handler() = 0;
};

struct EventDispatcher {
    virtual void dispatch(EventType type, const EventPayload& payload) = 0;
    virtual void register_handler(EventType type, const Handler& handler) = 0;
    virtual ~EventDispatcher() = 0;
};

class EventLoop {
public:
    EventLoop(
        EventDispatcher& dispatcher,
        std::vector<EventEmitter*>&& event_emitters);

    void run();

private:
    EventDispatcher& m_dispatcher;

    std::vector<EventEmitter*> m_event_emitters;

    void listen(EventEmitter& emitter);
};

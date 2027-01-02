#pragma once

#include <memory>
#include <string>
#include <vector>

namespace Event {

struct Payload {
    int fd;
    std::string msg;

    explicit Payload(int new_fd)
        : fd(new_fd)
    {
    }

    explicit Payload(int new_fd, const std::string& new_msg)
        : fd(new_fd)
        , msg(new_msg)
    {
    }
};

enum class Type {
    NewConnection,
    Input,
};

struct Emitter {

    Emitter() = default;

    Emitter(const Emitter&) = delete;
    Emitter operator=(const Emitter&) = delete;

    virtual std::pair<Type, Payload> emit() = 0;
    virtual ~Emitter() = 0;
};

struct Handler {
    virtual void handle(const Payload& payload) const = 0;
    virtual ~Handler() = 0;
};

struct Dispatcher {
    virtual void dispatch(Type type, const Payload& payload) = 0;
    virtual void register_handler(Type type, std::unique_ptr<Handler> handler) = 0;
    virtual ~Dispatcher() = 0;
};

class Loop {
public:
    Loop(
        Dispatcher& dispatcher,
        std::vector<Emitter*>&& event_emitters);

    void run();

private:
    Dispatcher& m_dispatcher;

    std::vector<Emitter*> m_event_emitters;

    void listen(Emitter& emitter);
};

};

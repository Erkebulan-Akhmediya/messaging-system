#include "event_loop.h"
#include "listener.h"

void listener_func(IListener&& listener)
{
    while (true) {
        int client_socket_fd = listener.listen();
        // call a handler
    }
}

EventLoop::EventLoop(IListener&& listener)
    : listener_thread(&listener_func, listener)
{
}

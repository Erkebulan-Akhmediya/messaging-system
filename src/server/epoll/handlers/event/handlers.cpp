#include "handlers.h"
#include "events/events.h"
#include "messages/messages.h"
#include "socket/socket.h"
#include <cstdint>
#include <netinet/in.h>
#include <vector>

NewConnHandler::NewConnHandler(const Epoll& epoll)
    : m_epoll(epoll)
{
}

void NewConnHandler::handle(const Event::Payload& payload) const
{
    epoll_event event {
        .events = EPOLLIN,
        .data {
            .ptr = reinterpret_cast<void*>(const_cast<Event::Payload*>(&payload)),
        },
    };
    m_epoll.add(payload.fd, &event);
}

InputHandler::InputHandler(const MessageDispatcher& dispatcher)
    : m_dispatcher(dispatcher)
{
}

void InputHandler::handle(const Event::Payload& payload) const
{
    WeakSocket client_socket { payload.fd };
    std::vector<uint8_t> msg_payload_len_bytes = client_socket.read(4);
    uint32_t msg_payload_len = *reinterpret_cast<uint32_t*>(msg_payload_len_bytes.data());
    msg_payload_len = ntohl(msg_payload_len);

    std::vector<uint8_t> msg_type_bytes = client_socket.read(1);
    MessageType msg_type;
    switch (msg_type_bytes[0]) {
    case 'c': // create a topic
        msg_type = MessageType::CreateTopic;
        break;
    case 'p': // publish
        msg_type = MessageType::Publish;
        break;
    case 's': // subscribe
        msg_type = MessageType::Subscribe;
        break;
    case 'u': // unsubscribe
        msg_type = MessageType::Unsubscribe;
        break;
    case 'x': // connection closed
        throw SocketConnClosed("handle_message");
        break;
    default:
        throw std::runtime_error("unknwon type: " + std::string { static_cast<char>(msg_type_bytes[0]) });
        break;
    };

    std::vector<uint8_t> msg_payload = client_socket.read(msg_payload_len);
    Message message {
        .type = msg_type,
        .payload = msg_payload,
        .sender = client_socket,
    };
    m_dispatcher.dispatch(message);
}

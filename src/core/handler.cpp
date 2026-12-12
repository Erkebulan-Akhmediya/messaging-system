#include "handler/handler.h"
#include "socket/socket.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

Message read_message(const Socket& client_socket)
{
    std::string payload_len_str = client_socket.read(4);
    int* payload_len = reinterpret_cast<int*>(const_cast<char*>(payload_len_str.c_str()));
    *payload_len = ntohl(*payload_len);

    std::string msg_type = client_socket.read(1);
    if (msg_type == "x") { // conn closed
        throw SocketConnClosed("handle_message");
    }

    std::string payload = client_socket.read(*payload_len);
    return { .type = msg_type[0], .payload = payload };
}

void handle_message(const Socket& client_socket)
{
    Message message = read_message(client_socket);
    std::string res = std::format("len: {}, type: {}, payload: {}", message.payload.size(), message.type, message.payload);
    std::cout << res << '\n';

    client_socket.write(res);
}

#include "socket/socket.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

const int port = 8080;

void handle_message(const Socket& client_socket)
{
    std::string payload_len_str = client_socket.read(4);
    int* payload_len = reinterpret_cast<int*>(const_cast<char*>(payload_len_str.c_str()));
    *payload_len = ntohl(*payload_len);

    std::string msg_type = client_socket.read(1);
    if (msg_type == "x") { // conn closed
        throw SocketConnClosed("handle_message");
    }

    std::string payload = client_socket.read(*payload_len);
    std::string res = std::format("len: {}, type: {}, payload: {}", *payload_len, msg_type, payload);
    std::cout << res << '\n';

    client_socket.write(res);
}

void handle_client(const Socket& server_socket)
{
    Socket client_socket = accept(server_socket.get(), nullptr, nullptr);
    if (client_socket.get() == -1) {
        throw std::runtime_error(strerror(errno));
    }

    while (true) {
        try {
            handle_message(client_socket);
        } catch (const SocketConnClosed& e) {
            break;
        } catch (const std::runtime_error& e) {
            std::cerr << e.what();
        }
    }
}

int main(int argc, char* argv[])
{
    Socket server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket.get() == -1) {
        perror("socket");
        return 1;
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket.get(), (sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }

    if (listen(server_socket.get(), 21) == -1) {
        perror("listen");
        return 1;
    }

    while (true) {
        try {
            handle_client(server_socket);
        } catch (const std::runtime_error& e) {
            std::cerr << e.what();
        }
    }
}

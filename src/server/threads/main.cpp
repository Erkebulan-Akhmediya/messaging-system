#include "handler/handler.h"
#include "socket/socket.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>

void handle_message(const Socket& client_socket)
{
    Message message = read_message(client_socket);
    std::cout << std::format("len: {}, type: {}, payload: {}\n", message.payload.size(), message.type, message.payload);

    client_socket.write(message.payload);
}

void handle_client(Socket client_socket)
{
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
    if (argc < 2) {
        std::cout << "usage: <path/to/bin> <port>\n";
        return 0;
    }
    char* port_str = argv[1];
    if (strcmp(port_str, "0") == 0) {
        std::cout << "port cannot be zero\n";
        return 0;
    }
    int port = std::atoi(port_str);
    if (port == 0) {
        std::perror("atoi");
        return 1;
    }

    Socket server_socket;
    server_socket.bind(port);
    server_socket.listen();

    while (true) {
        try {
            Socket client_socket = server_socket.accept();
            std::thread thread(handle_client, std::move(client_socket));
            thread.detach();
        } catch (const std::runtime_error& e) {
            std::cerr << e.what();
        }
    }
}

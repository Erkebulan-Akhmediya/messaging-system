#include "messages/messages.h"
#include "socket/socket.h"
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#include <vector>

void handle_message(const UniqueSocket& client_socket)
{
    Message2 message = read_message(client_socket);
    std::cout << message << '\n';

    client_socket.write(std::vector<uint8_t>(message.payload.begin(), message.payload.end()));
}

void handle_client(UniqueSocket client_socket)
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

    UniqueSocket server_socket;
    server_socket.bind(port);
    server_socket.listen();

    while (true) {
        try {
            UniqueSocket client_socket { server_socket.accept() };
            std::thread thread(handle_client, std::move(client_socket));
            thread.detach();
        } catch (const std::runtime_error& e) {
            std::cerr << e.what();
        }
    }
}

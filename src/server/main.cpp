#include "socket/socket.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <functional>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <thread>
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

void handle_client(const Socket& client_socket)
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
    Socket server_socket;
    server_socket.bind(port);
    server_socket.listen();

    while (true) {
        try {
            Socket client_socket = server_socket.accept();
            std::thread thread(handle_client, std::ref(client_socket));
            thread.detach();
        } catch (const std::runtime_error& e) {
            std::cerr << e.what();
        }
    }
}

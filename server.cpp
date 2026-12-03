#include "socket.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

const int port = 8080;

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
        Socket client_socket = accept(server_socket.get(), nullptr, nullptr);
        if (client_socket.get() == -1) {
            perror("accept");
            continue;
        }

        while (true) {
            std::string payload_len_str(4, '\0');
            ssize_t bytes_read = read(
                client_socket.get(),
                const_cast<char*>(payload_len_str.c_str()),
                payload_len_str.size());
            if (bytes_read == -1) {
                perror("read");
                continue;
            }
            if (bytes_read == 0) {
                break;
            }

            int* payload_len = reinterpret_cast<int*>(const_cast<char*>(payload_len_str.c_str()));
            *payload_len = ntohl(*payload_len);

            char msg_type;
            bytes_read = read(client_socket.get(), &msg_type, 1);
            if (bytes_read == -1) {
                perror("read");
                continue;
            }
            if (bytes_read == 0 || msg_type == 'x') {
                break;
            }

            std::string payload(*payload_len, '\0'); // try std::vector instead
            bytes_read = read(client_socket.get(), const_cast<char*>(payload.c_str()), payload.size());
            if (bytes_read == -1) {
                perror("read");
                continue;
            }
            if (bytes_read == 0) {
                break;
            }

            std::string res = std::format("len: {}, type: {}, payload: {}", *payload_len, msg_type, std::string(payload));
            std::cout << "res: " << res << '\n';

            ssize_t bytes_sent = send(client_socket.get(), res.c_str(), res.size(), 0);
            if (bytes_sent == -1) {
                perror("send");
                continue;
            }
        }
    }
}

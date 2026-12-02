#include "socket.h"
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>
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
        Socket client_socket = accept(server_socket.get(), NULL, NULL);
        if (client_socket.get() == -1) {
            perror("accept");
            continue;
        }

        while (true) {
            char payload_len_str[4];
            ssize_t bytes_read = read(client_socket.get(), payload_len_str, 4);
            if (bytes_read == -1) {
                perror("recv");
                continue;
            }
            if (bytes_read == 0) {
                break;
            }

            int payload_len = std::atoi(payload_len_str);
            payload_len = ntohl(payload_len);

            char msg_type;
            bytes_read = read(client_socket.get(), &msg_type, 1);
            if (bytes_read == -1) {
                perror("recv");
                continue;
            }
            if (bytes_read == 0 || msg_type == 'x') {
                break;
            }

            char payload[payload_len];
            bytes_read = read(client_socket.get(), payload, payload_len);
            if (bytes_read == -1) {
                perror("recv");
                continue;
            }
            if (bytes_read == 0) {
                break;
            }

            std::string res = std::format("len: {}, type: {}", payload_len, msg_type);

            ssize_t bytes_sent = send(client_socket.get(), res.c_str(), res.size(), 0);
            if (bytes_sent == -1) {
                perror("send");
                continue;
            }
        }
    }
}

// fcntl ioctl lseek pread readv fread

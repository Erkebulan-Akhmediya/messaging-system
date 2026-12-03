#include "socket.h"
#include <arpa/inet.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char* argv[])
{
    if (argc < 3) {
        std::cout << "usage: client [type] [payload]\n";
        return 1;
    }

    Socket sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock.get() == -1) {
        perror("socket");
        return 1;
    }
    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) != 1) {
        perror("inet_pton");
        return 1;
    }
    if (connect(sock.get(), (sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("connect");
        return 1;
    }

    std::cout << argv[0] << ' ' << argv[1] << ' ' << argv[2] << '\n';
    uint32_t payload_len = strlen(argv[2]);
    uint32_t payload_len_net = htonl(payload_len);
    int bytes_written = write(sock.get(), &payload_len_net, 4);
    if (bytes_written == -1) {
        perror("write");
        return 1;
    }
    std::cout << bytes_written << " bytes written\n";
    char* type = argv[1];
    if (write(sock.get(), type, 1) == -1) {
        perror("write");
        return 1;
    }
    if (write(sock.get(), argv[2], payload_len) == -1) {
        perror("write");
        return 1;
    }
}

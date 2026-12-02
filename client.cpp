#include <arpa/inet.h>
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

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }
    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) == -1) {
        perror("inet_pton");
        return 1;
    }
    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("connect");
        return 1;
    }

    char* type_str = argv[1];
    int type = std::atoi(type_str);
    type = htonl(type);
    char* type_bytes = reinterpret_cast<char*>(type);
    if (write(sock, type_bytes, 4) == -1) {
        perror("write");
        return 1;
    }
    if (write(sock, argv[2], strlen(argv[2])) == -1) {
        perror("write");
        return 1;
    }
}

#include "socket/socket.h"
#include <arpa/inet.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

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

    Socket socket;
    socket.connect(port);

    while (true) {
        try {
            char type;
            std::string payload;
            std::cin >> type >> payload;
            uint32_t payload_len = htonl(payload.size());
            char* payload_len_bytes = reinterpret_cast<char*>(&payload_len);
            socket.write({ payload_len_bytes, 4 });
            socket.write({ &type, 1 });
            socket.write(payload);
            socket.read(4 + 1 + payload.size() + 24);
        } catch (const std::exception& e) {
            std::cerr << e.what();
        }
    }
}

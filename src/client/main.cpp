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

int main()
{
    Socket socket;
    socket.connect(8080);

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
            socket.read(4 + 1 + payload.size());
        } catch (const std::exception& e) {
            std::cerr << e.what();
        }
    }
}

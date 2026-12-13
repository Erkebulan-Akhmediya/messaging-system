#include "server.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <iostream>
#include <thread>

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cout << "usage: <path/to/bin> <port>\n";
        return 0;
    }
    char* port_str = argv[1];
    if (std::strcmp(port_str, "0") == 0) {
        std::cout << "port cannot be zero\n";
        return 0;
    }
    int port = std::atoi(port_str);
    if (port == 0) {
        std::perror("atoi");
        return 1;
    }

    Server server;
    std::thread worker(&Server::wait_events, &server);
    server.listen(port);
    worker.join();
}

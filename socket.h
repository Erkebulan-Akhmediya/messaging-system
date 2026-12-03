#pragma once

#include <stdexcept>
#include <string>
class Socket {
public:
    Socket(int fd);
    ~Socket();
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    // reads bytes_count number of bytes from the socket and returns a string
    std::string read(int byte_count) const;

    // write data to the socket and returns number of bytes written
    int write(const std::string& data) const;

    int get() const;

private:
    int m_fd;
};

struct SocketConnClosed : public std::runtime_error {
    SocketConnClosed(const std::string& msg);
};

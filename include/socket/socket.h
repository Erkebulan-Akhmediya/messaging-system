#pragma once

#include <stdexcept>
#include <string>
class Socket {
public:
    Socket();
    ~Socket();
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    Socket(Socket&& socket) = default;

    // reads bytes_count number of bytes from the socket and returns a string
    std::string read(int byte_count) const;

    // write data to the socket and returns number of bytes written
    int write(const std::string& data) const;

    // convenience wrapper around bind sys call
    void bind(int port) const;

    // convenience wrapper around listen sys call
    void listen() const;

    // convenience wrapper around accept sys call
    Socket accept() const;

    // convenience wrapper around connect sys call
    void connect(int port) const;

private:
    Socket(int fd);

    const int m_fd;
};

struct SocketConnClosed : public std::runtime_error {
    SocketConnClosed(const std::string& msg);
};

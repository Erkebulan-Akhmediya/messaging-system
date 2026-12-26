#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

class SocketWrapper {
public:
    explicit SocketWrapper(int socket_fd);
    int get() const;

protected:
    int m_socket_fd;
};

// RAII wrapper for a socket
struct SocketOwner : virtual public SocketWrapper {

    // constructor and desctructor
    explicit SocketOwner(int socket_fd);
    ~SocketOwner();

    // copy constructor and operator
    SocketOwner(const SocketOwner&) = delete;
    SocketOwner& operator=(const SocketOwner&) = delete;

    // move constructor
    SocketOwner(SocketOwner&&);

    void reset();
    void reset(int new_socket_fd);
    int release();
};

// wrapper for scoket-related functions
struct SocketOperator : virtual public SocketWrapper {

    explicit SocketOperator(int socket_fd);

    // reads bytes_count number of bytes from the socket and returns a string
    std::vector<uint8_t> read(int byte_count) const;

    // write data to the socket and returns number of bytes written
    int write(const std::vector<uint8_t>& data) const;

    // convenience wrapper around bind sys call
    void bind(int port) const;

    // convenience wrapper around listen sys call
    void listen() const;

    // convenience wrappers around accept sys call
    int accept() const;

    // convenience wrapper around connect sys call
    void connect(int port) const;
};

struct UniqueSocket : public SocketOwner, public SocketOperator {
public:
    UniqueSocket();
    explicit UniqueSocket(int socket_fd);
};

struct WeakSocket2 : public SocketOperator {
public:
    WeakSocket2();
    explicit WeakSocket2(int socket_fd);
};

// depricated!
class Socket {
public:
    Socket();
    explicit Socket(int fd);
    ~Socket();
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    Socket(Socket&& socket);

    // reads bytes_count number of bytes from the socket and returns a string
    std::string read(int byte_count) const;

    // write data to the socket and returns number of bytes written
    int write(const std::string& data) const;

    // convenience wrapper around bind sys call
    void bind(int port) const;

    // convenience wrapper around listen sys call
    void listen() const;

    // convenience wrappers around accept sys call
    Socket accept() const;

    // convenience wrapper around connect sys call
    void connect(int port) const;

    int get() const;

    void reset();

private:
    int m_fd;
};

// depricated!
class WeakSocket : public Socket {
public:
    WeakSocket(int fd);
    ~WeakSocket();

    WeakSocket(const WeakSocket& other);
};

struct SocketConnClosed : public std::runtime_error {
    SocketConnClosed(const std::string& msg);
};

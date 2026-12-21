#include "socket/socket.h"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <netinet/in.h>
#include <stdexcept>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <utility>

Socket::Socket()
    : m_fd(socket(AF_INET, SOCK_STREAM, 0))
{
    if (m_fd == -1) {
        throw std::runtime_error(strerror(errno));
    }
}

Socket::Socket(int fd)
    : m_fd(fd)
{
}

Socket::Socket(Socket&& socket)
    : m_fd(std::exchange(socket.m_fd, -1))
{
}

Socket::~Socket()
{
    if (m_fd == -1)
        return;
    close(m_fd);
}

std::string Socket::read(int byte_count) const
{
    std::string buf(byte_count, '\0');

    ssize_t total_bytes_read = 0;
    while (total_bytes_read < byte_count) {
        ssize_t bytes_read = ::read(
            m_fd,
            const_cast<char*>(buf.c_str()) + total_bytes_read,
            buf.size() - total_bytes_read);
        if (bytes_read == -1) {
            throw std::runtime_error(strerror(errno));
        }
        if (bytes_read == 0) { // conn closed
            throw SocketConnClosed("Socket::read");
        }
        total_bytes_read += bytes_read;
    }
    return buf;
}

int Socket::write(const std::string& data) const
{
    ssize_t total_bytes_sent = 0;
    while (total_bytes_sent < data.size()) {
        ssize_t bytes_sent = ::write(m_fd, data.c_str(), data.size());
        if (bytes_sent == -1) {
            throw std::runtime_error(strerror(errno));
        }
        total_bytes_sent += bytes_sent;
    }
    return total_bytes_sent;
}

void Socket::bind(int port) const
{
    // make the socket re-use port when re-starting
    int opt = 1;
    setsockopt(m_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (::bind(m_fd, (sockaddr*)&addr, sizeof(addr)) == -1) {
        throw std::runtime_error(strerror(errno));
    }
}

void Socket::listen() const
{
    if (::listen(m_fd, 21) == -1) {
        throw std::runtime_error(strerror(errno));
    }
}

Socket Socket::accept() const
{
    Socket socket { ::accept(m_fd, nullptr, nullptr) };
    if (socket.m_fd == -1) {
        throw std::runtime_error(strerror(errno));
    }
    return socket;
}

void Socket::connect(int port) const
{
    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) != 1) {
        throw std::runtime_error(strerror(errno));
    }
    if (::connect(m_fd, (sockaddr*)&addr, sizeof(addr)) == -1) {
        throw std::runtime_error(strerror(errno));
    }
}

int Socket::get() const
{
    return m_fd;
}

void Socket::reset()
{
    m_fd = -1;
}

WeakSocket::WeakSocket(int fd)
    : Socket(fd)
{
}

WeakSocket::~WeakSocket()
{
    reset();
}

WeakSocket::WeakSocket(const WeakSocket& other)
{
    WeakSocket(other.get());
}

SocketConnClosed::SocketConnClosed(const std::string& msg)
    : std::runtime_error(msg)
{
}

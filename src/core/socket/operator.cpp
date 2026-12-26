#include "socket/socket.h"
#include <arpa/inet.h>
#include <cstring>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

SocketOperator::SocketOperator(int socket_fd)
    : SocketWrapper(socket_fd)
{
}

std::vector<uint8_t> SocketOperator::read(int byte_count) const
{
    std::vector<uint8_t> buf(byte_count);

    ssize_t total_bytes_read = 0;
    while (total_bytes_read < byte_count) {
        ssize_t bytes_read = ::read(
            m_socket_fd,
            buf.data() + total_bytes_read,
            buf.size() - total_bytes_read);
        if (bytes_read == -1) {
            throw std::runtime_error(strerror(errno));
        }
        if (bytes_read == 0) { // conn closed
            throw SocketConnClosed("SocketOperator::read");
        }
        total_bytes_read += bytes_read;
    }
    return buf;
}

int SocketOperator::write(const std::vector<uint8_t>& data) const
{
    ssize_t total_bytes_sent = 0;
    while (total_bytes_sent < data.size()) {
        ssize_t bytes_sent = ::write(m_socket_fd, data.data(), data.size());
        if (bytes_sent == -1) {
            throw std::runtime_error(strerror(errno));
        }
        total_bytes_sent += bytes_sent;
    }
    return total_bytes_sent;
}

void SocketOperator::bind(int port) const
{
    // make the socket re-use port when re-starting
    int opt = 1;
    setsockopt(m_socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (::bind(m_socket_fd, (sockaddr*)&addr, sizeof(addr)) == -1) {
        throw std::runtime_error(strerror(errno));
    }
}

void SocketOperator::listen() const
{
    if (::listen(m_socket_fd, 21) == -1) {
        throw std::runtime_error(strerror(errno));
    }
}

int SocketOperator::accept() const
{
    int socket = ::accept(m_socket_fd, nullptr, nullptr);
    if (socket == -1) {
        throw std::runtime_error(strerror(errno));
    }
    return socket;
}

void SocketOperator::connect(int port) const
{
    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) != 1) {
        throw std::runtime_error(strerror(errno));
    }
    if (::connect(m_socket_fd, (sockaddr*)&addr, sizeof(addr)) == -1) {
        throw std::runtime_error(strerror(errno));
    }
}

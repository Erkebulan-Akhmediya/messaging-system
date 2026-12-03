#include "socket.h"
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

Socket::Socket(int fd)
    : m_fd(fd)
{
}

Socket::~Socket()
{
    close(m_fd);
}

std::string Socket::read(int byte_count) const
{
    std::string buf(byte_count, '\0');

    // had to use recv to avoid naming collisions
    // TODO: check if it is possible to use read sys call anyways
    ssize_t bytes_read = recv(m_fd, const_cast<char*>(buf.c_str()), buf.size(), 0);
    if (bytes_read == -1) {
        throw std::runtime_error(strerror(errno));
    }
    if (bytes_read == 0) { // conn closed
        throw SocketConnClosed("Socket::read");
    }
    return buf;
}

int Socket::write(const std::string& data) const
{
    // TODO: use loop in case if data was sent partially
    auto bytes_sent = send(m_fd, data.c_str(), data.size(), 0);
    if (bytes_sent == -1) {
        throw std::runtime_error(strerror(errno));
    }
    return bytes_sent;
}

int Socket::get() const
{
    return m_fd;
}

SocketConnClosed::SocketConnClosed(const std::string& msg)
    : std::runtime_error(msg)
{
}

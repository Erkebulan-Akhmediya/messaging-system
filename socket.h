#pragma once

class Socket {
public:
    Socket(int fd);
    ~Socket();
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    int get() const;

private:
    int m_fd;
};

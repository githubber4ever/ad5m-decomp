#include "Serial.h"

#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <stdexcept>
#include <unistd.h>

Serial::Serial(const std::string& dev)
    : m_fd(-1),
      m_dev(dev),
      m_errmsg("success"),
      m_buf(NULL),
      m_buf_size(1024),
      m_buf_start(0),
      m_buf_end(0)
{
    memset(&m_old_tio, 0, sizeof(m_old_tio));
    memset(&m_new_tio, 0, sizeof(m_new_tio));

    m_buf = new char[m_buf_size];
    if (m_buf == NULL) {
        throw std::runtime_error("No memory");
    }
}

Serial::~Serial()
{
    close();
}

int Serial::open()
{
    if (m_fd >= 0) {
        return 0;
    }

    m_fd = ::open(m_dev.c_str(), O_RDWR);
    if (m_fd < 0) {
        m_errmsg = strerror(errno);
        return -1;
    }

    if (tcgetattr(m_fd, &m_old_tio) < 0) {
        m_errmsg = strerror(errno);
        return -1;
    }

    m_new_tio = m_old_tio;
    m_new_tio.c_oflag &= ~ONLCR;
    m_new_tio.c_iflag &= ~ICRNL;
    m_new_tio.c_lflag &= ~(ICANON | ECHO);
    m_new_tio.c_cc[VMIN] = 0;
    m_new_tio.c_cc[VTIME] = 10;
    cfsetispeed(&m_new_tio, B230400);
    cfsetospeed(&m_new_tio, B230400);

    if (tcsetattr(m_fd, TCSANOW, &m_new_tio) < 0) {
        m_errmsg = strerror(errno);
        return -1;
    }

    return 0;
}

int Serial::close()
{
    if (m_fd < 0) {
        return 0;
    }

    if (tcsetattr(m_fd, TCSANOW, &m_old_tio) < 0) {
        m_errmsg = strerror(errno);
        return -1;
    }

    ::close(m_fd);
    m_fd = -1;

    return 0;
}

const std::string& Serial::errmsg()
{
    return m_errmsg;
}

int Serial::send(const std::string& msg)
{
    char buf[256];
    int ret = 0;

    if (msg.size() > 253) {
        m_errmsg = "message size is too long";
        return -1;
    }

    sprintf(buf, "~%s\r\n", msg.c_str());

    sigset_t newset;
    sigset_t oldset;
    sigemptyset(&newset);
    sigaddset(&newset, SIGALRM);
    sigprocmask(SIG_BLOCK, &newset, &oldset);

    int n = write(m_fd, buf, strlen(buf));
    if (n < 0) {
        m_errmsg = strerror(errno);
        ret = -1;
    } else {
        std::cout << "send: " << buf << std::endl;
    }

    sigprocmask(SIG_SETMASK, &oldset, NULL);
    return ret;
}

int Serial::recv(std::string& msg)
{
    int len;
    size_t i;
    bool first = true;
    int n = 0;
    char buf[256];

    msg = "";

    if (m_buf_end != 0 || m_buf_start != 0) {
        goto parse;
    }

read_again:
    first = false;
    n = read(m_fd, m_buf + m_buf_end, m_buf_size - m_buf_end);
    if (n > 0) {
        m_buf_end += n;
    } else if (n < 0) {
        m_errmsg = strerror(errno);
        std::cout << "read failed:" << m_errmsg << std::endl;
        return -1;
    } else {
        std::cout << "waiting..." << std::endl;
        goto read_again;
    }

parse:
    len = 0;
    for (i = m_buf_start; i < m_buf_end; i++) {
        if (m_buf[i] == '\n') {
            if (i > m_buf_start && m_buf[i - 1] == '\r') {
                len = i - m_buf_start - 1;
                memcpy(buf, m_buf + m_buf_start, len);
            } else {
                continue;
            }
            if (len <= 255) {
                buf[len] = '\0';
            }
            msg = buf;
            m_buf_start = i + 1;
            if (m_buf[m_buf_start] == '\0') {
                m_buf_start++;
            }
            if (m_buf_start >= m_buf_end) {
                m_buf_start = 0;
                m_buf_end = 0;
            }
            break;
        }
    }

    if (len == 0) {
        goto read_again;
    }

    std::cout << "recv: " << msg << std::endl;
    return len;
}

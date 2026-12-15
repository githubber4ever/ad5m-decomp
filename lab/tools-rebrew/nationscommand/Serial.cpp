#include "Serial.h"

#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <sys/select.h>
#include <unistd.h>

Serial::Serial()
    : m_port("/dev/ttyS5")
{
    m_baudrate = 9600;
    m_databits = 8;
    m_stopbits = 1;
    m_parity = 'n';
    m_fd = 0;
    m_is_open = false;
}

Serial::~Serial()
{
}

int Serial::check_serial()
{
    std::string cmd = "/bin/ls /dev/ttyS*";
    FILE* fp = popen(cmd.c_str(), "r");
    if (fp == NULL) {
        std::cout << "popen error." << std::endl;
        return -1;
    }

    std::string result;
    char buf[128];
    while (!feof(fp)) {
        size_t n = fread(buf, 1, sizeof(buf), fp);
        if (ferror(fp)) {
            std::cout << "fread error" << std::endl;
            return -1;
        }
        buf[n] = '\0';
        result.append(buf, strlen(buf));
    }
    pclose(fp);

    std::cout << "Enum the COM port...\n" << std::endl;
    if (result.find("No") != std::string::npos) {
        std::cout << "No COM port was found." << std::endl;
        return -1;
    }

    std::cout << result << std::endl;
    std::cout << "Enum the COM port\n" << std::endl;
    return 0;
}

int Serial::open_serial(std::string port, unsigned int baudrate, unsigned int databits, char parity, unsigned int stopbits)
{
    m_port = port;

    if (m_is_open) {
        std::cout << "serial is open." << std::endl;
        return 0;
    }

    m_fd = open(m_port.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
    if (m_fd < 0) {
        std::cout << "open serial device error" << std::endl;
        return -1;
    }

    fcntl(m_fd, F_SETFL, 0);
    tcgetattr(m_fd, &m_old_tio);
    m_new_tio = m_old_tio;
    cfmakeraw(&m_new_tio);

    m_new_tio.c_cc[VMIN] = 0;
    m_new_tio.c_cc[VTIME] = 20;

    speed_t speed;
    switch (baudrate) {
    case 1200:
        speed = B1200;
        break;
    case 1800:
        speed = B1800;
        break;
    case 4800:
        speed = B4800;
        break;
    case 9600:
        speed = B9600;
        break;
    case 19200:
        speed = B19200;
        break;
    case 38400:
        speed = B38400;
        break;
    case 57600:
        speed = B57600;
        break;
    case 115200:
        speed = B115200;
        break;
    case 230400:
        speed = B230400;
        break;
    default:
        speed = B19200;
        break;
    }
    cfsetispeed(&m_new_tio, speed);
    cfsetospeed(&m_new_tio, speed);

    m_new_tio.c_cflag &= ~CRTSCTS;
    m_new_tio.c_cflag |= (CLOCAL | CREAD);
    m_new_tio.c_cflag &= ~CSIZE;
    m_new_tio.c_iflag &= ~(ICRNL | IXON);
    m_new_tio.c_oflag &= ~OPOST;

    switch (databits) {
    case 5:
        m_new_tio.c_cflag |= CS5;
        break;
    case 6:
        m_new_tio.c_cflag |= CS6;
        break;
    case 7:
        m_new_tio.c_cflag |= CS7;
        break;
    case 8:
    default:
        m_new_tio.c_cflag |= CS8;
        break;
    }

    m_new_tio.c_cflag |= PARENB;
    switch (parity) {
    case 'o':
    case 'O':
        m_new_tio.c_cflag &= PARODD;
        break;
    case 'e':
    case 'E':
        m_new_tio.c_cflag &= ~PARODD;
        break;
    case 'n':
    case 'N':
    default:
        m_new_tio.c_cflag &= ~PARENB;
        break;
    }

    if (stopbits == 2) {
        m_new_tio.c_cflag &= CSTOPB;
    } else {
        m_new_tio.c_cflag &= ~CSTOPB;
    }

    m_new_tio.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tcsetattr(m_fd, TCSANOW, &m_new_tio);
    m_is_open = true;

    return 0;
}

int Serial::close_serial()
{
    if (!m_is_open) {
        std::cout << "serial is close" << std::endl;
        return 0;
    }

    if (m_fd < 0) {
        std::cout << "serial fd error\n" << std::endl;
        return -1;
    }

    if (tcsetattr(m_fd, TCSANOW, &m_old_tio) < 0) {
        std::cout << "set serial attr error\n" << std::endl;
        return -1;
    }

    close(m_fd);
    m_fd = 0;
    m_is_open = false;
    return 0;
}

int Serial::serial_send(unsigned char* data, int len)
{
    while (len > 0) {
        int n = write(m_fd, data, len);
        if (n <= 0) {
            return -1;
        }
        len -= n;
        data += n;
    }
    return 0;
}

int Serial::serial_recv(unsigned char* data, int len)
{
    fd_set rfds;
    struct timeval tv;
    int received = 0;
    int ret = 0;

    tv.tv_sec = 2;
    tv.tv_usec = 0;

    while (received < len) {
        FD_ZERO(&rfds);
        FD_SET(m_fd, &rfds);
        tv.tv_sec = 2;
        tv.tv_usec = 0;

        ret = select(m_fd + 1, &rfds, NULL, NULL, &tv);
        if (ret == -1) {
            break;
        } else if (ret == 0) {
            break;
        } else {
            if (FD_ISSET(m_fd, &rfds)) {
                int n = read(m_fd, data + received, len - received);
                if (n >= 0) {
                    received += n;
                }
            }
        }
    }

    return ret;
}

int Serial::serial_flush()
{
    return tcflush(m_fd, TCIOFLUSH);
}

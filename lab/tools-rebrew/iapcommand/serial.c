#include <fcntl.h>
#include <string.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#include "serial.h"

int serialOpen(const char *port, unsigned int baudrate, int databits, unsigned char parity, int stopbits)
{
    int fd = open(port, O_RDWR | O_NOCTTY);
    if (fd <= 0)
        return fd;

    fcntl(fd, F_SETFL, 0);

    struct termios tio;
    tcgetattr(fd, &tio);
    cfmakeraw(&tio);

    tio.c_cc[VMIN] = 0;
    tio.c_cc[VTIME] = 50;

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
    default:
        speed = B19200;
        break;
    }

    cfsetispeed(&tio, speed);
    cfsetospeed(&tio, speed);

    tio.c_cflag |= (CLOCAL | CREAD);
    tio.c_cflag &= ~CRTSCTS;
    tio.c_cflag &= ~CSIZE;
    tio.c_iflag &= ~(ICRNL | IXON);
    tio.c_oflag &= ~OPOST;

    switch (databits) {
    case 5:
        tio.c_cflag |= CS5;
        break;
    case 6:
        tio.c_cflag |= CS6;
        break;
    case 7:
        tio.c_cflag |= CS7;
        break;
    case 8:
    default:
        tio.c_cflag |= CS8;
        break;
    }

    switch (parity) {
    case 'o':
    case 'O':
        tio.c_cflag &= PARODD;
        break;
    case 'e':
    case 'E':
        tio.c_cflag |= PARENB;
        tio.c_cflag &= ~PARODD;
        break;
    case 'n':
    case 'N':
    default:
        tio.c_cflag &= ~PARENB;
        break;
    }

    if (stopbits == 2)
        tio.c_cflag &= CSTOPB;
    else
        tio.c_cflag &= ~CSTOPB;

    tio.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    tcsetattr(fd, TCSANOW, &tio);
    return fd;
}

int serialFlush(int fd)
{
    return tcflush(fd, TCIOFLUSH);
}

int serialClose(int fd)
{
    tcflush(fd, TCIOFLUSH);
    close(fd);
    return 0;
}

int serialWrite(int fd, const void *buf, int len)
{
    int left = len;
    const char *p = (const char *)buf;

    while (1) {
        int n = write(fd, p, left);
        if (n == -1)
            return -1;
        if (n == left)
            return len;
        if (n > 0) {
            p += n;
            left -= n;
        }
    }
}

int serialRead(int fd, void *buf, int len)
{
    struct timeval tv;

    tv.tv_sec = 3;
    tv.tv_usec = 0;

    int received = 0;
    while (len > received) {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(fd, &fds);

        tv.tv_sec = 5;
        tv.tv_usec = 0;

        int ret = select(fd + 1, &fds, NULL, NULL, &tv);
        if (ret == -1)
            return -1;
        if (ret == 0)
            return -2;
        if (!FD_ISSET(fd, &fds))
            continue;
        int n = read(fd, (char *)buf + received, len - received);
        if (n >= 0)
            received += n;
    }
    return 0;
}

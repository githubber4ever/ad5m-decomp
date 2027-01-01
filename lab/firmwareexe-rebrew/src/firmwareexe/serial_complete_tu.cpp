#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>
#include <iostream>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_serial_rodata_anchor_fn() { return __func__; }

class Serial : public QObject {
public:
    static const QMetaObject staticMetaObject;
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;

    int m_fd;                    // +0x08
    std::string m_dev;           // +0x0c
    std::string m_header;        // +0x10
    std::string m_tail;          // +0x14
    struct termios m_oldTermios; // +0x18 (60B)
    struct termios m_newTermios; // +0x54 (60B)
    char *m_buf;                 // +0x90
    int m_bufSize;               // +0x94
    int m_bufPos;                // +0x98
    int m_bufLen;                // +0x9c
    struct timeval m_tv;         // +0xa0
    int m_shutDown;              // +0xa8

    Serial(const std::string &dev, const std::string &s2, const std::string &s3);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~Serial();

    void setShutDown(bool flag);
    void tcflush();
    std::string errmsg();
    static int close(int fd);
    int close();
    static ssize_t read(int fd, void *buf, size_t count);
    static ssize_t write(int fd, const void *buf, size_t count);
    static int open(const char *path, int flags);
    int open();
    int reopen();
    int recvLine(char *buf, int len);
    int dataReceivedScan(std::string &res);
    int send(const std::string &str);
    int recv(std::string &data, bool isBedMesh);
    int recvWaitOk(std::string &data);
    void sig_bedMesh(QString _t1);
};

Serial::Serial(const std::string &dev, const std::string &s2, const std::string &s3)
    : QObject(0), m_fd(-1), m_dev(dev), m_header(s2), m_tail(s3)
{
    m_buf = 0;
    m_bufSize = 4096;
    m_bufPos = 0;
    m_bufLen = 0;
    memset(&m_oldTermios, 0, sizeof(m_oldTermios));
    memset(&m_newTermios, 0, sizeof(m_newTermios));
    m_buf = new char[m_bufSize];
    m_tv.tv_sec = 5;
    m_tv.tv_usec = 0;
}

void Serial::setShutDown(bool flag)
{
    m_shutDown = flag;
}

void Serial::tcflush()
{
    ::tcflush(m_fd, 2);
}

std::string Serial::errmsg()
{
    return "";
}

int Serial::close(int fd)
{
    while (1) {
        int ret = ::close(fd);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
        qWarning() << "close" << "IOBase: close interrupted, close again";
    }
}

int Serial::close()
{
    if (m_fd > 0) {
        if (tcsetattr(m_fd, TCSANOW, &m_oldTermios) < 0) {
            printf("Serial: tcsetattr error, %s\n", strerror(errno));
        }
        close(m_fd);
        m_fd = -1;
    }
    return 0;
}

Serial::~Serial()
{
    if (m_buf) {
        delete m_buf;
    }
    close();
}

ssize_t Serial::read(int fd, void *buf, size_t count)
{
    static const char fn[] = "read";
    while (1) {
        ssize_t ret = ::read(fd, buf, count);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
        qWarning() << fn << "IOBase: read interrupted, read again";
    }
}

ssize_t Serial::write(int fd, const void *buf, size_t count)
{
    static const char fn[] = "write";
    while (1) {
        ssize_t ret = ::write(fd, buf, count);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
        qWarning() << fn << "IOBase: write interrupted, write again";
    }
}

int Serial::open(const char *path, int flags)
{
    static const char fn[] = "open";
    while (1) {
        int ret = ::open(path, flags | O_CLOEXEC, 0x777);
        if (ret >= 0 || errno != EINTR) {
            return ret;
        }
        qWarning() << fn << "IOBase: open interrupted, open again";
    }
}

int Serial::open()
{
    if (m_fd >= 0) {
        puts("Serial: device already opened");
        return 0;
    }
    int fd = open(m_dev.c_str(), O_RDWR);
    if (fd < 0) {
        printf("Serial: serial (%s) open fail, %s\n", m_dev.c_str(), strerror(errno));
        return -errno;
    }
    if (tcgetattr(fd, &m_oldTermios) < 0) {
        printf("Serial: tcgetattr error, %s\n", strerror(errno));
        return -errno;
    }
    m_newTermios = m_oldTermios;
    m_newTermios.c_oflag &= ~ONLCR;
    m_newTermios.c_iflag &= ~ICRNL;
    m_newTermios.c_lflag &= ~(ICANON | ECHO);
    m_newTermios.c_cc[VMIN] = 0;
    m_newTermios.c_cc[VTIME] = 0;
    cfsetispeed(&m_newTermios, B230400);
    cfsetospeed(&m_newTermios, B230400);
    if (tcsetattr(fd, TCSANOW, &m_newTermios) < 0) {
        printf("Serial: tcsetattr error, %s\n", strerror(errno));
        return -errno;
    }
    m_fd = fd;
    return 0;
}

int Serial::reopen()
{
    close();
    return open();
}

int Serial::recvLine(char *buf, int len)
{
    if (len <= 1) {
        return -2;
    }
    fd_set fds;
    struct timeval tv;
    int total = 0;
    do {
        FD_ZERO(&fds);
        FD_SET(m_fd, &fds);
        tv = m_tv;
        int ret = select(m_fd + 1, &fds, NULL, NULL, &tv);
        if (ret == 0) {
            return -2;
        }
        if (ret == -1) {
            if (errno != EINTR) {
                perror("recvLine error");
                return -2;
            }
        }
        if (ret == 1) {
            if (FD_ISSET(m_fd, &fds)) {
                int n = ::read(m_fd, &buf[total], 1);
                qDebug() << "buf:" << QString(buf);
                if (n > 0) {
                    total += n;
                    if (buf[total - (size_t)n] == '\n') {
                        return total;
                    }
                }
            }
        }
    } while (total < len);
    return -2;
}

int Serial::dataReceivedScan(std::string &res)
{
    QString str;
    char buf[2048];
    int len = 0;
    while (true) {
        len = recvLine(buf, 2048);
        if (len >= 0) {
            buf[len] = '\0';
            QString line(buf);
            str.append(line);
            if (line.contains(QString("ok"))) {
                res = str.toStdString();
                return len;
            }
        }
    }
}

int Serial::send(const std::string &str)
{
    if (str.size() > (4096 - m_header.size() - m_tail.size())) {
        qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: message size is too long";
        return -EINVAL;
    }

    char buf[4096];
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "%s%s", str.c_str(), m_tail.c_str());

    sigset_t set, oldset;
    sigemptyset(&set);
    sigaddset(&set, SIGALRM);
    sigprocmask(SIG_BLOCK, &set, &oldset);

    int ret = write(m_fd, buf, strlen(buf));
    if (ret < 0) {
        qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: write buf error : " << strerror(errno);
        printf("Serial: write buf error : %s\n", strerror(errno));
        ret = -errno;
    } else {
        ret = 0;
    }

    sigprocmask(SIG_SETMASK, &oldset, NULL);
    return ret;
}

int Serial::recv(std::string &data, bool isBedMesh)
{
    std::string ok = "ok";
    std::string tmp = "";
    tmp.clear();
    int count = 0;

    do {
        data.clear();
        while (data.size() == 0) {
            int ret = read(m_fd, m_buf + m_bufLen, m_bufSize - m_bufLen);
            if (ret < 0) {
                qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: read fail: " << strerror(errno);
                printf("Serial: read fail: %s\n", strerror(errno));
                return -errno;
            }
            m_bufLen += ret;
            char *p = strstr(m_buf + m_bufPos, m_tail.c_str());
            if (p != NULL) {
                *p = '\0';
                data.assign(m_buf + m_bufPos, strlen(m_buf + m_bufPos));
                m_bufPos += data.size() + m_tail.size();
                if (isBedMesh) {
                    emit sig_bedMesh(QString().fromStdString(data));
                }
            }
            if (m_bufPos >= m_bufLen) {
                if (m_bufLen >= m_bufSize) {
                    m_buf[m_bufSize - 1] = '\0';
                    qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: too many invalid message";
                    printf("Serial: too many invalid message\n");
                }
                m_bufPos = 0;
                m_bufLen = 0;
            }
            count++;
            if (count > 6000000) {
                printf("m_buf: \"%s\", m_bufsart (%i), m_bufend (%i)\n", m_buf + m_bufPos, m_bufPos, m_bufLen);
                qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << " error count > usleep = 500 * 1000";
                m_bufPos = 0;
                m_bufLen = 0;
                return -1;
            }
            usleep(100);
        }
        tmp.append(data);
    } while (!QString().fromStdString(tmp).contains("ok"));

    data = tmp;
    {
        QString str = QString().fromStdString(data);
        if (str != "ok") {
            str.replace("ok", "").trimmed();
        }
        data = str.toStdString();
    }
    return data.size();
}

int Serial::recvWaitOk(std::string &data)
{
    data.clear();
    std::string line;
    QString str;
    int ret;
    do {
        ret = recv(line, false);
        if (ret < 0)
            return ret;
        data.append(line);
        str = QString().fromStdString(data);
    } while (!str.contains("ok"));

    str = str.trimmed();
    if (str != "ok") {
        str.replace("ok", "").trimmed();
    }
    data = str.toStdString();
    return ret;
}

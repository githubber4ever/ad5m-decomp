#include <errno.h>
#include <stdio.h>
#include <sys/select.h>
#include <sys/time.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

class Serial {
public:
    int recvLine(char *buf, int len);

    int _pad00;          // +0x00
    int _pad04;          // +0x04
    int m_fd;            // +0x08
    char _pad0c[0xa0 - 0x0c];
    struct timeval m_tv; // +0xa0
};

static const char *__attribute__((used)) s_rodata_anchor_recvline() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x000b3844
// SYMBOL: _ZN6Serial8recvLineEPci
int Serial::recvLine(char *buf, int len) {
    fd_set fds;
    struct timeval tv;
    int total = 0;
    if (len == 1) return -2;
    for (int i = 0; total < len; ++i) {
        FD_ZERO(&fds);
        FD_SET(m_fd, &fds);
        tv = m_tv;
        int ret = select(m_fd + 1, &fds, NULL, NULL, &tv);
        if (ret == 0) {
            return -2;
        } else if (ret == -1 && errno != EINTR) {
            perror("recvLine error");
            return -2;
        } else if (ret == 1 && FD_ISSET(m_fd, &fds)) {
            int n = read(m_fd, buf + total, 1);
            qDebug() << "buf:" << QString(buf);
            if (n > 0) {
                total += n;
                if (*(buf + total - n) == '\n') {
                    return total;
                }
            }
        }
    }
    return -2;
}

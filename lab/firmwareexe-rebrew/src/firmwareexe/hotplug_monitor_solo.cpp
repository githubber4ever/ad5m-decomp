// Draft for 0x000cea64 (_Z14hotPlugMonitorPv)
#include <dirent.h>
#include <errno.h>
#include <linux/netlink.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_rodata_anchor_hpm() { return __func__; }

enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1,
    DEV_ACTION_2 = 2
};

class HotPlug : public QObject {
public:
    static const QMetaObject staticMetaObject;
    pthread_t m_thread; // +0x08
    QString m_devName;  // +0x0c

    void usbNotifyEvent(QString dev, dev_action_t action, QString mountPoint);
    void emitUsbNotifyEvent(QString dev, dev_action_t action);
};

void *hotPlugMonitor(void *arg)
{
    HotPlug *self = (HotPlug *)arg;
    const int buflen = 128;
    QString msg = "";
    QString actionStr = "";
    QString devName = "";

    struct sockaddr_nl nls;
    nls.nl_family = AF_NETLINK;
    nls.nl_pad = 0;
    nls.nl_pid = getpid();
    nls.nl_groups = 1;

    int fd = socket(AF_NETLINK, SOCK_DGRAM, NETLINK_KOBJECT_UEVENT);
    setsockopt(fd, SOL_SOCKET, SO_RCVBUF, &buflen, sizeof(buflen));
    if (bind(fd, (struct sockaddr *)&nls, sizeof(nls)) < 0) {
        printf("bind to usb fd failed: %s\n", strerror(errno));
        return NULL;
    }

    struct pollfd pfd;
    char buf[128];
    sigset_t sigmask;
    memset(&pfd, 0, sizeof(pfd));
    sigfillset(&sigmask);

    bool bFindSd = false;
    dev_action_t sdAction;

    while (1) {
        pfd.fd = fd;
        pfd.events = POLLIN;
        pfd.revents = 0;
        int ret = ppoll(&pfd, 1, NULL, &sigmask);
        if (ret < 0) {
            printf("poll error: %s\n", strerror(errno));
            continue;
        }
        if (bFindSd) {
            qDebug("hotPlugMonitor---------->bFindSd!");
            self->emitUsbNotifyEvent(devName, sdAction);
        }
        if (pfd.revents & POLLIN) {
            bFindSd = false;
            int len = read(fd, buf, sizeof(buf));
            if (len < 0) {
                usleep(10000);
                continue;
            }
            buf[len] = '\0';
            msg = QString(buf);
            qDebug() << __FUNCTION__ << "hotplug usb msg : " << msg;

            QRegExp rxSd("(/block/sd[a-z])");
            QRegExp rxPart("(add|remove)@.+/block/sd[a-z]{1}/(sd[a-z]{1}[0-9]+)");
            if (rxPart.indexIn(msg) != -1) {
                QString act = rxPart.cap(1);
                QString dev = rxPart.cap(2);
                self->emitUsbNotifyEvent(dev, act == "add" ? DEV_ADD : DEV_REMOVE);
            } else if (msg.indexOf(rxSd) != -1) {
                devName = msg.split("/block/", QString::SkipEmptyParts).last();
                actionStr = msg.split("@", QString::SkipEmptyParts).first();
                sdAction = (actionStr == "add") ? DEV_ADD : DEV_REMOVE;
                bFindSd = true;
            }
        }
    }
    return NULL;
}

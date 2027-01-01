// Complete stock-VA-ordered translation unit draft for hotPlug.cpp (0 tags)
#include <cerrno>
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <linux/netlink.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QDirIterator>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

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

    HotPlug(QObject *parent = 0);
    ~HotPlug();
    bool stop();
    void emitCameraNotifyEvent(dev_action_t action);
    void slot_mountfailed();
    bool StartSearchUdisk();
    bool start();
    void emitUsbNotifyEvent(QString dev, dev_action_t action);
    void usbNotifyEvent(QString dev, dev_action_t action, QString mountPoint);
    void cameraNotifyEvent(dev_action_t action);
};

bool getMountPoint(const QString &dev, QString &mountPoint);
bool unmountDev(const QString &dev);
bool mountDev(const QString &dev, QString &mountPoint);
void *hotPlugMonitor(void *arg);

// COPY-ADDR: FIRMWAREEXE 0x000cd434
// COPY-SYM: _ZN7HotPlugC1EP7QObject
HotPlug::HotPlug(QObject *parent)
    : QObject(parent), m_thread(0)
{
}

// COPY-ADDR: FIRMWAREEXE 0x000cd468
// COPY-SYM: _ZN7HotPlugD1Ev
HotPlug::~HotPlug()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        m_thread = 0;
    }
}

// COPY-ADDR: FIRMWAREEXE 0x000cd4bc
// COPY-SYM: _ZN7HotPlug4stopEv
bool HotPlug::stop()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        m_thread = 0;
    }
    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000cd4d8
// COPY-SYM: _ZN7HotPlug21emitCameraNotifyEventE12dev_action_t
void HotPlug::emitCameraNotifyEvent(dev_action_t action)
{
    cameraNotifyEvent(action);
}

// COPY-ADDR: FIRMWAREEXE 0x000cd4dc
// COPY-SYM: _ZN7HotPlug16slot_mountfailedEv
void HotPlug::slot_mountfailed()
{
    if (!m_devName.isEmpty())
        return;
    usbNotifyEvent("/dev/sda", DEV_ACTION_2, "/media");
}

// COPY-ADDR: FIRMWAREEXE 0x000cd570
// COPY-SYM: _Z13getMountPointRK7QStringRS_
bool getMountPoint(const QString &dev, QString &mountPoint)
{
    if (access("/proc/mounts", R_OK) != 0) {
        return true;
    }
    std::ifstream ifs;
    std::string line;
    ifs.open("/proc/mounts");
    if (!ifs) {
        return errno != 0;
    }
    while (std::getline(ifs, line)) {
        const QString entry(line.c_str());
        const QStringList parts = entry.split(QRegExp("\\s+"), QString::SkipEmptyParts);
        if (parts.size() <= 2) {
            continue;
        }
        if (parts.at(0) == ("/dev/" + dev)) {
            mountPoint = parts.at(1);
            return true;
        }
    }
    ifs.close();
    return false;
}

// COPY-ADDR: FIRMWAREEXE 0x000cd974
// COPY-SYM: _Z10unmountDevRK7QString
bool unmountDev(const QString &dev)
{
    QString mountPoint;
    if (dev.isEmpty() || !getMountPoint(dev, mountPoint) || mountPoint.isEmpty()) {
        return true;
    }
    int ret = umount(mountPoint.toStdString().c_str());
    return ret == 0;
}

// COPY-ADDR: FIRMWAREEXE 0x000cda78
// COPY-SYM: _Z8mountDevRK7QStringRS_
bool mountDev(const QString &dev, QString &mountPoint)
{
    if (dev.isEmpty()) {
        return true;
    }

    QString tmp;
    getMountPoint(dev, tmp);
    if (!tmp.isEmpty()) {
        mountPoint = tmp;
        return true;
    }

    QString usb = QString("/dev/%1").arg(dev);
    QString mpt("/media");
    QDir dir;
    if (!dir.exists(mpt)) {
        if (!dir.mkpath(mpt)) {
            return false;
        }
    }

    qDebug() << "mountDev" << "usb: " << usb;
    int ret = mount(usb.toStdString().c_str(), "/media", "vfat", MS_MGC_VAL, "codepage=936,iocharset=utf8");
    if (ret != 0) {
        qCritical("mount_user error");
        return false;
    }

    mountPoint = mpt;
    qDebug() << "mountDev" << "mpt: " << mountPoint;
    return true;
}

// UNPROMOTED: FIRMWAREEXE 0x000ce040
// UNPROMOTED_SYM: _ZN7HotPlug16StartSearchUdiskEv
bool HotPlug::StartSearchUdisk()
{
    QRegExp rx("sd[a-z][1-9]");
    QDir dir("/dev");
    dir.setFilter(QDir::System);
    dir.setNameFilters(QStringList() << "sd*");

    QDirIterator it(dir);
    QString usbDev;
    QString mountPath;
    QString devPath;
    QString devName("");
    bool foundRaw = false;

    while (it.hasNext()) {
        it.next();
        devName = it.fileInfo().fileName();
        if (rx.indexIn(devName) != -1) {
            QString cap = rx.cap(0);
            if (!cap.isEmpty() && mountDev(cap, mountPath)) {
                QString path = QString("/dev/%1").arg(cap);
                m_devName = mountPath;
                emit usbNotifyEvent(path, dev_action_t(0), mountPath);
                return true;
            }
            foundRaw = false;
        } else {
            QRegExp rxRaw("(sd[a-z])");
            if (devName.indexOf(rxRaw) != -1) {
                foundRaw = true;
            }
        }
    }

    if (__builtin_expect(foundRaw, 1)) {
        if (!devName.isEmpty()) {
            if (mountDev(devName, mountPath)) {
                devPath = QString("/dev/%1").arg(devName);
                m_devName = mountPath;
                emit usbNotifyEvent(usbDev, dev_action_t(0), mountPath);
            }
        }
    }

    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000ce668
// COPY-SYM: _ZN7HotPlug5startEv
bool HotPlug::start()
{
    if (m_thread != 0) {
        return true;
    }
    if (pthread_create(&m_thread, 0, hotPlugMonitor, this) != 0) {
        qWarning("start hotplug thread failed");
        return false;
    }
    StartSearchUdisk();
    qDebug("start hotplug thread successfully");
    return true;
}

// COPY-ADDR: FIRMWAREEXE 0x000ce6b0
// COPY-SYM: _ZN7HotPlug18emitUsbNotifyEventE7QString12dev_action_t
void HotPlug::emitUsbNotifyEvent(QString dev, dev_action_t action)
{
    qDebug() << __FUNCTION__ << "dev_action_t: " << action;
    if (action == DEV_ADD) {
        m_devName = "";
        if (mountDev(dev, m_devName) == 0) {
            emit usbNotifyEvent(dev, DEV_ACTION_2, "/media");
        } else {
            emit usbNotifyEvent(dev, DEV_ADD, m_devName);
        }
    } else if (action == DEV_REMOVE) {
        unmountDev(dev);
        m_devName = "";
        emit usbNotifyEvent(dev, DEV_REMOVE, m_devName);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000cea64
// UNPROMOTED_SYM: _Z14hotPlugMonitorPv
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
        qWarning("bind to usb fd failed: %s\n", strerror(errno));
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
            qWarning("poll error: %s\n", strerror(errno));
            continue;
        }
        if (bFindSd) {
            bFindSd = false;
            qDebug("hotPlugMonitor---------->bFindSd!");
            self->emitUsbNotifyEvent(devName, sdAction);
        }
        if (pfd.revents & POLLIN) {
            int len = read(fd, buf, sizeof(buf));
            if (len >= 0) {
                buf[len] = '\0';
                msg = QString(buf);
                qDebug() << __FUNCTION__ << "hotplug usb msg : " << msg;

                QRegExp rxSd("(/block/sd[a-z])");
                QRegExp rxPart("(add|remove)@.+/block/sd[a-z]{1}/(sd[a-z]{1}[0-9]+)");
                if (rxPart.indexIn(msg) != -1) {
                    const QString &act = rxPart.cap(1);
                    QString dev = rxPart.cap(2);
                    dev_action_t action = (act == "add") ? DEV_ADD : DEV_REMOVE;
                    self->emitUsbNotifyEvent(dev, action);
                    continue;
                } else if (msg.indexOf(rxSd) != -1) {
                    devName = msg.split("/block/").last();
                    actionStr = msg.split("@").first();
                    sdAction = (actionStr == "add") ? DEV_ADD : DEV_REMOVE;
                    bFindSd = true;
                }
            } else {
                usleep(10000);
                continue;
            }
        }
    }
    return NULL;
}

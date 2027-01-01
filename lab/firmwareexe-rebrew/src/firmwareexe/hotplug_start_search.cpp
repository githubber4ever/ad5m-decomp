// Draft for 0x000ce040 (_ZN7HotPlug16StartSearchUdiskEv)
#include <pthread.h>
#include <stdint.h>

#include <QtCore/QDir>
#include <QtCore/QDirIterator>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_rodata_anchor_hsu() { return __func__; }

enum dev_action_t {
    DEV_ADD = 0,
};

bool mountDev(const QString &dev, QString &mountPath);

class HotPlug : public QObject {
    static const QMetaObject staticMetaObject;
public:
    pthread_t m_thread; // +0x08
    QString m_devName;  // +0x0c

    bool StartSearchUdisk();
    void usbNotifyEvent(QString _t1, dev_action_t _t2, QString _t3);
};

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
        it.fileInfo().fileName().swap(devName);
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
                QString("/dev/%1").arg(devName).swap(devPath);
                m_devName = mountPath;
                emit usbNotifyEvent(usbDev, dev_action_t(0), mountPath);
            }
        }
    }

    return true;
}

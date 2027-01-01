#include <QtCore/QDebug>
#include <QtCore/QObject>

#include <cstdint>
#include <pthread.h>

extern void *pthreadM105(void *arg);

class SerialObject : public QObject {
public:
    uint8_t pad08[0x60 - sizeof(QObject)];
    pthread_t m_realPthread; // +0x60

    void startM105();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_sm105() { return __func__; }

// Draft for 0x000b93f0 (_ZN12SerialObject9startM105Ev)
void SerialObject::startM105()
{
    pthread_attr_t attr;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&m_realPthread, &attr, pthreadM105, this) != 0) {
        qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/serial/SerialObject.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(m_realPthread);
}

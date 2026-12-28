#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <atomic>
#include <deque>
#include <pthread.h>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QImage>
#include <QtGui/QWidget>

// ============================================================================
// 1. RTMPPacket_Alloc (0x0024bac4, 12 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x0024bac4
// UNPROMOTED_SYMBOL: RTMPPacket_Alloc
struct RTMPPacket {
    uint8_t m_headerType;
    uint8_t m_packetType;
    uint8_t m_hasAbsTimestamp;
    int m_nChannel;
    uint32_t m_nTimeStamp;
    int32_t m_nInfoField2;
    uint32_t m_nBodySize;
    uint32_t m_nBytesRead;
    void *m_chunk;
    char *m_body;
};

extern "C" int RTMPPacket_Alloc(RTMPPacket *p, uint32_t nSize) {
    char *ptr;
    if (nSize > (uint32_t)-1 - 18)
        return 0;
    ptr = (char *)calloc(1, nSize + 18);
    if (!ptr)
        return 0;
    p->m_body = ptr + 18;
    p->m_nBytesRead = 0;
    return 1;
}

// ============================================================================
// 2. update_keys (0x0027c1c0, 146 B) — EXACT at -O0 -std=gnu++11
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x0027c1c0
// UNPROMOTED_SYMBOL: _ZL11update_keysPmPKji
#define CRC32(c, b) ((*(pcrc_32_tab + (((int)(c) ^ (b)) & 0xff))) ^ ((c) >> 8))

static int update_keys(unsigned long *pkeys, const unsigned int *pcrc_32_tab, int c)
{
    (*(pkeys + 0)) = CRC32((*(pkeys + 0)), c);
    (*(pkeys + 1)) += (*(pkeys + 0)) & 0xff;
    (*(pkeys + 1)) = (*(pkeys + 1)) * 134775813L + 1;
    {
        register int keyshift = (int)((*(pkeys + 1)) >> 24);
        (*(pkeys + 2)) = CRC32((*(pkeys + 2)), keyshift);
    }
    return c;
}

void _zip_keys_keep(unsigned long *k, const unsigned int *t, int c)
{
    update_keys(k, t, c);
}

// ============================================================================
// Shared stub types
// ============================================================================
namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
}

namespace WIFINAMESPACE {
class Wifi {
public:
    void checkAndSetWifiCountry();
};
}

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char _pad[0x1b0];
    WIFINAMESPACE::Wifi *m_wifi;
};

class AppClient {
public:
    char _pad0[0x238];
    ffsdk::Mutex m_uploadMutex;
    char _pad1[0x26c - 0x238 - sizeof(ffsdk::Mutex)];
    std::atomic<bool> m_regStop;
    std::atomic<bool> m_regReset;
    int appRegisterPrinter();
    void registerTimeOut();
};

// ============================================================================
// 3. appRegThread (0x001bbd94, 296 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x001bbd94
// UNPROMOTED_SYMBOL: _Z12appRegThreadPv
void *appRegThread(void *arg)
{
    AppClient *client = (AppClient *)arg;
    qDebug() << __FUNCTION__ << "注册线程启动";
    bool timedOut = false;
    int retryCount = 0;
    while (!client->m_regStop.load()) {
        if (client->appRegisterPrinter() >= 0) {
            qDebug() << __FUNCTION__ << "注册成功，线程退出";
            if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_wifi) {
                MainWindow::instMainWindow->m_wifi->checkAndSetWifiCountry();
            }
            break;
        }
        int delaySteps = (retryCount < 31) ? 50 : 600;
        retryCount++;
        if (retryCount > 30 && !timedOut) {
            timedOut = true;
            client->registerTimeOut();
        }
        for (int i = 0; i < delaySteps && !client->m_regStop.load(); i++) {
            usleep(100000);
            if (client->m_regReset.load()) {
                retryCount = 0;
                timedOut = false;
                client->m_regReset.store(false);
            }
        }
    }
    client->m_regReset.store(false);
    client->m_regStop.store(false);
    pthread_exit(NULL);
}

// ============================================================================
// 4. showMoveBoundaryWarning (0x000754a4, 326 B)
// ============================================================================
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class ConfirmDialog : public QWidget {
public:
    int _pad;
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
};

// ADDRESS: FIRMWAREEXE 0x000754a4
// SYMBOL: _ZL23showMoveBoundaryWarningv
__attribute__((used))
static void showMoveBoundaryWarning()
{
    QString msg = QObject::tr("Axis limit reached, can't move any further.");
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"));
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ============================================================================
// 5. ParseXYZEFField (0x000a2b70, 714 B)
// ============================================================================
extern void AnalysisGcodeOffset(const char *str, const char *key, const char *delim, char *out);

// UNPROMOTED: FIRMWAREEXE 0x000a2b70
// UNPROMOTED_SYMBOL: _Z15ParseXYZEFField7QStringS_
QString ParseXYZEFField(QString line, QString key)
{
    char buf[20] = {0};
    try {
        QString str = line;
        str.append(" ");
        AnalysisGcodeOffset(str.toStdString().c_str(),
                            key.toStdString().c_str(),
                            " ", buf);
    } catch (...) {
        qDebug() << "ParseXYZEFField: error";
    }
    return QString(buf);
}

// ============================================================================
// 6. PlayerThreadHandler (0x001a95bc, 570 B)
// ============================================================================
namespace buzzerPlay {
enum TuneId { TUNE_0 = 0 };
struct Note {
    int freq;
    int duration;
};
extern Note *voiceList[];
}

struct BuzzerPlayer {
    const char *exportPath;
    const char *enablePath;
    const char *periodPath;
    const char *dutyPath;
    bool running;
    std::deque<buzzerPlay::TuneId> queue;
    int _pad_3c;
    pthread_mutex_t mutex;
};

// Register allocation and loop layout still differ.
// UNPROMOTED: FIRMWAREEXE 0x001a95bc
// UNPROMOTED_SYMBOL: _Z19PlayerThreadHandlerPv
void *PlayerThreadHandler(void *arg)
{
    BuzzerPlayer *player = static_cast<BuzzerPlayer *>(arg);
    char buf[100];

    int fd = open(player->exportPath, O_WRONLY);
    write(fd, "6", 1);
    close(fd);

    int enableFd = open(player->enablePath, O_RDWR);
    int dutyFd;
    int periodFd;
    if (enableFd < 0) {
        fprintf(stderr, "enable fd open failed\n");
        periodFd = -1;
        dutyFd = -1;
        close(enableFd);
        goto fail;
    }
    periodFd = open(player->periodPath, O_RDWR);
    if (periodFd < 0) {
        fprintf(stderr, "period  fd open failed\n");
        dutyFd = -1;
        close(periodFd);
        goto fail;
    }
    dutyFd = open(player->dutyPath, O_RDWR);
    if (dutyFd < 0) {
        fprintf(stderr, "Duty fd open failed\n");
        close(dutyFd);
        goto fail;
    }

    struct LockGuard {
        pthread_mutex_t *m;
        explicit LockGuard(pthread_mutex_t *p) : m(p) { pthread_mutex_lock(m); }
        ~LockGuard() { pthread_mutex_unlock(m); }
    };

    while (true) {
        pthread_testcancel();
        usleep(200000);
        buzzerPlay::Note *notes;
        {
            LockGuard guard(&player->mutex);
            if (!player->running) {
                goto done;
            }
            if (player->queue.size() == 0) {
                continue;
            }
            notes = buzzerPlay::voiceList[player->queue.front()];
            player->queue.pop_front();
        }

        if (__builtin_expect(!notes, 0)) {
            continue;
        }
        for (;;) {
            if (notes->freq > 0) {
                int period = 1000000000 / notes->freq;
                sprintf(buf, "%d", period);
                write(periodFd, buf, strlen(buf));
                sprintf(buf, "%d", period >> 1);
                write(dutyFd, buf, strlen(buf));
                write(enableFd, "1", 1);
                usleep(notes->duration * 1000);
                write(enableFd, "0", 1);
            } else {
                if (notes->freq == 0 && notes->duration == 0)
                    break;
                usleep(notes->duration * 1000);
            }
            ++notes;
        }
    }

done:
    close(dutyFd);
    close(periodFd);
    close(enableFd);
    return NULL;

fail:
    pthread_mutex_lock(&player->mutex);
    player->running = false;
    close(dutyFd);
    close(periodFd);
    close(enableFd);
    pthread_mutex_unlock(&player->mutex);
    return reinterpret_cast<void *>(-1);
}

void _keep_deque_pop(BuzzerPlayer *p) {
    p->queue.pop_front();
    p->queue.pop_front();
}

// ============================================================================
// 7. gxImage (0x000a28d8, 662 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a28d8
// UNPROMOTED_SYMBOL: _Z7gxImageRK7QStringiib
QImage gxImage(const QString &filePath, int w, int h, bool keepAspect)
{
    QImage ret;
    QFile file(filePath);
    file.open(QIODevice::ReadOnly);
    int headSize = 60;
    char head[headSize];
    if ((int)file.read(head, headSize) >= 60) {
        uint32_t offset1 = *(uint32_t *)(head + 0x14);
        uint32_t offset2 = *(uint32_t *)(head + 0x18);
        if (offset2 == offset1) {
            offset1 = *(uint32_t *)(head + 0x10);
            int len = offset2 - offset1;
            if (len > 0 && len < file.size()) {
                char buf[len + 1];
                memset(buf, 0, len + 1);
                file.seek(offset1);
                int n = file.read(buf, len);
                ret = QImage::fromData(QByteArray(buf, n));
                if (keepAspect) {
                    ret.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                } else {
                    ret.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                }
            } else {
                return ret;
            }
        } else {
            int len = offset2 - offset1;
            if (len > 0 && len < file.size()) {
                char buf[len];
                file.seek(offset1);
                int n = file.read(buf, len);
                ret = QImage::fromData(QByteArray(buf, n));
                if (keepAspect) {
                    ret.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                } else {
                    ret.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                }
            } else {
                return ret;
            }
        }
    }
    file.close();
    sync();
    return ret;
}

// ============================================================================
// 8. bootSerialMainEboardMcu (0x0003b5e8, 660 B)
// ============================================================================
// ADDRESS: FIRMWAREEXE 0x0003b5e8
// SYMBOL: _Z23bootSerialMainEboardMcuv
int bootSerialMainEboardMcu()
{
    const char *dev = "/dev/ttyS1";
    int fd = open(dev, O_RDWR);
    if (fd < 0) {
        printf("Serial: serial (%s) open fail, %s\n", dev, strerror(errno));
        return -1;
    }
    printf("Serial: serial fd: %d\n", fd);
    fcntl(fd, F_SETFL, 0);

    struct termios opt;
    if (tcgetattr(fd, &opt) < 0) {
        printf("Serial: tcgetattr error, %s\n", strerror(errno));
        return -1;
    }

    cfmakeraw(&opt);
    opt.c_cc[VTIME] = 1;
    opt.c_cc[VMIN] = 0;
    cfsetispeed(&opt, B115200);
    cfsetospeed(&opt, B115200);

    opt.c_cflag &= ~(PARODD | CSTOPB | CSIZE);
    opt.c_cflag |= CS8;
    opt.c_cflag &= ~CRTSCTS;
    opt.c_cflag |= CREAD | CLOCAL;
    opt.c_iflag &= ~(ICRNL | IXON);
    opt.c_oflag &= ~OPOST;
    opt.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);

    if (tcsetattr(fd, TCSANOW, &opt) < 0) {
        printf("Serial: tcsetattr error, %s\n", strerror(errno));
        return -1;
    }

    char buf[50] = {0};
    bool ready = false;
    for (int i = 0; i < 20; i++) {
        int n = read(fd, buf, 50);
        printf("Serial: serial ready recv: %s , count: %d\n", buf, n);
        if (n != 0) {
            ready = true;
            QString s(buf);
            bool found = s.contains("Ready");
            if (found) {
                break;
            }
        }
    }
    printf("Serial: serial ready end: %d\n", ready);
    unsigned char ackSend = 'A';
    if (__builtin_expect(!ready, 1)) {
        close(fd);
        return -1;
    } else {
        unsigned char ackRecv;
        for (int i = 0; i < 20; i++) {
            int n = write(fd, &ackSend, 1);
            printf("Serial: serial ACK send: %c , count: %d\n", ackSend, n);
            n = read(fd, &ackRecv, 1);
            printf("Serial: serial ACK recv: %d , count: %d\n", ackRecv, n);
            if (ackRecv == 6) {
                break;
            }
        }
        close(fd);
        return 0;
    }
}

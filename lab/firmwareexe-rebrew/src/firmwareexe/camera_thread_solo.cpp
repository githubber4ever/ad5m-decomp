// Draft for 0x00225274 (_Z13camera_threadPv)

#include <QtCore/QDebug>

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <linux/videodev2.h>
#include <pthread.h>
#include <string>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/time.h>
#include <unistd.h>

namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
    pthread_mutex_t m_mutex;
};
} // namespace ffsdk

struct MmapBuffer {
    unsigned char *start;
    size_t length;
};

struct GlobalControl {
    unsigned char *frameData;
    int frameSize;
    unsigned char pad08[0x24 - 0x08];
    pthread_mutex_t mutex;
    unsigned char pad3c[0x40 - 0x3c];
    pthread_cond_t cond;
    struct timeval timestamp;
};

struct user_buffer_info {
    struct v4l2_buffer *buf;
    MmapBuffer *buffers;
    int cameraFd;
    GlobalControl *global_control;
};

struct StreamClientInfo {
    unsigned char pad00[0x08];
    int clientCount;
    pthread_mutex_t mutex;
};

extern void cameraThreadCancelCleanup(void *arg);

class InputCamera {
public:
    unsigned char pad00[0x20];
    bool m_streaming;
    unsigned char pad21[0x24 - 0x21];
    ffsdk::Mutex m_streamMutex;
    unsigned char pad3c[0x304 - 0x3c];
    StreamClientInfo *m_streamCtrl;
    pthread_mutex_t m_snapMutex;
    unsigned char pad320[0x338 - 0x320];
    bool m_snapFlag;
    unsigned char pad339[0x36c - 0x339];
    bool m_running;
    unsigned char pad36d[0x370 - 0x36d];
    ffsdk::Mutex m_runMutex;
    bool m_exited;
    unsigned char pad389[0x38c - 0x389];
    ffsdk::Mutex m_exitMutex;

    bool isRunning() { m_runMutex.lock(); bool r = m_running; m_runMutex.unlock(); return r; }
    int clientCount() { pthread_mutex_lock(&m_streamCtrl->mutex); int c = m_streamCtrl->clientCount; pthread_mutex_unlock(&m_streamCtrl->mutex); return c; }
    bool isSnap() { pthread_mutex_lock(&m_snapMutex); bool s = m_snapFlag; pthread_mutex_unlock(&m_snapMutex); return s; }
    bool isStreaming() { m_streamMutex.lock(); bool s = m_streaming; m_streamMutex.unlock(); return s; }
    void setExited(bool v) { m_exitMutex.lock(); m_exited = v; m_exitMutex.unlock(); }

    void getUserBufferInfo(user_buffer_info &info);
    void getSnapShotFilePathName(std::string &path);
    void sendFrame(unsigned char *data, int size);
};

static const char *__attribute__((used)) s_rodata_anchor_ct() {
    return __func__;
}

void *camera_thread(void *arg)
{
    InputCamera *camera = static_cast<InputCamera *>(arg);
    if (!camera) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "inputCamera is nullptr!";
        return nullptr;
    }

    std::string snapPath;
    user_buffer_info info;
    pthread_cleanup_push(cameraThreadCancelCleanup, camera);

    camera->getUserBufferInfo(info);
    int cameraFd = info.cameraFd;
    if (cameraFd < 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "cameraFd is invalid!";
    } else if (!info.global_control) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "global_control is nullptr!";
    } else {
        while (camera->isRunning()) {
            pthread_testcancel();

            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(cameraFd, &fds);
            struct timeval tv;
            tv.tv_sec = 1;
            tv.tv_usec = 0;

            int ret = select(cameraFd + 1, &fds, nullptr, nullptr, &tv);
            if (ret == -1) {
                qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__
                            << "select error:" << strerror(errno);
                usleep(10000);
                continue;
            }
            if (ret == 0 || ret <= 0 || !FD_ISSET(cameraFd, &fds))
                continue;

            while (camera->isRunning() && camera->clientCount() == 0 && !camera->isSnap() && !camera->isStreaming()) {
                usleep(1000);
            }

            if (!camera->isRunning())
                break;

            info.buf->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            info.buf->memory = V4L2_MEMORY_MMAP;
            if (ioctl(cameraFd, VIDIOC_DQBUF, info.buf) == -1) {
                qCritical() << "readFrame ioctl VIDIOC_DQBUF error: " << strerror(errno);
                usleep(10000);
                continue;
            }

            GlobalControl *gc = info.global_control;
            pthread_mutex_lock(&gc->mutex);
            gc->frameData = info.buffers[info.buf->index].start;
            gc->frameSize = info.buf->bytesused;
            gc->timestamp = info.buf->timestamp;
            pthread_cond_broadcast(&gc->cond);
            pthread_mutex_unlock(&gc->mutex);

            if (camera->isSnap() && gc->frameData) {
                camera->getSnapShotFilePathName(snapPath);
                unlink(snapPath.c_str());
                sync();
                FILE *fp = fopen(snapPath.c_str(), "w");
                if (!fp) {
                    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__
                                << "fopen snap file failed:" << strerror(errno);
                } else {
                    fwrite(gc->frameData, 1, gc->frameSize, fp);
                    fclose(fp);
                    sync();
                }
                pthread_mutex_lock(&camera->m_snapMutex);
                camera->m_snapFlag = false;
                pthread_mutex_unlock(&camera->m_snapMutex);
            }

            if (gc->frameData && gc->frameSize != 0) {
                if (camera->isStreaming())
                    camera->sendFrame(gc->frameData, gc->frameSize);
            }

            if (ioctl(cameraFd, VIDIOC_QBUF, info.buf) == -1) {
                qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__
                            << "readFrame VIDIOC_QBUF error:" << strerror(errno);
            }
            usleep(10000);
        }

        qDebug() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "camera thread exit gracefully!";

        camera->setExited(true);
    }

    pthread_cleanup_pop(0);
    return nullptr;
}

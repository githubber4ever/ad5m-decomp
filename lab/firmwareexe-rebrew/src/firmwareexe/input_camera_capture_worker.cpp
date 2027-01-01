#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include <linux/videodev2.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QObject>

namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
    pthread_mutex_t m_mutex;
};
}

struct VideoBuffer {
    void *start;
    size_t length;
};

struct CameraClientInfo {
    unsigned char *buf;
    int size;
    int clientCount;
    pthread_mutex_t mutex;
    pthread_mutex_t condMutex;
    uint32_t pad3c;
    pthread_cond_t cond;
    timeval timestamp;
};

struct user_buffer_info {
    v4l2_buffer *v4l2Buf;
    VideoBuffer *mmapStarts;
    int fd;
    CameraClientInfo *clientInfo;
};

class InputCamera : public QObject {
public:
    uint8_t pad08[0x20 - sizeof(QObject)];
    bool m_rtmpStreamStatus;
    uint8_t pad21[3];
    ffsdk::Mutex m_rtmpMutex;
    uint8_t pad3c[0x304 - 0x3c];
    CameraClientInfo *m_clientInfo;
    pthread_mutex_t m_snapMutex;
    uint8_t pad320[0x338 - 0x320];
    bool m_snapShot;
    uint8_t pad339[0x36c - 0x339];
    bool m_cameraRunning;
    uint8_t pad36d[3];
    ffsdk::Mutex m_runningMutex;
    bool m_cameraThreadExited;
    uint8_t pad389[3];
    ffsdk::Mutex m_exitMutex;

    void getUserBufferInfo(user_buffer_info &info);
    int getSnapShotFilePathName(std::string &path);
    void sendFrame(unsigned char *data, int length);
};

void cameraThreadCancelCleanup(void *arg);

void *camera_thread(void *arg)
{
    auto *camera = static_cast<InputCamera *>(arg);
    if (!camera) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "inputCamera is nullptr!";
        return nullptr;
    }

    std::string filename;
    user_buffer_info info;
    camera->getUserBufferInfo(info);
    if (info.fd < 0) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "cameraFd is invalid!";
        return nullptr;
    }
    if (!info.clientInfo) {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "global_control is nullptr!";
        return nullptr;
    }

    pthread_cleanup_push(cameraThreadCancelCleanup, camera);
    for (;;) {
        camera->m_runningMutex.lock();
        bool running = camera->m_cameraRunning;
        camera->m_runningMutex.unlock();
        if (!running) {
            break;
        }

        pthread_testcancel();
        fd_set ready;
        FD_ZERO(&ready);
        FD_SET(info.fd, &ready);
        timeval timeout = {1, 0};
        const int result = select(info.fd + 1, &ready, nullptr, nullptr, &timeout);
        if (result == -1) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__
                        << "select error:" << strerror(errno);
            usleep(10000);
            continue;
        }
        if (result <= 0 || !FD_ISSET(info.fd, &ready)) {
            continue;
        }

        for (;;) {
            camera->m_runningMutex.lock();
            running = camera->m_cameraRunning;
            camera->m_runningMutex.unlock();
            if (!running) {
                break;
            }

            pthread_mutex_lock(&camera->m_clientInfo->mutex);
            const int clients = camera->m_clientInfo->clientCount;
            pthread_mutex_unlock(&camera->m_clientInfo->mutex);
            if (clients) {
                break;
            }
            pthread_mutex_lock(&camera->m_snapMutex);
            const bool snapshot = camera->m_snapShot;
            pthread_mutex_unlock(&camera->m_snapMutex);
            if (snapshot) {
                break;
            }
            camera->m_rtmpMutex.lock();
            const bool streaming = camera->m_rtmpStreamStatus;
            camera->m_rtmpMutex.unlock();
            if (streaming) {
                break;
            }
            usleep(1000);
        }

        camera->m_runningMutex.lock();
        running = camera->m_cameraRunning;
        camera->m_runningMutex.unlock();
        if (!running) {
            break;
        }

        v4l2_buffer *buffer = info.v4l2Buf;
        buffer->type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buffer->memory = V4L2_MEMORY_MMAP;
        if (ioctl(info.fd, VIDIOC_DQBUF, buffer) == -1) {
            qCritical() << "readFrame ioctl VIDIOC_DQBUF error: " << strerror(errno);
        } else {
            CameraClientInfo *client = info.clientInfo;
            pthread_mutex_lock(&client->condMutex);
            client->buf = static_cast<unsigned char *>(info.mmapStarts[buffer->index].start);
            client->size = buffer->bytesused;
            client->timestamp = buffer->timestamp;
            pthread_cond_broadcast(&client->cond);
            pthread_mutex_unlock(&client->condMutex);

            pthread_mutex_lock(&camera->m_snapMutex);
            const bool snapshot = camera->m_snapShot;
            pthread_mutex_unlock(&camera->m_snapMutex);
            if (snapshot && client->buf) {
                camera->getSnapShotFilePathName(filename);
                unlink(filename.c_str());
                sync();
                FILE *frame = fopen(filename.c_str(), "w");
                if (frame) {
                    fwrite(client->buf, 1, client->size, frame);
                    fclose(frame);
                    sync();
                } else {
                    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__
                                << "fopen snap file failed:" << strerror(errno);
                }
                pthread_mutex_lock(&camera->m_snapMutex);
                camera->m_snapShot = false;
                pthread_mutex_unlock(&camera->m_snapMutex);
            }

            if (client->buf && client->size) {
                camera->m_rtmpMutex.lock();
                const bool streaming = camera->m_rtmpStreamStatus;
                camera->m_rtmpMutex.unlock();
                if (streaming) {
                    camera->sendFrame(client->buf, client->size);
                }
            }
            if (ioctl(info.fd, VIDIOC_QBUF, buffer) == -1) {
                qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__
                            << "readFrame VIDIOC_QBUF error:" << strerror(errno);
            }
        }
        usleep(10000);
    }

    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "camera thread exit gracefully!";
    camera->m_exitMutex.lock();
    camera->m_cameraThreadExited = true;
    camera->m_exitMutex.unlock();
    pthread_cleanup_pop(0);
    return nullptr;
}

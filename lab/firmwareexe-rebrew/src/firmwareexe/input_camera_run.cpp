#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

static const char *__attribute__((used)) s_rodata_anchor_icr() { return __func__; }

class InputCamera {
public:
    int runCamera();
    int detectingCameraDevices();
    int openCameraDevice();
    int checkCameraCapability();
    int setCameraFrameFormat();
    int setCameraCaptureFps();
    int requestVideoBufferFromTheKernel();
    int mapVideoBufferToUserSpace();
    int startCaptureImage();
    void startCaptureImageError();
    void closeCameraDevice();

    uint8_t pad00[0x58];
    int m_cameraFD;     // +0x58
    uint8_t pad5c[0x348 - 0x5c];
    bool m_flag348;     // +0x348
};

static_assert(__builtin_offsetof(InputCamera, m_cameraFD) == 0x58, "m_cameraFD offset");
static_assert(__builtin_offsetof(InputCamera, m_flag348) == 0x348, "m_flag348 offset");

// Draft for 0x00224988 (_ZN11InputCamera9runCameraEv)
int InputCamera::runCamera()
{
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__;
    m_flag348 = false;
    int ret = -1;
    for (int retry = 0; retry < 3; ++retry) {
        ret = detectingCameraDevices();
        if (ret < 0) {
            continue;
        }
        ret = openCameraDevice();
        if (ret < 0) {
            continue;
        }
        ret = checkCameraCapability();
        if (ret < 0) {
            closeCameraDevice();
            continue;
        }
        ret = setCameraFrameFormat();
        if (ret < 0) {
            qCritical() << "ioctl VIDIOC_S_FMT error: " << strerror(errno)
                        << "  cameraFD: " << m_cameraFD;
            closeCameraDevice();
            if (__builtin_expect(retry == 1, 0)) {
                qCritical() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__
                            << "retry" << 2 << "after" << 1 << "s due to EBUSY";
                sleep(1);
            }
            continue;
        }
        ret = setCameraCaptureFps();
        if (ret < 0) {
            closeCameraDevice();
            continue;
        }
        ret = requestVideoBufferFromTheKernel();
        if (ret < 0) {
            closeCameraDevice();
            continue;
        }
        ret = mapVideoBufferToUserSpace();
        if (ret < 0) {
            closeCameraDevice();
            continue;
        }
        ret = startCaptureImage();
        if (ret < 0) {
            startCaptureImageError();
            continue;
        }
        break;
    }
    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __FUNCTION__ << "ret: " << ret;
    return ret;
}

#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ in all CameraFacade functions pools via ldr [pc].
static const char *__attribute__((used)) s_camera_facade_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    pthread_mutex_t m_mutex;
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};

enum FileType { TYPE_NONE, TYPE_FILE, TYPE_DIR };

struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};

class FileManager {
public:
    static bool exists(const std::string &path);
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
    static int remove(const std::string &path);
};
} // namespace ffsdk

class Config {
public:
    bool getCameraStatus();
    void setCameraStatus(bool status);
    void setCameraVideoStatus(bool status);
    void updateFileModifyTime(const std::string &path);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint32_t pad[(0x18 - sizeof(QWidget)) / 4];
    QString m_snapVideoName; // +0x18
};

class CameraControl : public QObject {
public:
    CameraControl();
    virtual ~CameraControl();
    int openCamera();
    int setSnapshotDir(const std::string &dir);
    void stopShotnapPicture(bool stop);
    void setRtmpStreamStatus(bool status);
    int syncCreateSnapShot();
    int setSnapShotFileName(const std::string &name);
    void closeCamera();
    int getSnapShotFilePathName(std::string &path);
    void clearCameraStreamer();
    bool getCameraErrorStatus();
};

void *snapthreadShotPicture(void *arg);
void *threadSnapVideo(void *arg);

class CameraFacade : public QObject {
public:
    ffsdk::Mutex m_mutex0;          // +0x08
    ffsdk::Mutex m_openMutex;       // +0x20
    ffsdk::Mutex m_shotMutex;       // +0x38
    ffsdk::Mutex m_mutex3;          // +0x50
    ffsdk::Mutex m_runningMutex;    // +0x68
    ffsdk::Mutex m_shotThreadMutex; // +0x80
    bool m_cameraRunning;           // +0x98
    bool pad99_0;
    bool pad99_1;
    bool m_shotThreadStarted;       // +0x9b
    CameraControl *m_control;       // +0x9c

    CameraFacade();
    virtual ~CameraFacade();

    void sig_cameraHappendError();
    void sig_mainCameraStatus(bool status);

    void createSnapShotVideo(QString fileName);
    void setCameraRunning(bool running);
    void emitSigOpenError();
    void emitSigOpenCamera();
    bool getCameraRunning();
    int closeCamera();
    void clearCameraStreamer();
    void cameraHappendError();
    void emitSigCloseCamera();
    int doShotPicture();
    void startShotPictureThread();
    int openCamera();
    bool getCameraErrorStatus();
    void setRtmpStreamStatus(bool status);
};





void CameraFacade::emitSigOpenCamera() {
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __func__;
    setCameraRunning(true);
    getConfigFile()->configFile()->setCameraStatus(true);
    m_control->stopShotnapPicture(false);
    sig_mainCameraStatus(true);
}
void CameraFacade::emitSigCloseCamera() {
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << "emitSigCloseCamera";
    getConfigFile()->configFile()->setCameraStatus(false);
    getConfigFile()->configFile()->setCameraVideoStatus(false);
}

void CameraFacade::startShotPictureThread() {
    ffsdk::MutexLocker locker(&m_shotThreadMutex);
    if (m_shotThreadStarted || m_control == 0)
        return;

    m_control->setSnapshotDir("/data/camera");
    m_control->setSnapShotFileName("camera.jpg");

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t tid = 0;
    if (pthread_create(&tid, &attr, snapthreadShotPicture, this) != 0) {
        qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }

    m_shotThreadStarted = true;
    qCritical() << __FUNCTION__ << 178 << "shot picture thread started";
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

int CameraFacade::doShotPicture() {
    ffsdk::MutexLocker locker(&m_shotMutex);
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "camera running: " << getCameraRunning();
    if (m_control == 0) {
        return 0;
    }
    if (!getCameraRunning()) {
        return 0;
    }
    if (m_control->syncCreateSnapShot() < 0) {
        return -1;
    }
    if (!getCameraRunning()) {
        return 0;
    }
    std::string pathName;
    QString qPath;
    m_control->getSnapShotFilePathName(pathName);
    for (int i = 0; i < 3; i++) {
        if (ffsdk::FileManager::exists(pathName)) {
            break;
        }
        usleep(100000);
    }
    qPath = QString().fromStdString(pathName);
    if (qPath.contains("/data/camera")) {
        getConfigFile()->configFile()->updateFileModifyTime(pathName);
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "set shot picture time";
    }
    return 0;
}

void CameraFacade::createSnapShotVideo(QString fileName) {
    MainWindow::instMainWindow->m_snapVideoName = fileName;
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
    if (pthread_create(&tid, &attr, threadSnapVideo, this) != 0) {
        qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

int CameraFacade::closeCamera() {
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __func__;
    m_openMutex.lock();
    m_runningMutex.lock();
    m_cameraRunning = false;
    m_runningMutex.unlock();
    m_control->stopShotnapPicture(true);
    if (m_control) {
        m_control->closeCamera();
    }
    emitSigCloseCamera();
    sync();
    m_openMutex.unlock();
    return 0;
}

void *snapthreadShotPicture(void *arg) {
    CameraFacade *facade = (CameraFacade *)arg;
    int errorCount = 0;
    bool lastCanShot = true;
    while (true) {
        pthread_testcancel();
        bool cameraStatus = getConfigFile()->configFile()->getCameraStatus();
        bool cameraRunning = facade->getCameraRunning();
        bool canShot = cameraStatus && cameraRunning;
        if (canShot != lastCanShot) {
            qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__
                        << "canShot changed to:" << canShot
                        << "cameraStatus:" << cameraStatus
                        << "cameraRunning:" << cameraRunning;
            lastCanShot = canShot;
        }
        if (canShot) {
            if (facade->doShotPicture() < 0) {
                errorCount++;
                if (errorCount > 9) {
                    errorCount = 0;
                    facade->sig_cameraHappendError();
                }
            } else {
                errorCount = 0;
            }
        }
        sleep(5);
    }
}

static const char *JPEG_DIR = "/data/camera/jpeg";
static const char *JPEG_VID_DIR = "/data/camera/jpeg-video";
static const char *VID_DIR = "/data/camera/video";
// ADDRESS: FIRMWAREEXE 0x002328a8
// SYMBOL: _Z15threadSnapVideoPv
void *threadSnapVideo(void *arg)
{
    CameraFacade *facade = static_cast<CameraFacade *>(arg);
    qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "get snapshot camera";
    facade->m_mutex3.lock();

    system("echo 1 > /proc/sys/vm/drop_caches");
    sleep(3);

    QString snapName = MainWindow::instMainWindow->m_snapVideoName;
    QFileInfo info(snapName);
    QString rawName = info.completeBaseName().trimmed();
    snapName = info.completeBaseName().trimmed();

    if (snapName.contains(" "))
        snapName.replace(" ", "\\ ");
    if (snapName.contains("("))
        snapName.replace("(", "\\(");
    if (snapName.contains(")"))
        snapName.replace(")", "\\)");
    if (snapName.contains(":"))
        snapName.replace(":", "\\:");
    if (snapName.contains(";"))
        snapName.replace(";", "\\;");
    if (snapName.contains("#"))
        snapName.replace("#", "\\#");

    QString cmd = "rm " + QString(JPEG_VID_DIR) + "/* -rf";
    int ret = system(cmd.toStdString().c_str());
    sync();
    qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "ret : " << ret
             << "delete old picture: " << cmd;
    sleep(1);

    cmd = "cp " + QString(JPEG_DIR) + "/" + snapName + "/*" + " " + QString(JPEG_VID_DIR) + "/ -rf";
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(2);
    qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "ret : " << ret
             << "copy picture: " << cmd;

    cmd = "mencoder mf://" + QString(JPEG_VID_DIR) + "/" + snapName
        + "_%03d.jpeg -mf w=460:h=560:fps=10:type=jpeg -ovc lavc -o "
        + QString(VID_DIR) + "/" + snapName + ".mp4";
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(2);
    qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "ret : "
             << "create video cmd: " << cmd;

    cmd = "cp /data/" + snapName + ".png " + QString(VID_DIR) + "/";
    qDebug() << __FUNCTION__ << "videoIcon : " << cmd;
    system(cmd.toStdString().c_str());
    sync();

    cmd = "rm /data/" + snapName + ".png";
    system(cmd.toStdString().c_str());

    cmd = QString(VID_DIR) + "/" + rawName + ".mp4";
    QFile videoFile(cmd);
    if (videoFile.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(cmd.toStdString());
        sync();
        sleep(1);
    } else {
        qCritical() << cmd << " file not exist";
    }

    QString picDirPath = QString(JPEG_DIR) + "/" + rawName;
    QDir picDir(picDirPath);
    if (picDir.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(picDirPath.toStdString());
        sync();
        sleep(1);
    } else {
        qCritical() << picDirPath << " folder not exist";
    }

    std::vector<ffsdk::FileInfo> jpegFiles;
    std::vector<std::string> jpegSuffix;
    jpegSuffix.emplace_back(std::string(".jpeg"));
    if (ffsdk::FileManager::entryList(jpegFiles, QString(JPEG_DIR).toStdString(), false, false, true, "", jpegSuffix) == 0) {
        if (!jpegFiles.empty())
            sync();
        else
            sync();
    } else {
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "entrylist error";
    }
    jpegFiles.clear();

    std::vector<ffsdk::FileInfo> videoFiles;
    std::vector<std::string> videoSuffix;
    videoSuffix.emplace_back(std::string(".avi"));
    videoSuffix.emplace_back(std::string(".mp4"));
    if (ffsdk::FileManager::entryList(videoFiles, QString(VID_DIR).toStdString(), false, false, true, "", videoSuffix) != 0) {
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "entrylist error";
    } else {
        if (videoFiles.size() > 20) {
            for (size_t i = 20; i < videoFiles.size(); ++i) {
                ffsdk::FileManager::remove(videoFiles[i].name);
                qCritical() << "removeVideo : " << QString().fromStdString(videoFiles[i].name);
                sync();
            }
            sync();
        }
    }
    videoFiles.clear();

    facade->m_mutex3.unlock();
    return 0;
}

void CameraFacade::emitSigOpenError() {
    setCameraRunning(false);
    m_control->stopShotnapPicture(true);
    sig_mainCameraStatus(false);
}
CameraFacade::~CameraFacade() {
    if (m_control) {
        closeCamera();
        delete m_control;
        m_control = 0;
    }
}

bool CameraFacade::getCameraRunning() {
    m_runningMutex.lock();
    bool ret = m_cameraRunning;
    m_runningMutex.unlock();
    return ret;
}

bool CameraFacade::getCameraErrorStatus() {
    if (m_control) {
        return m_control->getCameraErrorStatus();
    }
    return false;
}

CameraFacade::CameraFacade()
    : QObject(0), m_mutex0(), m_openMutex(), m_shotMutex(), m_mutex3(), m_runningMutex(), m_shotThreadMutex() {
    m_shotThreadStarted = false;
    m_control = new CameraControl();
    m_runningMutex.lock();
    m_cameraRunning = false;
    m_runningMutex.unlock();
}

void CameraFacade::clearCameraStreamer() {
    if (m_control) {
        m_control->clearCameraStreamer();
    }
}

void CameraFacade::cameraHappendError() {
    sig_cameraHappendError();
}

void CameraFacade::setCameraRunning(bool running) {
    m_runningMutex.lock();
    m_cameraRunning = running;
    m_runningMutex.unlock();
}
void CameraFacade::setRtmpStreamStatus(bool status) {
    if (m_control) {
        m_control->setRtmpStreamStatus(status);
    }
}

int CameraFacade::openCamera() {
    m_openMutex.lock();
    int ret = -1;
    if (m_control) {
        ret = m_control->openCamera();
        if (ret < 0) {
            emitSigOpenError();
            m_openMutex.unlock();
            return ret;
        }
        emitSigOpenCamera();
    }
    m_openMutex.unlock();
    return ret;
}


static_assert(sizeof(QWidget) == 0x14, "QWidget");
static_assert(offsetof(MainWindow, m_snapVideoName) == 0x18, "m_snapVideoName");
static_assert(offsetof(CameraFacade, m_mutex3) == 0x50, "m_mutex3");
static_assert(offsetof(CameraFacade, m_cameraRunning) == 0x98, "m_cameraRunning");
static_assert(offsetof(CameraFacade, m_shotThreadStarted) == 0x9b, "m_shotThreadStarted");
static_assert(offsetof(CameraFacade, m_control) == 0x9c, "m_control");

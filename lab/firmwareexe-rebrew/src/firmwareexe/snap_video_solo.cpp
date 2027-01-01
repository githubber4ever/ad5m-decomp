#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_thread_snap_video_rodata_anchor() { return __func__; }

namespace ffsdk {
enum FileType { TYPE_NONE, TYPE_FILE, TYPE_DIR };

struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};

class Mutex {
public:
    void lock();
    void unlock();
    pthread_mutex_t m_mutex;
};

class FileManager {
public:
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
    static int remove(const std::string &path);
};
} // namespace ffsdk

class Config {
public:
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
    uint8_t pad[0x18 - sizeof(QWidget)];
    QString m_snapVideoName; // +0x18
};

class CameraFacade : public QObject {
public:
    ffsdk::Mutex m_mutex0;          // +0x08
    ffsdk::Mutex m_openMutex;       // +0x20
    ffsdk::Mutex m_shotMutex;       // +0x38
    ffsdk::Mutex m_mutex3;          // +0x50
    ffsdk::Mutex m_runningMutex;    // +0x68
    ffsdk::Mutex m_shotThreadMutex; // +0x80
};

// Draft for 0x002328a8 (_Z15threadSnapVideoPv)
extern template std::vector<std::string>::~vector();
extern template std::vector<ffsdk::FileInfo>::~vector();
void *threadSnapVideo(void *arg)
{
    CameraFacade *facade = static_cast<CameraFacade *>(arg);
    qCritical() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "get snapshot camera";
    facade->m_mutex3.lock();

    system("echo 1 > /proc/sys/vm/drop_caches");
    sleep(3);

    QString snapName = MainWindow::instMainWindow->m_snapVideoName;
    QFileInfo info(snapName);
    QString baseName = info.completeBaseName().trimmed();
    QString rawName = info.completeBaseName().trimmed();

    if (baseName.contains(" "))
        baseName.replace(" ", "\\ ");
    if (baseName.contains("("))
        baseName.replace("(", "\\(");
    if (baseName.contains(")"))
        baseName.replace(")", "\\)");
    if (baseName.contains(":"))
        baseName.replace(":", "\\:");
    if (baseName.contains(";"))
        baseName.replace(";", "\\;");
    if (baseName.contains("#"))
        baseName.replace("#", "\\#");

    QString jpegVideoDir("/data/camera/jpeg-video");
    QString cmd = QString("rm ") + jpegVideoDir + "/* -rf";
    int ret = system(cmd.toStdString().c_str());
    sync();
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "ret : " << ret
             << "delete old picture: " << cmd;
    sleep(1);

    QString jpegDir("/data/camera/jpeg");
    cmd = QString("cp ") + jpegDir + "/" + baseName + "/* " + jpegVideoDir + "/ -rf";
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(2);
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "ret : " << ret
             << "copy picture: " << cmd;

    QString videoDir("/data/camera/video");
    cmd = QString("mencoder mf://") + jpegVideoDir + "/" + baseName
        + "_%03d.jpeg -mf w=460:h=560:fps=10:type=jpeg -ovc lavc -o "
        + videoDir + "/" + baseName + ".mp4";
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(2);
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "ret : " << ret
             << "create video cmd: " << cmd;

    cmd = QString("cp /data/") + baseName + ".png " + videoDir + "/" + baseName + ".png";
    qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "videoIcon : " << cmd;
    system(cmd.toStdString().c_str());
    sync();

    cmd = QString("rm /data/") + baseName + ".png";
    system(cmd.toStdString().c_str());

    cmd = videoDir + "/" + rawName + ".mp4";
    QFile videoFile(cmd);
    if (videoFile.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(cmd.toStdString());
        sync();
        sleep(1);
    } else {
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << cmd << " file not exist";
    }

    QString picDirPath = jpegDir + "/" + rawName;
    QDir picDir(picDirPath);
    if (picDir.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(picDirPath.toStdString());
        sync();
        sleep(1);
    } else {
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << picDirPath << " folder not exist";
    }

    std::vector<std::string> jpegSuffix;
    jpegSuffix.emplace_back(std::string(".jpeg"));
    std::vector<ffsdk::FileInfo> jpegFiles;
    if (ffsdk::FileManager::entryList(jpegFiles, jpegDir.toStdString(), false, false, true, "", jpegSuffix)) {
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "entrylist error";
    }
    sync();

    std::vector<std::string> videoSuffix;
    videoSuffix.emplace_back(std::string(".avi"));
    videoSuffix.emplace_back(std::string(".mp4"));
    std::vector<ffsdk::FileInfo> videoFiles;
    if (ffsdk::FileManager::entryList(videoFiles, videoDir.toStdString(), false, false, true, "", videoSuffix)) {
        qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "entrylist error";
    } else if (videoFiles.size() > 20) {
        for (size_t i = 20; i < videoFiles.size(); ++i) {
            QString removePath = videoDir + "/" + QString::fromStdString(videoFiles[i].name);
            sync();
            ffsdk::FileManager::remove(removePath.toStdString());
            qDebug() << "../source/videoStreamer/CameraFacade.cpp" << __FUNCTION__ << "removeVideo : " << removePath;
        }
    }

    facade->m_mutex3.unlock();
    return 0;
}

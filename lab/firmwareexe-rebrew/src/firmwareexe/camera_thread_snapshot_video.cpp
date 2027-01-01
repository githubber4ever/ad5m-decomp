#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_snapshot_video_rodata_anchor() { return __func__; }

QString shellQuote(const QString &str);

namespace ffsdk {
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
    static int entryList(std::vector<FileInfo> &files, const std::string &path,
                         bool recursive, bool includeSpecial, bool sort,
                         const std::string &pattern, const std::vector<std::string> &suffixes);
    static int remove(const std::string &path);
    static int removeDir(const std::string &path, bool recursive);
};

template <typename T>
class Singleton {
public:
    static T *instance();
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

class CameraControl {
public:
    void suspendForEncode(bool suspend);
};

class CameraFacade {
public:
    uint8_t pad00[0x9c];
    CameraControl *m_control; // +0x9c
    bool getCameraRunning();
};

class AppClient {
public:
    void uploadDelayVideo(QString file);
};

class PolarClient {
public:
    void sendPolarCameraVideo(QString path);
};

class MainWindow : public QWidget {
public:
    uint8_t pad00[0x18 - sizeof(QWidget)];
    QString m_snapVideoName;   // +0x18
    uint8_t pad1c[0xac - 0x1c];
    pthread_mutex_t m_mutex;   // +0xac
    uint8_t padc4[0x144 - 0xc4];
    AppClient *m_appClient;    // +0x144
    PolarClient *m_polarClient;
};

// Draft for 0x0005b914 (_Z19threadSnapShotVideoPv)
void *threadSnapShotVideo(void *arg)
{
    MainWindow *win = static_cast<MainWindow *>(arg);
    qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "get snapshot camera";
    pthread_mutex_lock(&win->m_mutex);

    QString snapName = win->m_snapVideoName;
    QFileInfo info(snapName);
    QString baseName = info.completeBaseName().trimmed();
    QString rawName = info.completeBaseName().trimmed();

    bool wasRunning = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    CameraControl *control = ffsdk::Singleton<CameraFacade>::instance()->m_control;
    if (wasRunning && control) {
        control->suspendForEncode(true);
    }

    system("echo 3 > /proc/sys/vm/drop_caches");

    QString jpegVideoDir("/data/camera/jpeg-video");
    QString cmd = QString("rm ") + jpegVideoDir + "/* -rf";
    int ret = system(cmd.toStdString().c_str());
    sync();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "ret : " << ret
             << "delete old picture: " << cmd;
    sleep(1);

    QString jpegDir("/data/camera/jpeg");
    QString srcDir = jpegDir + "/" + rawName;
    QDir sDir(srcDir);
    QStringList filter;
    filter.append("*.jpg");
    int srcJpgCount = sDir.entryList(filter, QDir::Files, QDir::Name).size();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "srcJpgCount : " << srcJpgCount
             << "dir: " << srcDir;

    QString cpErrLog = jpegVideoDir + "/../cp_err.log";
    cmd = QString("cp ") + shellQuote(srcDir) + "/* " + shellQuote(jpegVideoDir) + " -rf 2>" + shellQuote(cpErrLog);
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(1);
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "ret : " << ret
             << "copy picture: " << cmd;

    {
        QFile errFile(cpErrLog);
        if (errFile.open(QIODevice::ReadOnly)) {
            QByteArray data = errFile.readAll();
            errFile.close();
            if (!data.isEmpty()) {
                qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
                         << "cp stderr: " << QString::fromUtf8(data.constData(), data.size());
            }
        }
    }

    QDir dstDir(jpegVideoDir);
    int dstJpgCount = dstDir.entryList(filter, QDir::Files, QDir::Name).size();
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "dstJpgCount : " << dstJpgCount
             << "dir: " << jpegVideoDir;

    cmd = QString("cd ") + shellQuote(jpegVideoDir)
        + " && a=0; for f in *.jpg; do mv \"$f\" \"$(printf 'timelapse_%03d.jpg' $a)\"; a=$((a+1)); done";
    system(cmd.toStdString().c_str());
    sync();
    sleep(1);

    QString videoDir("/data/camera/video");
    QString ffmpegErrLog = videoDir + "/../ffmpeg_err.log";
    QString tmpMp4 = videoDir + "/timelapse_tmp.mp4";
    QString finalMp4 = videoDir + "/" + rawName + ".mp4";

    cmd = QString("/opt/ffmpeg-4.0.2/bin/ffmpeg -nostdin -y -loglevel error -f image2 -framerate 15 -i '")
        + jpegVideoDir + "/timelapse_%03d.jpg' '" + videoDir + "/timelapse_tmp.mp4' 2>" + shellQuote(ffmpegErrLog);
    ret = system(cmd.toStdString().c_str());
    sync();
    sleep(1);
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "ret : " << ret
             << "create video cmd: " << cmd;

    {
        QFile errFile(ffmpegErrLog);
        if (errFile.open(QIODevice::ReadOnly)) {
            QByteArray data = errFile.readAll();
            errFile.close();
            if (!data.isEmpty()) {
                qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
                         << "ffmpeg stderr: " << QString::fromUtf8(data.constData(), data.size());
            }
        }
    }

    if (ret != 0) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
                 << "create video failed, delete broken mp4: " << tmpMp4;
        ffsdk::FileManager::remove(tmpMp4.toStdString());
        sync();
    } else {
        cmd = QString("mv -f ") + shellQuote(tmpMp4) + " " + shellQuote(finalMp4);
        if (system(cmd.toStdString().c_str()) != 0) {
            qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
                     << "rename video failed, try cp: " << finalMp4;
            cmd = QString("cp -f ") + shellQuote(tmpMp4) + " " + shellQuote(finalMp4);
            if (system(cmd.toStdString().c_str()) != 0) {
                qDebug() << "../source/mainWindow.cpp" << __FUNCTION__
                         << "cp video also failed, keep tmp: " << tmpMp4;
            } else {
                ffsdk::FileManager::remove(tmpMp4.toStdString());
            }
        }
        sync();
    }

    QFile videoFile(finalMp4);
    if (videoFile.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(finalMp4.toStdString());
        sync();
        sleep(1);
    } else {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << finalMp4 << " file not exist";
    }

    QString iconSrc = QString("/data/") + rawName + ".bmp";
    QString iconDst = videoDir + "/" + rawName + ".bmp";
    QFileInfo srcInfo(iconSrc);
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "video icon source:" << iconSrc
             << "exists:" << (srcInfo.exists() ? "true" : "false")
             << "size:" << QString::number(srcInfo.size(), 10);
    if (!srcInfo.exists() || srcInfo.size() <= 0) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "video icon source check failed:" << iconSrc;
    } else {
        cmd = QString("cp ") + shellQuote(iconSrc) + " " + shellQuote(iconDst);
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "videoIcon copy cmd:" << cmd;
        ret = system(cmd.toStdString().c_str());
        sync();
        QFileInfo dstInfo(iconDst);
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "video icon copy result:" << ret
                 << "target:" << iconDst
                 << "exists:" << (dstInfo.exists() ? "true" : "false")
                 << "size:" << QString::number(dstInfo.size(), 10);
        if (!dstInfo.exists() || dstInfo.size() <= 0) {
            qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "video icon copy check failed:" << iconDst;
        }
        ffsdk::FileManager::remove(iconSrc.toStdString());
        sync();
    }

    if (sDir.exists()) {
        getConfigFile()->configFile()->updateFileModifyTime(srcDir.toStdString());
        sync();
        sleep(1);
    } else {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << srcDir << " folder not exist";
    }

    std::vector<std::string> jpgSuffix;
    jpgSuffix.emplace_back(std::string(".jpg"));
    std::vector<ffsdk::FileInfo> jpgDirs;
    if (ffsdk::FileManager::entryList(jpgDirs, jpegDir.toStdString(), false, false, true, "", jpgSuffix)) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "entrylist error";
    } else if (jpgDirs.size() > 20) {
        for (size_t i = 20; i < jpgDirs.size(); ++i) {
            QString dirPath = jpegDir + "/" + QString::fromStdString(jpgDirs[i].name);
            ffsdk::FileManager::removeDir(dirPath.toStdString(), true);
            qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "removeDir : " << dirPath;
            sync();
        }
    }
    sync();

    std::vector<std::string> videoSuffix;
    videoSuffix.emplace_back(std::string(".avi"));
    videoSuffix.emplace_back(std::string(".mp4"));
    std::vector<ffsdk::FileInfo> videoFiles;
    if (ffsdk::FileManager::entryList(videoFiles, videoDir.toStdString(), false, false, true, "", videoSuffix)) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "entrylist error";
    } else if (videoFiles.size() > 20) {
        for (size_t i = 20; i < videoFiles.size(); ++i) {
            QFileInfo vi(QString::fromStdString(videoFiles[i].name));
            QString removePath = videoDir + "/" + QString::fromStdString(videoFiles[i].name);
            QString removeBmp = videoDir + "/" + vi.completeBaseName().trimmed() + ".bmp";
            ffsdk::FileManager::remove(removePath.toStdString());
            ffsdk::FileManager::remove(removeBmp.toStdString());
            qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "removeVideo : " << removePath;
            sync();
        }
    }
    sync();

    if (wasRunning && control) {
        control->suspendForEncode(false);
    }
    system("echo 3 > /proc/sys/vm/drop_caches");

    if (win->m_appClient) {
        win->m_appClient->uploadDelayVideo(finalMp4);
    }
    if (win->m_polarClient) {
        win->m_polarClient->sendPolarCameraVideo(finalMp4);
    }

    pthread_mutex_unlock(&win->m_mutex);
    return 0;
}

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QObject>
#include <QtCore/QPair>
#include <QtCore/QString>

#include <cstdint>
#include <functional>
#include <string>
#include <unistd.h>

namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &path);
    static bool remove(const std::string &path);
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &cb = std::function<void(int, int)>());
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

extern GetConfigFile *getConfigFile();
extern bool g_isFail;
extern bool g_isUsbRemove;

class ShowFileList : public QObject {
public:
    char _pad[0x2c - sizeof(QObject)];
    int m_copyMode;
    QList<QPair<QString, QString>> getCopyTaskList();
    QString getMd5(QString path);
    void copyFail();
    void copySuccessful();
};

static const char *__attribute__((used)) s_rodata_anchor_tfdca() { return __func__; }

// Draft for 0x00071788 (_Z24pthreadTFDiskCopyAllFilePv)
void *pthreadTFDiskCopyAllFile(void *arg)
{
    qDebug() << "../source/UI/showFileList.cpp" << __func__;
    ShowFileList *self = static_cast<ShowFileList *>(arg);
    QList<QPair<QString, QString>> tasks = self->getCopyTaskList();
    QFile file;
    for (int i = 0; i < tasks.size(); ++i) {
        QString srcPath = tasks.at(i).first;
        QString dstPath = tasks.at(i).second;
        if (srcPath.isEmpty() || dstPath.isEmpty()) {
            qDebug() << __func__ << "empty task, skip:" << srcPath;
            continue;
        }
        qDebug() << "ffsdk::FileManager::copy start targetPath:" << dstPath;
        if (ffsdk::FileManager::exists(dstPath.toStdString())) {
            ffsdk::FileManager::remove(dstPath.toStdString());
            sync();
        }
        int ret = ffsdk::FileManager::copy(srcPath.toStdString(), dstPath.toStdString());
        if (ret < 0) {
            if (g_isUsbRemove) {
                qDebug() << "copy fail , usb remove";
                self->copyFail();
                return 0;
            }
            qDebug() << "copy file fail, copy error";
            g_isFail = true;
            continue;
        }
        qDebug() << "copy file finished.";
        QString srcMd5 = self->getMd5(srcPath);
        QString dstMd5 = self->getMd5(dstPath);
        qDebug() << __func__ << "srcFileMd5Str=" << srcMd5;
        qDebug() << __func__ << "dstFileMd5Str=" << dstMd5;
        if (srcMd5 != dstMd5) {
            if (ffsdk::FileManager::exists(dstPath.toStdString())) {
                ffsdk::FileManager::remove(dstPath.toStdString());
                sync();
            }
            sync();
            qDebug() << "copy file fail, md5 not same";
            g_isFail = true;
            continue;
        }
        if (QFileInfo(srcPath).suffix() == "3mf") {
            QString thumSrc;
            QString thumDst;
            if (self->m_copyMode == 0) {
                thumSrc = QString("/data/3mf/usb/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                thumDst = QString("/data/3mf/thum") + "/" + QFileInfo(dstPath).fileName() + ".png";
            } else if (self->m_copyMode == 1) {
                thumSrc = QString("/data/3mf/thum") + "/" + QFileInfo(srcPath).fileName() + ".png";
                thumDst = QString("/data/3mf/usb/thum") + "/" + QFileInfo(dstPath).fileName() + ".png";
            }
            int tret = ffsdk::FileManager::copy(thumSrc.toStdString(), thumDst.toStdString());
            if (tret < 0 && g_isUsbRemove) {
                qDebug() << "copy fail , usb remove";
                self->copyFail();
                return 0;
            }
        }
        getConfigFile()->configFile()->updateFileModifyTime(dstPath.toStdString());
    }
    sync();
    qDebug() << "../source/UI/showFileList.cpp" << __func__ << "g_isFail : " << (g_isFail ? "true" : "false");
    if (g_isFail) {
        self->copyFail();
    } else {
        self->copySuccessful();
    }
    qDebug() << "..................copy progress finished...............";
    return 0;
}

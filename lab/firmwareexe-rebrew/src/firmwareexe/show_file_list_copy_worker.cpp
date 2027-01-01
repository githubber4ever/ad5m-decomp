#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QPair>
#include <QtGui/QDialog>

#include <functional>
#include <string>
#include <unistd.h>

namespace ffsdk {
class FileManager {
public:
    static bool exists(const std::string &path);
    static int remove(const std::string &path);
    static int copy(const std::string &source, const std::string &destination,
                    const std::function<void(int, int)> &progress);
};
}

class MainWindow : public QWidget {
    char reserved[0x1a9 - sizeof(QWidget)];

public:
    static MainWindow *instMainWindow;
    bool m_bUsbExist;
};

class Config {
public:
    void updateFileModifyTime(const std::string &path);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
void CopyProgressCBResult(int copied, int total);

enum ShowFilesFromWhere { SHOW_FILES_USB, SHOW_FILES_LOCAL, SHOW_FILES_QUEUE };

class ShowFileList : public QDialog {
    char padToCopyTasks[0x18 - sizeof(QDialog)];
    QList<QPair<QString, QString>> m_copyTasks;
    char padToSource[0x2c - 0x18 - sizeof(m_copyTasks)];
    ShowFilesFromWhere m_fromWhere;
    bool m_bUsbRemoving;
    bool m_flag31;

    QString getMd5(QString path);
    void copyFail();
    void copySuccessful();

    friend void *pthreadTFDiskCopyAllFile(void *context);
};

// Draft for 0x00071788.
void *pthreadTFDiskCopyAllFile(void *context)
{
    auto *list = static_cast<ShowFileList *>(context);
    qCritical() << "../source/UI/showFileList.cpp" << __func__;

    QList<QPair<QString, QString>> tasks(list->m_copyTasks);
    tasks.detach();
    list->m_bUsbRemoving = true;
    QFile file;
    bool failed = false;
    for (int index = 0; index < tasks.size(); ++index) {
        if (!MainWindow::instMainWindow->m_bUsbExist) {
            list->copyFail();
            qCritical() << "copy fail , usb remove";
            failed = true;
            break;
        }
        const QString source = tasks.at(index).first;
        const QString destination = tasks.at(index).second;
        if (source.isEmpty() || destination.isEmpty()) {
            qCritical() << __func__ << 1296 << "empty task, skip:" << index;
            continue;
        }
        qDebug() << "ffsdk::FileManager::copy start targetPath:" << destination;
        for (int attempt = 0; attempt < 3; ++attempt) {
            if (ffsdk::FileManager::exists(destination.toStdString())) {
                ffsdk::FileManager::remove(destination.toStdString());
                sync();
            }
            const int result = ffsdk::FileManager::copy(
                source.toStdString(), destination.toStdString(),
                std::bind(CopyProgressCBResult, std::placeholders::_1, std::placeholders::_2));
            if (result != 0) {
                if (attempt == 2) {
                    qDebug() << "copy file fail, copy error";
                    failed = true;
                }
                continue;
            }

            qDebug() << "copy file finished.";
            const QString sourceHash = list->getMd5(source);
            const QString destinationHash = list->getMd5(destination);
            qDebug() << __func__ << "srcFileMd5Str=" << sourceHash;
            qDebug() << __func__ << "dstFileMd5Str=" << destinationHash;
            if (sourceHash == destinationHash && !sourceHash.isEmpty() && !destinationHash.isEmpty()) {
                if (QFileInfo(source).suffix() == "3mf") {
                    QString sourceThumbnail;
                    QString destinationThumbnail;
                    if (list->m_fromWhere == SHOW_FILES_USB) {
                        sourceThumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(source).fileName() + ".png";
                        destinationThumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(source).fileName() + ".png";
                    } else if (list->m_fromWhere == SHOW_FILES_LOCAL) {
                        sourceThumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(source).fileName() + ".png";
                        destinationThumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(source).fileName() + ".png";
                    }
                    int retries = 3;
                    while (ffsdk::FileManager::copy(sourceThumbnail.toStdString(),
                                                   destinationThumbnail.toStdString(),
                                                   std::function<void(int, int)>()) < 0
                           && --retries != 0) {
                    }
                }
                if (list->m_fromWhere == SHOW_FILES_USB) {
                    getConfigFile()->configFile()->updateFileModifyTime(destination.toStdString());
                }
                break;
            }

            if (ffsdk::FileManager::exists(destination.toStdString())) {
                ffsdk::FileManager::remove(destination.toStdString());
                sync();
            }
            sync();
            if (attempt == 2) {
                qDebug() << "copy file fail, md5 not same";
                failed = true;
            }
        }
        if (failed) {
            list->copyFail();
            break;
        }
    }

    sync();
    qCritical() << "../source/UI/showFileList.cpp" << __func__ << "g_isFail : " << failed;
    sleep(2);
    if (MainWindow::instMainWindow->m_bUsbExist) {
        if (!failed)
            list->copySuccessful();
    } else {
        list->copyFail();
        qCritical() << "copy fail , usb remove";
    }
    list->m_bUsbRemoving = false;
    list->m_flag31 = false;
    qCritical() << "..................copy progress finished...............";
    return nullptr;
}

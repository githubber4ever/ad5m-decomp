#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtGui/QDialog>
#include <cstdlib>
#include <unistd.h>
#include <functional>
#include <string>
#include <vector>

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
    static std::string fileName(const std::string &path);
    static int copy(const std::string &source, const std::string &destination,
                    const std::function<void(int, int)> &progress);
    static int removeDir(const std::string &path, bool keepRoot);
};

class Zip {
public:
    static int uncompress(const std::string &source, const std::string &destination,
                          const std::string &password);
};
}

struct MFConfig {
    int f00;
    QString s04;
    QString s08;
};

void read3mfConfig(QString path, QMap<int, MFConfig> &configMap);

enum ShowFilesFromWhere { SHOW_FILES_USB, SHOW_FILES_LOCAL, SHOW_FILES_QUEUE };

class ShowFileList : public QDialog {
    char padToQueue[0x20 - sizeof(QDialog)];
    std::vector<ffsdk::FileInfo> m_queue;
    ShowFilesFromWhere m_fromWhere;

public:
    void startUncompress();
};

void ShowFileList::startUncompress()
{
    qCritical() << "../source/UI/showFileList.cpp" << __func__;
    const std::vector<ffsdk::FileInfo> queue = m_queue;
    for (std::size_t i = 0; i < queue.size(); ++i) {
        if (queue[i].type != ffsdk::TYPE_FILE) {
            continue;
        }
        const QString name = QString().fromStdString(ffsdk::FileManager::fileName(queue[i].name));
        if (QFileInfo(name).suffix() != "3mf") {
            continue;
        }

        QString thumbnail;
        if (m_fromWhere != SHOW_FILES_USB) {
            thumbnail = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
        } else {
            thumbnail = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
        }
        const QString tempPath("/data/3mf/temp");
        QString thumbnailSource;
        const bool thumbnailExists = QFile(thumbnail).exists();
        if (thumbnailExists) {
            continue;
        }
        if (ffsdk::Zip::uncompress(queue[i].name, tempPath.toStdString(), "") < 0) {
            continue;
        }

        QMap<int, MFConfig> configMap;
        read3mfConfig(tempPath + "/Metadata/model_settings.config", configMap);
        for (int index = 0; index < configMap.size(); ++index) {
            const MFConfig config = configMap.value(index);
            if (!config.s04.isEmpty() && !config.s08.isEmpty()) {
                thumbnailSource = QString("/data/3mf/temp") + "/" + config.s08;
                break;
            }
        }
        qDebug() << __func__ << "3mf copy thum src:" << thumbnailSource;
        qDebug() << __func__ << "3mf copy thum tar:" << thumbnail;
        {
            const std::string source = thumbnailSource.toStdString();
            const std::string destination = thumbnail.toStdString();
            ffsdk::FileManager::copy(source, destination, std::function<void(int, int)>());
        }
        sync();
        ffsdk::FileManager::removeDir(QString("/data/3mf/temp").toStdString(), true);
    }
    std::system("echo 3 > /proc/sys/vm/drop_caches");
}

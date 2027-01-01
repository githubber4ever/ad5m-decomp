// Draft for 0x0006b400 _ZN12ShowFileList15startUncompressEv
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QString>
#include <QtGui/QDialog>

#include <cstdint>
#include <cstdlib>
#include <functional>
#include <string>
#include <unistd.h>
#include <vector>

namespace ffsdk {
enum FileType { TYPE_NONE = 0, TYPE_FILE = 1, TYPE_DIR = 2 };
struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string path;
};

class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &cb);
    static int removeDir(const std::string &path, bool force);
};

class Zip {
public:
    static int uncompress(const std::string &zipPath, const std::string &dstDir,
                          const std::string &password);
};
} // namespace ffsdk

struct MFConfig {
    int f0;
    QString s1;
    QString s2;
};

void read3mfConfig(QString path, QMap<int, MFConfig> &out);

enum ShowFilesFromWhere {
    FROM_USB = 0,
    FROM_LOCAL = 1,
    FROM_OTHER = 2
};

class ShowFileList : public QDialog {
public:
    uint8_t pad_14[0x20 - sizeof(QDialog)];
    std::vector<ffsdk::FileInfo> m_queue; // +0x20
    ShowFilesFromWhere m_fromWhere;       // +0x2c

    void startUncompress();
};

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_su() { return __func__; }

void ShowFileList::startUncompress()
{
    qCritical() << "../source/UI/showFileList.cpp" << __func__;
    std::vector<ffsdk::FileInfo> files = m_queue;
    for (size_t i = 0; i < files.size(); ++i) {
        if (files[i].type != ffsdk::TYPE_FILE) {
            continue;
        }
        QString name = QString::fromStdString(ffsdk::FileManager::fileName(files[i].name));
        if (QFileInfo(name).suffix() == "3mf") {
            QString thumbPath;
            if (m_fromWhere == FROM_USB) {
                thumbPath = QString("/data/3mf/usb/thum") + "/" + QFileInfo(name).fileName() + ".png";
            } else {
                thumbPath = QString("/data/3mf/thum") + "/" + QFileInfo(name).fileName() + ".png";
            }
            QString tempDir = "/data/3mf/temp";
            QString srcThumb;
            if (!QFile(thumbPath).exists()) {
                if (ffsdk::Zip::uncompress(files[i].name, tempDir.toStdString(), "") >= 0) {
                    QMap<int, MFConfig> configMap;
                    read3mfConfig(tempDir + "/Metadata/model_settings.config", configMap);
                    for (int k = 0; k < configMap.size(); ++k) {
                        MFConfig cfg = configMap.value(k);
                        if (!cfg.s1.isEmpty() && !cfg.s2.isEmpty()) {
                            srcThumb = tempDir + "/" + cfg.s2;
                            break;
                        }
                    }
                    qDebug() << __func__ << "3mf copy thum src:" << srcThumb;
                    qDebug() << __func__ << "3mf copy thum tar:" << thumbPath;
                    ffsdk::FileManager::copy(srcThumb.toStdString(), thumbPath.toStdString(),
                                             std::function<void(int, int)>());
                    sync();
                    ffsdk::FileManager::removeDir(QString("/data/3mf/temp").toStdString(), true);
                }
            }
        }
    }
    system("echo 3 > /proc/sys/vm/drop_caches");
}

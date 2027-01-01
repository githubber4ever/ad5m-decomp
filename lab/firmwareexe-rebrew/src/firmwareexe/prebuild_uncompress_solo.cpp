#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <string>
#include <unistd.h>

struct MFConfig {
    int f00;
    QString s04;
    QString s08;
};

namespace ffsdk {
class FileManager {
public:
    static int mkdir(const std::string &path);
    static int removeDir(const std::string &path, bool recursive);
};
class Zip {
public:
    static int uncompress(const std::string &src, const std::string &dst, const std::string &pwd);
};
} // namespace ffsdk

extern void read3mfConfig(QString path, QMap<int, MFConfig> &configMap);

class PreBuild : public QObject {
public:
    uint8_t pad08[0x34 - sizeof(QObject)];
    QString m_filePath; // +0x34
    QString m_thumPath; // +0x38

    void startUncompress();
};

static const char *__attribute__((used)) s_rodata_anchor_pbsu() { return __func__; }

// Draft for 0x0009a0e0 (_ZN8PreBuild15startUncompressEv)
void PreBuild::startUncompress()
{
    QString unPath = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
    qDebug() << __func__ << "fileName: " << m_filePath;
    qDebug() << __func__ << "unPath: " << unPath;
    if (!QDir(unPath).exists()) {
        ffsdk::FileManager::mkdir(unPath.toStdString());
        sync();
        int retry = 3;
        while (retry > 0) {
            int ret = ffsdk::Zip::uncompress(m_filePath.toStdString(), unPath.toStdString(), "");
            qDebug() << __func__ << "uncompress ret: " << ret;
            if (ret >= 0) {
                break;
            }
            ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
            retry--;
        }
    }
    QMap<int, MFConfig> configMap;
    read3mfConfig(unPath + "/Metadata/model_settings.config", configMap);
    for (int i = 0; i < configMap.size(); ++i) {
        MFConfig cfg = configMap[i];
        if (!cfg.s04.isEmpty() && !cfg.s08.isEmpty()) {
            m_thumPath = unPath + "/" + cfg.s08;
            qDebug() << __func__ << " 3mf thum: " << m_thumPath;
            break;
        }
    }
}

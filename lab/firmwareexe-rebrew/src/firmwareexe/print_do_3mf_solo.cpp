#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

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

class Print : public QObject {
public:
    uint8_t pad08[0x34 - sizeof(QObject)];
    int m_34;                // +0x34
    uint8_t pad38[0x54 - 0x38];
    QString m_printFilePath; // +0x54
    QString m_file58;        // +0x58
    QString m_file5c;        // +0x5c

    void read3mfConfig(QString path, QMap<int, MFConfig> &configMap);
    int do3MfPrintFile();
};

static const char *__attribute__((used)) s_rodata_anchor_d3mf() { return __func__; }

// Draft for 0x00135f54 (_ZN5Print14do3MfPrintFileEv)
int Print::do3MfPrintFile()
{
    qDebug() << "../source/UI/print.cpp" << __func__;
    QString suffix = m_printFilePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        QString unPath = QString("/data/3mf/model") + "/" + QFileInfo(m_printFilePath).completeBaseName();
        qDebug() << __func__ << "unPath: " << unPath;
        if (!QDir(unPath).exists()) {
            ffsdk::FileManager::mkdir(unPath.toStdString());
            sync();
            int retry = 3;
            while (retry > 0) {
                qDebug() << __func__ << "m_fileName: " << m_printFilePath;
                qDebug() << __func__ << "unPath: " << unPath;
                int ret = ffsdk::Zip::uncompress(m_printFilePath.toStdString(), unPath.toStdString(), "");
                if (ret >= 0) {
                    qCritical() << __func__ << "compress success";
                    break;
                }
                qCritical() << __func__ << "uncompress error";
                ffsdk::FileManager::removeDir(QString("/data/3mf/model").toStdString(), true);
                retry--;
            }
            if (retry == 0) {
                return -1;
            }
        } else {
            qCritical() << __func__ << "unPath is exists";
        }

        QMap<int, MFConfig> configMap;
        read3mfConfig(unPath + "/Metadata/model_settings.config", configMap);
        for (int i = 0; i < configMap.size(); i++) {
            MFConfig cfg = configMap[i];
            if (m_34 == -1) {
                if (!cfg.s04.isEmpty() && !cfg.s08.isEmpty()) {
                    m_file58 = unPath + "/" + cfg.s04;
                    m_file5c = unPath + "/" + cfg.s08;
                    break;
                }
            } else if (m_34 == cfg.f00) {
                m_file58 = unPath + "/" + cfg.s04;
                m_file5c = unPath + "/" + cfg.s08;
                break;
            }
        }
        sync();
        qDebug() << __func__ << "print 3mf filaName: " << m_file58;
        qDebug() << __func__ << "print 3mf thumName: " << m_file5c;
    }
    sync();
    return 0;
}

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QString>
#include <string>
#include <unistd.h>

namespace ffsdk {
class FileManager {
public:
    static int mkdir(const std::string &path);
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

class PreBuild {
    char pad00[0x1c];
    QString m_filePath;
    QString m_gcodePath;
    QString m_thumbnailPath;
    int m_count;
    QMap<int, MFConfig> m_modelConfig;
    char pad30[0x34];
    int m_plateIndex;

public:
    void startUncompress();
};

// UNPROMOTED: FIRMWAREEXE 0x0009a0e0
// UNPROMOTED_SYMBOL: _ZN8PreBuild15startUncompressEv
void PreBuild::startUncompress()
{
    sync();
    const QString destination = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
    if (QDir(destination).exists())
        ffsdk::FileManager::removeDir(destination.toStdString(), false);
    sync();
    ffsdk::FileManager::mkdir(QString(destination).toStdString());
    sync();

    qDebug() << __func__ << "fileName: " << m_filePath;
    qDebug() << __func__ << "unPath: " << destination;
    int result;
    {
        const std::string archive = m_filePath.toStdString();
        const std::string directory = destination.toStdString();
        result = ffsdk::Zip::uncompress(archive, directory, "");
    }
    sync();
    qDebug() << __func__ << "uncompress ret: " << result;
    if (result < 0) {
        m_gcodePath = m_filePath;
        return;
    }

    read3mfConfig(destination + "/Metadata/model_settings.config", m_modelConfig);
    for (int index = 0; index < m_modelConfig.size(); ++index) {
        const MFConfig config = m_modelConfig.value(index);
        m_plateIndex = index;
        if (!config.s04.isEmpty() && !config.s08.isEmpty()) {
            m_gcodePath = destination + "/" + config.s04;
            m_thumbnailPath = destination + "/" + config.s08;
            break;
        }
    }

    m_count = 0;
    for (int index = 0; index < m_modelConfig.size(); ++index) {
        const MFConfig config = m_modelConfig.value(index);
        if (!config.s04.isEmpty() && !config.s08.isEmpty())
            ++m_count;
    }
    sync();
    qDebug() << __func__ << " 3mf thum: " << m_thumbnailPath;
}

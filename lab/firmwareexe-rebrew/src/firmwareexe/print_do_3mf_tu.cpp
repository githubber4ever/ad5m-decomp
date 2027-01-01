#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>

#include <cstdint>
#include <pthread.h>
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

class UncompressPrint : public QDialog {
public:
    static UncompressPrint *instUncompressPrint;
    UncompressPrint(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad14[0x28 - 0x14];
};

class CloudDecompressingDialog {
public:
    static void showDialog();
};

extern void *pthreadUncompressPrint(void *arg);

class Print : public QDialog {
public:
    uint8_t pad08[0x34 - sizeof(QDialog)];
    int m_34;                // +0x34
    uint8_t pad38[0x54 - 0x38];
    QString m_printFilePath; // +0x54
    QString m_file58;        // +0x58
    QString m_file5c;        // +0x5c
    uint8_t pad60[0x65 - 0x60];
    bool m_isLocal;          // +0x65 (CTX-copy sibling offset)

    void read3mfConfig(QString path, QMap<int, MFConfig> &configMap);
    int do3MfPrintFile();
    void startPthreadUncompress();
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

// CTX-copy of 0x00135b60 (_ZN5Print22startPthreadUncompressEv) for real-TU inlining context
void Print::startPthreadUncompress()
{
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__;
    if (!m_isLocal) {
        CloudDecompressingDialog::showDialog();
    } else {
        QString msg = tr("Extracting file,please wait...");
        if (UncompressPrint::instUncompressPrint) {
            UncompressPrint::instUncompressPrint->setLabelText(msg);
        } else {
            UncompressPrint::instUncompressPrint = new UncompressPrint(msg, 0);
        }
        UncompressPrint::instUncompressPrint->setVisible(true);
        repaint();
        QCoreApplication::processEvents();
    }
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadUncompressPrint, this) != 0) {
        qCritical() << "../source/UI/print.cpp" << __FUNCTION__ << "create pthread error";
        if (UncompressPrint::instUncompressPrint) {
            UncompressPrint::instUncompressPrint->setVisible(false);
            UncompressPrint::instUncompressPrint->close();
            UncompressPrint::instUncompressPrint = nullptr;
        }
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/print.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

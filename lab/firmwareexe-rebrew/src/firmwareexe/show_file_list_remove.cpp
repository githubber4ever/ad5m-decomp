// Draft for 0x0006ac7c _ZN12ShowFileList16removeSelectItemERK7QString
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtGui/QDialog>

#include <cstdint>
#include <string>

namespace ffsdk {
class FileManager {
public:
    static int remove(const std::string &path);
    static int removeDir(const std::string &path, bool force);
};
} // namespace ffsdk

enum ShowFilesFromWhere {
    FROM_USB = 0,
    FROM_LOCAL = 1,
    FROM_OTHER = 2
};

class ShowFileList : public QDialog {
public:
    uint8_t pad_14[0x1c - sizeof(QDialog)];
    QList<QString> m_selectedList; // +0x1c
    uint8_t pad_20[0x2c - 0x20];
    ShowFilesFromWhere m_fromWhere; // +0x2c

    QString currentRootPath();
    int removeSelectItem(const QString &path);
};

static bool isSystemDataPath(const QString &path)
{
    static const char *const protectList[] = {
        "/data/queue",
        "/data/3mf",
        "/data/camera",
        "/data/logFiles",
        "/data/uploadThumbnail",
        "/data/AppConfig"
    };
    for (size_t i = 0; i < sizeof(protectList) / sizeof(protectList[0]); ++i) {
        QString p = QString(protectList[i]);
        if (path == p || path.startsWith(p + "/")) {
            return true;
        }
    }
    return false;
}

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_rsi() { return __func__; }

int ShowFileList::removeSelectItem(const QString &path)
{
    if (path.isEmpty()) {
        qWarning() << __func__ << 1557 << "empty path, skip";
        return -1;
    }

    QString cleanPath = QDir::cleanPath(path);
    QString root = currentRootPath();
    if (!cleanPath.startsWith(root + "/")) {
        qWarning() << __func__ << 1564 << "path out of root, skip:" << cleanPath << "root:" << root;
        return -1;
    }

    if (m_fromWhere != FROM_OTHER && isSystemDataPath(cleanPath)) {
        qWarning() << __func__ << 1569 << "system path protected, skip:" << cleanPath;
        return -1;
    }

    QFileInfo fi(cleanPath);
    if (!fi.exists()) {
        qWarning() << __func__ << 1574 << "path not exist, skip:" << cleanPath;
        return -1;
    }

    if (fi.isDir()) {
        int ret = ffsdk::FileManager::removeDir(cleanPath.toStdString(), false);
        qDebug() << __func__ << 1581 << "removeDir:" << cleanPath << "ret:" << ret;
        if (ret == 0) {
            m_selectedList.removeOne(cleanPath);
        }
        return ret;
    }

    if (fi.suffix().toLower() == "3mf" && m_fromWhere != FROM_OTHER) {
        QString thumbDir = (m_fromWhere == FROM_USB) ? QString("/data/3mf/usb/thum") : QString("/data/3mf/thum");
        QString thumbPath = thumbDir + "/" + fi.fileName() + ".png";
        ffsdk::FileManager::remove(thumbPath.toStdString());
    }

    int ret = ffsdk::FileManager::remove(cleanPath.toStdString());
    qDebug() << __func__ << 1590 << "remove:" << cleanPath << "ret:" << ret;
    if (ret == 0) {
        m_selectedList.removeOne(cleanPath);
    }
    return ret;
}

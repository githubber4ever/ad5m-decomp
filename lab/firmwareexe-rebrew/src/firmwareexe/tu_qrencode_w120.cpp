#include <stddef.h>
#include <stdint.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QPointer>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QImage>
#include <QtGui/QImageReader>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

class QrencodeApp : public QDialog {
public:
    QImage loadAvatarImage(const QString &path, const QSize &targetSize);
};

// ADDRESS: FIRMWAREEXE 0x001aba58
// SYMBOL: _ZN11QrencodeApp15loadAvatarImageERK7QStringRK5QSize
QImage QrencodeApp::loadAvatarImage(const QString &path, const QSize &targetSize) {
    qint64 fileSize = QFileInfo(path).size();
    if (fileSize <= 0 || fileSize > 2 * 1024 * 1024) {
        qWarning() << __func__ << 310 << "avatar file size invalid: " << fileSize;
        return QImage();
    }

    QImageReader reader(path);
    QSize srcSize = reader.size();
    qDebug() << __func__ << 315 << "avatar fileSize=" << fileSize << " srcSize=" << srcSize;

    if (!srcSize.isValid() || srcSize.width() <= 0 || srcSize.height() <= 0 || static_cast<qint64>(srcSize.width()) * srcSize.height() > 16777216) {
        qWarning() << __func__ << 318 << "avatar pixel size invalid";
        return QImage();
    }

    if (targetSize.isValid() && !targetSize.isEmpty()
        && (srcSize.width() > targetSize.width() || srcSize.height() > targetSize.height())) {
        QSize scaled = srcSize;
        scaled.scale(targetSize, Qt::KeepAspectRatio);
        reader.setScaledSize(scaled);
    }

    QImage img = reader.read();
    if (img.isNull()) {
        qWarning() << __func__ << 330 << "avatar decode failed: " << reader.errorString();
        return QImage();
    }
    return img;
}

// Trigger GCC 4.9.4 out-of-line QByteArray::~QByteArray() in EH landing pad
static QByteArray s_anchor_qba("");

#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_recovery_seek_rodata_anchor() { return __func__; }

QString ParseXYZEFField(QString cmd, QString field);

struct GXFileHeader {
    uint8_t pad00[0x18];
    int gcodeStart; // +0x18
    uint8_t pad1c[0x3c - 0x1c];
};

struct PrintContinueConfig {
    QString status;          // +0x00 (+0xb4)
    QString file;            // +0x04 (+0xb8)
    QString s1;              // +0x08 (+0xbc)
    QString s2;              // +0x0c (+0xc0)
    int i0;                  // +0x10 (+0xc4)
    float i1;                // +0x14 (+0xc8)
    float i2;                // +0x18 (+0xcc)
    int speedPrinting;       // +0x1c (+0xd0)
    int i3;                  // +0x20 (+0xd4)
    int i4;                  // +0x24 (+0xd8)
    int i5;                  // +0x28 (+0xdc)
    int i6;                  // +0x2c (+0xe0)
    int i7;                  // +0x30 (+0xe4)
    QString sE8;             // +0x34 (+0xe8)
    QString coolLeftFan;     // +0x38 (+0xec)
    QString coolRightFan;    // +0x3c (+0xf0)
    QString chamberFan;      // +0x40 (+0xf4)
    QString clearFan;        // +0x44 (+0xf8)
    QString zAdjustPrinting; // +0x48 (+0xfc)
    int i8;                  // +0x4c (+0x100)
    QString s3;              // +0x50 (+0x104)
    QString s4;              // +0x54 (+0x108)
    QString s5;              // +0x58 (+0x10c)
    QString s6;              // +0x5c (+0x110)
    int i9;                  // +0x60 (+0x114)
    int i10;                 // +0x64 (+0x118)
    QString excludeObjects;  // +0x68 (+0x11c)
};

class SerialObject : public QObject {
public:
    QMutex m_recoveryMutex;      // +0x08
    uint8_t pad0c[0x4c - 0x0c];
    int m_recoveryPrintSize;     // +0x4c
    uint8_t pad50[0x71 - 0x50];
    bool m_stopBuild;            // +0x71
    uint8_t pad72[0xb4 - 0x72];
    PrintContinueConfig m_powerCfg; // +0xb4
    uint8_t pad120[0x15c - 0x120];
    QString m_s15c;              // +0x15c
    QString m_s160;              // +0x160
    QString m_s164;              // +0x164
    QString m_s168;              // +0x168
    QString m_s16c;              // +0x16c
    QString m_recoveryZ;         // +0x170

    void openRecoveryProgressDialog(int size);
    void closeRecoveryProgressDialog();
    int getRecoveryPrintSeek(QString fileName);
};

// Draft for 0x000c44a0 (_ZN12SerialObject20getRecoveryPrintSeekE7QString)
extern template QList<QString>::~QList();
int SerialObject::getRecoveryPrintSeek(QString fileName)
{
    m_recoveryPrintSize = 0;
    QString line("");
    QString x("0.0");
    QString y("0.0");
    QString e("0.0");
    QString z("0.0");
    QString feed("0.0");
    QString primaryXY("");
    QString secondaryXY("");
    QString lineXY;
    QRegExp trailingZeros;
    trailingZeros.setPattern("(\\.){0,1}0+$");

    openRecoveryProgressDialog(QFileInfo(fileName).size());
    const QString extension = fileName.split("/").last().split(QChar('.')).last().trimmed();
    int position = 0;
    if (extension == "gx") {
        QFile headerFile(fileName);
        headerFile.open(QIODevice::ReadOnly);
        GXFileHeader header;
        if (headerFile.read(reinterpret_cast<char *>(&header), sizeof(header)) >= static_cast<qint64>(sizeof(header))) {
            position = header.gcodeStart;
        }
        headerFile.close();
    }

    const int savedPosition = m_powerCfg.i10;
    const QStringList primary = m_powerCfg.s1.split(",");
    const double primaryX = QString().number(primary.at(0).toDouble(), 'f', 3).toDouble();
    const double primaryY = QString().number(primary.at(1).toDouble(), 'f', 3).toDouble();
    const double primaryZ = QString().number(primary.at(2).toDouble(), 'f', 3).toDouble();
    QString primaryXText = QString("%1").arg(primaryX, 0, 'f', 3).replace(trailingZeros, "");
    QString primaryYText = QString("%1").arg(primaryY, 0, 'f', 3).replace(trailingZeros, "");
    if (primaryX < 1.0 && primaryX > -1.0) {
        primaryXText.replace("0.", ".");
    }
    if (primaryY < 1.0 && primaryY > -1.0) {
        primaryYText.replace("0.", ".");
    }
    primaryXY = "X" + QString("%1").arg(primaryX, 0, 'f', 3).replace(trailingZeros, "")
              + " Y" + QString("%1").arg(primaryY, 0, 'f', 3).replace(trailingZeros, "");
    qDebug() << __func__ << " gCodePowerStr: " << primaryXY << " gz: " << primaryZ;

    const QStringList secondary = m_powerCfg.s2.split(",");
    const double secondaryX = QString().number(secondary.at(0).toDouble(), 'f', 3).toDouble();
    const double secondaryY = QString().number(secondary.at(1).toDouble(), 'f', 3).toDouble();
    const double secondaryZ = QString().number(secondary.at(2).toDouble(), 'f', 3).toDouble();
    QString secondaryXText = QString("%1").arg(secondaryX, 0, 'f', 3).replace(trailingZeros, "");
    QString secondaryYText = QString("%1").arg(secondaryY, 0, 'f', 3).replace(trailingZeros, "");
    if (secondaryX < 1.0 && secondaryX > -1.0) {
        secondaryXText.replace("0.", ".");
    }
    if (secondaryY < 1.0 && secondaryY > -1.0) {
        secondaryYText.replace("0.", ".");
    }
    secondaryXY = "X" + QString("%1").arg(secondaryX, 0, 'f', 3).replace(trailingZeros, "")
                + " Y" + QString("%1").arg(secondaryY, 0, 'f', 3).replace(trailingZeros, "");
    qDebug() << __func__ << " gCodePowerStr2: " << secondaryXY << " gz2: " << secondaryZ;

    int primaryPosition = 0;
    int secondaryPosition = 0;
    bool foundPrimary = false;
    bool foundSecondary = false;
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly)) {
        file.seek(position);
        while (!file.atEnd() && !m_stopBuild) {
            {
                const QByteArray raw = file.readLine();
                QString::fromAscii(raw.constData(), qstrnlen(raw.constData(), raw.size())).swap(line);
            }
            position += line.size();
            m_recoveryMutex.lock();
            m_recoveryPrintSize = position;
            m_recoveryMutex.unlock();
            line.trimmed().swap(line);
            if (line.mid(0, 1) == ";") {
                continue;
            }

            if (line.contains("G1") || line.contains("G0") || line.contains("G2") || line.contains("G3")) {
                if (line.contains("X")) {
                    ParseXYZEFField(line, "X").swap(x);
                    m_s15c = x;
                }
                if (line.contains("Y")) {
                    ParseXYZEFField(line, "Y").swap(y);
                    m_s160 = y;
                }
                if (line.contains("Z")) {
                    ParseXYZEFField(line, "Z").swap(z);
                    m_s164 = z;
                }
                if (line.contains("E")) {
                    ParseXYZEFField(line, "E").swap(e);
                    m_s168 = e;
                }
                if (line.contains("F")) {
                    ParseXYZEFField(line, "F").swap(feed);
                    m_s16c = feed;
                }
            }

            const QString lineZText = QString().number(z.toDouble(), 'f', 2);
            const QString primaryZText = QString().number(primaryZ, 'f', 2);
            const QString secondaryZText = QString().number(secondaryZ, 'f', 2);
            const double lineZ = lineZText.toDouble();
            lineXY = "X" + QString("%1").arg(x.toDouble(), 0, 'f', 3).replace(trailingZeros, "")
                   + " Y" + QString("%1").arg(y.toDouble(), 0, 'f', 3).replace(trailingZeros, "");
            if (lineXY == secondaryXY) {
                if (lineZText == secondaryZText) {
                    m_recoveryZ = lineZText;
                    qDebug() << __func__ << "gz2=checkz2 recovery find line";
                    foundSecondary = true;
                    secondaryPosition = position;
                    break;
                }
                if (lineZ - secondaryZ > 0.09) {
                    m_recoveryZ = secondaryZText;
                    qDebug() << __func__ << "gz2!=checkz2 recovery find line ";
                    foundSecondary = true;
                    secondaryPosition = position;
                    break;
                }
            }
            if (lineXY == primaryXY) {
                if (lineZText == primaryZText) {
                    m_recoveryZ = lineZText;
                    qDebug() << __func__ << "gz=checkz recovery find line";
                    foundPrimary = true;
                    primaryPosition = position;
                    break;
                }
                if (lineZ - primaryZ > 0.09) {
                    m_recoveryZ = primaryZText;
                    qDebug() << __func__ << "gz!=checkz recovery find line ";
                    foundPrimary = true;
                    primaryPosition = position;
                    break;
                }
            }
            if (position >= savedPosition) {
                m_recoveryZ = lineZText;
                break;
            }
        }
    }
    file.close();
    sync();
    closeRecoveryProgressDialog();
    m_recoveryPrintSize = 0;

    const int resumePosition = foundPrimary ? primaryPosition
                             : foundSecondary ? secondaryPosition : savedPosition;
    qDebug() << __func__ << " find1:" << foundPrimary << " find2:" << foundSecondary
             << " size1:" << primaryPosition << " size2:" << secondaryPosition
             << " realSize:" << resumePosition;
    return resumePosition;
}

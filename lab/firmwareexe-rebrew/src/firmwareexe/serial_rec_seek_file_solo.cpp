#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

static const char *__attribute__((used)) s_recovery_seek_file_rodata_anchor() { return __func__; }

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

    int getRecoveryPrintSeekFromFile(QString fileName, int savedPosition);
};

// Draft for 0x000c2648 (_ZN12SerialObject28getRecoveryPrintSeekFromFileE7QStringi)
extern template QList<QString>::~QList();
extern template void QList<QString>::clear();
int SerialObject::getRecoveryPrintSeekFromFile(QString fileName, int savedPosition)
{
    const int seekPosition = savedPosition >= 0x2000 ? savedPosition - 0x2000 : 0;
    int position = seekPosition;
    QString line("");
    QString x("0.0");
    QString y("0.0");
    QString e("0.0");
    QString markerZ("0.0");
    QString feed("0.0");
    QString savedXY("");
    QString lineXY;
    QRegExp trailingZeros;
    trailingZeros.setPattern("(\\.){0,1}0+$");

    const QString extension = fileName.split("/").last().split(QChar('.')).last().trimmed();
    if (extension == "gx") {
        QFile headerFile(fileName);
        headerFile.open(QIODevice::ReadOnly);
        GXFileHeader header;
        if (headerFile.read(reinterpret_cast<char *>(&header), sizeof(header))
            >= static_cast<qint64>(sizeof(header))) {
            position = header.gcodeStart;
        }
        headerFile.close();
    }

    const QStringList saved = m_powerCfg.s1.split(",");
    const double savedX = QString().number(saved.at(0).toDouble(), 'f', 3).toDouble();
    const double savedY = QString().number(saved.at(1).toDouble(), 'f', 3).toDouble();
    const double savedZ = QString().number(saved.at(2).toDouble(), 'f', 3).toDouble();
    QString savedXText = QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "");
    QString savedYText = QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
    if (savedX < 1.0 && savedX > -1.0) {
        savedXText.replace("0.", ".");
    }
    if (savedY < 1.0 && savedY > -1.0) {
        savedYText.replace("0.", ".");
    }
    savedXY = "X" + QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "")
            + " Y" + QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
    qDebug() << __func__ << " gCodePowerStr: " << savedXY << " gz: " << savedZ;

    QFile file(fileName);
    int resumePosition = -1;
    if (file.open(QIODevice::ReadOnly)) {
        file.seek(seekPosition);
        QStringList recentLines;
        recentLines.clear();
        bool found = false;
        bool foundZMarker = false;
        bool reachedLimit = false;
        while (!file.atEnd()) {
            if (m_stopBuild) {
                resumePosition = -1;
                break;
            }
            {
                const QByteArray raw = file.readLine();
                QString::fromAscii(raw.constData(), qstrnlen(raw.constData(), raw.size())).swap(line);
            }
            qDebug() << __func__ << "gcode_cmd: " << line;
            recentLines.prepend(line);
            if (recentLines.size() > 9000) {
                recentLines.clear();
            }
            position += line.size();
            line.trimmed().swap(line);

            if (line.contains(";Z:")) {
                const QString layerZ = line.split(";Z:").last();
                m_recoveryZ = layerZ;
                m_s164 = layerZ;
                qDebug() << __func__ << "strGcodez: " << layerZ;
                foundZMarker = true;
            }
            if (line.mid(0, 1) == ";") {
                continue;
            }

            if (line.contains("G1") || line.contains("G0") || line.contains("G2")
                || line.contains("G3") || line.contains("G92")) {
                if (line.contains("X")) {
                    ParseXYZEFField(line, "X").swap(x);
                    m_s15c = x;
                }
                if (line.contains("Y")) {
                    ParseXYZEFField(line, "Y").swap(y);
                    m_s160 = y;
                }
                if (line.contains("E")) {
                    ParseXYZEFField(line, "E").swap(e);
                    m_s168 = e;
                }
                if (line.contains("F")) {
                    ParseXYZEFField(line, "F").swap(feed);
                    m_s16c = feed;
                }
                lineXY = "X" + QString("%1").arg(x.toDouble(), 0, 'f', 3).replace(trailingZeros, "")
                       + " Y" + QString("%1").arg(y.toDouble(), 0, 'f', 3).replace(trailingZeros, "");
                qDebug() << __func__ << "gCodePowerStr: " << savedXY << " gcodeStr:" << lineXY
                         << " strGcodez: " << markerZ << "gcode_e:" << e;
            }
            if (lineXY == savedXY) {
                qDebug() << __func__ << "realSize: " << position;
                resumePosition = position;
                found = true;
            }
            if (static_cast<qint64>(position) > static_cast<qint64>(savedPosition) + 0x80) {
                reachedLimit = true;
                break;
            }
        }

        if (reachedLimit) {
            if (found) {
                const int rowsToScan = (position <= savedPosition || feed.toInt() <= 6000) ? 5 : 30;
                qDebug() << __func__ << "size: " << rowsToScan << "gcode_f:" << feed;
                int backtrack = 0;
                for (int i = 0; i + 1 < recentLines.size(); ++i) {
                    const QString &previous = recentLines.at(i + 1);
                    const bool move = previous.contains("G1");
                    const bool hasX = previous.contains("X");
                    const bool hasY = previous.contains("Y");
                    if (move && hasX && hasY) {
                        ParseXYZEFField(previous, "X").swap(x);
                        ParseXYZEFField(previous, "Y").swap(y);
                        x.trimmed().swap(m_s15c);
                        y.trimmed().swap(m_s160);
                    }
                    if (move && previous.contains("E")) {
                        ParseXYZEFField(previous, "E").swap(e);
                        m_s168 = e;
                    }
                    qDebug() << __func__ << "i: " << i << "gLenStr.at(i)" << previous << "gcode_e:" << e;
                    if ((move && previous.contains("Z") && !hasX && !hasY) || i > rowsToScan) {
                        break;
                    }
                    backtrack += previous.size();
                }
                resumePosition -= backtrack;
                qDebug() << __func__ << "realSize: " << position << "seekSize:" << seekPosition
                         << "gLen:" << backtrack;
            } else {
                resumePosition = savedPosition;
            }
            if (!foundZMarker) {
                QString().number(savedZ, 'f', 2).swap(m_s164);
                m_recoveryZ = m_s164;
            }
        }
    }

    file.close();
    sync();
    return resumePosition;
}

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <cstdint>

QString ParseXYZEFField(QString cmd, QString field);

struct GXFileHeader {
    uint8_t pad00[0x18];
    int gcodeStart; // +0x18
    uint8_t pad1c[0x3c - 0x1c];
};

struct PrintContinueConfig {
    QString status;          // +0x00
    QString file;            // +0x04
    QString s1;              // +0x08
    uint8_t pad0c[0x6c - 0x0c];
};

class SerialObject : public QObject {
public:
    uint8_t pad08[0xb4 - sizeof(QObject)];
    PrintContinueConfig m_powerCfg; // +0xb4
    uint8_t pad120[0x158 - 0x120];
    int m_i158;                     // +0x158
    QString m_s15c;                 // +0x15c
    QString m_s160;                 // +0x160
    QString m_s164;                 // +0x164
    QString m_s168;                 // +0x168
    QString m_s16c;                 // +0x16c
    QString m_recoveryZ;            // +0x170

    int seekNumOfRowsOfFile(QFile &file, GXFileHeader *header, bool recovery);
};

static_assert(offsetof(SerialObject, m_powerCfg.s1) == 0xbc, "m_powerCfg.s1");
static_assert(offsetof(SerialObject, m_i158) == 0x158, "m_i158");
static_assert(offsetof(SerialObject, m_recoveryZ) == 0x170, "m_recoveryZ");

// Keep __func__ off .rodata+0 so GCC emits literal-pool ldr.
static const char *__attribute__((used)) s_rodata_anchor_sor() { return __func__; }

// Draft for 0x000bf5dc (_ZN12SerialObject19seekNumOfRowsOfFileER5QFileP12GXFileHeaderb)
extern template QList<QString>::~QList();
int SerialObject::seekNumOfRowsOfFile(QFile &file, GXFileHeader *header, bool recovery)
{
    qDebug() << __func__;
    QString x("");
    QString y("");
    QString e("");
    QString z("");
    QString feed("");
    QString recoveryXY("");
    QString lineXY;
    QString line;
    QRegExp trailingZeros;
    trailingZeros.setPattern("(\\.){0,1}0+$");

    double recoveryZ = 0;
    if (recovery) {
        const QStringList saved = m_powerCfg.s1.split(",");
        const double savedX = QString().number(saved.at(0).toDouble(), 'f', 3).toDouble();
        const double savedY = QString().number(saved.at(1).toDouble(), 'f', 3).toDouble();
        recoveryZ = QString().number(saved.at(2).toDouble(), 'f', 3).toDouble();
        QString formattedX = QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "");
        QString formattedY = QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
        if (savedX < 1.0 && savedX > -1.0) {
            formattedX.replace("0.", ".");
        }
        if (savedY < 1.0 && savedY > -1.0) {
            formattedY.replace("0.", ".");
        }

        recoveryXY = "X" + QString("%1").arg(savedX, 0, 'f', 3).replace(trailingZeros, "")
                   + " Y" + QString("%1").arg(savedY, 0, 'f', 3).replace(trailingZeros, "");
        qDebug() << __func__ << " gCodePowerStr: " << recoveryXY << " gz: " << recoveryZ;
    }

    if (header) {
        file.seek(static_cast<uint32_t>(header->gcodeStart));
    }

    int rows = 0;
    int belowLine = 0;
    int stableLine = 0;
    int sameZCount = 0;
    double previousZ = 0;
    bool stableZ = false;
    bool found = false;

    while (!file.atEnd()) {
        ++rows;
        {
            const QByteArray rawLine = file.readLine();
            const QByteArray trimmed = rawLine.trimmed();
            line = QString::fromAscii(trimmed.constData(), qstrnlen(trimmed.constData(), trimmed.size()));
        }
        if (!recovery || found || line.mid(0, 1) == ";") {
            continue;
        }

        if (line.contains("G1") || line.contains("G0") || line.contains("G2") || line.contains("G3")) {
            if (line.contains("X")) {
                x = ParseXYZEFField(line, "X");
                m_s15c = x;
            }
            if (line.contains("Y")) {
                y = ParseXYZEFField(line, "Y");
                m_s160 = y;
            }
            if (line.contains("Z")) {
                z = ParseXYZEFField(line, "Z");
                m_s164 = z;
            }
            if (line.contains("E")) {
                e = ParseXYZEFField(line, "E");
                m_s168 = e;
            }
            if (line.contains("F")) {
                feed = ParseXYZEFField(line, "F");
                m_s16c = feed;
            }
        }

        const QString lineZText = QString().number(z.toDouble(), 'f', 2);
        const QString savedZText = QString().number(recoveryZ, 'f', 2);
        const double lineZ = lineZText.toDouble();
        lineXY = QString::fromAscii("X").append(QString("%1").arg(x.toDouble(), 0, 'f', 3).replace(trailingZeros, ""))
               + " Y" + QString("%1").arg(y.toDouble(), 0, 'f', 3).replace(trailingZeros, "");
        if (lineXY == recoveryXY) {
            if (lineZText == savedZText) {
                m_i158 = rows;
                m_recoveryZ = lineZText;
                qDebug() << __func__ << "gz=checkz recovery find line: " << rows;
                found = true;
            } else if (lineZ - recoveryZ > 0.09) {
                m_i158 = rows;
                m_recoveryZ = savedZText;
                qDebug() << __func__ << "gz!=checkz recovery find line: " << rows;
                found = true;
            }
        }

        if (recoveryZ > lineZText.toDouble() && !stableZ) {
            belowLine = rows;
        }
        if (lineZText.toDouble() - recoveryZ >= 0.0
            && lineZText.toDouble() - recoveryZ < 0.3 && !stableZ) {
            if (previousZ == lineZText.toDouble()) {
                stableZ = ++sameZCount >= 10;
                if (stableZ) {
                    sameZCount = 0;
                    stableLine = rows;
                }
            } else {
                previousZ = lineZText.toDouble();
                sameZCount = 0;
            }
            qDebug() << __func__ << " find eoffset and maxz: " << stableLine
                     << " find: " << found;
        }
    }

    if (!found) {
        m_i158 = stableLine ? qMax(stableLine, belowLine) : belowLine;
        qDebug() << __func__ << "isFind = false; minz/maxz: " << belowLine << "/" << stableLine
                 << " result: " << m_i158 << " line: " << rows;
    }
    if (m_i158 <= 0) {
        m_i158 = 0;
    }
    qDebug() << "File lines: " << rows;
    return rows;
}

static QString __attribute__((used)) _ctx_qpl_s1(const QString &a, const QString &b) { return a + b + a; }
static QString __attribute__((used)) _ctx_qpl_s2(const QString &a, const QString &b) { return b + a + b; }

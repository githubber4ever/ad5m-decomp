#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QRegExp>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <cstdint>
#include <cstring>
#include <unistd.h>

static const char *__attribute__((used)) s_prebuild_info_rodata_anchor() { return __func__; }
static const QString ICON_PATH = ":/res/icon/";

enum ShowFilesFromWhere {
    SHOW_FILES_USB = 0,
    SHOW_FILES_LOCAL = 1
};

class Ui_PreBuild {
public:
    QWidget *dataWidget;
    QLabel *picture;
    QToolButton *copy;
    QToolButton *print;
    QToolButton *remove;
    QToolButton *close;
    QToolButton *boxLevel;
    QWidget *btnBoxLevel;
    QToolButton *up;
    QToolButton *down;
    QWidget *onePagewidget;
    QLabel *showTatleTime;
    QLabel *labelUsedMaterial;
    QLabel *showUsedMaterial;
    QLabel *showFilamentType;
    QLabel *labelTatleTime;
    QLabel *labelLayerHight;
    QLabel *labelLayerTotal;
    QLabel *showLayerTotal;
    QLabel *showLayerHight;
    QLabel *labelFill;
    QLabel *showFill;
    QLabel *labelFilamentType;
    QLabel *showTatleTime_2;
    QLabel *labelPlateTemp;
    QLabel *showTatleTime_3;
    QLabel *labelNozzleTemp;
    QLabel *showNozzleTemp;
};

struct MFConfig {
    int id;
    QString a;
    QString b;
};

class PreBuild : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui_PreBuild *ui;
    ShowFilesFromWhere m_fromWhere;
    QString m_filePath;
    QString m_qstr20;
    QString m_qstr24;
    int m_count;
    QMap<int, MFConfig> m_map;
    uint8_t pad_30[0x38 - 0x30];
    int m_estimatedSeconds;        // +0x38
    uint8_t pad_3c[0x40 - 0x3c];
    int m_filamentMillimeters;     // +0x40
    int m_field44;                 // +0x44
    float m_filamentGrams;         // +0x48
    int m_nozzleTemperature;       // +0x4c
    int m_secondNozzleTemperature; // +0x50
    int m_bedTemperature;          // +0x54
    int m_field58;
    float m_layerHeight;           // +0x5c
    int m_field60;
    int m_field64;
    QString m_infillDensity;       // +0x68
    QString m_rightMaterial;       // +0x6c
    QString m_leftMaterial;        // +0x70
    QString m_slicerVersion;       // +0x74
    int m_layerCount;              // +0x78
    bool m_bLevel;

    void getFileInfo();
};

QString ParseXYZEFField(QString line, QString field);
QPixmap readFileGetPixmap(const QString &path, int width, int height, bool keepAspect);

// Draft for 0x0009bfd0 (_ZN8PreBuild11getFileInfoEv)
void PreBuild::getFileInfo()
{
    const QString suffix = m_filePath.split("/").last().split('.').last().trimmed();
    m_layerHeight = 0.0f;
    m_nozzleTemperature = 0;
    m_secondNozzleTemperature = 0;
    m_bedTemperature = 0;
    m_field58 = 0;
    m_field60 = 0;
    m_estimatedSeconds = 0;
    m_filamentMillimeters = 0;
    QString::fromAscii("None").swap(m_infillDensity);
    QString::fromAscii("None").swap(m_rightMaterial);
    QString::fromAscii("None").swap(m_leftMaterial);
    m_filamentGrams = 0.0f;
    m_layerCount = 0;

    QString printName;
    QString line = "";
    if (suffix == "3mf") {
        printName = m_qstr20;
    } else {
        printName = m_filePath;
    }
    qDebug() << __func__ << "printName: " << printName;
    QFile file(printName);
    file.open(QIODevice::ReadOnly);
    if (suffix == "gx" || suffix == "g3drem") {
        char header[60];
        if (file.read(header, sizeof(header)) >= static_cast<qint64>(sizeof(header))) {
            uint32_t gcodeOffset;
            std::memcpy(&gcodeOffset, header + 0x18, sizeof(gcodeOffset));
            std::memcpy(&m_estimatedSeconds, header + 0x1c, sizeof(m_estimatedSeconds));
            std::memcpy(&m_filamentMillimeters, header + 0x20, sizeof(m_filamentMillimeters));
            std::memcpy(&m_field44, header + 0x24, sizeof(m_field44));
            file.seek(gcodeOffset);
        }
    }

    bool hasRightTemperature = false;
    bool hasLeftTemperature = false;
    bool hasBedTemperature = false;
    int lines = 0;
    while (!file.atEnd()) {
        QString(file.readLine().trimmed()).swap(line);
        ++lines;
        if ((line.contains("M104") || line.contains("M109")) && line.mid(0, 1) != ";") {
            qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "M104/M109=" << line;
            const int temperature = ParseXYZEFField(line, "S").toInt();
            if (line.contains("T1")) {
                if (hasLeftTemperature) {
                    continue;
                }
                m_secondNozzleTemperature = qBound(0, temperature, 280);
                hasLeftTemperature = m_secondNozzleTemperature != 0;
            } else {
                if (hasRightTemperature) {
                    continue;
                }
                m_nozzleTemperature = qBound(0, temperature, 280);
                hasRightTemperature = m_nozzleTemperature != 0;
            }
        }
        if ((line.contains("M140") || line.contains("M190")) && !hasBedTemperature && line.mid(0, 1) != ";") {
            m_bedTemperature = qBound(0, ParseXYZEFField(line, "S").toInt(), 110);
            hasBedTemperature = m_bedTemperature != 0;
        }
        if (line.contains(";right_extruder_material:") && !line.contains("start gcode")) {
            qDebug() << __func__ << "material: " << line;
            const int start = line.indexOf(':') + 1;
            m_rightMaterial = line.mid(start, line.size() - line.indexOf(':') - 1).trimmed();
        }
        if (line.contains(";layer_height:") || line.contains(";HEIGHT:")) {
            m_layerHeight = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            qDebug() << __func__ << "layer_height: " << m_layerHeight << line;
        }
        if (line.contains("; layer_height =")) {
            m_layerHeight = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            qDebug() << __func__ << "orca layer_height: " << m_layerHeight << line;
        }
        if (line.contains(";layer_count:") || line.contains("total layer number:")) {
            m_layerCount = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();
        }
        if (line.contains(";fill_density:")) {
            m_infillDensity = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
        }
        if (line.contains("; sparse_infill_density")) {
            m_infillDensity = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
        }
        if (line.contains("; filament used [mm]")) {
            const QString value = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (value.contains(',')) {
                const QStringList parts = value.split(',');
                int total = 0;
                for (int index = 0; index < parts.size(); ++index) {
                    total += static_cast<int>(parts.at(index).trimmed().toFloat());
                }
                m_filamentMillimeters = total;
            } else {
                m_filamentMillimeters = static_cast<int>(line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat());
            }
        }
        if (line.contains("; filament used [g]")) {
            qDebug() << "../source/dialog/preBuild.cpp" << __func__ << " [g]: " << line;
            const QString value = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (value.contains(',')) {
                const QStringList parts = value.split(',');
                float total = 0.0f;
                for (int index = 0; index < parts.size(); ++index) {
                    total += parts.at(index).trimmed().toFloat();
                }
                m_filamentGrams = total;
            } else {
                m_filamentGrams = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            }
            qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "materialWeight [g]: " << m_filamentGrams;
        }
        if (line.contains("estimated printing time") || line.contains("total estimated time")) {
            QString duration;
            if (line.contains("estimated printing time")) {
                duration = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            }
            if (line.contains("total estimated time")) {
                duration = line.mid(line.indexOf("total"), line.size() - line.indexOf("total"));
                duration = duration.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            }
            qDebug() << "printing time: " << duration;
            int days = 0, hours = 0, minutes = 0, seconds = 0;
            const QStringList components = duration.split(" ");
            for (int index = 0; index < components.size(); ++index) {
                const QString &part = components.at(index);
                if (part.contains("d")) {
                    days = QString(part).replace("d", "").trimmed().toInt();
                }
                if (part.contains("h")) {
                    hours = QString(part).replace("h", "").trimmed().toInt();
                }
                if (part.contains("m")) {
                    minutes = QString(part).replace("m", "").trimmed().toInt();
                }
                if (part.contains("s")) {
                    seconds = QString(part).replace("s", "").trimmed().toInt();
                }
            }
            m_estimatedSeconds = days * 86400 + hours * 3600 + minutes * 60 + seconds;
        }
        if (line.contains("generated by ffslicer")) {
            m_slicerVersion = line.section(QRegExp("[ ]"), 1, 5, QString::SectionSkipEmpty).trimmed().replace("by ffslicer", "").trimmed();
            m_slicerVersion = m_slicerVersion.section(QRegExp("[ ]"), 1, 2, QString::SectionSkipEmpty).trimmed();
        }
        if (lines > 5000 && (m_nozzleTemperature || lines > 10000)) {
            file.close();
            break;
        }
    }
    file.close();

    ui->labelTatleTime->setText(tr("None"));
    ui->labelFilamentType->setText(tr("None"));
    ui->labelUsedMaterial->setText(tr("None"));
    ui->labelLayerHight->setText(tr("None"));
    ui->labelLayerTotal->setText(tr("None"));
    ui->labelFill->setText(tr("None"));
    if (m_estimatedSeconds) {
        ui->labelTatleTime->setText(QString::number(m_estimatedSeconds / 3600) + " " + tr("h") + " " +
                                    QString::number(m_estimatedSeconds % 3600 / 60) + " " + tr("min"));
    } else {
        ui->labelTatleTime->setText(tr("None"));
    }
    if (m_filamentMillimeters) {
        ui->labelUsedMaterial->setText(QString::number(m_filamentMillimeters / 1000.0, 'f', 2) + " " + tr("m"));
    } else {
        ui->labelUsedMaterial->setText(tr("None"));
    }
    {
        const QString prefix = QString::number(m_layerHeight, 'f', 2) + " ";
        const QString unit = tr("mm");
        QString height = prefix;
        ui->labelLayerHight->setText(height.append(unit));
    }
    ui->showNozzleTemp->setText(QString::number(m_nozzleTemperature));
    ui->showTatleTime_3->setText(QString::number(m_bedTemperature));
    if (m_infillDensity.trimmed().isEmpty()) {
        ui->labelFill->setText(tr("None"));
    } else {
        ui->labelFill->setText(m_infillDensity);
    }
    if (m_rightMaterial.trimmed().isEmpty()) {
        tr("None").swap(m_rightMaterial);
    } else if (m_rightMaterial.contains("custom_material")) {
        tr("custom").swap(m_rightMaterial);
    }
    if (m_leftMaterial.trimmed().isEmpty()) {
        tr("None").swap(m_leftMaterial);
    } else if (m_leftMaterial.contains("custom_material")) {
        tr("custom").swap(m_leftMaterial);
    }
    QString elidedMaterial;
    const QString material = m_rightMaterial;
    QFontMetrics materialMetrics(ui->labelFilamentType->font());
    materialMetrics.elidedText(material, Qt::ElideRight, ui->labelFilamentType->width())
        .swap(elidedMaterial);
    ui->labelFilamentType->setText(elidedMaterial);
    if (m_layerCount) {
        ui->labelLayerTotal->setText(QString::number(m_layerCount));
    } else {
        ui->labelLayerTotal->setText(tr("None"));
    }

    if (suffix == "3mf") {
        ui->picture->setPixmap(QPixmap(m_qstr24).scaled(ui->picture->size()));
    } else {
        const QPixmap thumbnail = readFileGetPixmap(printName, ui->picture->width(), ui->picture->height(), true);
        if (thumbnail.isNull()) {
            ui->picture->setPixmap(QPixmap(ICON_PATH + "G_File.png").scaled(ui->picture->size()));
        } else {
            ui->picture->setPixmap(thumbnail.scaled(ui->picture->size()));
        }
    }
    const QFileInfo fileInfo(m_filePath);
    QFontMetrics nameMetrics(ui->close->font());
    const QString elidedName = nameMetrics.elidedText(fileInfo.fileName(), Qt::ElideRight,
                                                      ui->close->width() - 70);
    ui->close->setText(elidedName);
    update();
    file.close();
    sync();
}

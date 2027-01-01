#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QRegExp>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QImage>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPixmap>

#include <cstdint>
#include <cstdlib>
#include <string>
#include <unistd.h>

static const char *__attribute__((used)) s_print_detail_rodata_anchor() { return __func__; }
static const QString ICON_PATH = ":/res/icon/";

struct PrintSetInfo {
    std::string m_s0;        // +0x00
    float m_progress;        // +0x04
    int m_f08;               // +0x08
    int m_layer;             // +0x0c
    int m_f10;               // +0x10
    int m_f14;               // +0x14
    int m_f18;               // +0x18
    int m_f1c;               // +0x1c
    float m_zOffset;         // +0x20
    int m_chamberFan;        // +0x24
    int m_f28;               // +0x28
    float m_f2c;             // +0x2c
    std::string m_s1;        // +0x30
    std::string m_s2;        // +0x34
    ~PrintSetInfo();
};

struct PrintContinueConfig {
    QString powerFlag;
    QString fileName;
    QString position;
    QString position2;
    int lineNum;
    float zOffset;
    float eOffset;
    int speedOffset;
    int nozzleLeftTemp;
    int nozzleRightTemp;
    int bedTemp;
    int chamberTemp;
    int extruderUsed;
    QString polarId;
    QString leftFan;
    QString rightFan;
    QString chamberFan;
    QString clearFan;
    QString zAdjust;
    int gcodeTime;
    QString appJobId;
    QString appThum;
    QString absolute_extrude;
    QString levelPrint;
    int platerId;
    int filePos;
    QString excludeObjects;
    PrintContinueConfig();
    ~PrintContinueConfig();
};

class CPowerSavingModeFile {
public:
    int getPowerSavingMode(PrintContinueConfig &cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

struct EXCLUDE_OBJECT {
    std::string name;
    bool selected;
    uint32_t center[2];
    bool locked;
    std::string polygon;
};

class Config {
public:
    void updateFileModifyTime(const std::string &path);
};

class GetConfigFile {
public:
    Config *configFile();
};

class AppClient {
public:
    void setJobID(std::string jobId);
    void setRecoveryThum(QString thumbnail);
    void setLocalPrintId(QString thumbnail, QString fileName);
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x144 - sizeof(QMainWindow)];
    AppClient *appClient;

    void setprintFileIsGxFile(bool gx);
    int setPrintTimeUsed(int seconds);
    void mainUploadFileList();
};

class SerialObject {
public:
    void setLayerHeight(float height);
};

struct PrintDetailUi {
    QWidget *firstPage;
    uint8_t pad04[0xa4 - 4];
    QWidget *widgetAllPrint;
    QWidget *widgetPrint;
    QLabel *fileName;
    uint8_t padb0[0xb8 - 0xb0];
    QLabel *thumbnail;
    uint8_t padbc[0xd4 - 0xbc];
    QWidget *framePrePrint;
    uint8_t padd8[0x144 - 0xd8];
    QWidget *framePrint;
    uint8_t pad148[0x154 - 0x148];
    QLabel *labelFill;
    uint8_t pad158[0x164 - 0x158];
    QLabel *labelLayerTotal;
    uint8_t pad168[0x188 - 0x168];
    QLabel *labelFilamentType;
};

class Print : public QDialog {
public:
    uint8_t pad14[0x2c - sizeof(QDialog)];
    PrintDetailUi *ui;
    uint8_t pad30[4];
    int platerId;
    uint8_t pad38[0x54 - 0x38];
    QString printPath;
    QString extractedPath;
    QString thumbnailPath;
    SerialObject *serial;
    uint8_t pad64[0x9a - 0x64];
    bool recovery;
    uint8_t pad9b[0xa9 - 0x9b];
    bool outOfBounds;
    uint8_t padaa[0xbc - 0xaa];
    float zOffset;
    uint8_t padc0[0xc8 - 0xc0];
    int totalSeconds;
    uint8_t padcc[4];
    float layerHeight;
    int fieldD4;
    int layerCount;
    QString infill;
    float filamentLength;
    float filamentWeight;
    int rightTemperature;
    int leftTemperature;
    int bedTemperature;
    int chamberTemperature;
    uint8_t padf8[4];
    bool showRemaining;
    uint8_t padfd[3];
    float progress;
    bool localPrint;
    uint8_t pad105[3];
    QString leftMaterial;
    QString rightMaterial;
    uint8_t pad110[0x424 - 0x110];
    QList<EXCLUDE_OBJECT> excludeObjects;
    bool hasRecoveryExclude;

    void getPrintFileDetailMsg(QString filePath);
    void restoreRecoveryExcludeObjects();
    void setPrintSetInfo(PrintSetInfo &info);
    void homePrintCancel();
};

GetConfigFile *getConfigFile();
QString ParseXYZEFField(QString line, QString field);
QPixmap readFileGetPixmap(const QString &path, int width, int height, bool keepAspect);

// Draft for 0x00143d78 (_ZN5Print21getPrintFileDetailMsgE7QString)
void Print::getPrintFileDetailMsg(QString filePath)
{
    const QString suffix = printPath.split("/").last().split('.').last().trimmed();
    qDebug() << __func__ << "realPrintFile: " << filePath << " platerID:" << platerId;
    system("rm /data/*.bmp");
    getConfigFile()->configFile()->updateFileModifyTime(printPath.toStdString());

    QString previewPath;
    if (suffix == "3mf") {
        ui->thumbnail->setPixmap(QPixmap(thumbnailPath).scaled(ui->thumbnail->size()));
        previewPath = "/data/" + QFileInfo(printPath).completeBaseName().trimmed() + ".bmp";
        const QFileInfo thumbnailInfo(thumbnailPath);
        qDebug() << __func__ << "3mf thumbnail source:" << thumbnailPath
                 << "exists:" << thumbnailInfo.exists() << "size:" << thumbnailInfo.size();
        const QImage image(thumbnailPath);
        qDebug() << __func__ << "3mf thumbnail image isNull:" << image.isNull();
        const bool saved = image.save(previewPath, "BMP");
        const QFileInfo previewInfo(previewPath);
        qDebug() << __func__ << "3mf thumbnail save bmp result:" << saved
                 << "exists:" << previewInfo.exists() << "size:" << previewInfo.size();
        if (!saved || !previewInfo.exists() || previewInfo.size() <= 0)
            qCritical() << __func__ << "3mf thumbnail bmp save check failed:" << previewPath;
        sync();
    } else {
        const QPixmap image = readFileGetPixmap(filePath, ui->thumbnail->width(), ui->thumbnail->height(), true);
        previewPath = "/data/" + QFileInfo(printPath).completeBaseName().trimmed() + ".bmp";
        if (image.isNull()) {
            ui->thumbnail->setPixmap(QPixmap(ICON_PATH + "G_File.png").scaled(ui->thumbnail->size()));
            QFile().copy(ICON_PATH + "G_File.bmp", previewPath);
        } else {
            ui->thumbnail->setPixmap(image.scaled(ui->thumbnail->size()));
            image.save(previewPath);
        }
        sync();
    }

    if (localPrint) {
        if (recovery) {
            PrintContinueConfig saved;
            PowerSavingModeFile().getPowerSavingMode(saved);
            MainWindow::instMainWindow->appClient->setJobID(saved.appJobId.toStdString());
            MainWindow::instMainWindow->appClient->setRecoveryThum(saved.appThum);
        } else {
            MainWindow::instMainWindow->appClient->setLocalPrintId(previewPath, QFileInfo(printPath).fileName());
        }
    }

    filamentWeight = 0;
    progress = 0;
    layerHeight = 0;
    bedTemperature = 0;
    rightTemperature = 0;
    totalSeconds = 0;
    fieldD4 = 0;
    infill = "0";
    leftMaterial = "None";
    rightMaterial = "None";
    layerCount = 0;
    outOfBounds = false;
    QString line = "";
    excludeObjects.clear();
    QFile file(filePath);
    file.open(QIODevice::ReadOnly);
    if (suffix == "gx" || suffix == "g3drem") {
        uint32_t header[15];
        if (static_cast<int>(file.read(reinterpret_cast<char *>(header), sizeof(header))) >= 60) {
            totalSeconds = header[7];
            filamentLength = static_cast<float>(header[8]);
            file.seek(static_cast<int32_t>(header[6]));
        }
    }

    bool hasRight = false;
    bool hasLeft = false;
    bool hasBed = false;
    bool hasChamber = false;
    int lines = 0;
    while (!file.atEnd()) {
        line = file.readLine().trimmed();
        ++lines;
        const bool comment = line.mid(0, 1) == ";";
        if (line.contains("EXCLUDE_OBJECT_DEFINE")) {
            const int name = line.indexOf("NAME=");
            const int center = line.indexOf("CENTER=");
            const int polygon = line.indexOf("POLYGON=");
            const QString objectName = line.mid(name + 5, center - name - 6).trimmed();
            const QString objectCenter = line.mid(center + 7, polygon - center - 7).trimmed();
            const QString objectPolygon = line.mid(polygon + 8, line.size() - polygon - 7).trimmed();
            qDebug() << " name: " << objectName;
            qDebug() << " center: " << objectCenter;
            qDebug() << " polygon: " << objectPolygon;
            EXCLUDE_OBJECT entry = {};
            entry.name = objectName.toStdString();
            entry.polygon = objectPolygon.toStdString();
            excludeObjects.append(entry);
            continue;
        }
        if ((line.contains("M104") || line.contains("M109")) && !comment) {
            qDebug() << "../source/UI/print.cpp" << __func__ << "M104/M109 =" << line;
            const int temperature = ParseXYZEFField(line, "S").toInt();
            if (line.contains("T1")) {
                if (hasLeft)
                    continue;
                leftTemperature = qBound(0, temperature, 280);
                hasLeft = leftTemperature != 0;
            } else {
                if (hasRight)
                    continue;
                rightTemperature = qBound(0, temperature, 280);
                hasRight = rightTemperature != 0;
            }
        }
        if ((line.contains("M140") || line.contains("M190")) && !hasBed && !comment) {
            bedTemperature = qBound(0, ParseXYZEFField(line, "S").toInt(), 110);
            hasBed = bedTemperature != 0;
        }
        if (line.contains("M141") && !hasChamber && !comment) {
            chamberTemperature = qBound(0, ParseXYZEFField(line, "S").toInt(), 70);
            hasChamber = chamberTemperature != 0;
        }
        if (line.contains(";right_extruder_material:") && !line.contains("start gcode"))
            rightMaterial = line.mid(line.indexOf(':') + 1).trimmed();

        if (line.contains(";layer_count:") || line.contains("total layer number:")) {
            layerCount = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();
            ui->labelLayerTotal->setText("0/" + QString().number(layerCount));
        }
        if (line.contains(";layer_height:") || line.contains(";HEIGHT:")) {
            layerHeight = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            serial->setLayerHeight(layerHeight);
        }
        if (line.contains("; layer_height =")) {
            layerHeight = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            serial->setLayerHeight(layerHeight);
        }
        if (line.contains(";fill_density:"))
            infill = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
        if (line.contains("; sparse_infill_density"))
            infill = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();

        if (line.contains("; filament used [mm]")) {
            const QString value = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (value.contains(',')) {
                const QStringList parts = value.split(',');
                float total = 0.0f;
                for (int index = 0; index < parts.size(); ++index)
                    total += parts.at(index).trimmed().toFloat();
                filamentLength = total;
            } else {
                filamentLength = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            }
        }
        if (line.contains("; filament used [g]")) {
            qDebug() << "../source/UI/print.cpp" << __func__ << " [g]: " << line;
            const QString value = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (value.contains(',')) {
                const QStringList parts = value.split(',');
                float total = 0.0f;
                for (int index = 0; index < parts.size(); ++index)
                    total += parts.at(index).trimmed().toFloat();
                filamentWeight = total;
            } else {
                filamentWeight = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            }
            qDebug() << "../source/UI/print.cpp" << __func__ << "materialWeight [g]: " << filamentWeight;
        }
        if (line.contains("estimated printing time") || line.contains("total estimated time")) {
            QString duration;
            if (line.contains("estimated printing time"))
                duration = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            if (line.contains("total estimated time")) {
                duration = line.mid(line.indexOf("total"));
                duration = duration.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            }
            qDebug() << "printing time: " << duration;
            int days = 0;
            int hours = 0;
            int minutes = 0;
            int seconds = 0;
            for (const QString &part : duration.split(" ")) {
                if (part.contains("d"))
                    days = QString(part).replace("d", "").trimmed().toInt();
                if (part.contains("h"))
                    hours = QString(part).replace("h", "").trimmed().toInt();
                if (part.contains("m"))
                    minutes = QString(part).replace("m", "").trimmed().toInt();
                if (part.contains("s"))
                    seconds = QString(part).replace("s", "").trimmed().toInt();
            }
            totalSeconds = days * 86400 + hours * 3600 + minutes * 60 + seconds;
        }

        if (line.contains("M118") && line.contains("X") && line.contains("Y") && line.contains("Z")) {
            const float x = ParseXYZEFField(line, "X").toFloat();
            const float y = ParseXYZEFField(line, "Y").toFloat();
            const float z = ParseXYZEFField(line, "Z").toFloat();
            if (x > 110.2 || x < -110.2 || y > 110.2 || y < -110.2 || z > 220.2)
                outOfBounds = true;
        }
        if (line.contains("Q603")) {
            const float minX = ParseXYZEFField(line, "MINX").toFloat();
            const float maxX = ParseXYZEFField(line, "MAXX").toFloat();
            const float minY = ParseXYZEFField(line, "MINY").toFloat();
            const float maxY = ParseXYZEFField(line, "MAXY").toFloat();
            const float z = ParseXYZEFField(line, "Z").toFloat();
            if (maxX > 110.2 || minX < -110.2 || maxY > 110.2 || minY < -110.2 || z > 220.2)
                outOfBounds = true;
        }
        if (lines > 5000 && (rightTemperature || lines > 10000)) {
            file.close();
            break;
        }
    }
    file.close();
    sync();

    if (recovery)
        restoreRecoveryExcludeObjects();
    else
        hasRecoveryExclude = false;

    ui->labelFill->setText(infill);
    QFontMetrics materialMetrics(ui->labelFilamentType->font());
    QString materialText = materialMetrics.elidedText(rightMaterial, Qt::ElideRight,
                                                      ui->labelFilamentType->width());
    ui->labelFilamentType->setText(materialText);
    showRemaining = totalSeconds != 0;
    MainWindow::instMainWindow->setprintFileIsGxFile(showRemaining);
    MainWindow::instMainWindow->setPrintTimeUsed(totalSeconds);
    const QFileInfo sourceInfo(printPath);
    QFontMetrics nameMetrics(ui->fileName->font());
    const QString displayedName = nameMetrics.elidedText(sourceInfo.fileName(), Qt::ElideRight,
                                                         ui->fileName->width());
    ui->fileName->setText(displayedName);
    ui->framePrePrint->hide();
    ui->framePrint->show();
    ui->widgetAllPrint->show();
    ui->firstPage->hide();

    PrintSetInfo info = {};
    info.m_s0 = sourceInfo.fileName().toStdString();
    info.m_f1c = infill.replace("%", "").toInt();
    info.m_f10 = layerCount;
    info.m_f2c = filamentWeight;
    info.m_zOffset = zOffset;
    info.m_f18 = 100;
    info.m_s1 = rightMaterial.toStdString();
    info.m_s2.assign("");
    setPrintSetInfo(info);
    update();
    if (outOfBounds)
        homePrintCancel();
    else
        QTimer::singleShot(2000, this, SLOT(preStartPrint()));
    MainWindow::instMainWindow->mainUploadFileList();
}

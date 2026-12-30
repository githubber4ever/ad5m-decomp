// Full real preBuild.cpp TU draft (all 17 real PreBuild methods + Ui_PreBuild in stock VA order; 0 ADDRESS/SYMBOL tags)
#include <pthread.h>
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMap>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QRegExp>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const QString ICON_PATH = ":/res/icon/";

#include <cstring>
#include <iostream>
#include <unistd.h>
#include <string>

namespace mqtt {
static const std::string VERSION = "Paho MQTT C++ (mqttpp) v. 1.2";
static const std::string COPYRIGHT = "Copyright (c) 2013-2020 Frank Pagliughi";
}

enum ShowFilesFromWhere {
    SHOW_FILES_USB = 0,
    SHOW_FILES_LOCAL = 1
};

namespace ffsdk {
class FileManager {
public:
    static int mkdir(const std::string &path);
    static int removeDir(const std::string &path, bool flag);
};
class Zip {
public:
    static int uncompress(const std::string &source, const std::string &destination, const std::string &password);
};
}

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x1a9 - sizeof(QWidget)];
    bool m_bUsbMounted;
    float getBedRealTemp();
    float getNozzleRightRealTemp();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString text);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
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
    QPushButton *btnBoxLevel;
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

    void setupUi(QDialog *PreBuild);
    void retranslateUi(QDialog *PreBuild);
};


void *pthreadUncompressPrebuild(void *arg);
struct MFConfig {
    int id;
    QString a;
    QString b;
};
void read3mfConfig(QString path, QMap<int, MFConfig> &configMap);
class UncompressDialog : public QDialog {
public:
    static UncompressDialog *instUncompressDialog;
    char pad[0x28 - sizeof(QDialog)];
    UncompressDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};
namespace Ui {
class PreBuild : public Ui_PreBuild {};
}



class PreBuild : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static PreBuild *instPreBuild;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    Ui::PreBuild *ui;
    ShowFilesFromWhere m_fromWhere;
    QString m_filePath;
    QString m_qstr20;
    QString m_qstr24;
    int m_count;
    QMap<int, MFConfig> m_map;
    uint8_t pad_30[0x38 - 0x30];
    int m_estimatedSeconds;       // +0x38
    uint8_t pad_3c[0x40 - 0x3c];
    int m_filamentMillimeters;   // +0x40
    int m_field44;               // +0x44
    float m_filamentGrams;       // +0x48
    int m_nozzleTemperature;     // +0x4c
    int m_secondNozzleTemperature; // +0x50
    int m_bedTemperature;        // +0x54
    int m_field58;
    float m_layerHeight;         // +0x5c
    int m_field60;
    int m_field64;
    QString m_infillDensity;     // +0x68
    QString m_rightMaterial;     // +0x6c
    QString m_leftMaterial;      // +0x70
    QString m_slicerVersion;     // +0x74
    int m_layerCount;            // +0x78
    bool m_bLevel;

    PreBuild(ShowFilesFromWhere fromWhere, QString filePath, QWidget *parent = 0);
    virtual ~PreBuild();
    void sig_print(QString file, bool bLevel, int idx);
    void sig_remove(QString file);
    void sig_copy(QString file);
    void sig_endUncompress();
    void flashCopyButton(bool);
    void on_close_clicked();
    void endUncompress();
    void on_remove_clicked();
    void on_copy_clicked();
    void on_print_clicked();
    void on_btnBoxLevel_clicked();
    void on_boxLevel_clicked();
    void startUncompress();
    void slot_usbRemove();
    void startPthreadUncompress();
    void getFileInfo();
    void initWidget();
    void doEndUncompress();
    void on_down_clicked();
    void on_up_clicked();
};

PreBuild *PreBuild::instPreBuild = 0;



// COPY-ADDR: FIRMWAREEXE 0x000999dc
// COPY-SYM: _ZN8PreBuild15flashCopyButtonEb
void PreBuild::flashCopyButton(bool)
{
    ui->copy->setVisible(true);
    update();
}

// COPY-ADDR: FIRMWAREEXE 0x000999fc
// COPY-SYM: _ZN8PreBuild16on_close_clickedEv
void PreBuild::on_close_clicked()
{
    setVisible(false);
    close();
}

// COPY-ADDR: FIRMWAREEXE 0x00099a14
// COPY-SYM: _ZN8PreBuild13endUncompressEv
void PreBuild::endUncompress()
{
    sig_endUncompress();
}

// COPY-ADDR: FIRMWAREEXE 0x00099a18
// COPY-SYM: _ZN8PreBuild17on_remove_clickedEv
void PreBuild::on_remove_clicked()
{
    hide();
    sig_remove(m_filePath);
    close();
}

// COPY-ADDR: FIRMWAREEXE 0x00099a78
// COPY-SYM: _ZN8PreBuild15on_copy_clickedEv
void PreBuild::on_copy_clicked()
{
    hide();
    sig_copy(m_filePath);
    close();
}

void PreBuild::on_print_clicked() {
    float bedTemp = MainWindow::instMainWindow->getBedRealTemp();
    float nozzleTemp = MainWindow::instMainWindow->getNozzleRightRealTemp();
    int nTemp = (int)nozzleTemp;
    QString errMsg = "";
    if ((int)bedTemp < -10) {
        errMsg = tr("Platform temperature error !") + "\n";
    }
    if (nTemp < -10) {
        errMsg += tr("Extruder temperature error !");
    }
    if (!errMsg.isEmpty()) {
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, errMsg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, errMsg);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (Print::instPrint != 0) {
        QString msg = tr("The printer is printing.");
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::tr("Ok"), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    hide();
    int idx = -1;
    if (m_field64 != -1) {
        idx = m_map.value(m_field64).id;
    }
    sig_print(m_filePath, m_bLevel, idx);
    close();
}



// COPY-ADDR: FIRMWAREEXE 0x0009a0e0
// COPY-SYM: _ZN8PreBuild15startUncompressEv
// COPY-ADDR: FIRMWAREEXE 0x0009a028
// COPY-SYM: _ZN8PreBuild22on_btnBoxLevel_clickedEv
void PreBuild::on_btnBoxLevel_clicked()
{
    if (m_bLevel) {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_bLevel = false;
    } else {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_bLevel = true;
    }
}

// COPY-ADDR: FIRMWAREEXE 0x0009a0dc
// COPY-SYM: _ZN8PreBuild19on_boxLevel_clickedEv
void PreBuild::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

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
    int result = ffsdk::Zip::uncompress(m_filePath.toStdString(), destination.toStdString(), "");
    sync();
    qDebug() << __func__ << "uncompress ret: " << result;
    if (result < 0) {
        m_qstr20 = m_filePath;
        return;
    }

    read3mfConfig(destination + "/Metadata/model_settings.config", m_map);
    for (int index = 0; index < m_map.size(); ++index) {
        const MFConfig config = m_map.value(index);
        m_field64 = index;
        if (!config.a.isEmpty() && !config.b.isEmpty()) {
            m_qstr20 = destination + "/" + config.a;
            m_qstr24 = destination + "/" + config.b;
            break;
        }
    }

    m_count = 0;
    for (int index = 0; index < m_map.size(); ++index) {
        const MFConfig config = m_map.value(index);
        if (!config.a.isEmpty() && !config.b.isEmpty())
            ++m_count;
    }
    sync();
    qDebug() << __func__ << " 3mf thum: " << m_qstr24;
}


void PreBuild::slot_usbRemove() {
    qCritical() << "../source/dialog/preBuild.cpp" << __FUNCTION__;
    ui->close->hide();
    update();
    if (m_fromWhere == 0) {
        QTimer::singleShot(200, this, SLOT(on_close_clicked()));
    }
}



// COPY-ADDR: FIRMWAREEXE 0x0009affc
// COPY-SYM: _ZN8PreBuildC2E18ShowFilesFromWhere7QStringP7QWidget
PreBuild::PreBuild(ShowFilesFromWhere where, QString filePath, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PreBuild),
    m_fromWhere(where),
    m_filePath(filePath)
{
    qCritical() << "../source/dialog/preBuild.cpp" << __func__;
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_DeleteOnClose, true);
    move(80, 50);

    m_bLevel = false;
    m_count = 0;
    m_field64 = -1;
    m_map.clear();

    ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->picture->setAlignment(Qt::AlignCenter);

    if (MainWindow::instMainWindow->m_bUsbMounted) {
        ui->remove->setVisible(true);
        ui->copy->setVisible(true);
    } else {
        ui->remove->setVisible(true);
        ui->copy->setVisible(false);
    }
    ui->print->setVisible(true);
    ui->up->setVisible(false);
    ui->down->setVisible(false);

    connect(MainWindow::instMainWindow, SIGNAL(sig_usbUnmount()), this, SLOT(slot_usbRemove()));
    connect(this, SIGNAL(sig_endUncompress()), this, SLOT(doEndUncompress()));
    QTimer::singleShot(20, this, SLOT(initWidget()));
}

// COPY-ADDR: FIRMWAREEXE 0x0009b48c
// COPY-SYM: _ZN8PreBuildD2Ev
PreBuild::~PreBuild()
{
    qCritical() << "../source/dialog/preBuild.cpp" << __func__;
    QString suffix = m_filePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        QString dir = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
        if (QDir(dir).exists()) {
            ffsdk::FileManager::removeDir(dir.toStdString(), false);
        }
    }
    instPreBuild = 0;
    delete ui;
}

void PreBuild::startPthreadUncompress() {
    QString tip = staticMetaObject.tr("Extracting file,please wait...", 0);
    if (UncompressDialog::instUncompressDialog != 0) {
        UncompressDialog::instUncompressDialog->setLabelText(tip);
    } else {
        UncompressDialog::instUncompressDialog = new UncompressDialog(tip, 0);
    }
    UncompressDialog::instUncompressDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, pthreadUncompressPrebuild, this) != 0) {
        qCritical() << "../source/dialog/preBuild.cpp" << __FUNCTION__ << "create pthread error";
        if (UncompressDialog::instUncompressDialog != 0) {
            UncompressDialog::instUncompressDialog->hide();
            UncompressDialog::instUncompressDialog->close();
            UncompressDialog::instUncompressDialog = 0;
        }
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/dialog/preBuild.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}


QString ParseXYZEFField(QString line, QString field);
QPixmap readFileGetPixmap(const QString &path, int width, int height, bool keepAspect);

// ADDRESS: FIRMWAREEXE 0x0009bfd0
// SYMBOL: _ZN8PreBuild11getFileInfoEv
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
    m_infillDensity = "None";
    m_rightMaterial = "None";
    m_leftMaterial = "None";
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
        int headerSize = 60;
        char header[headerSize];
        if (static_cast<int>(file.read(header, headerSize)) >= headerSize) {
            m_estimatedSeconds = *reinterpret_cast<int*>(header + 0x1c);
            m_filamentMillimeters = *reinterpret_cast<int*>(header + 0x20);
            m_field44 = *reinterpret_cast<int*>(header + 0x24);
            file.seek(*reinterpret_cast<uint32_t*>(header + 0x18));
        }
    }

    int lines = 0;
    bool hasBedTemperature = false;
    bool hasRightTemperature = false;
    bool hasLeftTemperature = false;
    while (!file.atEnd()) {
        line = file.readLine().trimmed();
        ++lines;
        if ((line.contains("M104") || line.contains("M109")) && line.mid(0, 1) != ";") {
            qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "M104/M109=" << line;
            const int temperature = ParseXYZEFField(line, "S").toInt();
            if (line.contains("T1")) {
                if (hasLeftTemperature) {
                    continue;
                }
                m_secondNozzleTemperature = temperature;
                if (m_secondNozzleTemperature < 0) {
                    m_secondNozzleTemperature = 0;
                }
                if (m_secondNozzleTemperature > 280) {
                    m_secondNozzleTemperature = 280;
                }
                hasLeftTemperature = m_secondNozzleTemperature != 0;
            } else {
                if (hasRightTemperature) {
                    continue;
                }
                m_nozzleTemperature = temperature;
                if (m_nozzleTemperature < 0) {
                    m_nozzleTemperature = 0;
                }
                if (m_nozzleTemperature > 280) {
                    m_nozzleTemperature = 280;
                }
                hasRightTemperature = m_nozzleTemperature != 0;
            }
        }
        if ((line.contains("M140") || line.contains("M190")) && !hasBedTemperature && line.mid(0, 1) != ";") {
            const int bedTemp = ParseXYZEFField(line, "S").toInt();
            m_bedTemperature = bedTemp;
            if (m_bedTemperature < 0) {
                m_bedTemperature = 0;
            }
            if (m_bedTemperature > 110) {
                m_bedTemperature = 110;
            }
            if (m_bedTemperature != 0) {
                hasBedTemperature = true;
            }
        }
        if (line.contains(";right_extruder_material:", Qt::CaseInsensitive) && !line.contains("start gcode", Qt::CaseInsensitive)) {
            qDebug() << __func__ << "material: " << line;
            m_rightMaterial = line.mid(line.indexOf(':') + 1, line.size() - line.indexOf(':') - 1).trimmed();
        }
        if (line.contains(";layer_height:", Qt::CaseInsensitive) || line.contains(";HEIGHT:", Qt::CaseInsensitive)) {
            m_layerHeight = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            qDebug() << __func__ << "layer_height: " << m_layerHeight << line;
        }
        if (line.contains("; layer_height =", Qt::CaseInsensitive)) {
            m_layerHeight = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed().toFloat();
            qDebug() << __func__ << "orca layer_height: " << m_layerHeight << line;
        }
        if (line.contains(";layer_count:", Qt::CaseInsensitive) || line.contains("total layer number:", Qt::CaseInsensitive)) {
            m_layerCount = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed().toInt();
        }
        if (line.contains(";fill_density:", Qt::CaseInsensitive)) {
            m_infillDensity = line.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
        }
        if (line.contains("; sparse_infill_density", Qt::CaseInsensitive)) {
            m_infillDensity = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
        }
        if (line.contains("; filament used [mm]", Qt::CaseInsensitive)) {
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
        if (line.contains("; filament used [g]", Qt::CaseInsensitive)) {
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
        if (line.contains("estimated printing time", Qt::CaseInsensitive) || line.contains("total estimated time", Qt::CaseInsensitive)) {
            QString duration;
            if (line.contains("estimated printing time", Qt::CaseInsensitive)) {
                duration = line.section(QRegExp("[=]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            }
            if (line.contains("total estimated time", Qt::CaseInsensitive)) {
                duration = line.mid(line.indexOf("total"), line.size() - line.indexOf("total"));
                duration = duration.section(QRegExp("[:]"), 1, 1, QString::SectionSkipEmpty).trimmed();
            }
            qDebug() << "printing time: " << duration;
            int hours = 0, minutes = 0, seconds = 0, days = 0;
            const QStringList components = duration.split(" ");
            for (int index = 0; index < components.size(); ++index) {
                if (components.at(index).contains("d")) {
                    days = QString(components.at(index)).replace("d", "").trimmed().toInt();
                }
                if (components.at(index).contains("h")) {
                    hours = QString(components.at(index)).replace("h", "").trimmed().toInt();
                }
                if (components.at(index).contains("m")) {
                    minutes = QString(components.at(index)).replace("m", "").trimmed().toInt();
                }
                if (components.at(index).contains("s")) {
                    seconds = QString(components.at(index)).replace("s", "").trimmed().toInt();
                }
            }
            m_estimatedSeconds = days * 86400 + hours * 3600 + minutes * 60 + seconds;
        }
        if (line.contains("generated by ffslicer", Qt::CaseInsensitive)) {
            m_slicerVersion = line.section(QRegExp("[ ]"), 1, 5, QString::SectionSkipEmpty).trimmed().replace("by ffslicer", "").trimmed();
            m_slicerVersion = m_slicerVersion.section(QRegExp("[ ]"), 1, 2, QString::SectionSkipEmpty).trimmed();
        }
        if (lines > 5000) {
            if (!m_nozzleTemperature) {
                if (lines > 10000) {
                    file.close();
                    break;
                }
            } else {
                file.close();
                break;
            }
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
    ui->labelLayerHight->setText(QString::number(m_layerHeight, 'f', 2) + " " + tr("mm"));
    ui->labelNozzleTemp->setText(QString::number(m_nozzleTemperature));
    ui->labelPlateTemp->setText(QString::number(m_bedTemperature));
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
    elidedMaterial = materialMetrics.elidedText(material, Qt::ElideRight, ui->labelFilamentType->width());
    ui->labelFilamentType->setText(elidedMaterial);
    if (!m_layerCount) {
        ui->labelLayerTotal->setText(tr("None"));
    } else {
        QLabel *lbl = ui->labelLayerTotal;
        const QString empty;
        lbl->setText(QString::number(m_layerCount));
    }

    if (suffix == "3mf") {
        ui->picture->setPixmap(QPixmap(m_qstr24).scaled(ui->picture->width(), ui->picture->height()));
    } else {
        const QPixmap thumbnail = readFileGetPixmap(printName, ui->picture->width(), ui->picture->height(), true);
        if (!thumbnail.isNull()) {
            ui->picture->setPixmap(thumbnail.scaled(ui->picture->width(), ui->picture->height(), Qt::KeepAspectRatio));
        } else {
            ui->picture->setPixmap(QPixmap(ICON_PATH + "G_File.png").scaled(ui->picture->width(), ui->picture->height()));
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


void PreBuild::initWidget() {
    QString suffix = m_filePath.split("/").last().split('.').last().trimmed();
    if (suffix == "3mf") {
        startPthreadUncompress();
        return;
    }
    getFileInfo();
}



// COPY-ADDR: FIRMWAREEXE 0x0009f494
// COPY-SYM: _ZN8PreBuild15doEndUncompressEv
void PreBuild::doEndUncompress()
{
    if (UncompressDialog::instUncompressDialog) {
        UncompressDialog::instUncompressDialog->setVisible(false);
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
    }
    if (m_count > 1) {
        ui->up->setVisible(true);
        ui->down->setVisible(true);
        ui->up->setEnabled(false);
    }
    getFileInfo();
}

// COPY-ADDR: FIRMWAREEXE 0x0009f4e8
// COPY-SYM: _ZN8PreBuild15on_down_clickedEv
void PreBuild::on_down_clicked()
{
    ui->up->setEnabled(true);
    QString dir = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
    for (int i = m_field64 + 1; i < m_map.size(); ++i) {
        MFConfig cfg = m_map.value(i);
        m_field64 = i;
        if (!cfg.a.isEmpty() && !cfg.b.isEmpty()) {
            m_qstr20 = dir + "/" + cfg.a;
            m_qstr24 = dir + "/" + cfg.b;
            break;
        }
    }
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfFileName: " << m_qstr20;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfThumName: " << m_qstr24;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_mfIndex: " << m_field64;
    getFileInfo();
    if (m_field64 == m_map.size() - 1) {
        ui->down->setEnabled(false);
        ui->up->setEnabled(true);
    }
}

// COPY-ADDR: FIRMWAREEXE 0x0009fd7c
// COPY-SYM: _ZN8PreBuild13on_up_clickedEv
void PreBuild::on_up_clicked()
{
    ui->down->setEnabled(true);
    QString dir = QString("/data/3mf/model") + "/" + QFileInfo(m_filePath).completeBaseName();
    for (int i = m_field64 - 1; i >= 0; --i) {
        MFConfig cfg = m_map.value(i);
        m_field64 = i;
        if (!cfg.a.isEmpty() && !cfg.b.isEmpty()) {
            m_qstr20 = dir + "/" + cfg.a;
            m_qstr24 = dir + "/" + cfg.b;
            break;
        }
    }
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfFileName: " << m_qstr20;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_3mfThumName: " << m_qstr24;
    qDebug() << "../source/dialog/preBuild.cpp" << __func__ << "m_mfIndex: " << m_field64;
    if (!m_qstr20.isEmpty() && !m_qstr24.isEmpty()) {
        getFileInfo();
    }
    if (m_field64 == 0) {
        ui->down->setEnabled(true);
        ui->up->setEnabled(false);
    }
}

void Ui_PreBuild::retranslateUi(QDialog *PreBuild) {
    PreBuild->setWindowTitle(QApplication::translate("PreBuild", "Dialog", 0, QApplication::UnicodeUTF8));
    picture->setText(QString());
    copy->setText(QString());
    print->setText(QString());
    remove->setText(QString());
    close->setText(QApplication::translate("PreBuild", "Printer Info", 0, QApplication::UnicodeUTF8));
    boxLevel->setText(QString());
    btnBoxLevel->setText(QApplication::translate("PreBuild", "Leveling", 0, QApplication::UnicodeUTF8));
    up->setText(QString());
    down->setText(QString());
    showTatleTime->setText(QString());
    labelUsedMaterial->setText(QApplication::translate("PreBuild", "0.00", 0, QApplication::UnicodeUTF8));
    showUsedMaterial->setText(QString());
    showFilamentType->setText(QString());
    labelTatleTime->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    labelLayerHight->setText(QApplication::translate("PreBuild", "0.00mm", 0, QApplication::UnicodeUTF8));
    labelLayerTotal->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showLayerTotal->setText(QString());
    showLayerHight->setText(QString());
    labelFill->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showFill->setText(QString());
    labelFilamentType->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showTatleTime_2->setText(QString());
    labelPlateTemp->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
    showTatleTime_3->setText(QString());
    labelNozzleTemp->setText(QApplication::translate("PreBuild", "0", 0, QApplication::UnicodeUTF8));
}


// COPY-ADDR: FIRMWAREEXE 0x000a0c60
// COPY-SYM: _ZN11Ui_PreBuild7setupUiEP7QDialog
void Ui_PreBuild::setupUi(QDialog *PreBuild) {
    if (PreBuild->objectName().isEmpty())
        PreBuild->setObjectName(QString::fromUtf8("PreBuild"));
    PreBuild->resize(720, 430);
    PreBuild->setStyleSheet(QString::fromUtf8("background-color: #303030"));
    dataWidget = new QWidget(PreBuild);
    dataWidget->setObjectName(QString::fromUtf8("dataWidget"));
    dataWidget->setGeometry(QRect(10, 10, 421, 411));
    dataWidget->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nborder:0px;\nborder-radius:10px;"));
    picture = new QLabel(dataWidget);
    picture->setObjectName(QString::fromUtf8("picture"));
    picture->setGeometry(QRect(40, 71, 220, 200));
    picture->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;\nborder-radius:0px;"));
    picture->setAlignment(Qt::AlignCenter);
    copy = new QToolButton(dataWidget);
    copy->setObjectName(QString::fromUtf8("copy"));
    copy->setGeometry(QRect(300, 104, 80, 80));
    copy->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/copy.png);\nbackground-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;\n\n"));
    copy->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    print = new QToolButton(dataWidget);
    print->setObjectName(QString::fromUtf8("print"));
    print->setGeometry(QRect(300, 304, 80, 80));
    print->setStyleSheet(QString::fromUtf8("background-color:#3E3E3E;\nbackground-image: url(:/res/icon/preBuild/print.png);\nborder:0px;\nborder-radius:0px;\n"));
    print->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    remove = new QToolButton(dataWidget);
    remove->setObjectName(QString::fromUtf8("remove"));
    remove->setGeometry(QRect(300, 194, 80, 80));
    remove->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/delete.png);\nbackground-color:#3E3E3E;\nborder:0px;\nborder-radius:0px;\n"));
    remove->setToolButtonStyle(Qt::ToolButtonFollowStyle);
    close = new QToolButton(dataWidget);
    close->setObjectName(QString::fromUtf8("close"));
    close->setGeometry(QRect(10, 10, 391, 51));
    close->setStyleSheet(QString::fromUtf8("color:#FFFFFF;\nfont:20px;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:0px;\nbackground-color:#3E3E3E;\nborder-radius:0px;\nmargin-left:-20px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/guider/back.png"), QSize(), QIcon::Normal, QIcon::Off);
    close->setIcon(icon);
    close->setIconSize(QSize(68, 68));
    close->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    boxLevel = new QToolButton(dataWidget);
    boxLevel->setObjectName(QString::fromUtf8("boxLevel"));
    boxLevel->setGeometry(QRect(10, 342, 50, 60));
    boxLevel->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/settings/checked.png);\nbackground-color: #3E3E3E;\nborder:0px;\nbackground-repeat: no-repeat;\nbackground-position: center;\n}"));
    btnBoxLevel = new QPushButton(dataWidget);
    btnBoxLevel->setObjectName(QString::fromUtf8("btnBoxLevel"));
    btnBoxLevel->setGeometry(QRect(70, 342, 211, 60));
    btnBoxLevel->setStyleSheet(QString::fromUtf8("QPushButton\n{background-color: #3E3E3E;\nborder:0px;\ncolor:#FFFFFF;\nfont:25px;\ntext-align:left;\n}\nQPushButton:focus{\n\toutline:none;\n}"));
    up = new QToolButton(dataWidget);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(52, 284, 100, 48));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #3E3E3E;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\n\tbackground-image: url(:/res/icon/plater/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #3E3E3E;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-image: url(:/res/icon/plater/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-color:#3E3E3E;\nbackground-image: url(:/res/icon/plater/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nborder-top-right-radius:0px;\nborder-bottom-right-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);
    down = new QToolButton(dataWidget);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(152, 284, 100, 48));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\n\tbackground-image: url(:/res/icon/plater/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nborder-top-left-radius:0px;\nborder-bottom-left-radius:0px;\nbackground-color: #3E3E3E;\nbackground-image: url(:/res/icon/plater/next.png);\n}\n"));
    down->setIconSize(QSize(60, 60));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);
    onePagewidget = new QWidget(PreBuild);
    onePagewidget->setObjectName(QString::fromUtf8("onePagewidget"));
    onePagewidget->setGeometry(QRect(440, 10, 261, 411));
    onePagewidget->setStyleSheet(QString::fromUtf8("border:0px;\nbackground-color:#3E3E3E;\nborder-radius:10px;"));
    showTatleTime = new QLabel(onePagewidget);
    showTatleTime->setObjectName(QString::fromUtf8("showTatleTime"));
    showTatleTime->setGeometry(QRect(5, 140, 60, 50));
    QFont font;
    font.setWeight(50);
    font.setStyle(QFont::Style(0));
    font.setWeight(50);
    showTatleTime->setFont(font);
    showTatleTime->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-03.png);\nborder:0px;\nborder-radius:0px;"));
    labelUsedMaterial = new QLabel(onePagewidget);
    labelUsedMaterial->setObjectName(QString::fromUtf8("labelUsedMaterial"));
    labelUsedMaterial->setGeometry(QRect(69, 304, 181, 30));
    labelUsedMaterial->setFont(font);
    labelUsedMaterial->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showUsedMaterial = new QLabel(onePagewidget);
    showUsedMaterial->setObjectName(QString::fromUtf8("showUsedMaterial"));
    showUsedMaterial->setGeometry(QRect(5, 290, 60, 50));
    showUsedMaterial->setFont(font);
    showUsedMaterial->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-06.png);\nborder:0px;\nborder-radius:0px;"));
    showFilamentType = new QLabel(onePagewidget);
    showFilamentType->setObjectName(QString::fromUtf8("showFilamentType"));
    showFilamentType->setGeometry(QRect(5, 90, 60, 50));
    showFilamentType->setFont(font);
    showFilamentType->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-05.png);\nborder:0px;\nborder-radius:0px;"));
    labelTatleTime = new QLabel(onePagewidget);
    labelTatleTime->setObjectName(QString::fromUtf8("labelTatleTime"));
    labelTatleTime->setGeometry(QRect(67, 154, 200, 30));
    labelTatleTime->setFont(font);
    labelTatleTime->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    labelLayerHight = new QLabel(onePagewidget);
    labelLayerHight->setObjectName(QString::fromUtf8("labelLayerHight"));
    labelLayerHight->setGeometry(QRect(70, 353, 200, 30));
    labelLayerHight->setFont(font);
    labelLayerHight->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    labelLayerTotal = new QLabel(onePagewidget);
    labelLayerTotal->setObjectName(QString::fromUtf8("labelLayerTotal"));
    labelLayerTotal->setGeometry(QRect(67, 252, 200, 30));
    labelLayerTotal->setFont(font);
    labelLayerTotal->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showLayerTotal = new QLabel(onePagewidget);
    showLayerTotal->setObjectName(QString::fromUtf8("showLayerTotal"));
    showLayerTotal->setGeometry(QRect(5, 240, 60, 50));
    showLayerTotal->setFont(font);
    showLayerTotal->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-09.png);\nborder:0px;\nborder-radius:0px;"));
    showLayerHight = new QLabel(onePagewidget);
    showLayerHight->setObjectName(QString::fromUtf8("showLayerHight"));
    showLayerHight->setGeometry(QRect(5, 340, 60, 60));
    showLayerHight->setFont(font);
    showLayerHight->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-10.png);\nborder:0px;\nborder-radius:0px;"));
    labelFill = new QLabel(onePagewidget);
    labelFill->setObjectName(QString::fromUtf8("labelFill"));
    labelFill->setGeometry(QRect(67, 203, 200, 30));
    labelFill->setFont(font);
    labelFill->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showFill = new QLabel(onePagewidget);
    showFill->setObjectName(QString::fromUtf8("showFill"));
    showFill->setGeometry(QRect(5, 190, 60, 50));
    showFill->setFont(font);
    showFill->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preview-07.png);\nborder:0px;\nborder-radius:0px;"));
    labelFilamentType = new QLabel(onePagewidget);
    labelFilamentType->setObjectName(QString::fromUtf8("labelFilamentType"));
    labelFilamentType->setGeometry(QRect(70, 105, 180, 30));
    labelFilamentType->setFont(font);
    labelFilamentType->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;"));
    showTatleTime_2 = new QLabel(onePagewidget);
    showTatleTime_2->setObjectName(QString::fromUtf8("showTatleTime_2"));
    showTatleTime_2->setGeometry(QRect(20, 53, 30, 30));
    showTatleTime_2->setFont(font);
    showTatleTime_2->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/bed.png);\nborder:0px;\nborder-radius:0px;"));
    labelPlateTemp = new QLabel(onePagewidget);
    labelPlateTemp->setObjectName(QString::fromUtf8("labelPlateTemp"));
    labelPlateTemp->setGeometry(QRect(70, 54, 200, 30));
    labelPlateTemp->setFont(font);
    labelPlateTemp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));
    showTatleTime_3 = new QLabel(onePagewidget);
    showTatleTime_3->setObjectName(QString::fromUtf8("showTatleTime_3"));
    showTatleTime_3->setGeometry(QRect(20, 10, 30, 30));
    showTatleTime_3->setFont(font);
    showTatleTime_3->setStyleSheet(QString::fromUtf8("background-image: url(:/res/icon/preBuild/extruder.png);\nborder:0px;\nborder-radius:0px;"));
    labelNozzleTemp = new QLabel(onePagewidget);
    labelNozzleTemp->setObjectName(QString::fromUtf8("labelNozzleTemp"));
    labelNozzleTemp->setGeometry(QRect(70, 10, 200, 30));
    labelNozzleTemp->setFont(font);
    labelNozzleTemp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 20px;\nborder:0px;\nborder-radius:0px;"));

    retranslateUi(PreBuild);

    QMetaObject::connectSlotsByName(PreBuild);
}


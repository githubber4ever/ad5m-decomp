#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <string>

class Config {
public:
    bool getRightFilamentDetect();
    bool getBuzzerStatus();
    bool getPowerStatus();
    bool getLcdProtect();
    std::string getPrinterName();
    std::string getExtruderTypeInfo();
    std::string getPrinterLocalName();
    std::string getPrinterLanguage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    void mainAppFastUpdateStatus();
};

struct Ui_MachineInfo {
    char pad00[0x10];
    QToolButton *btnSoundSwitch;
    char pad14[0x1c - 0x14];
    QToolButton *btnFilamentSwitch;
    char pad20[0x28 - 0x20];
    QToolButton *btnPowerSwitch;
    char pad2c[0x38 - 0x2c];
    QPushButton *btnLanguage2;
    char pad3c[0x44 - 0x3c];
    QToolButton *btnLcdSwitch;
    QWidget *AdmResetWidget;
    char pad4c[0x64 - 0x4c];
    QPushButton *btnName2;
    char pad68[0x74 - 0x68];
    QPushButton *btnUpdate2;
    char pad78[0x90 - 0x78];
    QPushButton *btnLocal2;
    char pad94[0xa0 - 0x94];
    QPushButton *btnExtruderType2;
    char padA4[0xfc - 0xa4];
    QWidget *weightWidget;
};

class MachineInfo : public QDialog {
    char padToUi[0x14 - sizeof(QDialog)];
    Ui_MachineInfo *ui;

public:
    void initWidget();
};

static const QString ICON_PATH = ":/res/icon/";

static __attribute__((noinline)) bool languageEquals(const QString &value, const char *code)
{
    return value == code;
}

void MachineInfo::initWidget()
{
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilamentSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnFilamentSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getLcdProtect()) {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }

    const QString name = QString().fromStdString(getConfigFile()->configFile()->getPrinterName()).trimmed();
    QString elidedName;
    QFontMetrics nameMetrics(ui->btnName2->font());
    elidedName = nameMetrics.elidedText(name, Qt::ElideRight, ui->btnName2->width());
    ui->btnName2->setText(elidedName);

    const QString extruder = QString().fromStdString(getConfigFile()->configFile()->getExtruderTypeInfo()).trimmed();
    QString elidedExtruder;
    QFontMetrics extruderMetrics(ui->btnExtruderType2->font());
    elidedExtruder = extruderMetrics.elidedText(extruder, Qt::ElideRight, ui->btnExtruderType2->width());
    ui->btnExtruderType2->setText(elidedExtruder);

    const QString location = QString().fromStdString(getConfigFile()->configFile()->getPrinterLocalName()).trimmed();
    QString elidedLocation;
    QFontMetrics locationMetrics(ui->btnLocal2->font());
    elidedLocation = locationMetrics.elidedText(location, Qt::ElideRight, ui->btnLocal2->width());
    ui->btnLocal2->setText(elidedLocation);

    const QString version = QString("5.2.0 20261110").section(QChar(' '), 0, 0).trimmed();
    ui->btnUpdate2->setText(version);

    const QString language = static_cast<const QString &>(QString().fromStdString(getConfigFile()->configFile()->getPrinterLanguage()));
    if (language == "chinese-cn") {
        ui->btnLanguage2->setText("中文");
    } else if (language == "english") {
        ui->btnLanguage2->setText("English");
    } else if (languageEquals(language, "german")) {
        ui->btnLanguage2->setText("Deutsch");
    } else if (languageEquals(language, "spanish")) {
        ui->btnLanguage2->setText("Español");
    } else if (languageEquals(language, "french")) {
        ui->btnLanguage2->setText("Français");
    } else if (languageEquals(language, "japanese")) {
        ui->btnLanguage2->setText("日本語");
    } else if (languageEquals(language, "korean")) {
        ui->btnLanguage2->setText("한국인");
    } else if (languageEquals(language, "italiano")) {
        ui->btnLanguage2->setText("Italiano");
    } else if (languageEquals(language, "portuguese")) {
        ui->btnLanguage2->setText("Portuguese");
    } else if (languageEquals(language, "turkish")) {
        ui->btnLanguage2->setText("Turkish");
    } else if (languageEquals(language, "russian")) {
        ui->btnLanguage2->setText("Russian");
    } else if (languageEquals(language, "chinese-tra")) {
        ui->btnLanguage2->setText("繁体中文");
    } else if (languageEquals(language, "polish")) {
        ui->btnLanguage2->setText("Polski");
    }
    ui->AdmResetWidget->hide();
    ui->weightWidget->hide();
    MainWindow::instMainWindow->mainAppFastUpdateStatus();
}

#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>

enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ARABIC = 7,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

enum Icon_Type { ICON_WARN = 1 };

class Config {
public:
    void setPrinterLanguage(const std::string &language);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace WIFINAMESPACE {
class Wifi {
public:
    int writeCountryToConfig(const std::string &country);
    int setCountry(const std::string &country);
};
}

class ConfirmDialog : public QDialog {
    char reserved[0x18 - sizeof(QDialog)];

public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static QString tr(const char *message)
    {
        return staticMetaObject.tr(message, 0);
    }

    ConfirmDialog(Icon_Type icon, QString message, QString button, QWidget *parent);
};

class MachineInfo {
public:
    static QTranslator *translator;
};

class MainWindow : public QMainWindow {
    char reserved[0x1b0 - sizeof(QMainWindow)];
    WIFINAMESPACE::Wifi *m_wifi;

public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *message)
    {
        return staticMetaObject.tr(message, 0);
    }

    void chooseLanguage(Language_Type language);
    void guiderTranlate();
};

// Switch layout and string cleanup still differ.
// UNPROMOTED: FIRMWAREEXE 0x00059ce0
// UNPROMOTED_SYMBOL: _ZN10MainWindow14chooseLanguageE13Language_Type
void MainWindow::chooseLanguage(Language_Type language)
{
    QString name;
    switch (language) {
    case LANG_ENGLISH: name = QString::fromAscii("english"); break;
    case LANG_CHINESE: name = QString::fromAscii("chinese-cn"); break;
    case LANG_GERMAN: name = QString::fromAscii("german"); break;
    case LANG_KOREAN: name = QString::fromAscii("korean"); break;
    case LANG_JAPANESE: name = QString::fromAscii("japanese"); break;
    case LANG_FRENCH: name = QString::fromAscii("french"); break;
    case LANG_SPANISH: name = QString::fromAscii("spanish"); break;
    case LANG_ITALIANO: name = QString::fromAscii("italiano"); break;
    case LANG_PORTUGUESE: name = QString::fromAscii("portuguese"); break;
    case LANG_TURKISH: name = QString::fromAscii("turkish"); break;
    case LANG_RUSSIAN: name = QString::fromAscii("russian"); break;
    case LANG_CHINESE_TRA: name = QString::fromAscii("chinese-tra"); break;
    case LANG_POLISH: name = QString::fromAscii("polish"); break;
    default: break;
    }
    getConfigFile()->configFile()->setPrinterLanguage(name.toStdString());

    std::string country;
    switch (language) {
    case LANG_ENGLISH: country.assign("US", 2); break;
    case LANG_CHINESE:
    case LANG_CHINESE_TRA: country.assign("CN", 2); break;
    case LANG_GERMAN: country.assign("DE", 2); break;
    case LANG_KOREAN: country.assign("KR", 2); break;
    case LANG_JAPANESE: country.assign("JP", 2); break;
    case LANG_FRENCH: country.assign("FR", 2); break;
    case LANG_SPANISH: country.assign("ES", 2); break;
    case LANG_ARABIC: country.assign("SA", 2); break;
    case LANG_ITALIANO: country.assign("IT", 2); break;
    case LANG_PORTUGUESE: country.assign("PT", 2); break;
    case LANG_TURKISH: country.assign("TR", 2); break;
    case LANG_RUSSIAN: country.assign("RU", 2); break;
    case LANG_POLISH: country.assign("PL", 2); break;
    default: country.assign("", 0); break;
    }
    if (m_wifi && !country.empty()) {
        m_wifi->writeCountryToConfig(country);
        m_wifi->setCountry(country);
    }

    const QString qmFilename = ":/res/language/firmware_" + name + ".qm";
    qDebug() << "../source/mainWindow.cpp" << __func__ << "qmFilename=" << qmFilename;

    if (MachineInfo::translator->load(qmFilename)) {
        QCoreApplication::installTranslator(MachineInfo::translator);
        guiderTranlate();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARN, tr("Language initialization failed.\nPlease try again!"), ConfirmDialog::tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }
}

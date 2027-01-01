#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>

#include "classes/MachineInfo.h"

static const char *__attribute__((used)) s_rodata_anchor_mi_lang() { return __func__; }

enum Icon_Type {
    ICON_WARNING = 1,
};

class ConfirmDialog : public QDialog {
    char reserved[0x18 - sizeof(QDialog)];

public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static QString tr(const char *message) { return staticMetaObject.tr(message, nullptr); }
    ConfirmDialog(Icon_Type icon, QString text, QString btnText, QWidget *parent = 0);
};

class Config {
public:
    void setPrinterLanguage(const std::string &lang);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Language : public QDialog {
public:
    static Language *instLanguage;
};

// Draft for 0x001a0960 (_ZN11MachineInfo14chooseLanguageE13Language_Type)
void MachineInfo::chooseLanguage(Language_Type type)
{
    QString lang;
    switch (type) {
    case LANG_ENGLISH:
        lang = "english";
        break;
    case LANG_CHINESE:
        lang = "chinese-cn";
        break;
    case LANG_GERMAN:
        lang = "german";
        break;
    case LANG_KOREAN:
        lang = "korean";
        break;
    case LANG_JAPANESE:
        lang = "japanese";
        break;
    case LANG_FRENCH:
        lang = "french";
        break;
    case LANG_SPANISH:
        lang = "spanish";
        break;
    case LANG_ITALIANO:
        lang = "italiano";
        break;
    case LANG_PORTUGUESE:
        lang = "portuguese";
        break;
    case LANG_TURKISH:
        lang = "turkish";
        break;
    case LANG_RUSSIAN:
        lang = "russian";
        break;
    case LANG_CHINESE_TRA:
        lang = "chinese-tra";
        break;
    case LANG_POLISH:
        lang = "polish";
        break;
    default:
        break;
    }

    getConfigFile()->configFile()->setPrinterLanguage(lang.toStdString());
    QString qmFilename = ":/res/language/firmware_" + lang + ".qm";
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "qmFilename=" << qmFilename;

    if (translator->load(qmFilename)) {
        QCoreApplication::installTranslator(translator);
        translationLabel();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            ICON_WARNING,
            MachineInfo::tr("Language initialization failed.\nPlease try again!"),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->setVisible(true);
    }

    disconnect(Language::instLanguage,
               SIGNAL(confirmLanguage(Language_Type)),
               this,
               SLOT(chooseLanguage(Language_Type)));
    initWidget();
}

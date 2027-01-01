#include <QtCore/QString>
#include <QtGui/QMainWindow>
#include <QtGui/QToolButton>

#include <cstdint>
#include <string>

bool qStringComparisonHelper(const QString &text, const char *ascii);

class Config {
public:
    std::string getPrinterLanguage();
};
class GetConfigFile {
public:
    Config *configFile();
};
GetConfigFile *getConfigFile();

namespace Ui {
class MainWindow {
public:
    uint8_t pad00[0x10];
    QToolButton *btnChinese;    // +0x10
    QToolButton *btnEnglish;    // +0x14
    QToolButton *btnJapanese;   // +0x18
    QToolButton *btnGerman;     // +0x1c
    QToolButton *btnFrence;     // +0x20
    QToolButton *btnSpanish;    // +0x24
    QToolButton *btnKorean;     // +0x28
    QToolButton *btnItaliano;   // +0x2c
    QToolButton *btnPortuguese; // +0x30
    QToolButton *btnTurkish;    // +0x34
    QToolButton *btnRussian;    // +0x38
    QToolButton *btnChineseTra; // +0x3c
    QToolButton *btnPolish;     // +0x40
};
} // namespace Ui

class MainWindow : public QMainWindow {
public:
    uint8_t pad00[0x198 - sizeof(QMainWindow)];
    Ui::MainWindow *ui; // +0x198

    void guiderInitLanguage();
};

// Draft for 0x00046658 (_ZN10MainWindow18guiderInitLanguageEv)
void MainWindow::guiderInitLanguage()
{
    const QString language = static_cast<const QString &>(
        QString().fromStdString(getConfigFile()->configFile()->getPrinterLanguage()));
    if (language == "chinese-cn") {
        ui->btnChinese->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "english") {
        ui->btnEnglish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "german") {
        ui->btnGerman->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "spanish") {
        ui->btnSpanish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "french") {
        ui->btnFrence->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "japanese")) {
        ui->btnJapanese->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (language == "korean") {
        ui->btnKorean->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "italiano")) {
        ui->btnItaliano->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "portuguese")) {
        ui->btnPortuguese->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "turkish")) {
        ui->btnTurkish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "russian")) {
        ui->btnRussian->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "chinese-tra")) {
        ui->btnChineseTra->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    } else if (qStringComparisonHelper(language, "polish")) {
        ui->btnPolish->setStyleSheet(
            "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    }
}

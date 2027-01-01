// Draft for 0x002407c8 _ZN14GuiderQrencode12showUserThumEb (3,226 B)
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtGui/QImage>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_guider_qr_rodata_anchor() { return __func__; }

class Config {
public:
    std::string getUserImage();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class Ui_GuiderQrencode {
public:
    QWidget *qrcodeWidget;
    QLabel *qrcodeTip;
    QWidget *widget;
    QLabel *labelQrencode;
    QWidget *refresh;
    QWidget *noNetworkWidget;
    QLabel *noNetwork;
    QWidget *accountWidget;
    QLabel *accountIcon;
    QLabel *accountName;
};

class GuiderQrencode : public QWidget {
public:
    Ui_GuiderQrencode *ui;

    void showAccountPage();
    QImage convertToGrayImage(const QImage &img);
    void showUserThum(bool isConnect);
};

extern template QList<QString>::~QList();

void GuiderQrencode::showUserThum(bool isConnect) {
    qCritical() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__ << isConnect;
    showAccountPage();
    std::string userImage = getConfigFile()->configFile()->getUserImage();
    qDebug() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__
             << QString().fromStdString(userImage);
    std::string fileName = QString().fromStdString(userImage).split("/").last().toStdString();
    qDebug() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__
             << "thum: " << QString().fromStdString(fileName);
    QString path = QString("/root/") + QString().fromStdString(fileName);
    ui->accountIcon->setAlignment(Qt::AlignCenter);
    if (!QPixmap(path).isNull()) {
        qDebug() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__
                 << "path thum: " << path;
        if (isConnect) {
            QPixmap pix(path);
            ui->accountIcon->setPixmap(pix.scaled(ui->accountIcon->size(),
                                                  Qt::KeepAspectRatio,
                                                  Qt::SmoothTransformation));
        } else {
            QPixmap pix(path);
            QImage gray = convertToGrayImage(pix.toImage());
            ui->accountIcon->setPixmap(QPixmap::fromImage(gray).scaled(ui->accountIcon->size(),
                                                                       Qt::KeepAspectRatio,
                                                                       Qt::SmoothTransformation));
        }
    }
}

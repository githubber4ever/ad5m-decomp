#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPushButton>
#include <QtGui/QTableWidget>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

class Ui_NetworkWifi {
public:
    QWidget *heatWidget;     // +0x00
    QLabel *label_2;         // +0x04
    QTableWidget *tableWidget; // +0x08
    QLabel *chooseTip;       // +0x0c
    QLabel *showIp;          // +0x10
    QWidget *widgetPage;     // +0x14
    QToolButton *labelPage;  // +0x18
    QToolButton *up;         // +0x1c
    QToolButton *down;       // +0x20
    QToolButton *switchWifi; // +0x24
    QLabel *label;           // +0x28
    QPushButton *title;      // +0x2c

    void setupUi(QDialog *NetworkWifi);
    void retranslateUi(QDialog *NetworkWifi);
};

// Draft for 0x000e3acc (_ZN14Ui_NetworkWifi7setupUiEP7QDialog)
void Ui_NetworkWifi::setupUi(QDialog *NetworkWifi)
{
    if (NetworkWifi->objectName().isEmpty())
        NetworkWifi->setObjectName(QString::fromUtf8("NetworkWifi"));
    NetworkWifi->resize(800, 480);
    NetworkWifi->setStyleSheet(QString::fromUtf8("background-color: #303030;"));

    heatWidget = new QWidget(NetworkWifi);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(0, 60, 800, 420));
    heatWidget->setStyleSheet(QString::fromUtf8(""));

    label_2 = new QLabel(heatWidget);
    label_2->setObjectName(QString::fromUtf8("label_2"));
    label_2->setGeometry(QRect(20, 10, 400, 30));
    label_2->setStyleSheet(QString::fromUtf8(""));
    label_2->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);

    tableWidget = new QTableWidget(heatWidget);
    tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
    tableWidget->setGeometry(QRect(20, 50, 760, 280));
    tableWidget->setStyleSheet(QString::fromUtf8(""));
    tableWidget->setIconSize(QSize(40, 40));

    chooseTip = new QLabel(heatWidget);
    chooseTip->setObjectName(QString::fromUtf8("chooseTip"));
    chooseTip->setGeometry(QRect(20, 340, 300, 30));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(48, 48, 48, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    chooseTip->setPalette(palette);
    QFont font;
    font.setBold(false);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    chooseTip->setFont(font);
    chooseTip->setStyleSheet(QString::fromUtf8(""));

    showIp = new QLabel(heatWidget);
    showIp->setObjectName(QString::fromUtf8("showIp"));
    showIp->setGeometry(QRect(20, 380, 300, 30));
    QPalette palette1;
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    showIp->setPalette(palette1);
    showIp->setFont(font);
    showIp->setStyleSheet(QString::fromUtf8(""));

    widgetPage = new QWidget(heatWidget);
    widgetPage->setObjectName(QString::fromUtf8("widgetPage"));
    widgetPage->setGeometry(QRect(500, 340, 280, 60));
    widgetPage->setStyleSheet(QString::fromUtf8("background-color: #303030;"));

    labelPage = new QToolButton(widgetPage);
    labelPage->setObjectName(QString::fromUtf8("labelPage"));
    labelPage->setGeometry(QRect(90, 0, 100, 60));
    labelPage->setStyleSheet(QString::fromUtf8(""));
    labelPage->setIconSize(QSize(40, 40));
    labelPage->setToolButtonStyle(Qt::ToolButtonTextOnly);

    up = new QToolButton(heatWidget);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(500, 340, 60, 60));
    up->setStyleSheet(QString::fromUtf8(""));
    up->setIconSize(QSize(40, 40));
    up->setToolButtonStyle(Qt::ToolButtonIconOnly);

    down = new QToolButton(heatWidget);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(700, 340, 60, 60));
    down->setStyleSheet(QString::fromUtf8(""));
    down->setIconSize(QSize(40, 40));
    down->setToolButtonStyle(Qt::ToolButtonIconOnly);

    switchWifi = new QToolButton(heatWidget);
    switchWifi->setObjectName(QString::fromUtf8("switchWifi"));
    switchWifi->setGeometry(QRect(700, 10, 80, 30));
    switchWifi->setStyleSheet(QString::fromUtf8(""));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchWifi->setIcon(icon);
    switchWifi->setIconSize(QSize(60, 30));

    label = new QLabel(NetworkWifi);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(0, 0, 800, 60));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));

    title = new QPushButton(NetworkWifi);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 150, 40));
    title->setStyleSheet(QString::fromUtf8(""));
    title->setIconSize(QSize(30, 30));

    label_2->raise();
    tableWidget->raise();
    chooseTip->raise();
    showIp->raise();
    widgetPage->raise();
    up->raise();
    down->raise();
    switchWifi->raise();

    retranslateUi(NetworkWifi);

    QMetaObject::connectSlotsByName(NetworkWifi);
}

void Ui_NetworkWifi::retranslateUi(QDialog *NetworkWifi)
{
    NetworkWifi->setWindowTitle(QCoreApplication::translate("NetworkWifi", "Dialog", 0, QApplication::UnicodeUTF8));
    label_2->setText(QCoreApplication::translate("NetworkWifi", "No connect wifi", 0, QApplication::UnicodeUTF8));
    chooseTip->setText(QCoreApplication::translate("NetworkWifi", "Select a network", 0, QApplication::UnicodeUTF8));
    showIp->setText(QCoreApplication::translate("NetworkWifi", "Ip: 10.33.23.222", 0, QApplication::UnicodeUTF8));
    labelPage->setText(QCoreApplication::translate("NetworkWifi", "1 / 1", 0, QApplication::UnicodeUTF8));
    up->setText(QString());
    down->setText(QString());
    switchWifi->setText(QString());
    label->setText(QString());
    title->setText(QCoreApplication::translate("NetworkWifi", "WiFi", 0, QApplication::UnicodeUTF8));
}

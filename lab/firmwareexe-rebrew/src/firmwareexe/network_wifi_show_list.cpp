// Draft for 0x000dec6c (_ZN11NetworkWifi8showListEv)

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QTableWidget>
#include <QtGui/QTableWidgetItem>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include <cstdint>

static const QString ICON_PATH = ":/res/icon/";

namespace WIFINAMESPACE {
enum WifiSignalLevel {
    SIGNAL_LEVEL_0 = 0,
    SIGNAL_LEVEL_1 = 1,
    SIGNAL_LEVEL_2 = 2,
    SIGNAL_LEVEL_3 = 3
};

enum WifiLockFlag {
    LOCK_FLAG_0 = 0,
    LOCK_FLAG_1 = 1
};

enum WI_FI_key_mgmt {
    KEY_MGMT_0 = 0,
    KEY_MGMT_2 = 2
};

class WifiInfo {
public:
    QString ssid() const;
    QString connect() const;
    WifiLockFlag locked() const;
    WifiSignalLevel signalLevel() const;
    WI_FI_key_mgmt wifiMgmt() const;
};
}

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
};

struct WifiListUi {
    uint8_t pad00[8];
    QTableWidget *tableWidget;
    uint8_t pad0c[0x18 - 0x0c];
    QToolButton *labelPage;
};

class NetworkWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *text) { return staticMetaObject.tr(text, 0); }

    WifiListUi *ui;
    uint8_t pad18[4];
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c;
    QTableWidgetItem *m_curItem;
    uint8_t pad24[0x6c - 0x24];
    bool m_flag6c;
    uint8_t pad6d[0x70 - 0x6d];
    int m_curPage;
    uint8_t pad74[0x7c - 0x74];
    int m_pageCount;
    WIFINAMESPACE::WifiInfo *m_otherWifiInfo;

    void showList();
};

static const char *__attribute__((used)) s_rodata_anchor_sl() { return __func__; }

void NetworkWifi::showList()
{
    qCritical() << "../source/UI/networkWifi.cpp" << __func__ << "size=" << m_wifiInfoList1c.size();
    for (int row = 0; row < m_wifiInfoList1c.size(); ++row) {
        if (m_wifiInfoList1c.at(row) == m_otherWifiInfo)
            qDebug() << __func__ << 763 << " [DEBUG] button at row=" << row;
    }
    qDebug() << __func__ << 766 << " [DEBUG] curPage=" << m_curPage
             << " pageCount=" << m_pageCount << " showListSize=" << m_wifiInfoList1c.size();

    m_flag6c = true;
    m_curItem = 0;
    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(m_wifiInfoList1c.size());
    for (int row = 0; row < m_wifiInfoList1c.size(); ++row) {
        qDebug() << "../source/UI/networkWifi.cpp" << __func__ << m_wifiInfoList1c.at(row)->ssid()
                 << "is locked: " << m_wifiInfoList1c.at(row)->locked()
                 << " level:" << m_wifiInfoList1c.at(row)->signalLevel()
                 << m_wifiInfoList1c.at(row)->wifiMgmt();
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(" "));
        ui->tableWidget->setRowHeight(row, 45);
        if (m_wifiInfoList1c.at(row) == m_otherWifiInfo) {
            ui->tableWidget->setItem(row, 1, new QTableWidgetItem(" "));
            const QString title = tr("Add another network");
            const int width = qMax(10, ui->tableWidget->columnWidth(2) - 10);
            QTableWidgetItem *item = new QTableWidgetItem(
                QFontMetrics(ui->tableWidget->font()).elidedText(title, Qt::ElideRight, width));
            item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            ui->tableWidget->setItem(row, 2, item);
            const QString morePath = QString(ICON_PATH).append("info/more.png");
            ui->tableWidget->setItem(row, 3, new QTableWidgetItem(
                QIcon(morePath), QString(static_cast<const char *>(nullptr))));
            continue;
        }

        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(m_wifiInfoList1c.at(row)->ssid()));
        if (row == 0 && m_wifiInfoList1c.at(0)->connect() == "connected" && MainWindow::instMainWindow->getNetworkConnectStatus()) {
            ui->tableWidget->setItem(0, 3, new QTableWidgetItem(QIcon(ICON_PATH + "network/choose_c.png"), QString(static_cast<const char *>(nullptr))));
        } else {
            ui->tableWidget->setItem(row, 3, new QTableWidgetItem(" "));
        }

        switch (m_wifiInfoList1c.at(row)->locked()) {
        case WIFINAMESPACE::LOCK_FLAG_0:
            switch (m_wifiInfoList1c.at(row)->signalLevel()) {
            case 0:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_1.png"), QString(static_cast<const char *>(nullptr))));
                break;
            case 1:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_2.png"), QString(static_cast<const char *>(nullptr))));
                break;
            case 2:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_3.png"), QString(static_cast<const char *>(nullptr))));
                break;
            case 3:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_4.png"), QString(static_cast<const char *>(nullptr))));
                break;
            }
            break;
        case WIFINAMESPACE::LOCK_FLAG_1:
            switch (m_wifiInfoList1c.at(row)->signalLevel()) {
            case 0:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_key_1.png"), QString(static_cast<const char *>(nullptr))));
                break;
            case 1:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_key_2.png"), QString(static_cast<const char *>(nullptr))));
                break;
            case 2:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_key_3.png"), QString(static_cast<const char *>(nullptr))));
                break;
            case 3:
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(
                    QIcon(ICON_PATH + "network/wifi_dbm_key_4.png"), QString(static_cast<const char *>(nullptr))));
                break;
            }
            break;
        }
    }

    ui->labelPage->setText(QString::number(m_curPage + 1) + "/" + QString::number(m_pageCount));
    m_flag6c = true;
    qCritical() << "../source/UI/networkWifi.cpp" << __func__ << " end";
    m_curItem = 0;
    qCritical() << "../source/UI/networkWifi.cpp" << __func__ << " end after";
}

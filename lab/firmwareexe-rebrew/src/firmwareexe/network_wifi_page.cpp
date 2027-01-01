#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>

namespace WIFINAMESPACE {
class WifiInfo;
}

using WifiInfoList = QList<WIFINAMESPACE::WifiInfo *>;

extern "C" void clearWifiInfoList(WifiInfoList *) __asm__("_ZN5QListIPN13WIFINAMESPACE8WifiInfoEE5clearEv");
extern "C" void appendWifiInfo(WifiInfoList *, WIFINAMESPACE::WifiInfo *const &)
    __asm__("_ZN5QListIPN13WIFINAMESPACE8WifiInfoEE6appendERKS2_");

class QTableWidgetItem;

struct WifiPageUi {
    unsigned char reserved[0x1c];
    QToolButton *up;
    QToolButton *down;
};

class NetworkWifi : public QDialog {
    WifiPageUi *ui;
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList18;
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c;
    QTableWidgetItem *m_curItem;
    unsigned char reserved24[0x6c - 0x24];
    bool m_flag6c;
    unsigned char reserved6d[7];
    int m_perPage;
    int m_wifiListSize;
    int m_pageCount;
    WIFINAMESPACE::WifiInfo *m_otherWifiInfo;

public:
    void getShowList(int page);
};

void NetworkWifi::getShowList(int page)
{
    qCritical() << "../source/UI/networkWifi.cpp" << __func__;
    m_flag6c = true;
    m_curItem = nullptr;
    clearWifiInfoList(&m_wifiInfoList1c);

    qCritical() << "../source/UI/networkWifi.cpp" << __func__ << " WIFI item count per page: " << m_perPage;
    m_wifiListSize = m_wifiInfoList18.size();
    int lastPage = m_wifiListSize / m_perPage;
    m_pageCount = lastPage + 1;
    const int start = page * m_perPage;
    const int count = qMin(m_perPage, m_wifiListSize - start);
    if (count > 0) {
        int i = start;
        do {
            appendWifiInfo(&m_wifiInfoList1c, m_wifiInfoList18.at(i));
        } while (++i != start + count);
        lastPage = m_wifiListSize / m_perPage;
    }
    if (page == lastPage)
        appendWifiInfo(&m_wifiInfoList1c, m_otherWifiInfo);

    qDebug() << __func__ << 252 << " [DEBUG] page=" << page
             << " wifiListSize=" << m_wifiListSize << " perPage=" << m_perPage
             << " pageCount=" << m_pageCount << " showListSize=" << m_wifiInfoList1c.size()
             << " writenWifiNum=" << count
             << " hasBtn=" << (!m_wifiInfoList1c.isEmpty() && m_wifiInfoList1c.last() == m_otherWifiInfo);

    if (page > 0)
        ui->up->setEnabled(true);
    else
        ui->up->setEnabled(false);
    ui->down->setEnabled(page < m_pageCount - 1);
    m_flag6c = true;
    m_curItem = nullptr;
}

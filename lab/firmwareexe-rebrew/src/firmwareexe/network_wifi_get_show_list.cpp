// Draft for 0x000ddaac (_ZN11NetworkWifi11getShowListEi)

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>

namespace WIFINAMESPACE {
class WifiInfo;
}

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

static const char *__attribute__((used)) s_rodata_anchor_gsl() {
    return __func__;
}

void NetworkWifi::getShowList(int page)
{
    qCritical() << "../source/UI/networkWifi.cpp" << __func__;
    m_flag6c = true;
    m_curItem = nullptr;
    m_wifiInfoList1c.clear();

    qCritical() << "../source/UI/networkWifi.cpp" << __func__ << " WIFI item count per page: " << m_perPage;
    m_wifiListSize = m_wifiInfoList18.size();
    int lastPage = m_wifiListSize / m_perPage;
    m_pageCount = lastPage + 1;
    const int start = page * m_perPage;
    const int count = qMin(m_wifiListSize - start, m_perPage);
    if (count > 0) {
        int i = start;
        do {
            m_wifiInfoList1c.append(m_wifiInfoList18.at(i));
        } while (++i != start + count);
        lastPage = m_wifiListSize / m_perPage;
    }
    if (page == lastPage)
        m_wifiInfoList1c.append(m_otherWifiInfo);

#line 252
    qDebug() << __func__ << __LINE__ << " [DEBUG] page=" << page
             << " wifiListSize=" << m_wifiListSize << " perPage=" << m_perPage
             << " pageCount=" << m_pageCount << " showListSize=" << m_wifiInfoList1c.size()
             << " writenWifiNum=" << count
             << " hasBtn=" << (!m_wifiInfoList1c.isEmpty() && m_wifiInfoList1c.last() == m_otherWifiInfo);

    if (page > 0)
        ui->up->setEnabled(true);
    else
        ui->up->setEnabled(false);
    if (page >= m_pageCount - 1)
        ui->down->setEnabled(false);
    else
        ui->down->setEnabled(true);
    m_flag6c = true;
    m_curItem = nullptr;
}

// UNPROMOTED-CTX: keep QList<WifiInfo*>::clear() out-of-line and model sibling
// QString usage in networkWifi.cpp so ipa-inline matches stock cutoff.
void _ctx_clear_wifi_list(QList<WIFINAMESPACE::WifiInfo *> &l) { l.clear(); }

void _ctx_gsl_qstr(QString &a, QString &b, QString &c)
{
    QString t1(a);
    QString t2(b);
    QString t3(c);
}

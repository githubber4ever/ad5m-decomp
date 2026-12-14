// Qt 4.8.6 moc_networkWifi.cpp — NetworkWifi::qt_static_metacall (recovered from staticMetaObject).

#include <QtCore/QObject>
#include <QtCore/QString>

class QTableWidgetItem;

class NetworkWifi : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_hideOneLableDialog() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
    void closeMovieDialog();
    void changeUIForWIFIConnected(QString ssid = "");
    void changeUIForWIFIConnectFailed(QString);
    void changeUIForWIFIDisconnect();
    void changeUIForWIFIConnecting();
    void getInitWIFIList();
    void itemClicked(QTableWidgetItem*);
    void itemDoClicked(QTableWidgetItem*);
    void itemDoubleClicked(QTableWidgetItem*);
    void on_down_pressed();
    void on_up_pressed();
    void on_switchWifi_clicked();
    void receiveData(QString);
    void closeKeyboard();
    void handleReceiveData();
    void timerOut();
    void hideOneLableDialog();
    void connectedEapWifi();
    void enableSwitch();
    void startSearchWifi();
    void getWifiScanResult(int);
};

// ADDRESS: FIRMWAREEXE 0x00269fd4
// SYMBOL: _ZN11NetworkWifi18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void NetworkWifi::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        NetworkWifi *_t = static_cast<NetworkWifi *>(_o);
        switch (_id) {
        case 0: _t->sig_hideOneLableDialog(); break;
        case 1: _t->closeMovieDialog(); break;
        case 2: _t->changeUIForWIFIConnected((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 3: _t->changeUIForWIFIConnected(); break;
        case 4: _t->changeUIForWIFIConnectFailed((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 5: _t->changeUIForWIFIDisconnect(); break;
        case 6: _t->changeUIForWIFIConnecting(); break;
        case 7: _t->getInitWIFIList(); break;
        case 8: _t->itemClicked((*reinterpret_cast< QTableWidgetItem*(*)>(_a[1]))); break;
        case 9: _t->itemDoClicked((*reinterpret_cast< QTableWidgetItem*(*)>(_a[1]))); break;
        case 10: _t->itemDoubleClicked((*reinterpret_cast< QTableWidgetItem*(*)>(_a[1]))); break;
        case 11: _t->on_down_pressed(); break;
        case 12: _t->on_up_pressed(); break;
        case 13: _t->on_switchWifi_clicked(); break;
        case 14: _t->receiveData((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 15: _t->closeKeyboard(); break;
        case 16: _t->handleReceiveData(); break;
        case 17: _t->timerOut(); break;
        case 18: _t->hideOneLableDialog(); break;
        case 19: _t->connectedEapWifi(); break;
        case 20: _t->enableSwitch(); break;
        case 21: _t->startSearchWifi(); break;
        case 22: _t->getWifiScanResult((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    }
}

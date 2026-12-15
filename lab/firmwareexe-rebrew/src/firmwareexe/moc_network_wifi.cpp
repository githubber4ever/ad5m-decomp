// TU layout (consolidation review): moc_networkWifi.cpp unit
// (-O2 -std=gnu++11 + Qt includes, class-owned TU for NetworkWifi
// moc only; VA-contiguous 0x00269fc0..0x0026a21c -- verified in
// firmwareExe .symtab (nm -S): metaObject 0x269fc0 (0x14 B),
// qt_static_metacall 0x269fd4 (0x1fe B, anchored here),
// sig_hideOneLableDialog 0x26a1d4 (0x10 B), qt_metacast 0x26a1e4
// (0x2c B), qt_metacall 0x26a210 (0x30 B)). STT_FILE
// moc_networkWifi.cpp (tu-coverage.txt 4/6 matched). The other
// four bodies stay bound in moc_meta_object.cpp (metaObject),
// moc_metacast.cpp (qt_metacast), moc_metacall.cpp (qt_metacall)
// and moc_ui_signals.cpp (sig_hideOneLableDialog): rebrew
// bindings are per-VA and rehome/rebind refuse C++ methods
// (6.154.0), and moc_metacast.cpp carries a verified
// unanchored copy of this qt_static_metacall body (0x269fd4,
// RELOC 510/510B) -- consolidating into one file would
// duplicate every VA, so the split stays. sig_* is declared
// (inline body below kept for the qt_static_metacall dispatch:
// it must emit the activate() call inline, not a call to the
// moc_ui_signals.cpp out-of-line body) -- do not move bodies
// across files without a toml-owner rebind.
// Base: QDialog, not QObject (_ZTI11NetworkWifi @0x3d94c4 base
// _ZTI7QDialog @0x6a17f0; staticMetaObject superdata
// _ZN7QDialog16staticMetaObjectE @0x6a14c8; _ZTV11NetworkWifi
// @0x3d94d0 264B). Canonical spelling per ff_batch11_print_wifi.cpp.

#include <QtCore/QObject>
#include <QtCore/QString>
#include <string>
#include <QtGui/QDialog>

class QTableWidgetItem;

class NetworkWifi : public QDialog {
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
    // Canonical non-moc decls (include/classes/NetworkWifi.h;
    // symtab @0x269628..0x2699a8): declared-only here, bodies
    // stay in app TUs; codegen-neutral for qt_static_metacall.
    void closeOneLabelDialog();
    void openOneLabelDialog(QString ssid);
    void trim(const std::string &s);
    static NetworkWifi *instNetworkWifi;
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

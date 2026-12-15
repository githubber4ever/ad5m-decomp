#ifndef REBREW_SCAFFOLD_NETWORKWIFI_H
#define REBREW_SCAFFOLD_NETWORKWIFI_H

#include <stdint.h>
#include <QtCore/QList>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QTableWidgetItem>
#include <string>

// LIBRARY audit 2026-12-15 (lane 13): NetworkWifi/Ui_NetworkWifi
// are first-party FUNCTION (stock networkwifi.cpp/ui), never
// LIBRARY; QList/QMap/QHash weak rows stay sourceless LIBRARY
// (note 'Qt 4.8.6'), std::* helpers 'libstdc++ (GCC 4.9.4)'.
// WIFINAMESPACE::Wifi/WiFiInfo element types (canonical
// ff_batch11_print_wifi.cpp: WifiInfo sizeof 0x24 -- ssid
// +0x00, password +0x04, identity +0x08, eapMethod +0x0c,
// eapPhase2 +0x10, locked +0x14, signalLevel +0x18, wifiMgmt
// +0x1c, connect +0x20; init-lists use this order). Wifi is
// pointer-only here (forward declaration); WifiInfo is a value
// member of NetworkWifi, so it is defined canonically below.
namespace WIFINAMESPACE {
class Wifi;
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };
class WifiInfo {
public:
    QString m_ssid;                   // +0x00
    QString m_password;               // +0x04
    QString m_identity;               // +0x08
    eap_method m_eapMethod;           // +0x0c
    eap_phase_authentication m_eapPhase2; // +0x10
    WifiLockFlag m_locked;            // +0x14
    WifiSignalLevel m_signalLevel;    // +0x18
    WI_FI_key_mgmt m_wifiMgmt;        // +0x1c
    QString m_connect;                // +0x20 (sizeof = 0x24)
};
} // namespace WIFINAMESPACE

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d94c4) & vtable (_ZTV @ 0x003d94d0)
class NetworkWifi : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d9068, super=QDialog)
public:
    // _ZN11NetworkWifi16staticMetaObjectE @0x003d9068, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL30qt_meta_stringdata_NetworkWifi
    // @0x003d9078 (563B), data _ZL24qt_meta_data_NetworkWifi
    // @0x003d92ac (520B: rev6, methodCount 23 = 1 signal + 22 slots), extradata
    // _ZN11NetworkWifi25staticMetaObjectExtraDataE @0x003d95d8 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN11NetworkWifi15instNetworkWifiE
    // @0x006a1e2c, 4B OBJECT GLOBAL sec26 (.bss) = NetworkWifi*
    // (.symtab-verified; zero-init, decl-only in this header).
    static NetworkWifi *instNetworkWifi;
    // Canonical layout per ff_batch11_print_wifi.cpp /
    // ff_batch8_settings_ui.cpp (sizeof 0x88). Ctor
    // _ZN11NetworkWifiC1EP7QWidget @0xdd038 evidence: new
    // Ui::NetworkWifi(0x30) @0xdd050 str [r4,#0x14] @0xdd062;
    // QStringData singleton stores +0x18/+0x1c @0xdd068/@0xdd07c
    // (kept pad: real QString here regresses hideOneLableDialog,
    // sibling-verified); m_wifiStationStatusCache +0x24 =
    // Config::getWifiStationStatus() widened bool->int (ctor
    // stores, sibling); QList self-slot pointers
    // str.w r8(=this+0x28) [r4,#0x28]/[r4,#0x2c] @0xdd09c/
    // @0xdd0a0 + QString shared_null stores +0x34/+0x38
    // @0xdd0a4/@0xdd0b8 (scan-list head, kept pad to m_info per
    // sibling); WifiInfo C1 via add r4,#0x3c @0xdc23c;
    // QTimer new str [r4,#0x60] @0xdd380, m_wifi copy
    // str [r4,#0x64] @0xdd2b2, bool zeroes strb +0x68..+0x6c
    // @0xdd302-@0xdd342, paging ints +0x70 (0) @0xdd2ae,
    // +0x74 (6) @0xdd1dc, +0x78 (0) @0xdd2b0, +0x7c (1)
    // @0xdd2b4, m_showList null store +0x80 @0xdd2d0,
    // m_connectState 0 store +0x84 @0xdd2f8 (closeKeyboard
    // @0xdc754 zeroes it). QDialog base ends +0x14.
    // Stock Ui type is Ui_NetworkWifi (setupUi @0xe3acc; sibling
    // ff_batch11_print_wifi.cpp spells the member Ui* with widgetPage
    // at ui+0x14, ctor stores Ui* to [this+0x14] @0xdd062).
    struct Ui_NetworkWifi;
    Ui_NetworkWifi *ui;         // +0x14 (Ui_NetworkWifi*)
    // Dtor @0xe180c calls QList<WifiInfo*>D1 on this+0x18 and
    // this+0x1c (@0xe19b4/@0xe19bc); ctor cleanup likewise (dd5b8/
    // dd5c0). QListData shared_null stores +0x18/+0x1c @0xdd068/
    // @0xdd07c. (Sibling note: real QString here regresses
    // hideOneLableDialog; QList<WifiInfo*> is the dtor-evidenced
    // type.) +0x28: _List_base<wifi_ap_t>_M_clear in dtor
    // (@0xe19a8) + self-slot stores +0x28/+0x2c @0xdd09c/@0xdd0a0
    // (empty-list head); +0x34/+0x38 QString shared_null stores
    // @0xdd0a4/@0xdd0b8 (ctor cleanup QStringD1 @dd5aa/dd5a2).
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList18; // +0x18 (4B)
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c; // +0x1c (4B)
    uint8_t pad_20[4];          // +0x20 (unattested word; dtor installs
                                // no cleanup here, ctor stores nothing)
    int m_wifiStationStatusCache; // +0x24 (was m_field24; int)
    void *m_wifiApList28;       // +0x28 (std::list<wifi_ap_t> head slot)
    uint8_t pad_2c[0x34 - 0x2c]; // +0x2c (second self-slot word + gaps)
    QString m_qstr34;           // +0x34
    QString m_qstr38;           // +0x38 (-> +0x3c)
    WIFINAMESPACE::WifiInfo m_info; // +0x3c (sizeof 0x24 -> +0x60)
    QTimer *m_wifiTimer;        // +0x60
    WIFINAMESPACE::Wifi *m_wifi; // +0x64
    bool m_flag68;              // +0x68 (ctor strb-zero @0xdd302)
    bool m_flag69;              // +0x69 (ctor strb-zero @0xdd308)
    bool m_flag6a;              // +0x6a (ctor strb-zero @0xdd33a)
    bool m_flag6b;              // +0x6b (ctor strb-zero @0xdd342)
    bool m_flag6c;              // +0x6c (ctor strb-zero @0xdd2fe)
    uint8_t pad_6d[0x70 - 0x6d]; // +0x6d
    int m_curPage;              // +0x70
    int m_perPage;              // +0x74
    int m_wifiListSize;         // +0x78
    int m_pageCount;            // +0x7c
    QList<WIFINAMESPACE::WifiInfo *> m_showList; // +0x80
    int m_connectState;         // +0x84 (sizeof = 0x88)
    NetworkWifi(QWidget *parent = 0);
    virtual ~NetworkWifi();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_hideOneLableDialog();
    void closeOneLabelDialog();
    void openOneLabelDialog(QString text);
    // Qt4 slots (qt4-metaobjects.txt: NetworkWifi, 22 slots):
    // closeMovieDialog @0x000dfa5c (864 B) and the () overload of
    // changeUIForWIFIConnected below were missing from this header
    // (present in staticMetaObject + .symtab); declared, not defined
    // here (bodies unbound, remain in skeletons inventory).
    void closeMovieDialog();
    void closeKeyboard();
    void enableSwitch();
    void changeUIForWIFIConnected();
    void changeUIForWIFIConnected(QString text);
    void changeUIForWIFIConnectFailed(QString text);
    void changeUIForWIFIDisconnect();
    void changeUIForWIFIConnecting();
    void getInitWIFIList();
    void itemClicked(QTableWidgetItem *_t1);
    void itemDoClicked(QTableWidgetItem *_t1);
    void itemDoubleClicked(QTableWidgetItem *_t1);
    void on_down_pressed();
    void on_up_pressed();
    void on_switchWifi_clicked();
    void receiveData(QString text);
    void handleReceiveData();
    void timerOut();
    void hideOneLableDialog();
    void connectedEapWifi();
    void startSearchWifi();
    void getWifiScanResult(int _t1);
    // Non-void helpers (.symtab; NOT in staticMetaObject): trim()
    // returns std::string by value, takes const& (_ZN11NetworkWifi4trimERKSs
    // @0x000dc78c, RELOC in ff_batch11_print_wifi.cpp);
    // getPasswordBySSID is void(const string&, const string&)
    // (_ZN11NetworkWifi17getPasswordBySSIDERKSsS1_ @0x000dc834).
    // Declared only; getPassword body unbound.
    std::string trim(const std::string &str);
    void getPasswordBySSID(const std::string &ssid, const std::string &password);
    // Remaining non-slot helpers (.symtab; NOT in staticMetaObject):
    // void getShowList(int) @0x000ddaac, void ensureConnectedWifiListed()
    // @0x000de260, void getWIFIList() @0x000de580, void showList()
    // @0x000dec6c, void onAddOtherNetworkClicked() @0x000e0170.
    // Signatures per
    // mangled .symtab (_ZN11NetworkWifi11getShowListEi etc.);
    // getShowList(int) corroborated by ff_batch11_print_wifi.cpp
    // m_perPage/m_pageCount notes; showList() declared in
    // ff_batch11_print_wifi.cpp. Declared only; bodies unbound
    // (inventory in skeletons/networkWifi.cpp).
    void getShowList(int page);
    void ensureConnectedWifiListed();
    void getWIFIList();
    void showList();
    void onAddOtherNetworkClicked();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_hideOneLableDialog()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   closeMovieDialog()
    //   slot:   changeUIForWIFIConnected(QString)
    //   slot:   changeUIForWIFIConnected()
    //   slot:   changeUIForWIFIConnectFailed(QString)
    //   slot:   changeUIForWIFIDisconnect()
    //   slot:   changeUIForWIFIConnecting()
    //   slot:   getInitWIFIList()
    //   slot:   itemClicked(QTableWidgetItem*)
    //   slot:   itemDoClicked(QTableWidgetItem*)
    //   slot:   itemDoubleClicked(QTableWidgetItem*)
    //   slot:   on_down_pressed()
    //   slot:   on_up_pressed()
    //   slot:   on_switchWifi_clicked()
    //   slot:   receiveData(QString)
    //   slot:   closeKeyboard()
    //   slot:   handleReceiveData()
    //   slot:   timerOut()
    //   slot:   hideOneLableDialog()
    //   slot:   connectedEapWifi()
    //   slot:   enableSwitch()
    //   slot:   startSearchWifi()
    //   slot:   getWifiScanResult(int)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00269fc0: NetworkWifi::metaObject() const
    // slot[ 1] @ 0x0026a1e4: NetworkWifi::qt_metacast(char const*)
    // slot[ 2] @ 0x0026a210: NetworkWifi::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000e180c: NetworkWifi::~NetworkWifi()
    // slot[ 4] @ 0x000e1bc8: NetworkWifi::~NetworkWifi()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x00031f34: QDialog::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00031c1c: QDialog::setVisible(bool)
    // slot[14] @ 0x000305b8: QDialog::sizeHint() const
    // slot[15] @ 0x00032494: QDialog::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x00031fcc: QDialog::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0003086c: QDialog::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031b64: QDialog::closeEvent(QCloseEvent*)
    // slot[33] @ 0x0002ea5c: QDialog::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x000317fc: QDialog::showEvent(QShowEvent*)
    // slot[41] @ 0x00030460: QWidget::hideEvent(QHideEvent*)
    // slot[42] @ 0x0002e744: QWidget::qwsEvent(QWSEvent*)
    // slot[43] @ 0x0002fc78: QWidget::changeEvent(QEvent*)
    // slot[44] @ 0x00030cc0: QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // slot[45] @ 0x0002ee44: QWidget::inputMethodEvent(QInputMethodEvent*)
    // slot[46] @ 0x0002f848: QWidget::inputMethodQuery(Qt::InputMethodQuery) const
    // slot[47] @ 0x0002fff4: QWidget::focusNextPrevChild(bool)
    // slot[48] @ 0x0002eef0: QWidget::styleChange(QStyle&)
    // slot[49] @ 0x0003057c: QWidget::enabledChange(bool)
    // slot[50] @ 0x000322e4: QWidget::paletteChange(QPalette const&)
    // slot[51] @ 0x00030ac8: QWidget::fontChange(QFont const&)
    // slot[52] @ 0x0002e714: QWidget::windowActivationChange(bool)
    // slot[53] @ 0x00031838: QWidget::languageChange()
    // slot[54] @ 0x00030754: QDialog::done(int)
    // slot[55] @ 0x0002f3a8: QDialog::accept()
    // slot[56] @ 0x0002f8fc: QDialog::reject()
    // Secondary QWidget-base vtable group (offset-to-top -8,
    // RTTI _ZTI11NetworkWifi @0x3d94c4; _ZTV 264B = 8B header +
    // 57 primary + 8B secondary header + 5 entries):
    // slot[57] @ 0x000e1bc0: non-virtual thunk to NetworkWifi::~NetworkWifi() (D1)
    // slot[58] @ 0x000e1bdc: non-virtual thunk to NetworkWifi::~NetworkWifi() (D0)
    // slot[59] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[60] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[61] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI11NetworkWifi @0x003d94c4,
    // then D1 thunk _ZThn8_N11NetworkWifiD1Ev @0x000e1bc0,
    // D0 thunk _ZThn8_N11NetworkWifiD0Ev @0x000e1bdc,
    // QWidget devType/paintEngine/metric thunks
    // @0x0002e6e4/@0x0002ebb8/@0x000303e8 (not ~QWidget thunks).
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x000dc678 (24 B) _ZN11NetworkWifi19closeOneLabelDialogEv
    //   NetworkWifi::closeOneLabelDialog();
    // 0x000dc690 (192 B) _ZN11NetworkWifi18openOneLabelDialogE7QString
    //   NetworkWifi::openOneLabelDialog(QString);
    // 0x000dc750 (16 B) _ZN11NetworkWifi13closeKeyboardEv
    //   NetworkWifi::closeKeyboard();
    // 0x000dc760 (10 B) _ZN11NetworkWifi12enableSwitchEv
    //   NetworkWifi::enableSwitch();
    // 0x000dc76c (32 B) _ZN11NetworkWifi24changeUIForWIFIConnectedE7QString
    //   NetworkWifi::changeUIForWIFIConnected(QString);
    // 0x000dc78c (168 B) _ZN11NetworkWifi4trimERKSs
    //   NetworkWifi::trim(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000dc834 (2052 B) _ZN11NetworkWifi17getPasswordBySSIDERKSsS1_
    //   NetworkWifi::getPasswordBySSID(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x000dd038 (1532 B) _ZN11NetworkWifiC1EP7QWidget
    //   NetworkWifi::NetworkWifi(QWidget*);
    // 0x000dd038 (1532 B) _ZN11NetworkWifiC2EP7QWidget
    //   NetworkWifi::NetworkWifi(QWidget*);
    // 0x000dd634 (1144 B) _ZN11NetworkWifi15startSearchWifiEv
    //   NetworkWifi::startSearchWifi();
    // 0x000ddaac (1972 B) _ZN11NetworkWifi11getShowListEi
    //   NetworkWifi::getShowList(int);
    // 0x000de260 (800 B) _ZN11NetworkWifi25ensureConnectedWifiListedEv
    //   NetworkWifi::ensureConnectedWifiListed();
    // 0x000de580 (1770 B) _ZN11NetworkWifi11getWIFIListEv
    //   NetworkWifi::getWIFIList();
    // 0x000dec6c (3470 B) _ZN11NetworkWifi8showListEv
    //   NetworkWifi::showList();
    // 0x000df9fc (94 B) _ZN11NetworkWifi18hideOneLableDialogEv
    //   NetworkWifi::hideOneLableDialog();
    // 0x000dfa5c (864 B) _ZN11NetworkWifi16closeMovieDialogEv
    //   NetworkWifi::closeMovieDialog();
    // 0x000dfdbc (528 B) _ZN11NetworkWifi25changeUIForWIFIDisconnectEv
    //   NetworkWifi::changeUIForWIFIDisconnect();
    // 0x000dffcc (420 B) _ZN11NetworkWifi13on_up_pressedEv
    //   NetworkWifi::on_up_pressed();
    // 0x000e0170 (740 B) _ZN11NetworkWifi24onAddOtherNetworkClickedEv
    //   NetworkWifi::onAddOtherNetworkClicked();
    // 0x000e0454 (448 B) _ZN11NetworkWifi11receiveDataE7QString
    //   NetworkWifi::receiveData(QString);
    // 0x000e0614 (488 B) _ZN11NetworkWifi15getInitWIFIListEv
    //   NetworkWifi::getInitWIFIList();
    // 0x000e07fc (488 B) _ZN11NetworkWifi25changeUIForWIFIConnectingEv
    //   NetworkWifi::changeUIForWIFIConnecting();
    // 0x000e09e4 (42 B) _ZN11NetworkWifi16connectedEapWifiEv
    //   NetworkWifi::connectedEapWifi();
    // 0x000e0a10 (2320 B) _ZN11NetworkWifi11itemClickedEP16QTableWidgetItem
    //   NetworkWifi::itemClicked(QTableWidgetItem*);
    // 0x000e1320 (436 B) _ZN11NetworkWifi8timerOutEv
    //   NetworkWifi::timerOut();
    // 0x000e14d4 (824 B) _ZN11NetworkWifi15on_down_pressedEv
    //   NetworkWifi::on_down_pressed();
    // 0x000e180c (948 B) _ZN11NetworkWifiD2Ev
    //   NetworkWifi::~NetworkWifi();
    // 0x000e180c (948 B) _ZN11NetworkWifiD1Ev
    //   NetworkWifi::~NetworkWifi();
    // 0x000e1bc0 (8 B) _ZThn8_N11NetworkWifiD1Ev
    //   non-virtual thunk to NetworkWifi::~NetworkWifi();
    // 0x000e1bc8 (18 B) _ZN11NetworkWifiD0Ev
    //   NetworkWifi::~NetworkWifi();
    // 0x000e1bdc (8 B) _ZThn8_N11NetworkWifiD0Ev
    //   non-virtual thunk to NetworkWifi::~NetworkWifi();
    // 0x000e1be4 (1000 B) _ZN11NetworkWifi17getWifiScanResultEi
    //   NetworkWifi::getWifiScanResult(int);
    // 0x000e1fcc (1814 B) _ZN11NetworkWifi17handleReceiveDataEv
    //   NetworkWifi::handleReceiveData();
    // 0x000e26e4 (858 B) _ZN11NetworkWifi28changeUIForWIFIConnectFailedE7QString
    //   NetworkWifi::changeUIForWIFIConnectFailed(QString);
    // 0x000e2a40 (1490 B) _ZN11NetworkWifi21on_switchWifi_clickedEv
    //   NetworkWifi::on_switchWifi_clicked();
    // 0x000e3014 (1114 B) _ZN11NetworkWifi17itemDoubleClickedEP16QTableWidgetItem
    //   NetworkWifi::itemDoubleClicked(QTableWidgetItem*);
    // 0x000e3470 (1628 B) _ZN11NetworkWifi13itemDoClickedEP16QTableWidgetItem
    //   NetworkWifi::itemDoClicked(QTableWidgetItem*);
    // 0x00269fc0 (20 B) _ZNK11NetworkWifi10metaObjectEv
    //   NetworkWifi::metaObject() const;
    // 0x00269fd4 (510 B) _ZN11NetworkWifi18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   NetworkWifi::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026a1d4 (16 B) _ZN11NetworkWifi22sig_hideOneLableDialogEv
    //   NetworkWifi::sig_hideOneLableDialog();
    // 0x0026a1e4 (44 B) _ZN11NetworkWifi11qt_metacastEPKc
    //   NetworkWifi::qt_metacast(char const*);
    // 0x0026a210 (48 B) _ZN11NetworkWifi11qt_metacallEN11QMetaObject4CallEiPPv
    //   NetworkWifi::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only: LP64 hosts widen pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char NetworkWifi_ui_at_0x14[__builtin_offsetof(NetworkWifi, ui) == 0x14 ? 1 : -1];
typedef char NetworkWifi_statusCache_at_0x24[__builtin_offsetof(NetworkWifi, m_wifiStationStatusCache) == 0x24 ? 1 : -1];
typedef char NetworkWifi_info_at_0x3c[__builtin_offsetof(NetworkWifi, m_info) == 0x3c ? 1 : -1];
typedef char NetworkWifi_timer_at_0x60[__builtin_offsetof(NetworkWifi, m_wifiTimer) == 0x60 ? 1 : -1];
typedef char NetworkWifi_wifi_at_0x64[__builtin_offsetof(NetworkWifi, m_wifi) == 0x64 ? 1 : -1];
typedef char NetworkWifi_state_at_0x84[__builtin_offsetof(NetworkWifi, m_connectState) == 0x84 ? 1 : -1];
typedef char NetworkWifi_size_88[sizeof(NetworkWifi) == 0x88 ? 1 : -1];

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_NETWORKWIFI_H

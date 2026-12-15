#ifndef REBREW_SCAFFOLD_GUIDERWIFI_H
#define REBREW_SCAFFOLD_GUIDERWIFI_H

#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QTableWidget>
#include <QtGui/QToolButton>
#include <stdint.h>
#include <list>
#include <string>

namespace WIFINAMESPACE {
struct wifi_ap_t {               // sizeof 0x14 (28B list alloc = 8B node hdr + 20B payload @0xd4dfa)
    std::string ssid;            // +0x00 (4B pre-dual-ABI string; dtor @0xdb7c8 ldr [r5,#0])
    int signalStrength;          // +0x04 percent 0..100 (clamped @0xd4eb2; compare_dbm @0xdc12a ldr [node+16]=payload+4; scalar copy str [r4,#12] @0xd4e20 is payload+4: node=alloc+8, +12-8=+4)
    int frequency;               // +0x08 (toInt @0xd4cf6; scalar copy str [r4,#16] @0xd4e22 is payload+8: +16-8=+8; not destroyed)
    std::string bssid;           // +0x0c (dtor @0xdb7e0 ldr [r5,#12]; string-copy ctor @0xd4e24 dst node+20=payload+12; parseScanResults @0xd4a6c: "bssid / frequency" @0x3aae68 split of aux field -> temp [sp,0x30] via sp+0x38 copy @0xd49xx/@0xd4d66, then stored @0xd4fa4 to node+20=payload+12; debug "SSid:"@0x3aaea8 concat @0xd4f34 prints temp [sp,0x54] offset -12)
    std::string auth;            // +0x10 (" auth:" @0x3aaebc; dtor ldr [r0,#16] @0xdb7c8 destroys +16/+12/+0 only; string-copy @0xd4e30 dst node+24=payload+16)
};
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };
struct WifiInfo {                // sizeof 0x24 (canonical)
    QString m_ssid;              // +0x00
    QString m_password;          // +0x04
    QString m_identity;          // +0x08
    eap_method m_eapMethod;      // +0x0c
    eap_phase_authentication m_eapPhase2;  // +0x10
    WifiLockFlag m_locked;       // +0x14
    WifiSignalLevel m_signalLevel;  // +0x18
    WI_FI_key_mgmt m_wifiMgmt;   // +0x1c
    QString m_connect;           // +0x20
};
class Wifi;
}  // namespace WIFINAMESPACE

// TU boundary (consolidation review): types-only header, no
// ownership. Bound bodies stay in their current class-grouped TUs
// (no VA moved; rehome needs a toml rebind + destination edit out
// of scope): guiderWifi.cpp body 0x0023773c..0x0023b348 in
// printer_dialogs.cpp (tu-coverage.txt 15/38; header there banners
// the section + warns do-not-merge -O0), moc_guiderWifi.cpp (5/6,
// 54B) split by method: qt_static_metacall @0x00271890 in
// ff_batch11_dialogs.cpp, metaObject @0x0027187c in
// moc_meta_object.cpp, qt_metacast/qt_metacall in
// moc_metacast.cpp/moc_metacall.cpp (all -O2). Keep moc_*
// separated by method.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e6928, 12B OBJECT sec15
// (.rodata)) & vtable (_ZTV @ 0x003e6938, 264B OBJECT sec15 (.rodata)).
// Qt4 meta-object: staticMetaObject @0x003e64c0 (16B, sec15) =
// {super _ZN7QDialog16staticMetaObjectE, stringdata
// _ZL29qt_meta_stringdata_GuiderWifi @0x003e64d0 (555B, sec15),
// data _ZL23qt_meta_data_GuiderWifi @0x003e66fc (540B, sec15;
// rev6, methodCount 24, signalCount 1), extraData
// _ZN10GuiderWifi25staticMetaObjectExtraDataE @0x003e6a40 (8B)}.
// Layout verified with Linaro GCC 4.9.4: sizeof 0x7c, ui +0x14,
// m_apList +0x28, m_connectedSsid +0x38, m_wifiInfo +0x3c, m_wifi +0x64.
// wifi_ap_t fields corrected: was pad_04[8]/s_1@+12/s_2@+16; binary
// is ssid@0/strength(int)@4/frequency(int)@8/bssid(string)@12/auth@16,
// sizeof 0x14 (parseScanResults @0xd4a6c 28B alloc incl. 8B
// list-node header; dtor @0xdb7c8 destroys strings at +0/+12/+16
// only -- ldr [r5,#0]/[r5,#12]/[r0,#16]; scalar copies @0xd4e20/
// @0xd4e22 store [node,#12]/[node,#16], i.e. payload+4/+8).
// Canonical TUs ff_batch11_print_wifi.cpp (pad_04 kept there for
// dtor-cleanup emission) and printer_dialogs.cpp agree on these
// offsets; only the +0x08 member name/type differs
// (frequency int here, per printer_dialogs.cpp hermeneutics).
// bssid naming (2026-12-15 re-verified vs disassembly): aux token
// after freq split ("bssid / frequency" @0x3aae68, @0xd4ba8) flows
// [sp,0x30]->[sp,0x38] @0xd4d66, stored to node+20 (payload+12)
// @0xd4fa4; debug concat @0xd4f34 loads [sp,0x54]-12. Former s_1.
class GuiderWifi : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e64c0, super=QDialog)
    // .symtab: instGuiderWifi @0x6a24e4 4B .bss sec26; staticMetaObject
    // @0x3e64c0 16B .rodata sec15 (super _ZN7QDialog16staticMetaObjectE
    // @0x6a14c8 .bss sec26, in imported Qt lib); declared-only.
    static GuiderWifi *instGuiderWifi;
    static const QMetaObject staticMetaObject;
public:
    // Verified layout (canonical TUs: printer_dialogs.cpp ctor
    // @0x23a140, ff_batch8_final_o2.cpp Ui::GuiderWifi, ff_batch10
    // ui_core.cpp setupUi @0x23cc20; types-only, no ownership).
    struct Ui {
        QWidget *heatWidget;          // +0x00 objectName heatWidget
        QLabel *label_2;              // +0x04 objectName label_2
        QTableWidget *tableWidget;    // +0x08 objectName tableWidget
        QLabel *chooseTip;            // +0x0c objectName chooseTip
        QLabel *showIp;               // +0x10 objectName showIp
        QWidget *widgetPage;          // +0x14 objectName widgetPage
        QToolButton *labelPage;       // +0x18 objectName labelPage
        QToolButton *up;              // +0x1c objectName up
        QToolButton *down;            // +0x20 objectName down
        QLabel *network_wifi_icon;    // +0x24 objectName network_wifi_icon
        QToolButton *network_wifi;    // +0x28 objectName network_wifi
        QLabel *title_2;              // +0x2c objectName title_2
        QPushButton *drop;            // +0x30 objectName drop
        QToolButton *switchWifi;      // +0x34 objectName switchWifi
    };  // sizeof 0x38
    Ui *ui;                           // +0x14 new Ui in ctor
    uint8_t pad1a[0x04];              // +0x18
    uint8_t pad1b[0x0c];              // +0x1c..+0x27
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList;  // +0x28 8B to +0x30
    uint8_t pad2[0x08];               // +0x30
    QString m_connectedSsid;          // +0x38 stub QString word
    WIFINAMESPACE::WifiInfo m_wifiInfo;  // +0x3c 0x24B to +0x60
    uint8_t pad3[0x04];               // +0x60
    WIFINAMESPACE::Wifi *m_wifi;      // +0x64
    bool m_isScanning;                // +0x68
    uint8_t pad4[3];                  // +0x69
    int m_pageIndex;                  // +0x6c
    int m_pageSize;                   // +0x70 ctor str 7
    int m_showListCount;              // +0x74
    bool m_isConnecting;              // +0x78
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_hideOneLableDialog()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   closeMovieDialog()
    //   slot:   changeUIForWIFIConnected(QString)
    //   slot:   changeUIForWIFIConnected()
    //   slot:   changeUIForWIFIConnectFailed(QString)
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
    //   slot:   slot_connected()
    //   slot:   doInitWifi()
    //   slot:   on_drop_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0027187c: GuiderWifi::metaObject() const
    // slot[ 1] @ 0x00271aa4: GuiderWifi::qt_metacast(char const*)
    // slot[ 2] @ 0x00271ad0: GuiderWifi::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00238d88: GuiderWifi::~GuiderWifi()
    // slot[ 4] @ 0x00238fec: GuiderWifi::~GuiderWifi()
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
    // Secondary QPaintDevice vtable group (offset-to-top -8, for
    // the QWidget subobject at +8; _ZTV10GuiderWifi @0x003e6938
    // 264B OBJECT sec15 (.rodata) = 8B header + 57 primary +
    // 8B secondary header + 5 entries):
    // slot[57] @ 0xfffffff8: <secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e6928: _ZTI10GuiderWifi
    // slot[59] @ 0x00238fe4: non-virtual thunk to GuiderWifi::~GuiderWifi() [D1] (_ZThn8_N10GuiderWifiD1Ev)
    // slot[60] @ 0x00239000: non-virtual thunk to GuiderWifi::~GuiderWifi() [D0] (_ZThn8_N10GuiderWifiD0Ev)
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x00237600 (316 B) _ZN10GuiderWifi10doInitWifiEv
    //   GuiderWifi::doInitWifi();
    // 0x0023773c (24 B) _ZN10GuiderWifi19closeOneLabelDialogEv
    //   GuiderWifi::closeOneLabelDialog();
    // 0x00237754 (202 B) _ZN10GuiderWifi18openOneLabelDialogE7QString
    //   GuiderWifi::openOneLabelDialog(QString);
    // 0x00237820 (16 B) _ZN10GuiderWifi22endInitWiFiListAndShowEv
    //   GuiderWifi::endInitWiFiListAndShow();
    // 0x00237830 (10 B) _ZN10GuiderWifi13closeKeyboardEv
    //   GuiderWifi::closeKeyboard();
    // 0x0023783c (10 B) _ZN10GuiderWifi12enableSwitchEv
    //   GuiderWifi::enableSwitch();
    // 0x00237848 (822 B) _ZN10GuiderWifi14slot_connectedEv
    //   GuiderWifi::slot_connected();
    // 0x00237b80 (38 B) _ZN10GuiderWifi24changeUIForWIFIConnectedE7QString
    //   GuiderWifi::changeUIForWIFIConnected(QString);
    // 0x00237ba8 (68 B) _ZN10GuiderWifi15on_drop_clickedEv
    //   GuiderWifi::on_drop_clicked();
    // 0x00237bec (448 B) _ZN10GuiderWifi11receiveDataE7QString
    //   GuiderWifi::receiveData(QString);
    // 0x00237dac (488 B) _ZN10GuiderWifi15getInitWIFIListEv
    //   GuiderWifi::getInitWIFIList();
    // 0x00237f94 (488 B) _ZN10GuiderWifi25changeUIForWIFIConnectingEv
    //   GuiderWifi::changeUIForWIFIConnecting();
    // 0x0023817c (42 B) _ZN10GuiderWifi16connectedEapWifiEv
    //   GuiderWifi::connectedEapWifi();
    // 0x002381a8 (878 B) _ZN10GuiderWifi17handleReceiveDataEv
    //   GuiderWifi::handleReceiveData();
    // 0x00238518 (804 B) _ZN10GuiderWifi28changeUIForWIFIConnectFailedE7QString
    //   GuiderWifi::changeUIForWIFIConnectFailed(QString);
    // 0x0023883c (1354 B) _ZN10GuiderWifi21on_switchWifi_clickedEv
    //   GuiderWifi::on_switchWifi_clicked();
    // 0x00238d88 (604 B) _ZN10GuiderWifiD2Ev
    //   GuiderWifi::~GuiderWifi();
    // 0x00238d88 (604 B) _ZN10GuiderWifiD1Ev
    //   GuiderWifi::~GuiderWifi();
    // 0x00238fec (18 B) _ZN10GuiderWifiD0Ev
    //   GuiderWifi::~GuiderWifi();
    // 0x00238fe4 (8 B) _ZThn8_N10GuiderWifiD1Ev
    //   non-virtual thunk to GuiderWifi::~GuiderWifi();
    // 0x00239000 (8 B) _ZThn8_N10GuiderWifiD0Ev
    //   non-virtual thunk to GuiderWifi::~GuiderWifi();
    // 0x00239008 (1756 B) _ZN10GuiderWifi11itemClickedEP16QTableWidgetItem
    //   GuiderWifi::itemClicked(QTableWidgetItem*);
    // 0x002396e4 (436 B) _ZN10GuiderWifi8timerOutEv
    //   GuiderWifi::timerOut();
    // 0x00239898 (1124 B) _ZN10GuiderWifi11getShowListEi
    //   GuiderWifi::getShowList(int);
    // 0x00239cfc (1090 B) _ZN10GuiderWifi15startSearchWifiEv
    //   GuiderWifi::startSearchWifi();
    // 0x0023a140 (1380 B) _ZN10GuiderWifiC1EP7QWidget
    //   GuiderWifi::GuiderWifi(QWidget*);
    // 0x0023a140 (1380 B) _ZN10GuiderWifiC2EP7QWidget
    //   GuiderWifi::GuiderWifi(QWidget*);
    // 0x0023a6a4 (3234 B) _ZN10GuiderWifi11getWIFIListEv
    //   GuiderWifi::getWIFIList();
    // 0x0023b348 (32 B) _ZN10GuiderWifi17startInitWiFiListEv
    //   GuiderWifi::startInitWiFiList();
    // 0x0023b398 (5234 B) _ZN10GuiderWifi8showListEv
    //   GuiderWifi::showList();
    // 0x0023c80c (78 B) _ZN10GuiderWifi18hideOneLableDialogEv
    //   GuiderWifi::hideOneLableDialog();
    // 0x0023c85c (956 B) _ZN10GuiderWifi17itemDoubleClickedEP16QTableWidgetItem
    //   GuiderWifi::itemDoubleClicked(QTableWidgetItem*);
    // 0x0023cc18 (1828 B) _ZN10GuiderWifi13itemDoClickedEP16QTableWidgetItem
    //   GuiderWifi::itemDoClicked(QTableWidgetItem*);
    // 0x0023d33c (432 B) _ZN10GuiderWifi15on_down_pressedEv
    //   GuiderWifi::on_down_pressed();
    // 0x0023d4ec (420 B) _ZN10GuiderWifi13on_up_pressedEv
    //   GuiderWifi::on_up_pressed();
    // 0x0023d690 (2808 B) _ZN10GuiderWifi16closeMovieDialogEv
    //   GuiderWifi::closeMovieDialog();
    // 0x0027187c (20 B) _ZNK10GuiderWifi10metaObjectEv
    //   GuiderWifi::metaObject() const;
    // 0x00271890 (514 B) _ZN10GuiderWifi18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderWifi::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271a94 (16 B) _ZN10GuiderWifi22sig_hideOneLableDialogEv
    //   GuiderWifi::sig_hideOneLableDialog();
    // 0x00271aa4 (44 B) _ZN10GuiderWifi11qt_metacastEPKc
    //   GuiderWifi::qt_metacast(char const*);
    // 0x00271ad0 (48 B) _ZN10GuiderWifi11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderWifi::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified wifi_ap_t / GuiderWifi layout pins (ARM32, ILP32 only;
// matches parseScanResults 28B node alloc = 8B header + 0x14 payload).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char gw_assert_ap_size[(sizeof(WIFINAMESPACE::wifi_ap_t) == 0x14) ? 1 : -1];
typedef char gw_assert_ap_ssid[(offsetof(WIFINAMESPACE::wifi_ap_t, ssid) == 0x00) ? 1 : -1];
typedef char gw_assert_ap_strength[(offsetof(WIFINAMESPACE::wifi_ap_t, signalStrength) == 0x04) ? 1 : -1];
typedef char gw_assert_ap_freq[(offsetof(WIFINAMESPACE::wifi_ap_t, frequency) == 0x08) ? 1 : -1];
typedef char gw_assert_ap_bssid[(offsetof(WIFINAMESPACE::wifi_ap_t, bssid) == 0x0c) ? 1 : -1];
typedef char gw_assert_ap_auth[(offsetof(WIFINAMESPACE::wifi_ap_t, auth) == 0x10) ? 1 : -1];
typedef char gw_assert_gw_size[(sizeof(GuiderWifi) == 0x7c) ? 1 : -1];
typedef char gw_assert_gw_ui_off[(offsetof(GuiderWifi, ui) == 0x14) ? 1 : -1];
typedef char gw_assert_gw_aps[(offsetof(GuiderWifi, m_apList) == 0x28) ? 1 : -1];
typedef char gw_assert_gw_conn_ssid[(offsetof(GuiderWifi, m_connectedSsid) == 0x38) ? 1 : -1];
typedef char gw_assert_gw_wifi[(offsetof(GuiderWifi, m_wifi) == 0x64) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_GUIDERWIFI_H
// LIBRARY re-audit 2026-12-15: Qt 4.8.6 DT_NEEDED, staged headers emit no LIBRARY rows; std::string/list weak instantiations are libstdc++ candidates (toml lane), never FUNCTION here.


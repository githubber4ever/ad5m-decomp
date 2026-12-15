#ifndef REBREW_SCAFFOLD_GUIDERQRENCODE_H
#define REBREW_SCAFFOLD_GUIDERQRENCODE_H

#include <QtGui/QImage>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

// Stock Ui_GuiderQrencode::setupUi @0x242b90 (WEAK
// _ZN17Ui_GuiderQrencode7setupUiEP7QWidget) stores slots at
// +0x00 "qrcodeWidget", +0x04 "qrcodeTip", +0x08 "widget",
// +0x0c "labelQrencode", +0x10 "refresh", +0x14
// "noNetworkWidget", +0x18 "noNetwork", +0x1c "accountWidget",
// +0x20 "accountIcon", +0x24 "accountName", +0x28 "out",
// +0x2c "Next", +0x30 "title", +0x34 "drop" (objdump-verified
// 2026-12-14: per-slot str [r4,#off] + setObjectName .rodata VA +
// PLT ctor: QWidget/QLabel/QToolButton/QPushButton @+0x34);
// sizeof 0x38. The @0x3bfde0 style string belongs to +0x28 out,
// not a +0x2c slot (cf. flashforge_ui.cpp Ui_GuiderQrencode).
class QLabel;
class QPushButton;
class QToolButton;
class Ui_GuiderQrencode {
public:
    QWidget *qrcodeWidget;    // +0x00 "qrcodeWidget" (QWidgetC1)
    QLabel *qrcodeTip;        // +0x04 "qrcodeTip" (QLabelC1)
    QWidget *widget;          // +0x08 "widget" (QWidgetC1)
    QLabel *labelQrencode;    // +0x0c "labelQrencode" (QLabelC1)
    QToolButton *refresh;     // +0x10 "refresh" (QToolButtonC1)
    QWidget *noNetworkWidget; // +0x14 "noNetworkWidget" (QWidgetC1)
    QLabel *noNetwork;        // +0x18 "noNetwork" (QLabelC1)
    QWidget *accountWidget;   // +0x1c "accountWidget" (QWidgetC1)
    QLabel *accountIcon;      // +0x20 "accountIcon" (QLabelC1)
    QLabel *accountName;      // +0x24 "accountName" (QLabelC1)
    QToolButton *out;         // +0x28 "out" (QToolButtonC1)
    QToolButton *next;        // +0x2c "Next" (@0x399630 .rodata name)
    QLabel *title;            // +0x30 "title" (@0x398a84 .rodata name)
    QPushButton *drop;        // +0x34 "drop" (@0x3999d8 .rodata name)
    void setupUi(QWidget *);
};
namespace Ui {
class GuiderQrencode : public ::Ui_GuiderQrencode {};
} // namespace Ui

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e6b7c) & vtable (_ZTV @ 0x003e6b88)
class GuiderQrencode : public QWidget /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e6a48, super=QWidget)
public:
    // _ZN14GuiderQrencode16staticMetaObjectE @0x003e6a48, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QWidget16staticMetaObjectE
    // @0x006a1820 (16B sec26 .bss, Qt-core side), stringdata _ZL33qt_meta_stringdata_GuiderQrencode
    // @0x003e6a58 (109B), data _ZL27qt_meta_data_GuiderQrencode
    // @0x003e6ac8 (160B: rev6, methodCount 5 = 0 signals + 5 slots), extradata
    // _ZN14GuiderQrencode25staticMetaObjectExtraDataE @0x003e6c84 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN14GuiderQrencode18instGuiderQrencodeE
    // @0x006a24f8, 4B OBJECT GLOBAL sec26 (.bss) = GuiderQrencode*
    // (.symtab-verified; zero-init, decl-only in this header).
    static GuiderQrencode *instGuiderQrencode;
    // QWidget head ends +0x14; ctor @0x242700 news 0x38 Ui struct
    // and stores it at [this+0x14] (str r0,[r4,#20] @0x242724),
    // then setupUi(this) @0x24281c. Sole derived member
    // (ff_batch9_moc11.cpp gq_assert_ui +0x14, sizeof(GuiderQrencode)
    // is 0x18: pin below). Stock stored type is
    // ::Ui_GuiderQrencode* (nm sole setupUi
    // _ZN17Ui_GuiderQrencode7setupUiEP7QWidget @0x242b90; no
    // Ui::GuiderQrencode setupUi symbol exists) -- the
    // Ui::GuiderQrencode subclass below is the uic alias name only.
    ::Ui_GuiderQrencode *ui; // +0x14
    GuiderQrencode(QWidget *parent = 0);
    ~GuiderQrencode();
    // .symtab: base64Encode(const unsigned char*, unsigned int) @0x23fcf8
    // (_ZN14GuiderQrencode12base64EncodeEPKhj), rsaEncrypt(std::string,
    // std::string&) @0x241464 (_ZN14GuiderQrencode10rsaEncryptESsRSs),
    // convertToGrayImage(const QImage&) @0x24066c.
    QString base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len);
    // _ZN14GuiderQrencode10rsaEncryptESsRSs: std::string, std::string&.
    void rsaEncrypt(std::string, std::string &);
    QImage convertToGrayImage(const QImage &);
    void createQrencode();
    void showExistOut();
    void showUserName(bool show);
    void showUserThum(bool show);
    // No clearUserThum()/showNoNetwork() here: .symtab has no
    // _ZN14GuiderQrencode13clearUserThumEv /
    // _ZN14GuiderQrencode13showNoNetworkEv; both are QrencodeApp
    // methods (_ZN11QrencodeApp13clearUserThumEv @0x1aa808 /
    // _ZN11QrencodeApp13showNoNetworkEv @0x1aab10; cf.
    // ff_batch9_moc11.cpp, which already dropped these phantoms).
    void showAccountPage();
    void registerTimeOut();
    void on_back_clicked();
    void on_out_clicked();
    void on_Next_clicked();
    void on_drop_clicked();
    void on_refresh_clicked();
    // Qt4 moc trio (vtable slots 0-2 below; decl-only here, bodies
    // in moc TUs -- cf. Filament.h/CloudSliceProgressDialog.h).
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // Attribution (2026-12-14, re-verified 2026-12-15): GuiderQrencode::* rows are
    // first-party FUNCTION (moc-generated dispatch included), never
    // LIBRARY. createQrencode @0x241ee4 drives libqrencode 4.0.2
    // LIBRARY helpers but stays FUNCTION; convertToGrayImage
    // @0x24066c is FUNCTION (ff_batch9_utils_app.cpp anchor).
    // Qt 4.8.6 weak/template helpers emitted by includers are
    // LIBRARY candidates for match-lib only; do not anchor them here.
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_back_clicked()
    //   slot:   on_out_clicked()
    //   slot:   on_Next_clicked()
    //   slot:   on_drop_clicked()
    //   slot:   on_refresh_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271b00: GuiderQrencode::metaObject() const
    // slot[ 1] @ 0x00271b40: GuiderQrencode::qt_metacast(char const*)
    // slot[ 2] @ 0x00271b6c: GuiderQrencode::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0023f508: GuiderQrencode::~GuiderQrencode()
    // slot[ 4] @ 0x0023f6b0: GuiderQrencode::~GuiderQrencode()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00030cb4: QWidget::setVisible(bool)
    // slot[14] @ 0x0002f938: QWidget::sizeHint() const
    // slot[15] @ 0x0002f9a8: QWidget::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x0002f1f0: QWidget::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0002fb58: QWidget::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031280: QWidget::closeEvent(QCloseEvent*)
    // slot[33] @ 0x00030a98: QWidget::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x0002e8c4: QWidget::showEvent(QShowEvent*)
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
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI14GuiderQrencode @0x003e6b7c,
    // then D1 thunk _ZThn8_N14GuiderQrencodeD1Ev @0x0023f6a9,
    // D0 thunk _ZThn8_N14GuiderQrencodeD0Ev @0x0023f6c5,
    // QWidget::~QWidget thunks @0x0002e6e4/@0x0002ebb8/@0x000303e8.
    // (252B total: 2 header + 54 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x0023f328 (56 B) _ZN14GuiderQrencode15showAccountPageEv
    //   GuiderQrencode::showAccountPage();
    // 0x0023f360 (12 B) _ZN14GuiderQrencode15registerTimeOutEv
    //   GuiderQrencode::registerTimeOut();
    // 0x0023f36c (412 B) _ZN14GuiderQrencode15on_back_clickedEv
    //   GuiderQrencode::on_back_clicked();
    // 0x0023f508 (416 B) _ZN14GuiderQrencodeD2Ev
    //   GuiderQrencode::~GuiderQrencode();
    // 0x0023f508 (416 B) _ZN14GuiderQrencodeD1Ev
    //   GuiderQrencode::~GuiderQrencode();
    // 0x0023f6a8 (8 B) _ZThn8_N14GuiderQrencodeD1Ev
    //   non-virtual thunk to GuiderQrencode::~GuiderQrencode();
    // 0x0023f6b0 (18 B) _ZN14GuiderQrencodeD0Ev
    //   GuiderQrencode::~GuiderQrencode();
    // 0x0023f6c4 (8 B) _ZThn8_N14GuiderQrencodeD0Ev
    //   non-virtual thunk to GuiderQrencode::~GuiderQrencode();
    // 0x0023f6cc (460 B) _ZN14GuiderQrencode15on_drop_clickedEv
    //   GuiderQrencode::on_drop_clicked();
    // 0x0023f898 (460 B) _ZN14GuiderQrencode15on_Next_clickedEv
    //   GuiderQrencode::on_Next_clicked();
    // 0x0023fa64 (660 B) _ZN14GuiderQrencode14on_out_clickedEv
    //   GuiderQrencode::on_out_clicked();
    // 0x0023fcf8 (880 B) _ZN14GuiderQrencode12base64EncodeEPKhj
    //   GuiderQrencode::base64Encode(unsigned char const*, unsigned int);
    // 0x00240068 (1538 B) _ZN14GuiderQrencode12showUserNameEb
    //   GuiderQrencode::showUserName(bool);
    // 0x0024066c (348 B) _ZN14GuiderQrencode18convertToGrayImageERK6QImage
    //   GuiderQrencode::convertToGrayImage(QImage const&);
    // 0x002407c8 (3226 B) _ZN14GuiderQrencode12showUserThumEb
    //   GuiderQrencode::showUserThum(bool);
    // 0x00241464 (2688 B) _ZN14GuiderQrencode10rsaEncryptESsRSs
    //   GuiderQrencode::rsaEncrypt(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x00241ee4 (2074 B) _ZN14GuiderQrencode14createQrencodeEv
    //   GuiderQrencode::createQrencode();
    // 0x00242700 (732 B) _ZN14GuiderQrencodeC2EP7QWidget
    //   GuiderQrencode::GuiderQrencode(QWidget*);
    // 0x00242700 (732 B) _ZN14GuiderQrencodeC1EP7QWidget
    //   GuiderQrencode::GuiderQrencode(QWidget*);
    // 0x002429dc (408 B) _ZN14GuiderQrencode12showExistOutEv
    //   GuiderQrencode::showExistOut();
    // 0x00242b74 (28 B) _ZN14GuiderQrencode18on_refresh_clickedEv
    //   GuiderQrencode::on_refresh_clicked();
    // 0x00271b00 (20 B) _ZNK14GuiderQrencode10metaObjectEv
    //   GuiderQrencode::metaObject() const;
    // 0x00271b14 (36 B) _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   GuiderQrencode::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x00271b38 (8 B) _ZN14GuiderQrencode18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderQrencode::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271b40 (44 B) _ZN14GuiderQrencode11qt_metacastEPKc
    //   GuiderQrencode::qt_metacast(char const*);
    // 0x00271b6c (38 B) _ZN14GuiderQrencode11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderQrencode::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char guiderqrencode_assert_qwidget_end[(sizeof(QWidget) == 0x14) ? 1 : -1];
typedef char guiderqrencode_assert_ui[( __builtin_offsetof(GuiderQrencode, ui) == 0x14) ? 1 : -1];
typedef char guiderqrencode_assert_ui_size[(sizeof(Ui::GuiderQrencode) == 0x38) ? 1 : -1];
typedef char guiderqrencode_assert_size[(sizeof(GuiderQrencode) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_GUIDERQRENCODE_H

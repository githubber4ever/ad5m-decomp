#ifndef REBREW_SCAFFOLD_NETWORKETH_H
#define REBREW_SCAFFOLD_NETWORKETH_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

// Stock Ui_NetworkEth (@0x10c7a4) is a class, not Ui:: struct:
// _ZN13Ui_NetworkEth7setupUiEP7QDialog. Slots per setupUi ctor
// PLT: +0x00 heatWidget QWidget, +0x04 description QLabel,
// +0x08 title QPushButton, +0x0c label QLabel, +0x10
// connectStatus QToolButton, +0x14 switchEth QToolButton
// (ff_batch11_dialogs.cpp, identical offsets).
class QToolButton;
class Ui_NetworkEth {
public:
    QWidget *heatWidget;       // +0x00
    QLabel *description;       // +0x04
    QPushButton *title;        // +0x08
    QLabel *label;             // +0x0c
    QToolButton *connectStatus; // +0x10
    QToolButton *switchEth;     // +0x14
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003da920) & vtable (_ZTV @ 0x003da930)
class NetworkEth : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003da860, super=QDialog)
public:
    // _ZN10NetworkEth16staticMetaObjectE @0x003da860, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8 (16B sec26 .bss, Qt-core side), stringdata _ZL29qt_meta_stringdata_NetworkEth
    // @0x003da870 (60B), data _ZL23qt_meta_data_NetworkEth
    // @0x003da8ac (100B: rev6, methodCount 2 = 0 signals + 2 slots), extradata
    // _ZN10NetworkEth25staticMetaObjectExtraDataE @0x003daa38 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN10NetworkEth14instNetworkEthE
    // @0x006a2024, 4B OBJECT GLOBAL sec26 (.bss) = NetworkEth*
    // (.symtab-verified; zero-init, decl-only in this header).
    static NetworkEth *instNetworkEth;
    // QDialog head ends +0x14; ctor @0x10bfac news Ui_NetworkEth
    // -> str [this+0x14], QTimer new -> str [this+0x18]
    // (ff_batch11_dialogs.cpp NetworkEth: ui +0x14, m_timer +0x18;
    // changeConnectedStatus @0x10b9b5 hops m_timer+0x18 ->
    // Ui +0x00 heatWidget setStyleSheet). No further members.
    Ui_NetworkEth *ui; // +0x14
    QTimer *m_timer;   // +0x18
    NetworkEth(QWidget *parent = 0);
    ~NetworkEth();
    void connectedStyle(QString ip);
    void notConnectedStyle();
    void changeConnectedStatus();
    void on_switchEth_clicked();
    // Qt4 moc trio (vtable slots 0-2 below; decl-only here, bodies
    // in moc TUs -- cf. Filament.h/CloudSliceProgressDialog.h).
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // Attribution (2026-12-14, re-verified 2026-12-15): NetworkEth::* rows are first-party
    // FUNCTION (moc-generated dispatch included), never LIBRARY.
    // Qt 4.8.6 weak/template helpers emitted by includers are
    // LIBRARY candidates for match-lib only; do not anchor them here.
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   changeConnectedStatus()
    //   slot:   on_switchEth_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026ae94: NetworkEth::metaObject() const
    // slot[ 1] @ 0x0026aec0: NetworkEth::qt_metacast(char const*)
    // slot[ 2] @ 0x0026aeec: NetworkEth::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0010bdd8: NetworkEth::~NetworkEth()
    // slot[ 4] @ 0x0010bf90: NetworkEth::~NetworkEth()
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
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI10NetworkEth @0x003da920,
    // then D1 thunk _ZThn8_N10NetworkEthD1Ev @0x0010bf89,
    // D0 thunk _ZThn8_N10NetworkEthD0Ev @0x0010bfa5,
    // QWidget::~QWidget thunks @0x0002e6e4/@0x0002ebb8/@0x000303e8.
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x0010b5b4 (516 B) _ZN10NetworkEth14connectedStyleE7QString
    //   NetworkEth::connectedStyle(QString);
    // 0x0010b7b8 (444 B) _ZN10NetworkEth17notConnectedStyleEv
    //   NetworkEth::notConnectedStyle();
    // 0x0010b974 (240 B) _ZN10NetworkEth21changeConnectedStatusEv
    //   NetworkEth::changeConnectedStatus();
    // 0x0010ba64 (884 B) _ZN10NetworkEth20on_switchEth_clickedEv
    //   NetworkEth::on_switchEth_clicked();
    // 0x0010bdd8 (432 B) _ZN10NetworkEthD2Ev
    //   NetworkEth::~NetworkEth();
    // 0x0010bdd8 (432 B) _ZN10NetworkEthD1Ev
    //   NetworkEth::~NetworkEth();
    // 0x0010bf88 (8 B) _ZThn8_N10NetworkEthD1Ev
    //   non-virtual thunk to NetworkEth::~NetworkEth();
    // 0x0010bf90 (18 B) _ZN10NetworkEthD0Ev
    //   NetworkEth::~NetworkEth();
    // 0x0010bfa4 (8 B) _ZThn8_N10NetworkEthD0Ev
    //   non-virtual thunk to NetworkEth::~NetworkEth();
    // 0x0010bfac (2038 B) _ZN10NetworkEthC2EP7QWidget
    //   NetworkEth::NetworkEth(QWidget*);
    // 0x0010bfac (2038 B) _ZN10NetworkEthC1EP7QWidget
    //   NetworkEth::NetworkEth(QWidget*);
    // 0x0026ae94 (20 B) _ZNK10NetworkEth10metaObjectEv
    //   NetworkEth::metaObject() const;
    // 0x0026aea8 (16 B) _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
    //   NetworkEth::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.1];
    // 0x0026aeb8 (8 B) _ZN10NetworkEth18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   NetworkEth::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026aec0 (44 B) _ZN10NetworkEth11qt_metacastEPKc
    //   NetworkEth::qt_metacast(char const*);
    // 0x0026aeec (42 B) _ZN10NetworkEth11qt_metacallEN11QMetaObject4CallEiPPv
    //   NetworkEth::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char networketh_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char networketh_assert_ui[( __builtin_offsetof(NetworkEth, ui) == 0x14) ? 1 : -1];
typedef char networketh_assert_m_timer[( __builtin_offsetof(NetworkEth, m_timer) == 0x18) ? 1 : -1];
typedef char networketh_assert_ui_size[(sizeof(Ui_NetworkEth) == 0x18) ? 1 : -1];
typedef char networketh_assert_size[(sizeof(NetworkEth) == 0x1c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_NETWORKETH_H

#ifndef REBREW_SCAFFOLD_COMPLETEPRINTDIALOG_H
#define REBREW_SCAFFOLD_COMPLETEPRINTDIALOG_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QWidget>

// Icon_Type (ctor 2nd arg _ZN19CompletePrintDialogC1E9Icon_Type7QStringS1_P7QWidget
// @0x2356a4; enumerators canonically named in ff_batch11_dialogs.cpp).
// Icon_Type_3 evidenced: setLabelText @0x2352dc cmp r1,#3/bhi
// (cases 0..3, tbb @0x2352ea); ff_batch11_mainwindow.cpp passes
// Icon_Type_3 to ConfirmDialog::setLabelText (cmp r1,#4 @0xd02a0)
// sharing this enum. Prior 0..2 contradicted both.
// Sole derived member is `ui` below: ctor @0x2356a4 stores the
// 24B (0x18) Ui_CompletePrintDialog allocation at [this+0x14]
// (str r0,[r4,#20] @0x2356d2) and calls setupUi(this) (bl @0x2357cc);
// D1 @0x2354e0 reads ui at +0x14 (ldr r0,[r6,#20] @0x2355f0) and
// deletes it. QDialog head is 0x14 (QObject 8B + QPaintDevice
// head + data at +0x10), so ui is the first derived member; no
// pad/field beyond. Verified vs stock .text (objdump-verified
// 2026-12-14) and ff_batch9_moc02/flashforge_ui QDialog-head
// 0x14 consensus; prior +0x18 claim contradicted both stores.
// Canonical layout/dtor pattern per ff_batch11_dialogs.cpp /
// flashforge_ui.cpp CompletePrintDialog projections.
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3
};

// Stock Ui_CompletePrintDialog::setupUi @0x235b58 (WEAK
// _ZN22Ui_CompletePrintDialog7setupUiEP7QDialog) stores slots at
// +0x00 "widget" (QWidget, str [r4] @0x235c20), +0x04 "title"
// (QLabel, @0x235cc0), +0x08 "label" (QLabel, @0x235d98),
// +0x0c "icon" (QLabel, @0x235f82), +0x10 "close"
// (QToolButton, @0x236144), +0x14 "next" (QToolButton,
// @0x2361e4); objectNames are .rodata literals at those sites.
class QToolButton;
class Ui_CompletePrintDialog {
public:
    QWidget *widget;       // +0x00 "widget"
    QLabel *title;         // +0x04 "title"
    QLabel *label;         // +0x08 "label"
    QLabel *icon;          // +0x0c "icon"
    QToolButton *close;    // +0x10 "close"
    QToolButton *next;     // +0x14 "next"
    void setupUi(QDialog *);
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e61d0) & vtable (_ZTV @ 0x003e61e0)
class CompletePrintDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e60c8, super=QDialog)
public:
    // _ZN19CompletePrintDialog16staticMetaObjectE @0x003e60c8, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8 (16B sec26 .bss, Qt-core side), stringdata _ZL38qt_meta_stringdata_CompletePrintDialog
    // @0x003e60d8 (82B), data _ZL32qt_meta_data_CompletePrintDialog
    // @0x003e612c (140B: rev6, methodCount 4 = 2 signals + 2 slots), extradata
    // _ZN19CompletePrintDialog25staticMetaObjectExtraDataE @0x003e62e8 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN19CompletePrintDialog23instCompletePrintDialogE
    // @0x006a24c8, 4B OBJECT GLOBAL sec26 (.bss) = CompletePrintDialog*
    // (.symtab-verified; zero-init, decl-only in this header).
    static CompletePrintDialog *instCompletePrintDialog;
    Ui_CompletePrintDialog *ui; // +0x14 (ctor @0x2356a4 str [this,#20] @0x2356d2; sole derived member)
    CompletePrintDialog(Icon_Type type, QString title, QString text, QWidget *parent = 0);
    ~CompletePrintDialog();
    void setLabelText(Icon_Type type, QString text); // _ZN19CompletePrintDialog12setLabelTextE9Icon_Type7QString @0x2352dc
    void setStateClear();
    void on_close_clicked();
    void on_next_clicked();
    void sig_next();
    void sig_close();
    // Qt4 moc trio (vtable slots 0-2 below; decl-only here, bodies
    // in moc TUs -- cf. Filament.h/CloudSliceProgressDialog.h).
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // Attribution (2026-12-14, re-verified 2026-12-15): CompletePrintDialog::* rows are
    // first-party FUNCTION (moc-generated dispatch included), never
    // LIBRARY. Qt 4.8.6 weak/template helpers emitted by includers
    // are LIBRARY candidates for match-lib only; do not anchor them
    // here. Distinct from PrintCompleteDialog (moc_printCompleteDialog).
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_next()
    //   signal: sig_close()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()
    //   slot:   on_next_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271714: CompletePrintDialog::metaObject() const
    // slot[ 1] @ 0x00271780: CompletePrintDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x002717ac: CompletePrintDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x002354e0: CompletePrintDialog::~CompletePrintDialog()
    // slot[ 4] @ 0x00235688: CompletePrintDialog::~CompletePrintDialog()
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
    // header words 0xfffffff8, _ZTI19CompletePrintDialog @0x003e61d0,
    // then D1 thunk _ZThn8_N19CompletePrintDialogD1Ev @0x00235681,
    // D0 thunk _ZThn8_N19CompletePrintDialogD0Ev @0x0023569d,
    // QWidget::~QWidget thunks @0x0002e6e4/@0x0002ebb8/@0x000303e8.
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x002352dc (456 B) _ZN19CompletePrintDialog12setLabelTextE9Icon_Type7QString
    //   CompletePrintDialog::setLabelText(Icon_Type, QString);
    // 0x002354a4 (18 B) _ZN19CompletePrintDialog13setStateClearEv
    //   CompletePrintDialog::setStateClear();
    // 0x002354b8 (18 B) _ZN19CompletePrintDialog16on_close_clickedEv
    //   CompletePrintDialog::on_close_clicked();
    // 0x002354cc (18 B) _ZN19CompletePrintDialog15on_next_clickedEv
    //   CompletePrintDialog::on_next_clicked();
    // 0x002354e0 (416 B) _ZN19CompletePrintDialogD1Ev
    //   CompletePrintDialog::~CompletePrintDialog();
    // 0x002354e0 (416 B) _ZN19CompletePrintDialogD2Ev
    //   CompletePrintDialog::~CompletePrintDialog();
    // 0x00235680 (8 B) _ZThn8_N19CompletePrintDialogD1Ev
    //   non-virtual thunk to CompletePrintDialog::~CompletePrintDialog();
    // 0x00235688 (18 B) _ZN19CompletePrintDialogD0Ev
    //   CompletePrintDialog::~CompletePrintDialog();
    // 0x0023569c (8 B) _ZThn8_N19CompletePrintDialogD0Ev
    //   non-virtual thunk to CompletePrintDialog::~CompletePrintDialog();
    // 0x002356a4 (1202 B) _ZN19CompletePrintDialogC2E9Icon_Type7QStringS1_P7QWidget
    //   CompletePrintDialog::CompletePrintDialog(Icon_Type, QString, QString, QWidget*);
    // 0x002356a4 (1202 B) _ZN19CompletePrintDialogC1E9Icon_Type7QStringS1_P7QWidget
    //   CompletePrintDialog::CompletePrintDialog(Icon_Type, QString, QString, QWidget*);
    // 0x00271714 (20 B) _ZNK19CompletePrintDialog10metaObjectEv
    //   CompletePrintDialog::metaObject() const;
    // 0x00271728 (56 B) _ZN19CompletePrintDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   CompletePrintDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271760 (16 B) _ZN19CompletePrintDialog8sig_nextEv
    //   CompletePrintDialog::sig_next();
    // 0x00271770 (16 B) _ZN19CompletePrintDialog9sig_closeEv
    //   CompletePrintDialog::sig_close();
    // 0x00271780 (44 B) _ZN19CompletePrintDialog11qt_metacastEPKc
    //   CompletePrintDialog::qt_metacast(char const*);
    // 0x002717ac (48 B) _ZN19CompletePrintDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   CompletePrintDialog::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns (-Winvalid-offsetof);
// diagnostic pragma localizes suppression to these pins only (GCC 4.9-ok).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char completeprint_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char completeprint_assert_ui[( __builtin_offsetof(CompletePrintDialog, ui) == 0x14) ? 1 : -1];
typedef char completeprint_assert_ui_size[(sizeof(Ui_CompletePrintDialog) == 0x18) ? 1 : -1];
typedef char completeprint_assert_size[(sizeof(CompletePrintDialog) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_COMPLETEPRINTDIALOG_H

#ifndef REBREW_SCAFFOLD_RESUMEDIALOG_H
#define REBREW_SCAFFOLD_RESUMEDIALOG_H

#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <stdint.h>

#ifndef REBREW_ICON_TYPE_DEFINED
#define REBREW_ICON_TYPE_DEFINED
enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 };
#endif
// Ui view per setupUi @0x247ff8 (ff_batch7_ui.cpp UiResumeDialog twin):
// five 4B stores, sizeof 0x14. Header spells Ui_ResumeDialog (setupUi
// mangling _ZN19Ui_ResumeDialog7setupUiEP7QDialog evidences that name).
struct Ui_ResumeDialog {
    QWidget *widget;    // +0x00 "widget"
    QLabel *title;      // +0x04 "title"
    QToolButton *close; // +0x08 "close"
    QLabel *label;      // +0x0c "label" (setLabelText [ui,#12] @0x2478a6)
    QLabel *icon;       // +0x10 "icon" (setLabelText [ui,#16] @0x24782e)
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e6fdc) & vtable (_ZTV @ 0x003e6fe8)
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): ResumeDialog/Ui_ResumeDialog are
// first-party FUNCTION (stock resumeDialog.cpp; setupUi WEAK @0x00247ff8 is uic-generated
// first-party, not Qt 4.8.6 LIBRARY). Qt 4.8.6 weak/template LIBRARY rows for its types live
// sourceless in toml (note 'Qt 4.8.6'); no archive/source-dir hit touches this class's VAs.
class ResumeDialog : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e6f48, super=QDialog)
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];
    static ResumeDialog *instResumeDialog; // @0x6a2514 nm-verified
    static inline QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    Ui_ResumeDialog *ui; // +0x14 (ctor new(20) str [r4,#20] @0x247b72; sizeof 0x18)
    ResumeDialog(Icon_Type icon, QString title, QString text, QWidget *parent = 0);
    virtual ~ResumeDialog();
    void setLabelText(Icon_Type icon, QString text);
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271c38: ResumeDialog::metaObject() const
    // slot[ 1] @ 0x00271c58: ResumeDialog::qt_metacast(char const*)
    // slot[ 2] @ 0x00271c84: ResumeDialog::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00247980: ResumeDialog::~ResumeDialog()
    // slot[ 4] @ 0x00247b28: ResumeDialog::~ResumeDialog()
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
    // Secondary QPaintDevice vtable (offset-to-top -8, for the
    // QWidget subobject at +8; _ZTV12ResumeDialog @0x003e6fe8
    // 264B OBJECT sec15 (.rodata) = 8B header + 57 primary +
    // 8B secondary header @ _ZTV+0xec + 5 entries @ _ZTV+0xf4):
    // slot[57] @ 0xfffffff8: <secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e6fdc: _ZTI12ResumeDialog
    // slot[59] @ 0x00247b20: non-virtual thunk to ResumeDialog::~ResumeDialog() [D1] (_ZThn8_N12ResumeDialogD1Ev)
    // slot[60] @ 0x00247b3c: non-virtual thunk to ResumeDialog::~ResumeDialog() [D0] (_ZThn8_N12ResumeDialogD0Ev)
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x002477b4 (456 B) _ZN12ResumeDialog12setLabelTextE9Icon_Type7QString
    //   ResumeDialog::setLabelText(Icon_Type, QString);
    // 0x0024797c (4 B) _ZN12ResumeDialog16on_close_clickedEv
    //   ResumeDialog::on_close_clicked();
    // 0x00247980 (416 B) _ZN12ResumeDialogD1Ev
    //   ResumeDialog::~ResumeDialog();
    // 0x00247980 (416 B) _ZN12ResumeDialogD2Ev
    //   ResumeDialog::~ResumeDialog();
    // 0x00247b20 (8 B) _ZThn8_N12ResumeDialogD1Ev
    //   non-virtual thunk to ResumeDialog::~ResumeDialog();
    // 0x00247b28 (18 B) _ZN12ResumeDialogD0Ev
    //   ResumeDialog::~ResumeDialog();
    // 0x00247b3c (8 B) _ZThn8_N12ResumeDialogD0Ev
    //   non-virtual thunk to ResumeDialog::~ResumeDialog();
    // 0x00247b44 (1202 B) _ZN12ResumeDialogC2E9Icon_Type7QStringS1_P7QWidget
    //   ResumeDialog::ResumeDialog(Icon_Type, QString, QString, QWidget*);
    // 0x00247b44 (1202 B) _ZN12ResumeDialogC1E9Icon_Type7QStringS1_P7QWidget
    //   ResumeDialog::ResumeDialog(Icon_Type, QString, QString, QWidget*);
    // 0x00271c38 (20 B) _ZNK12ResumeDialog10metaObjectEv
    //   ResumeDialog::metaObject() const;
    // 0x00271c4c (10 B) _ZN12ResumeDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ResumeDialog::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271c58 (44 B) _ZN12ResumeDialog11qt_metacastEPKc
    //   ResumeDialog::qt_metacast(char const*);
    // 0x00271c84 (38 B) _ZN12ResumeDialog11qt_metacallEN11QMetaObject4CallEiPPv
    //   ResumeDialog::qt_metacall(QMetaObject::Call, int, void**);
};

// Canonical member layout (ctor @0x00247b44, setLabelText
// @0x002477b4; real-Qt QDialog head 0x14): ui +0x14
// (Ui_ResumeDialog* new(20) str [r4,#20] @0x247b72, setupUi
// @0x247ff8; setLabelText loads [r0,#20] then [ui,#12]/[ui,#16]).
// Ui_ResumeDialog (setupUi @0x247ff8, 20B by five str [r4,#imm]
// stores): +0x00 "widget" QWidget* (QWidget C1 PLT 0x313e8, str
// [r4] @0x2480c0, string 0x39e884), +0x04 "title" QLabel* (QLabel
// C1 PLT 0x30cd8 parent widget, str [r4,#4] @0x248160, string
// 0x398a84), +0x08 "close" QToolButton* (C1 PLT 0x2efc8 parent
// widget, str [r4,#8] @0x248232, string 0x39c19c), +0x0c "label"
// QLabel* (QLabel C1 parent widget, str [r4,#0xc] @0x2482da,
// string 0x39ed8c; setLabelText QLabel::setText via [ui,#12]
// @0x2478a6/0x300f8, setPixmap via [ui,#12] @0x24783e),
// +0x10 "icon" QLabel* (QLabel C1 parent widget, str [r4,#0x10]
// @0x2484c4, string 0x3c7928; setLabelText setVisible via
// [ui,#16] @0x24782e).
// No other member store in ctor (r7/r8/r9 ctor args consumed by
// setLabelText calls, not stored); total size 0x18 by ui tail.
// Ctor: ResumeDialog(Icon_Type, QString, QString, QWidget*)
// @0x00247b44 (1202B). SMO 16B @0x003e6f48 super QDialog.
// Dtor bodies @0x00247980/@0x00247b28 touch ui only (delete ui).
// Singleton instResumeDialog @0x6a2514 (4B GLOBAL .bss sec26,
// nm-verified; spelling in print_ui.cpp). Memberful spelling
// (ui Ui_ResumeDialog* +0x14, sizeof 0x18, 5-slot Ui view above)
// lives in ff_batch7_ui.cpp's UiResumeDialog/ResumeDialog pair
// and is cross-checked against setupUi @0x247ff8 (20B alloc,
// five str [r4,#imm] stores) and setLabelText @0x2477b4
// ([ui,#12] setText/@0x2478a6, [ui,#16] setVisible/@0x24782e).
// Real Qt4.8.6 header (this run): ui slot + 5-slot Ui view
// verbatim from ff_batch7_ui.cpp twin (offsets/cross-checks
// above); no src/ TU includes it yet (print_ui.cpp/ff_batch7_ui.cpp
// keep their spellings -- rehome is a toml-owner lane).

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char rebrew_assert_ResumeDialog_ui_0x14[(__builtin_offsetof(ResumeDialog, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_ResumeDialog_sizeof_0x18[(sizeof(ResumeDialog) == 0x18) ? 1 : -1];
typedef char rebrew_assert_UiResumeDialog_label_0x0c[(__builtin_offsetof(Ui_ResumeDialog, label) == 0x0c) ? 1 : -1];
#pragma GCC diagnostic pop
#endif // REBREW_SCAFFOLD_RESUMEDIALOG_H

#ifndef REBREW_SCAFFOLD_WAITMOVIEBTN_H
#define REBREW_SCAFFOLD_WAITMOVIEBTN_H

#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QMovie>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <stdint.h>

// Ui_WaitMovieBtn::setupUi @0x25ccf8 stores "widget"@+0 (QWidget PLT
// 0x313e8), "label"@+4 (QLabel PLT 0x30cd8), "showMessage"@+8 (QLabel
// PLT 0x30cd8, name @0x3aa39c), "close"@+12 (QToolButton PLT 0x2efc8,
// name @0x39c19c). setLabelText reads [ui,#8] (ff_batch7_ui.cpp).
struct UiWaitMovieBtn {
    QWidget *widget;       // +0x00 "widget"
    QLabel *label;         // +0x04 "label"
    QLabel *showMessage;   // +0x08 "showMessage"
    QToolButton *close;    // +0x0c "close" (QToolButton ctor PLT 0x2efc8 in setupUi)
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e7a2c) & vtable (_ZTV @ 0x003e7a38)
class WaitMovieBtn : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7998, super=QDialog)
public:
    // _ZN12WaitMovieBtn16staticMetaObjectE @0x003e7998, 16B .rodata
    // (super _ZN7QDialog16staticMetaObjectE); declared-only.
    static const QMetaObject staticMetaObject;
    // _ZN12WaitMovieBtn16instWaitMovieBtnE @0x6a2588, 4B OBJECT
    // GLOBAL .bss (init glue in waitMovieBtn.cpp skeleton).
    static WaitMovieBtn *instWaitMovieBtn;
    // Canonical layout: ctor @0x25c994 stores new(16) Ui* at +0x14
    // (str [r4,#20] @0x25c9c2, UiWaitMovieBtn is 16B/4 slots and
    // setupUi @0x25ccf8 stores widget/label/showMessage/close at
    // +0/+4/+8/+12: str #12 after the 0x2efc8 ctor call @0x25cf94,
    // name ptr 0x39c19c="close"; a 3-slot Ui would end at +0xc and
    // cannot carry it) and QString shared_null
    // (_ZN7QString11shared_nullE @0x6a1598, ref-increment) at +0x1c
    // (str [r4,#28] @0x25c9c8); new(24) QMovie(":/res/icon/loading.gif"
    // @0x3aa3d8; ctor PLT 0x3172c = _ZN6QMovieC1ERK7QStringRK10QByteArrayP7QObject)
    // stored at +0x18 (str [r4,#24] @0x25cb7a), then
    // QLabel::setMovie (PLT 0x31ef8) with [ui,#4] label and
    // QMovie::start (PLT 0x320f8) on it; ctor zeroes 6 bytes at
    // +0x20..+0x25 (strb [r4,#32..37] @0x25cbe4..). ~WaitMovieBtn
    // @0x25c7a4 deletes [this,#24] QMovie* and ref-decrements
    // [this,#28] QString. setLabelText acts on the ctor QString arg
    // directly (inlined @0x25cbd0), not via a member. Real Qt
    // QDialog ends +0x14. sizeof 0x28 (6 trailing bytes unevidenced;
    // kept as sized pad, no name guessed).
    UiWaitMovieBtn *ui; // +0x14
    QMovie *m_movie;    // +0x18 (name unevidenced, slot evidenced)
    QString m_text;     // +0x1c (ctor-arg member; refcounted in ctor/dtor)
    // +0x20..+0x25: six zeroed bytes (strb [r4,#32..37] @0x25cbe4..),
    // no evidenced type/name. Kept as explicit unnamed slots at
    // identical offsets (was m_pad20[6]); sizeof stays 0x28.
    bool m_zero20; // +0x20
    bool m_zero21; // +0x21
    bool m_zero22; // +0x22
    bool m_zero23; // +0x23
    bool m_zero24; // +0x24
    bool m_zero25; // +0x25
    WaitMovieBtn(QString text, QWidget *parent = 0);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~WaitMovieBtn();
    void setLabelText(QString text);
    void on_close_clicked();
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_close_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00272070: WaitMovieBtn::metaObject() const
    // slot[ 1] @ 0x00272090: WaitMovieBtn::qt_metacast(char const*)
    // slot[ 2] @ 0x002720bc: WaitMovieBtn::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0025c7a4: WaitMovieBtn::~WaitMovieBtn()
    // slot[ 4] @ 0x0025c978: WaitMovieBtn::~WaitMovieBtn()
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
    // slot[57] @ 0xfffffff8: <QPaintDevice secondary vtable: offset-to-top -8>
    // slot[58] @ 0x003e7a2c: _ZTI12WaitMovieBtn
    // slot[59] @ 0x0025c970: non-virtual thunk to WaitMovieBtn::~WaitMovieBtn() [D1]
    // slot[60] @ 0x0025c98c: non-virtual thunk to WaitMovieBtn::~WaitMovieBtn() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x0025c798 (8 B) _ZN12WaitMovieBtn12setLabelTextE7QString
    //   WaitMovieBtn::setLabelText(QString);
    // 0x0025c7a0 (4 B) _ZN12WaitMovieBtn16on_close_clickedEv
    //   WaitMovieBtn::on_close_clicked();
    // 0x0025c7a4 (460 B) _ZN12WaitMovieBtnD2Ev
    //   WaitMovieBtn::~WaitMovieBtn();
    // 0x0025c7a4 (460 B) _ZN12WaitMovieBtnD1Ev
    //   WaitMovieBtn::~WaitMovieBtn();
    // 0x0025c970 (8 B) _ZThn8_N12WaitMovieBtnD1Ev
    //   non-virtual thunk to WaitMovieBtn::~WaitMovieBtn();
    // 0x0025c978 (18 B) _ZN12WaitMovieBtnD0Ev
    //   WaitMovieBtn::~WaitMovieBtn();
    // 0x0025c98c (8 B) _ZThn8_N12WaitMovieBtnD0Ev
    //   non-virtual thunk to WaitMovieBtn::~WaitMovieBtn();
    // 0x0025c994 (868 B) _ZN12WaitMovieBtnC2E7QStringP7QWidget
    //   WaitMovieBtn::WaitMovieBtn(QString, QWidget*);
    // 0x0025c994 (868 B) _ZN12WaitMovieBtnC1E7QStringP7QWidget
    //   WaitMovieBtn::WaitMovieBtn(QString, QWidget*);
    // 0x00272070 (20 B) _ZNK12WaitMovieBtn10metaObjectEv
    //   WaitMovieBtn::metaObject() const;
    // 0x00272084 (10 B) _ZN12WaitMovieBtn18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   WaitMovieBtn::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00272090 (44 B) _ZN12WaitMovieBtn11qt_metacastEPKc
    //   WaitMovieBtn::qt_metacast(char const*);
    // 0x002720bc (38 B) _ZN12WaitMovieBtn11qt_metacallEN11QMetaObject4CallEiPPv
    //   WaitMovieBtn::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char rebrew_assert_waitmoviebtn_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_ui[( __builtin_offsetof(WaitMovieBtn, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_movie[( __builtin_offsetof(WaitMovieBtn, m_movie) == 0x18) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_text[( __builtin_offsetof(WaitMovieBtn, m_text) == 0x1c) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_zero20[( __builtin_offsetof(WaitMovieBtn, m_zero20) == 0x20) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_zero25[( __builtin_offsetof(WaitMovieBtn, m_zero25) == 0x25) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_size[(sizeof(WaitMovieBtn) == 0x28) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_ui_size[(sizeof(UiWaitMovieBtn) == 0x10) ? 1 : -1];
typedef char rebrew_assert_waitmoviebtn_ui_close[( __builtin_offsetof(UiWaitMovieBtn, close) == 0x0c) ? 1 : -1];
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_WAITMOVIEBTN_H

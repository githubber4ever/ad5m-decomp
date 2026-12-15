#ifndef REBREW_SCAFFOLD_SCANNER_H
#define REBREW_SCAFFOLD_SCANNER_H

#include <stddef.h>
#include <stdint.h>
#include <map>
#include <pthread.h>
#include <QtCore/QString>
#include <QtGui/QDialog>

namespace Ui {
class Scanner;
}

struct ScannerInputEvent {
    long tv_sec;
    long tv_usec;
    uint16_t type;
    uint16_t code;
    int32_t value;
};

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e01f8) & vtable (_ZTV @ 0x003e0208)
class Scanner : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e00c8, super=QDialog)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_showScanStr(QString)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_clear_pressed()
    //   slot:   on_ok_pressed()
    //   slot:   showScanStr(QString)
    //   slot:   on_lineEdit_pressed()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d114: Scanner::metaObject() const
    // slot[ 1] @ 0x0026d21c: Scanner::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d248: Scanner::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001860d4: Scanner::~Scanner()
    // slot[ 4] @ 0x001862a8: Scanner::~Scanner()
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
    // --- Secondary QPaintDevice vtable group in _ZTV7Scanner
    // (@0x3e0208, 264B = 2 header words + 57 primary + 7 secondary):
    // word59 offset-to-top=-8, word60 typeinfo=_ZTI7Scanner
    // @0x3e01f8. List numbering continues the flat _ZTV word index.
    // slot[57] @ 0xfffffff8: (offset-to-top -8 for QPaintDevice subobject)
    // slot[58] @ 0x003e01f8: _ZTI7Scanner
    // slot[59] @ 0x001862a0: _ZThn8_N7ScannerD1Ev (D1/D2 thunk)
    // slot[60] @ 0x001862bc: _ZThn8_N7ScannerD0Ev (D0 thunk)
    // slot[61] @ 0x0002e6e4: _ZThn8_NK7QWidget7devTypeEv
    // slot[62] @ 0x0002ebb8: _ZThn8_NK7QWidget11paintEngineEv
    // slot[63] @ 0x000303e8: _ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE

    // Attribution (2026-12-14): Scanner::* rows are first-party
    // FUNCTION (moc-generated dispatch included), never LIBRARY. Qt 4.8.6
    // weak/template helpers emitted by includers are LIBRARY candidates
    // for match-lib only; do not anchor them here.
    // --- Discovered methods (.symtab) ---
    // 0x00185d40 (444 B) _ZN7Scanner4stopEv
    //   Scanner::stop();
    // 0x00185efc (468 B) _ZN7Scanner16on_clear_pressedEv
    //   Scanner::on_clear_pressed();
    // 0x001860d0 (4 B) _ZN7Scanner19on_lineEdit_pressedEv
    //   Scanner::on_lineEdit_pressed();
    // 0x001860d4 (460 B) _ZN7ScannerD2Ev
    //   Scanner::~Scanner();
    // 0x001860d4 (460 B) _ZN7ScannerD1Ev
    //   Scanner::~Scanner();
    // 0x001862a0 (8 B) _ZThn8_N7ScannerD1Ev
    //   non-virtual thunk to Scanner::~Scanner();
    // 0x001862a8 (18 B) _ZN7ScannerD0Ev
    //   Scanner::~Scanner();
    // 0x001862bc (8 B) _ZThn8_N7ScannerD0Ev
    //   non-virtual thunk to Scanner::~Scanner();
    // 0x001862c4 (592 B) _ZN7Scanner14emitInputEventERK7QString
    //   Scanner::emitInputEvent(QString const&);
    // 0x00186514 (724 B) _ZN7Scanner11showScanStrE7QString
    //   Scanner::showScanStr(QString);
    // 0x001867e8 (668 B) _ZN7Scanner13on_ok_pressedEv
    //   Scanner::on_ok_pressed();
    // 0x00186f4c (3160 B) _ZN7Scanner11init_keymapEv
    //   Scanner::init_keymap();
    // 0x00187ba4 (2702 B) _ZN7Scanner5startEv
    //   Scanner::start();
    // 0x00188634 (1228 B) _ZN7ScannerC1E7QStringP7QWidget
    //   Scanner::Scanner(QString, QWidget*);
    // 0x00188634 (1228 B) _ZN7ScannerC2E7QStringP7QWidget
    //   Scanner::Scanner(QString, QWidget*);
    // 0x0026d114 (20 B) _ZNK7Scanner10metaObjectEv
    //   Scanner::metaObject() const;
    // 0x0026d128 (210 B) _ZN7Scanner18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Scanner::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d1fc (30 B) _ZN7Scanner15sig_showScanStrE7QString
    //   Scanner::sig_showScanStr(QString);
    // 0x0026d21c (44 B) _ZN7Scanner11qt_metacastEPKc
    //   Scanner::qt_metacast(char const*);
    // 0x0026d248 (48 B) _ZN7Scanner11qt_metacallEN11QMetaObject4CallEiPPv
    //   Scanner::qt_metacall(QMetaObject::Call, int, void**);
    static const QMetaObject staticMetaObject;
    // _ZN7Scanner25staticMetaObjectExtraDataE @0x003e0310, 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x0026d129}
    // (Qt4 moc extra-data block, SMO word3; real Qt 4.8.6
    // QMetaObjectExtraData type as in MoreInfo.h/ff_batch9_moc03.cpp).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static Scanner *instScanner;
    Scanner(QString text, QWidget *parent);
    ~Scanner();
    void sig_showScanStr(QString str);
    void on_clear_pressed();
    void on_ok_pressed();
    void showScanStr(QString str);
    void on_lineEdit_pressed();
    void emitInputEvent(const QString &str);
    void init_keymap();
    void start();
    void stop();
public:
    // +0x14 ui (ctor new 28B @0x188634, str [r4,#20]).
    // +0x18 m_text QString (ctor arg rep str [r4,#24] + refcount++;
    // D1 refcount-dec [this+0x18] @0x1861f8).
    // +0x1c m_fd int (ctor str -1 [r4,#28]; start open/ioctl,
    // monitor read, stop close on same slot).
    // +0x20 m_event (monitor read(fd,this+0x20,16) @0x186ab4;
    // type@+0x28==1, code@+0x2a, value@+0x2c gate emitInputEvent).
    // +0x30 m_keymap map<s8,char> (ctor header init +0x34..+0x44;
    // D1 _M_erase(this+0x30,[this+0x38]) @0x1861f4; node 24B;
    // init_keymap @0x186f4c inserts ldrsb-key/value pairs, no
    // semantic key name evidenced -- m_keymap stays.
    // +0x48 m_monitorThread pthread_t (start pthread_create
    // (&this+0x48,...,inputEventMonitor,this) @0x187f50).
    // sizeof 0x4c (new #76 @0x57046 MainWindow::showScanner).
    Ui::Scanner *ui;
    QString m_text;
    int m_fd;
    ScannerInputEvent m_event;
    std::map<signed char, char> m_keymap;
    pthread_t m_monitorThread;
};
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char scanner_assert_size[(sizeof(Scanner) == 0x4c) ? 1 : -1];
typedef char scanner_assert_map[(offsetof(Scanner, m_keymap) == 0x30) ? 1 : -1];
typedef char scanner_assert_event_size[(sizeof(ScannerInputEvent) == 0x10) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_SCANNER_H

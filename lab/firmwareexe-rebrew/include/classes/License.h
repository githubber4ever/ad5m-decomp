#ifndef REBREW_SCAFFOLD_LICENSE_H
#define REBREW_SCAFFOLD_LICENSE_H

#include <stddef.h>
#include <QtCore/QFile>
#include <QtGui/QDialog>
#include <QtGui/QPlainTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

// Ui_License::setupUi @0x199bf0 (2012B) stores onePagewidget/
// plainTextEdit/pageWidget/up/down/close at +0x00..+0x14
// (str [r4,#off] before setObjectName; up=0x39edf8,
// down=0x62b840, close=0x39c19c). Ctors: QWidget PLT 0x313e8
// (onePagewidget/pageWidget), QPlainTextEdit PLT 0x31114
// (plainTextEdit), QToolButton PLT 0x2efc8 (up/down/close).
// on_up_pressed/on_down_pressed slots name the up/down buttons.
// All slots are 4B pointers.
namespace Ui {
struct License {
    QWidget *onePagewidget;       // +0x00 "onePagewidget"
    QPlainTextEdit *plainTextEdit; // +0x04 "plainTextEdit"
    QWidget *pageWidget;          // +0x08 "pageWidget" (0x39ed80)
    QToolButton *up;              // +0x0c "up"
    QToolButton *down;            // +0x10 "down"
    QToolButton *close;           // +0x14 "close"
};
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e18c8) & vtable (_ZTV @ 0x003e18d8)
class License : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e17d0, super=QDialog)
public:
    // Declarations mirror the evidenced Qt4 meta methods below
    // (qt_meta_data_License @0x3e1830 140B, methods=4, all flags=8
    // slots; on_up_pressed idx0 before on_down_pressed idx1) and
    // vtable slots 0-4 (_ZTV7License @0x3e18d8 264B: D1==D2 alias
    // @0x19924c (424B), D0 @0x1993fc (18B)).
    static const QMetaObject staticMetaObject; // _ZN7License16staticMetaObjectE @0x3e17d0 16B .rodata
    // _ZN7License25staticMetaObjectExtraDataE @0x3e19e0, 8B OBJECT
    // GLOBAL sec15 (.rodata) = {0, qt_static_metacall} (SMO word3).
    // Real Qt 4.8.6 type is QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32), not void*const[2]; decl-only.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN7License11instLicenseE @0x6a2280, 4B OBJECT
    // GLOBAL sec26 (.bss) = License* (zero-init; canonical
    // ff_batch7_app.cpp). ExtraData
    // _ZN7License25staticMetaObjectExtraDataE @0x3e19e0 8B
    // .rodata; stringdata _ZL26qt_meta_stringdata_License
    // @0x3e17e0 78B .rodata.
    static License *instLicense;
    // Layout (canonical ff_batch11_dialogs.cpp/ff_batch7_app.cpp):
    // Ui::License* ui +0x14, QFile m_file +0x18 (8B QFilePrivate
    // holder, -> +0x20), bool m_flag +0x20 (showLicenses @0x199358
    // ldrb [this,#0x20]), bool m_closed +0x21 (on_close_clicked
    // strb [this,#0x21] @0x199300), bool m_canClose +0x22 (ctor
    // strb [this,#0x22] in ctor (ff_batch7_app.cpp canonical); closeEvent gates on it).
    // sizeof 0x24 (pad to 4B alignment after +0x22).
    Ui::License *ui; // +0x14
    QFile m_file;    // +0x18
    bool m_flag;     // +0x20
    bool m_closed;   // +0x21
    bool m_canClose; // +0x22
    License(QWidget *parent = 0);
    void initWidget();
    void on_up_pressed();
    void on_down_pressed();
    void showLicenses();
    void on_close_clicked();
    ~License();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_up_pressed()
    //   slot:   on_down_pressed()
    //   slot:   showLicenses()
    //   slot:   on_close_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d8f4: License::metaObject() const
    // slot[ 1] @ 0x0026d930: License::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d95c: License::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0019924c: License::~License()
    // slot[ 4] @ 0x001993fc: License::~License()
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

    // --- Discovered methods (.symtab) ---
    // 0x001991cc (44 B) _ZN7License15on_down_pressedEv
    //   License::on_down_pressed();
    // 0x001991f8 (58 B) _ZN7License13on_up_pressedEv
    //   License::on_up_pressed();
    // 0x00199234 (22 B) _ZN7License16on_close_clickedEv
    //   License::on_close_clicked();
    // 0x0019924c (424 B) _ZN7LicenseD2Ev
    //   License::~License();
    // 0x0019924c (424 B) _ZN7LicenseD1Ev
    //   License::~License();
    // 0x001993f4 (8 B) _ZThn8_N7LicenseD1Ev
    //   non-virtual thunk to License::~License();
    // 0x001993fc (18 B) _ZN7LicenseD0Ev
    //   License::~License();
    // 0x00199410 (8 B) _ZThn8_N7LicenseD0Ev
    //   non-virtual thunk to License::~License();
    // 0x00199418 (180 B) _ZN7License10initWidgetEv
    //   License::initWidget();
    // 0x001994cc (592 B) _ZN7LicenseC2EP7QWidget
    //   License::License(QWidget*);
    // 0x001994cc (592 B) _ZN7LicenseC1EP7QWidget
    //   License::License(QWidget*);
    // 0x0019971c (1236 B) _ZN7License12showLicensesEv
    //   License::showLicenses();
    // 0x0026d8f4 (20 B) _ZNK7License10metaObjectEv
    //   License::metaObject() const;
    // 0x0026d908 (30 B) _ZN7License18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   License::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026d928 (8 B) _ZN7License18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   License::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d930 (44 B) _ZN7License11qt_metacastEPKc
    //   License::qt_metacast(char const*);
    // 0x0026d95c (38 B) _ZN7License11qt_metacallEN11QMetaObject4CallEiPPv
    //   License::qt_metacall(QMetaObject::Call, int, void**);
};

// Offset/sizeof pins (ui +0x14; QFile +0x18 8B; bools +0x20..+0x22).
typedef char rebrew_assert_License_ui_offset[(offsetof(License, ui) == 0x14) ? 1 : -1];
typedef char rebrew_assert_License_m_file_offset[(offsetof(License, m_file) == 0x18) ? 1 : -1];
typedef char rebrew_assert_License_m_canClose_offset[(offsetof(License, m_canClose) == 0x22) ? 1 : -1];
typedef char rebrew_assert_License_sizeof[(sizeof(License) == 0x24) ? 1 : -1];
typedef char rebrew_assert_Ui_License_sizeof[(sizeof(Ui::License) == 0x18) ? 1 : -1];

#endif // REBREW_SCAFFOLD_LICENSE_H

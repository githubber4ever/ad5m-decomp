#ifndef REBREW_SCAFFOLD_CLEARFILAMENT_H
#define REBREW_SCAFFOLD_CLEARFILAMENT_H

#include <stddef.h>
#include <QtCore/QString>
#include <QtGui/QWidget>

// Tag only: ctor ClearFilament(ExtruderType,QWidget*) @0x121ae0
// overwrites r1 with parent, arg not stored (see ui note below);
// mangling uses the tag. Value 0 is EXTRUDER_LEFT per the Print
// twins (print_ui.cpp:596-598, ff_batch11_print_wifi.cpp:1369);
// no second enumerator is evidenced in any TU, so none is named.
enum ExtruderType { EXTRUDER_LEFT = 0 };

namespace Ui {
class ClearFilament;
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dbeec) & vtable (_ZTV @ 0x003dbef8)
class ClearFilament : public QWidget /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dbe80, super=QWidget)
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b4f4: ClearFilament::metaObject() const
    // slot[ 1] @ 0x0026b508: ClearFilament::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b534: ClearFilament::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0012191c: ClearFilament::~ClearFilament()
    // slot[ 4] @ 0x00121ac4: ClearFilament::~ClearFilament()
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
    // --- Secondary QPaintDevice vtable group in _ZTV13ClearFilament
    // (@0x3dbef8, 252B = 2 header words + 54 primary + 7 secondary):
    // word56 offset-to-top=-8, word57 typeinfo=_ZTI13ClearFilament
    // @0x3dbeec. List numbering continues the flat _ZTV word index.
    // slot[54] @ 0xfffffff8: (offset-to-top -8 for QPaintDevice subobject)
    // slot[55] @ 0x003dbeec: _ZTI13ClearFilament
    // slot[56] @ 0x00121abc: _ZThn8_N13ClearFilamentD1Ev (D1/D2 thunk)
    // slot[57] @ 0x00121ad8: _ZThn8_N13ClearFilamentD0Ev (D0 thunk)
    // slot[58] @ 0x0002e6e4: _ZThn8_NK7QWidget7devTypeEv
    // slot[59] @ 0x0002ebb8: _ZThn8_NK7QWidget11paintEngineEv
    // slot[60] @ 0x000303e8: _ZThn8_NK7QWidget6metricEN12QPaintDevice17PaintDeviceMetricE

    // Attribution (2026-12-14): ClearFilament::* rows are first-party
    // FUNCTION (moc-generated dispatch included), never LIBRARY. Qt 4.8.6
    // weak/template helpers emitted by includers are LIBRARY candidates
    // for match-lib only; do not anchor them here.
    // --- Discovered methods (.symtab) ---
    // 0x0012191c (416 B) _ZN13ClearFilamentD1Ev
    //   ClearFilament::~ClearFilament();
    // 0x0012191c (416 B) _ZN13ClearFilamentD2Ev
    //   ClearFilament::~ClearFilament();
    // 0x00121abc (8 B) _ZThn8_N13ClearFilamentD1Ev
    //   non-virtual thunk to ClearFilament::~ClearFilament();
    // 0x00121ac4 (18 B) _ZN13ClearFilamentD0Ev
    //   ClearFilament::~ClearFilament();
    // 0x00121ad8 (8 B) _ZThn8_N13ClearFilamentD0Ev
    //   non-virtual thunk to ClearFilament::~ClearFilament();
    // 0x00121ae0 (504 B) _ZN13ClearFilamentC2E12ExtruderTypeP7QWidget
    //   ClearFilament::ClearFilament(ExtruderType, QWidget*);
    // 0x00121ae0 (504 B) _ZN13ClearFilamentC1E12ExtruderTypeP7QWidget
    //   ClearFilament::ClearFilament(ExtruderType, QWidget*);
    // 0x0026b4f0 (2 B) _ZN13ClearFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ClearFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b4f4 (20 B) _ZNK13ClearFilament10metaObjectEv
    //   ClearFilament::metaObject() const;
    // 0x0026b508 (44 B) _ZN13ClearFilament11qt_metacastEPKc
    //   ClearFilament::qt_metacast(char const*);
    // 0x0026b534 (4 B) _ZN13ClearFilament11qt_metacallEN11QMetaObject4CallEiPPv
    //   ClearFilament::qt_metacall(QMetaObject::Call, int, void**);
    static const QMetaObject staticMetaObject;
    // _ZN13ClearFilament25staticMetaObjectExtraDataE @0x003dbff4, 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x0026b4f1}
    // (Qt4 moc extra-data block, SMO word3; real Qt 4.8.6
    // QMetaObjectExtraData type as in MoreInfo.h/ff_batch9_moc03.cpp).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static ClearFilament *instClearFilament;
    ClearFilament(ExtruderType type, QWidget *parent);
    ~ClearFilament();
public:
    // +0x14 (ctor new 8B @0x121ae0, str [r4,#20]; D1 delete this+0x14).
    // ExtruderType arg is not stored (ctor overwrites r1 with parent;
    // caller new #24 @0x8c2b4 proves sizeof 0x18 with ui at +0x14).
    Ui::ClearFilament *ui;
};
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char clearfilament_assert_size[(sizeof(ClearFilament) == 0x18) ? 1 : -1];
typedef char clearfilament_assert_ui[(offsetof(ClearFilament, ui) == 0x14) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_CLEARFILAMENT_H

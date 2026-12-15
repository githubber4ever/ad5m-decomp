#ifndef REBREW_SCAFFOLD_PREBUILD_H
#define REBREW_SCAFFOLD_PREBUILD_H

#include <stdint.h>
#include <QtGui/QDialog>
#include <QtCore/QString>

// LIBRARY audit 2026-12-15 (lane 13): PreBuild/Ui_PreBuild are
// first-party FUNCTION (stock preBuild.cpp/ui), never LIBRARY;
// Qt 4.8.6 template/weak rows stay sourceless LIBRARY (note
// 'Qt 4.8.6'). See skeletons/preBuild.cpp for the TU inventory.
// Constructor first argument (_ZN8PreBuildC1E18ShowFilesFromWhere7QString
// P7QWidget @0x9affc; canonical ShowFileList.h enum, SHOW_FILES_LOCAL=1
// attested in sibling bodies). Guarded so ShowFileList.h (same enum)
// can be co-included: single definition, either include order.
#ifndef REBREW_SHOW_FILES_FROM_WHERE_DEFINED
#define REBREW_SHOW_FILES_FROM_WHERE_DEFINED 1
enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};
#endif

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d7918) & vtable (_ZTV @ 0x003d7928)
class PreBuild : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d7648, super=QDialog)
public:
    // _ZN8PreBuild16staticMetaObjectE @0x003d7648, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL27qt_meta_stringdata_PreBuild
    // @0x003d7658 (332B), data _ZL21qt_meta_data_PreBuild
    // @0x003d77a4 (360B: rev6, methodCount 15 = 4 signals + 11 slots), extradata
    // _ZN8PreBuild25staticMetaObjectExtraDataE @0x003d7a30 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN8PreBuild12instPreBuildE
    // @0x006a1948, 4B OBJECT GLOBAL sec26 (.bss) = PreBuild*
    // (.symtab-verified; zero-init, decl-only in this header).
    static PreBuild *instPreBuild;
    // Verified member tail (canonical sibling ff_batch11_print_wifi.cpp
    // PreBuild; ctor _ZN8PreBuildC1E18ShowFilesFromWhere7QStringP7QWidget
    // @0x9affc stores Ui ptr
    // at +0x14 (str [r5,#20] @0x9b02c) after new Ui::PreBuild(0x6c)
    // @0x9b01c): explicit pads keep unattested slots at their
    // evidenced offsets; do not rename pads without binary evidence.
    // Stock Ui type is Ui_PreBuild (_ZN11Ui_PreBuild7setupUiEP7QDialog
    // @0xa0c60; canonical sibling ff_batch11_print_wifi.cpp member).
    struct Ui_PreBuild;
    Ui_PreBuild *ui;             // +0x14 (Ui_PreBuild*)
    // Ctor @0x9affc: arg1 fromWhere str [r5,#0x18] @0x9b02e; arg2
    // QString filePath copied to +0x1c @0x9b030 (refcount bump);
    // QString shared_null stores +0x20 @0x9b04c, +0x24 @0x9b060;
    // QMapData shared_null 0x6a15d8 + refcount @+0x34 store +0x2c
    // @0x9b07c (QMapData* d slot); int -1 store +0x64 @0x9b210;
    // QString shared_null stores +0x68..+0x74 @0x9b094-@0x9b0d0.
    // Names past m_filePath unattested; generic typed names.
    ShowFilesFromWhere m_fromWhere; // +0x18 (ctor arg1)
    QString m_filePath;          // +0x1c (ctor arg2; sig_remove/
                                 // sig_copy(QString) payload)
    QString m_qstr20;            // +0x20
    QString m_qstr24;            // +0x24
    int m_count;                 // +0x28 (zeroes @0x9b20e; sibling)
    void *m_qmapData2c;          // +0x2c (QMapData* d; 4B slot)
    uint8_t pad_30[0x64 - 0x30]; // +0x30 (unattested slots)
    int m_field64;               // +0x64 (-1 @0x9b210)
    QString m_qstr68;            // +0x68
    QString m_qstr6c;            // +0x6c
    QString m_qstr70;            // +0x70
    QString m_qstr74;            // +0x74
    uint8_t pad_78[0x7c - 0x78]; // +0x78 (unattested slot)
    bool m_bLevel;               // +0x7c (on_btnBoxLevel_clicked
                                 // @0x9a028 toggles; sibling)
    PreBuild(ShowFilesFromWhere fromWhere, QString filePath, QWidget *parent = 0);
    virtual ~PreBuild();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_print(QString file, bool level, int count);
    void sig_remove(QString file);
    void sig_copy(QString file);
    void sig_endUncompress();
    void on_print_clicked();
    void on_close_clicked();
    void on_remove_clicked();
    void on_copy_clicked();
    void slot_usbRemove();
    void on_btnBoxLevel_clicked();
    void on_boxLevel_clicked();
    void initWidget();
    void on_down_clicked();
    void on_up_clicked();
    void doEndUncompress();
    void flashCopyButton(bool flag);
    // Non-slot helpers (.symtab; NOT in staticMetaObject except
    // paintEvent @0x000999f8, vtable slot[29] above). Declared only;
    // bodies unbound (inventory in skeletons/preBuild.cpp) except
    // paintEvent, bound EXACT in ff_batch11_print_wifi sibling TU
    // (flashforge_ui.cpp).
    virtual void paintEvent(QPaintEvent *event);
    void endUncompress();
    void startUncompress();
    void startPthreadUncompress();
    void getFileInfo();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_print(QString,bool,int)
    //   signal: sig_remove(QString)
    //   signal: sig_copy(QString)
    //   signal: sig_endUncompress()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_print_clicked()
    //   slot:   on_close_clicked()
    //   slot:   on_remove_clicked()
    //   slot:   on_copy_clicked()
    //   slot:   slot_usbRemove()
    //   slot:   on_btnBoxLevel_clicked()
    //   slot:   on_boxLevel_clicked()
    //   slot:   initWidget()
    //   slot:   on_down_clicked()
    //   slot:   on_up_clicked()
    //   slot:   doEndUncompress()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00268a10: PreBuild::metaObject() const
    // slot[ 1] @ 0x00268c10: PreBuild::qt_metacast(char const*)
    // slot[ 2] @ 0x00268c3c: PreBuild::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0009b48c: PreBuild::~PreBuild()
    // slot[ 4] @ 0x0009ba40: PreBuild::~PreBuild()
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
    // slot[29] @ 0x000999f8: PreBuild::paintEvent(QPaintEvent*)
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
    // RTTI _ZTI8PreBuild @0x3d7918; _ZTV 264B = 8B header +
    // 57 primary + 8B secondary header + 5 entries):
    // slot[57] @ 0x0009ba38: non-virtual thunk to PreBuild::~PreBuild() (D1)
    // slot[58] @ 0x0009ba54: non-virtual thunk to PreBuild::~PreBuild() (D0)
    // slot[59] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[60] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[61] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI8PreBuild @0x003d7918,
    // then D1 thunk _ZThn8_N8PreBuildD1Ev @0x0009ba38,
    // D0 thunk _ZThn8_N8PreBuildD0Ev @0x0009ba54,
    // QWidget devType/paintEngine/metric thunks
    // @0x0002e6e4/@0x0002ebb8/@0x000303e8 (not ~QWidget thunks).
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x000999dc (26 B) _ZN8PreBuild15flashCopyButtonEb
    //   PreBuild::flashCopyButton(bool);
    // 0x000999f8 (2 B) _ZN8PreBuild10paintEventEP11QPaintEvent
    //   PreBuild::paintEvent(QPaintEvent*);
    // 0x000999fc (22 B) _ZN8PreBuild16on_close_clickedEv
    //   PreBuild::on_close_clicked();
    // 0x00099a14 (4 B) _ZN8PreBuild13endUncompressEv
    //   PreBuild::endUncompress();
    // 0x00099a18 (96 B) _ZN8PreBuild17on_remove_clickedEv
    //   PreBuild::on_remove_clicked();
    // 0x00099a78 (96 B) _ZN8PreBuild15on_copy_clickedEv
    //   PreBuild::on_copy_clicked();
    // 0x00099ad8 (1360 B) _ZN8PreBuild16on_print_clickedEv
    //   PreBuild::on_print_clicked();
    // 0x0009a028 (178 B) _ZN8PreBuild22on_btnBoxLevel_clickedEv
    //   PreBuild::on_btnBoxLevel_clicked();
    // 0x0009a0dc (4 B) _ZN8PreBuild19on_boxLevel_clickedEv
    //   PreBuild::on_boxLevel_clicked();
    // 0x0009a0e0 (3406 B) _ZN8PreBuild15startUncompressEv
    //   PreBuild::startUncompress();
    // 0x0009ae44 (440 B) _ZN8PreBuild14slot_usbRemoveEv
    //   PreBuild::slot_usbRemove();
    // 0x0009affc (1168 B) _ZN8PreBuildC1E18ShowFilesFromWhere7QStringP7QWidget
    //   PreBuild::PreBuild(ShowFilesFromWhere, QString, QWidget*);
    // 0x0009affc (1168 B) _ZN8PreBuildC2E18ShowFilesFromWhere7QStringP7QWidget
    //   PreBuild::PreBuild(ShowFilesFromWhere, QString, QWidget*);
    // 0x0009b48c (1450 B) _ZN8PreBuildD2Ev
    //   PreBuild::~PreBuild();
    // 0x0009b48c (1450 B) _ZN8PreBuildD1Ev
    //   PreBuild::~PreBuild();
    // 0x0009ba38 (8 B) _ZThn8_N8PreBuildD1Ev
    //   non-virtual thunk to PreBuild::~PreBuild();
    // 0x0009ba40 (18 B) _ZN8PreBuildD0Ev
    //   PreBuild::~PreBuild();
    // 0x0009ba54 (8 B) _ZThn8_N8PreBuildD0Ev
    //   non-virtual thunk to PreBuild::~PreBuild();
    // 0x0009ba5c (1394 B) _ZN8PreBuild22startPthreadUncompressEv
    //   PreBuild::startPthreadUncompress();
    // 0x0009bfd0 (13118 B) _ZN8PreBuild11getFileInfoEv
    //   PreBuild::getFileInfo();
    // 0x0009f310 (386 B) _ZN8PreBuild10initWidgetEv
    //   PreBuild::initWidget();
    // 0x0009f494 (84 B) _ZN8PreBuild15doEndUncompressEv
    //   PreBuild::doEndUncompress();
    // 0x0009f4e8 (2196 B) _ZN8PreBuild15on_down_clickedEv
    //   PreBuild::on_down_clicked();
    // 0x0009fd7c (2168 B) _ZN8PreBuild13on_up_clickedEv
    //   PreBuild::on_up_clicked();
    // 0x00268a10 (20 B) _ZNK8PreBuild10metaObjectEv
    //   PreBuild::metaObject() const;
    // 0x00268a24 (46 B) _ZN8PreBuild9sig_printE7QStringbi
    //   PreBuild::sig_print(QString, bool, int);
    // 0x00268a54 (364 B) _ZN8PreBuild18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   PreBuild::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00268bc0 (30 B) _ZN8PreBuild10sig_removeE7QString
    //   PreBuild::sig_remove(QString);
    // 0x00268be0 (30 B) _ZN8PreBuild8sig_copyE7QString
    //   PreBuild::sig_copy(QString);
    // 0x00268c00 (16 B) _ZN8PreBuild17sig_endUncompressEv
    //   PreBuild::sig_endUncompress();
    // 0x00268c10 (44 B) _ZN8PreBuild11qt_metacastEPKc
    //   PreBuild::qt_metacast(char const*);
    // 0x00268c3c (48 B) _ZN8PreBuild11qt_metacallEN11QMetaObject4CallEiPPv
    //   PreBuild::qt_metacall(QMetaObject::Call, int, void**);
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
typedef char PreBuild_ui_at_0x14[__builtin_offsetof(PreBuild, ui) == 0x14 ? 1 : -1];
typedef char PreBuild_fromWhere_at_0x18[__builtin_offsetof(PreBuild, m_fromWhere) == 0x18 ? 1 : -1];
typedef char PreBuild_filePath_at_0x1c[__builtin_offsetof(PreBuild, m_filePath) == 0x1c ? 1 : -1];
typedef char PreBuild_count_at_0x28[__builtin_offsetof(PreBuild, m_count) == 0x28 ? 1 : -1];
typedef char PreBuild_qstr68_at_0x68[__builtin_offsetof(PreBuild, m_qstr68) == 0x68 ? 1 : -1];
typedef char PreBuild_bLevel_at_0x7c[__builtin_offsetof(PreBuild, m_bLevel) == 0x7c ? 1 : -1];

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_PREBUILD_H

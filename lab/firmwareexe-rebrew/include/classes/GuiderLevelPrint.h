#ifndef REBREW_SCAFFOLD_GUIDERLEVELPRINT_H
#define REBREW_SCAFFOLD_GUIDERLEVELPRINT_H

#include <QtGui/QDialog>
#include <QtCore/QTimer>

class SerialObject;
namespace Ui { class GuiderLevelPrint; }

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e1168) & vtable (_ZTV @ 0x003e1178)
class GuiderLevelPrint : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e0d10, super=QDialog)
public:
    // _ZN16GuiderLevelPrint20instGuiderLevelPrintE @0x6a223c 4B .bss sec26
    static GuiderLevelPrint *instGuiderLevelPrint;
    static const QMetaObject staticMetaObject; // _ZN16GuiderLevelPrint16staticMetaObjectE @0x3e0d10 16B .rodata
    static const void *const staticMetaObjectExtraData[2]; // _ZN16GuiderLevelPrint25staticMetaObjectExtraDataE @0x3e1280 8B .rodata sec15 {0,qt_static_metacall@0x26d505} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)
    // Verified layout (ctor 0x00193afc; canonical
    // ff_batch11_dialogs.cpp/printer_dialogs.cpp/ff_batch8_ui_dialogs.cpp):
    // ui +0x14, m_serial +0x18, m_points[25] +0x1c..0x148,
    // m_cnt1 +0x148, m_cnt2 +0x14c, m_timer +0x150, m_remainTime +0x154,
    // word +0x158, bytes +0x15c/+0x15d (+0x15e/+0x15f gap), word +0x160,
    // byte +0x164 (+0x165..+0x167 tail pad), sizeof 0x168.
    // Tail evidence: ctor @0x193afc str.w [r4,#0x160]=0,
    // strb.w [r4,#0x15c]/[r4,#0x15d]/[r4,#0x164]=0; doRemainTime
    // @0x190c38 ldrb.w [r0,#0x164] selects the ascii-art branch
    // (@0x190f0e reaches the QFontDatabase/krb5 banner path);
    // doAutoCalibrationMesh @0x194c20 strb.w [r0,#0x15c]=r1,
    // [r0,#0x15d]=r2, str.w [r0,#0x160]=r3 at entry. No meta/UI/
    // setObjectName name evidences +0x15c/+0x15d/+0x160/+0x164, so
    // offset names are retained (never guess).
    struct Point { float x, y, z; };
    Ui::GuiderLevelPrint *ui;      // +0x14
    SerialObject *m_serial;        // +0x18
    Point m_points[25];            // +0x1c..+0x148
    int m_cnt1;                    // +0x148
    int m_cnt2;                    // +0x14c
    QTimer *m_timer;               // +0x150
    int m_remainTime;              // +0x154
    int m_levelingFlag158;         // +0x158 (str.w in ctor; zeroed in doStartLeveling @0x1904d4, canonical ff_batch11_dialogs.cpp)
    bool m_bool_15c;               // +0x15c (strb in ctor)
    bool m_bool_15d;               // +0x15d (strb in ctor)
    unsigned char m_pad_15e[2];    // +0x15e..+0x160
    int m_word_160;                // +0x160 (str.w in ctor)
    bool m_bool_164;               // +0x164 (strb in ctor)
    unsigned char m_pad_165[3];    // +0x165..+0x168
    GuiderLevelPrint(QWidget *parent = 0); // _ZN16GuiderLevelPrintC1EP7QWidget/C2 @0x00193afc
    virtual ~GuiderLevelPrint(); // _ZN16GuiderLevelPrintD1Ev/D2Ev @0x00191c6c, D0 @0x00191e3c
    void sig_doAutoCalibrationMesh(QString info); // @0x0026d6cc
    void sig_recommendX(); // @0x0026d6ec
    void sig_recommendY(); // @0x0026d6fc
    void sig_shapeComplete(); // @0x0026d70c
    void sig_saveCfg(); // @0x0026d71c
    // TU provenance (consolidation, re-verified 2026-12-15): STT_FILE
    // guiderLevelPrint.cpp -> guiderlevelprint.cpp, all -O2 (15 movable
    // + 6 already-home per cpp_elf_import.py consolidate); movable
    // bodies stay in ff_batch11_dialogs.cpp/ff_batch8_ui_dialogs.cpp/
    // ff_batch7_controllers.cpp/ff_batch9_qwidget_thunks.cpp/
    // ff_batch7_dtors.cpp until .cpp rehome preserves qualified names
    // (see ff_batch7_app.cpp). moc_guiderLevelPrint stays separate.
    // Unmatched 13 (no toml row/src anchor) stay in
    // skeletons/guiderLevelPrint.cpp; doRemainTime @0x190c38 first.
    void doStartLeveling(); // @0x001901a8 (ff_batch11_dialogs.cpp)
    void doZCalibrationShowUI(); // @0x00190538
    void preAutoCalibration(); // @0x001906e4
    void doSaveCfg(); // @0x0019073c
    void saveCfg(); // @0x00190b18
    void doRemainTime(); // @0x00190c38
    void goLoadFilament(); // @0x001916a8
    void on_zAutoStop_clicked(); // @0x00191704 (printer_dialogs.cpp)
    void on_zAutoAgain_clicked(); // @0x0019174c
    void preTestShaper(); // @0x00191788
    void doRecommendX(); // @0x00191990 (bx lr, 2B empty)
    void doRecommendY(); // @0x00191994 (bx lr, 2B empty)
    void completeTestShaper(); // @0x00191998
    void doStartShaper(); // @0x00191ba0 (ff_batch11_dialogs.cpp)
    void on_back_clicked(); // @0x00191be0
    void on_drop_clicked(); // @0x00191c24
    void slot_doAutoCalibrationMesh(QString mesh); // @0x00191e58
    void startSavePrinter(); // @0x00192aac
    void homeFirst(); // @0x00192d10
    void doAutoCalibration(); // @0x0019318c
    void startTestShaper(); // @0x001936b8
    void showBedMeshInfo(QString info); // @0x00193f04
    void doAutoCalibrationMesh(); // @0x00194c20 (void(); ff_batch7_controllers.cpp call site)
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a); // @0x0026d504
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_doAutoCalibrationMesh(QString)
    //   signal: sig_recommendX()
    //   signal: sig_recommendY()
    //   signal: sig_shapeComplete()
    //   signal: sig_saveCfg()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   showBedMeshInfo(QString)
    //   slot:   doStartLeveling()
    //   slot:   goLoadFilament()
    //   slot:   homeFirst()
    //   slot:   doZCalibrationShowUI()
    //   slot:   preAutoCalibration()
    //   slot:   doAutoCalibration()
    //   slot:   slot_doAutoCalibrationMesh(QString)
    //   slot:   startSavePrinter()
    //   slot:   on_zAutoStop_clicked()
    //   slot:   on_zAutoAgain_clicked()
    //   slot:   preTestShaper()
    //   slot:   startTestShaper()
    //   slot:   completeTestShaper()
    //   slot:   doRecommendX()
    //   slot:   doRecommendY()
    //   slot:   on_back_clicked()
    //   slot:   on_drop_clicked()
    //   slot:   doRemainTime()
    //   slot:   doSaveCfg()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d4f0: GuiderLevelPrint::metaObject() const
    // slot[ 1] @ 0x0026d72c: GuiderLevelPrint::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d758: GuiderLevelPrint::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00191c6c: GuiderLevelPrint::~GuiderLevelPrint()
    // slot[ 4] @ 0x00191e3c: GuiderLevelPrint::~GuiderLevelPrint()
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
    // slot[58] @ 0x003e1168: _ZTI16GuiderLevelPrint
    // slot[59] @ 0x00191e35: non-virtual thunk to GuiderLevelPrint::~GuiderLevelPrint() [D1]
    // slot[60] @ 0x00191e51: non-virtual thunk to GuiderLevelPrint::~GuiderLevelPrint() [D0]
    // slot[61] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[62] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[63] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const

    // --- Discovered methods (.symtab) ---
    // 0x001901a8 (912 B) _ZN16GuiderLevelPrint15doStartLevelingEv
    //   GuiderLevelPrint::doStartLeveling();
    // 0x00190538 (426 B) _ZN16GuiderLevelPrint20doZCalibrationShowUIEv
    //   GuiderLevelPrint::doZCalibrationShowUI();
    // 0x001906e4 (86 B) _ZN16GuiderLevelPrint18preAutoCalibrationEv
    //   GuiderLevelPrint::preAutoCalibration();
    // 0x0019073c (986 B) _ZN16GuiderLevelPrint9doSaveCfgEv
    //   GuiderLevelPrint::doSaveCfg();
    // 0x00190b18 (274 B) _ZN16GuiderLevelPrint7saveCfgEv
    //   GuiderLevelPrint::saveCfg();
    // 0x00190c38 (2672 B) _ZN16GuiderLevelPrint12doRemainTimeEv
    //   GuiderLevelPrint::doRemainTime();
    // 0x001916a8 (92 B) _ZN16GuiderLevelPrint14goLoadFilamentEv
    //   GuiderLevelPrint::goLoadFilament();
    // 0x00191704 (72 B) _ZN16GuiderLevelPrint20on_zAutoStop_clickedEv
    //   GuiderLevelPrint::on_zAutoStop_clicked();
    // 0x0019174c (60 B) _ZN16GuiderLevelPrint21on_zAutoAgain_clickedEv
    //   GuiderLevelPrint::on_zAutoAgain_clicked();
    // 0x00191788 (518 B) _ZN16GuiderLevelPrint13preTestShaperEv
    //   GuiderLevelPrint::preTestShaper();
    // 0x00191990 (2 B) _ZN16GuiderLevelPrint12doRecommendXEv
    //   GuiderLevelPrint::doRecommendX();
    // 0x00191994 (2 B) _ZN16GuiderLevelPrint12doRecommendYEv
    //   GuiderLevelPrint::doRecommendY();
    // 0x00191998 (520 B) _ZN16GuiderLevelPrint18completeTestShaperEv
    //   GuiderLevelPrint::completeTestShaper();
    // 0x00191ba0 (52 B) _ZN16GuiderLevelPrint13doStartShaperEv
    //   GuiderLevelPrint::doStartShaper();
    // 0x00191be0 (66 B) _ZN16GuiderLevelPrint15on_back_clickedEv
    //   GuiderLevelPrint::on_back_clicked();
    // 0x00191c24 (72 B) _ZN16GuiderLevelPrint15on_drop_clickedEv
    //   GuiderLevelPrint::on_drop_clicked();
    // 0x00191c6c (456 B) _ZN16GuiderLevelPrintD1Ev
    //   GuiderLevelPrint::~GuiderLevelPrint();
    // 0x00191c6c (456 B) _ZN16GuiderLevelPrintD2Ev
    //   GuiderLevelPrint::~GuiderLevelPrint();
    // 0x00191e34 (8 B) _ZThn8_N16GuiderLevelPrintD1Ev
    //   non-virtual thunk to GuiderLevelPrint::~GuiderLevelPrint();
    // 0x00191e3c (18 B) _ZN16GuiderLevelPrintD0Ev
    //   GuiderLevelPrint::~GuiderLevelPrint();
    // 0x00191e50 (8 B) _ZThn8_N16GuiderLevelPrintD0Ev
    //   non-virtual thunk to GuiderLevelPrint::~GuiderLevelPrint();
    // 0x00191e58 (3156 B) _ZN16GuiderLevelPrint26slot_doAutoCalibrationMeshE7QString
    //   GuiderLevelPrint::slot_doAutoCalibrationMesh(QString);
    // 0x00192aac (612 B) _ZN16GuiderLevelPrint16startSavePrinterEv
    //   GuiderLevelPrint::startSavePrinter();
    // 0x00192d10 (1148 B) _ZN16GuiderLevelPrint9homeFirstEv
    //   GuiderLevelPrint::homeFirst();
    // 0x0019318c (1322 B) _ZN16GuiderLevelPrint17doAutoCalibrationEv
    //   GuiderLevelPrint::doAutoCalibration();
    // 0x001936b8 (1090 B) _ZN16GuiderLevelPrint15startTestShaperEv
    //   GuiderLevelPrint::startTestShaper();
    // 0x00193afc (1030 B) _ZN16GuiderLevelPrintC2EP7QWidget
    //   GuiderLevelPrint::GuiderLevelPrint(QWidget*);
    // 0x00193afc (1030 B) _ZN16GuiderLevelPrintC1EP7QWidget
    //   GuiderLevelPrint::GuiderLevelPrint(QWidget*);
    // 0x00193f04 (3354 B) _ZN16GuiderLevelPrint15showBedMeshInfoE7QString
    //   GuiderLevelPrint::showBedMeshInfo(QString);
    // 0x00194c20 (3592 B) _ZN16GuiderLevelPrint21doAutoCalibrationMeshEv
    //   GuiderLevelPrint::doAutoCalibrationMesh();
    // 0x0026d4f0 (20 B) _ZNK16GuiderLevelPrint10metaObjectEv
    //   GuiderLevelPrint::metaObject() const;
    // 0x0026d504 (456 B) _ZN16GuiderLevelPrint18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderLevelPrint::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d6cc (30 B) _ZN16GuiderLevelPrint25sig_doAutoCalibrationMeshE7QString
    //   GuiderLevelPrint::sig_doAutoCalibrationMesh(QString);
    // 0x0026d6ec (16 B) _ZN16GuiderLevelPrint14sig_recommendXEv
    //   GuiderLevelPrint::sig_recommendX();
    // 0x0026d6fc (16 B) _ZN16GuiderLevelPrint14sig_recommendYEv
    //   GuiderLevelPrint::sig_recommendY();
    // 0x0026d70c (16 B) _ZN16GuiderLevelPrint17sig_shapeCompleteEv
    //   GuiderLevelPrint::sig_shapeComplete();
    // 0x0026d71c (16 B) _ZN16GuiderLevelPrint11sig_saveCfgEv
    //   GuiderLevelPrint::sig_saveCfg();
    // 0x0026d72c (44 B) _ZN16GuiderLevelPrint11qt_metacastEPKc
    //   GuiderLevelPrint::qt_metacast(char const*);
    // 0x0026d758 (48 B) _ZN16GuiderLevelPrint11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderLevelPrint::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char glp_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char glp_assert_ui[( __builtin_offsetof(GuiderLevelPrint, ui) == 0x14) ? 1 : -1];
typedef char glp_assert_points[( __builtin_offsetof(GuiderLevelPrint, m_points) == 0x1c) ? 1 : -1];
typedef char glp_assert_cnt1[( __builtin_offsetof(GuiderLevelPrint, m_cnt1) == 0x148) ? 1 : -1];
typedef char glp_assert_timer[( __builtin_offsetof(GuiderLevelPrint, m_timer) == 0x150) ? 1 : -1];
typedef char glp_assert_size[(sizeof(GuiderLevelPrint) == 0x168) ? 1 : -1];
typedef char glp_assert_serial[( __builtin_offsetof(GuiderLevelPrint, m_serial) == 0x18) ? 1 : -1];
typedef char glp_assert_cnt2[( __builtin_offsetof(GuiderLevelPrint, m_cnt2) == 0x14c) ? 1 : -1];
typedef char glp_assert_remain[( __builtin_offsetof(GuiderLevelPrint, m_remainTime) == 0x154) ? 1 : -1];
typedef char glp_assert_flag158[( __builtin_offsetof(GuiderLevelPrint, m_levelingFlag158) == 0x158) ? 1 : -1];
typedef char glp_assert_bool15c[( __builtin_offsetof(GuiderLevelPrint, m_bool_15c) == 0x15c) ? 1 : -1];
typedef char glp_assert_bool15d[( __builtin_offsetof(GuiderLevelPrint, m_bool_15d) == 0x15d) ? 1 : -1];
typedef char glp_assert_word160[( __builtin_offsetof(GuiderLevelPrint, m_word_160) == 0x160) ? 1 : -1];
typedef char glp_assert_bool164[( __builtin_offsetof(GuiderLevelPrint, m_bool_164) == 0x164) ? 1 : -1];
#endif

#endif // REBREW_SCAFFOLD_GUIDERLEVELPRINT_H

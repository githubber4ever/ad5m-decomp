#ifndef REBREW_SCAFFOLD_LANGUAGE_H
#define REBREW_SCAFFOLD_LANGUAGE_H

#include <QtCore/QMetaObject>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

// Ui_Language::setupUi @0x127384 stores fifteen QToolButton*
// at +0x00..+0x38 (str r6,[r4,#off] after each ctor +
// setObjectName; language_filament_ui.cpp canonical Ui::Language):
// btnPo +0x00 ("btnPo" @0x3b1a90, truncated stock literal),
// btnChinese +0x04, btnEnglish +0x08, btnJapanese +0x0c,
// btnGerman +0x10, btnFrence +0x14, btnSpanish +0x18,
// btnKorean +0x1c, btnItaliano +0x20, btnPortuguese +0x24,
// btnTurkish +0x28, btnRussian +0x2c, btnChineseTra +0x30,
// btnPolish +0x34, toolButton +0x38. No langComboBox slot exists
// in setupUi (initWidget spells it at this+0x14 in that TU's
// shadow view, not a Ui member).
namespace Ui {
struct Language {
    QToolButton *btnPo;         // +0x00 "btnPo"
    QToolButton *btnChinese;    // +0x04 "btnChinese"
    QToolButton *btnEnglish;    // +0x08 "btnEnglish"
    QToolButton *btnJapanese;   // +0x0c "btnJapanese"
    QToolButton *btnGerman;     // +0x10 "btnGerman"
    QToolButton *btnFrence;     // +0x14 "btnFrence"
    QToolButton *btnSpanish;    // +0x18 "btnSpanish"
    QToolButton *btnKorean;     // +0x1c "btnKorean"
    QToolButton *btnItaliano;   // +0x20 "btnItaliano"
    QToolButton *btnPortuguese; // +0x24 "btnPortuguese"
    QToolButton *btnTurkish;    // +0x28 "btnTurkish"
    QToolButton *btnRussian;    // +0x2c "btnRussian"
    QToolButton *btnChineseTra; // +0x30 "btnChineseTra"
    QToolButton *btnPolish;     // +0x34 "btnPolish"
    QToolButton *toolButton;    // +0x38 "toolButton"
};
}

// TU provenance (lane-17 consolidation, re-verified 2026-12-15):
// class TU language.cpp (30/35 matched) -- pressed/clicked bodies in
// language_filament_ui.cpp (e.g. on_btnPortuguese_clicked
// @0x126e88 / on_toolButton_clicked @0x126f8c file-bound there;
// pressed rows RELOC without file= bind), D0 @0x127138 in
// ff_batch7_dtors.cpp; initWidget @0x124024, D1/D2 @0x126f90,
// ctor @0x127154 have no toml row. Moc TU moc_language.cpp (6/7):
// qt_static_metacall @0x26b5d4/.part.0 + @0x26b6c0 in
// moc_language.cpp (the one moc_* TU already class-owned),
// metaObject @0x26b5c0 (moc_meta_object.cpp), confirmLanguage
// @0x26b6d0 (moc_ui_signals.cpp), qt_metacast @0x26b6f4
// (moc_metacast.cpp), qt_metacall @0x26b720 (moc_metacall.cpp)
// -- keep split; rejoining needs toml rehome writes to those
// four sibling TUs, outside this lane's scope.
// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dc748) & vtable (_ZTV @ 0x003dc758)
class Language : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dc200, super=QDialog)
    // .symtab: instLanguage @0x6a20c4 4B .bss sec26; staticMetaObject @0x3dc200 16B .rodata sec15 (super _ZN7QDialog16staticMetaObjectE @0x6a14c8 .bss sec26); qt_meta_stringdata_Language @0x3dc210 703B, qt_meta_data_Language @0x3dc4d0 620B (signalcount 1: confirmLanguage index 0).
    static Language *instLanguage;
    static const QMetaObject staticMetaObject;
    // _ZN8Language25staticMetaObjectExtraDataE @0x3dc860 8B HIDDEN .rodata (SMO word3; Qt 4.8.6 moc extra-data block, paired with SMO @0x3dc200 16B).
    static const void *const staticMetaObjectExtraData[2]; // 8B .rodata {0,qt_static_metacall} (ff_batch9_moc03.cpp QMetaObjectExtraData; lone void* typed it 4B)
public:
    // Layout (language_filament_ui.cpp canonical): ctor @0x127154
    // stores Ui_Language* at +0x14 (str [r4,#20] @0x127178; real
    // QDialog head 0x14). No sig_arg member exists: pressed bodies
    // touch only ui->btn* (style sheets, [ui,#20] loads) and clicked
    // bodies pass the Language_Type enum directly to
    // confirmLanguage (e.g. confirmLanguage(LANG_PORTUGUESE) @
    // 0x126e88); keep ui as sole derived pointer, matching
    // CompletePrintDialog.h sole-ui pattern.
    Ui::Language *ui; // +0x14
    Language(QWidget *parent = 0);
    ~Language();
    void initWidget();
    void confirmLanguage(Language_Type lang);
    void on_btnChinese_pressed();
    void on_btnEnglish_pressed();
    void on_btnJapanese_pressed();
    void on_btnGerman_pressed();
    void on_btnFrence_pressed();
    void on_btnSpanish_pressed();
    void on_btnKorean_pressed();
    void on_btnItaliano_pressed();
    void on_btnPortuguese_pressed();
    void on_btnTurkish_pressed();
    void on_btnRussian_pressed();
    void on_btnChineseTra_pressed();
    void on_btnPolish_pressed();
    void on_btnPortuguese_clicked();
    void on_btnItaliano_clicked();
    void on_btnChinese_clicked();
    void on_btnEnglish_clicked();
    void on_btnJapanese_clicked();
    void on_btnGerman_clicked();
    void on_btnFrence_clicked();
    void on_btnSpanish_clicked();
    void on_btnKorean_clicked();
    void on_btnTurkish_clicked();
    void on_btnRussian_clicked();
    void on_btnChineseTra_clicked();
    void on_btnPolish_clicked();
    void on_toolButton_clicked();
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: confirmLanguage(Language_Type)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   on_btnChinese_pressed()
    //   slot:   on_btnEnglish_pressed()
    //   slot:   on_btnJapanese_pressed()
    //   slot:   on_btnGerman_pressed()
    //   slot:   on_btnFrence_pressed()
    //   slot:   on_btnSpanish_pressed()
    //   slot:   on_btnKorean_pressed()
    //   slot:   on_btnItaliano_pressed()
    //   slot:   on_btnPortuguese_pressed()
    //   slot:   on_btnPortuguese_clicked()
    //   slot:   on_btnChinese_clicked()
    //   slot:   on_btnEnglish_clicked()
    //   slot:   on_btnJapanese_clicked()
    //   slot:   on_btnGerman_clicked()
    //   slot:   on_btnFrence_clicked()
    //   slot:   on_btnSpanish_clicked()
    //   slot:   on_btnKorean_clicked()
    //   slot:   on_btnItaliano_clicked()
    //   slot:   on_toolButton_clicked()
    //   slot:   on_btnTurkish_clicked()
    //   slot:   on_btnTurkish_pressed()
    //   slot:   on_btnRussian_pressed()
    //   slot:   on_btnRussian_clicked()
    //   slot:   on_btnChineseTra_clicked()
    //   slot:   on_btnChineseTra_pressed()
    //   slot:   on_btnPolish_clicked()
    //   slot:   on_btnPolish_pressed()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b5c0: Language::metaObject() const
    // slot[ 1] @ 0x0026b6f4: Language::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b720: Language::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00126f90: Language::~Language()
    // slot[ 4] @ 0x00127138: Language::~Language()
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
    // 0x00124024 (2204 B) _ZN8Language10initWidgetEv
    //   Language::initWidget();
    // 0x001248c0 (742 B) _ZN8Language21on_btnChinese_pressedEv
    //   Language::on_btnChinese_pressed();
    // 0x00124ba8 (742 B) _ZN8Language21on_btnEnglish_pressedEv
    //   Language::on_btnEnglish_pressed();
    // 0x00124e90 (742 B) _ZN8Language22on_btnJapanese_pressedEv
    //   Language::on_btnJapanese_pressed();
    // 0x00125178 (742 B) _ZN8Language20on_btnGerman_pressedEv
    //   Language::on_btnGerman_pressed();
    // 0x00125460 (742 B) _ZN8Language20on_btnFrence_pressedEv
    //   Language::on_btnFrence_pressed();
    // 0x00125748 (742 B) _ZN8Language21on_btnSpanish_pressedEv
    //   Language::on_btnSpanish_pressed();
    // 0x00125a30 (742 B) _ZN8Language20on_btnKorean_pressedEv
    //   Language::on_btnKorean_pressed();
    // 0x00125d18 (742 B) _ZN8Language22on_btnItaliano_pressedEv
    //   Language::on_btnItaliano_pressed();
    // 0x00126000 (742 B) _ZN8Language24on_btnPortuguese_pressedEv
    //   Language::on_btnPortuguese_pressed();
    // 0x001262e8 (742 B) _ZN8Language21on_btnTurkish_pressedEv
    //   Language::on_btnTurkish_pressed();
    // 0x001265d0 (742 B) _ZN8Language21on_btnRussian_pressedEv
    //   Language::on_btnRussian_pressed();
    // 0x001268b8 (742 B) _ZN8Language24on_btnChineseTra_pressedEv
    //   Language::on_btnChineseTra_pressed();
    // 0x00126ba0 (742 B) _ZN8Language20on_btnPolish_pressedEv
    //   Language::on_btnPolish_pressed();
    // 0x00126e88 (20 B) _ZN8Language24on_btnPortuguese_clickedEv
    //   Language::on_btnPortuguese_clicked();
    // 0x00126e9c (20 B) _ZN8Language22on_btnItaliano_clickedEv
    //   Language::on_btnItaliano_clicked();
    // 0x00126eb0 (20 B) _ZN8Language21on_btnChinese_clickedEv
    //   Language::on_btnChinese_clicked();
    // 0x00126ec4 (20 B) _ZN8Language21on_btnEnglish_clickedEv
    //   Language::on_btnEnglish_clicked();
    // 0x00126ed8 (20 B) _ZN8Language22on_btnJapanese_clickedEv
    //   Language::on_btnJapanese_clicked();
    // 0x00126eec (20 B) _ZN8Language20on_btnGerman_clickedEv
    //   Language::on_btnGerman_clicked();
    // 0x00126f00 (20 B) _ZN8Language20on_btnFrence_clickedEv
    //   Language::on_btnFrence_clicked();
    // 0x00126f14 (20 B) _ZN8Language21on_btnSpanish_clickedEv
    //   Language::on_btnSpanish_clicked();
    // 0x00126f28 (20 B) _ZN8Language20on_btnKorean_clickedEv
    //   Language::on_btnKorean_clicked();
    // 0x00126f3c (20 B) _ZN8Language21on_btnTurkish_clickedEv
    //   Language::on_btnTurkish_clicked();
    // 0x00126f50 (20 B) _ZN8Language21on_btnRussian_clickedEv
    //   Language::on_btnRussian_clicked();
    // 0x00126f64 (20 B) _ZN8Language24on_btnChineseTra_clickedEv
    //   Language::on_btnChineseTra_clicked();
    // 0x00126f78 (20 B) _ZN8Language20on_btnPolish_clickedEv
    //   Language::on_btnPolish_clicked();
    // 0x00126f8c (4 B) _ZN8Language21on_toolButton_clickedEv
    //   Language::on_toolButton_clicked();
    // 0x00126f90 (416 B) _ZN8LanguageD2Ev
    //   Language::~Language();
    // 0x00126f90 (416 B) _ZN8LanguageD1Ev
    //   Language::~Language();
    // 0x00127130 (8 B) _ZThn8_N8LanguageD1Ev
    //   non-virtual thunk to Language::~Language();
    // 0x00127138 (18 B) _ZN8LanguageD0Ev
    //   Language::~Language();
    // 0x0012714c (8 B) _ZThn8_N8LanguageD0Ev
    //   non-virtual thunk to Language::~Language();
    // 0x00127154 (560 B) _ZN8LanguageC1EP7QWidget
    //   Language::Language(QWidget*);
    // 0x00127154 (560 B) _ZN8LanguageC2EP7QWidget
    //   Language::Language(QWidget*);
    // 0x0026b5c0 (20 B) _ZNK8Language10metaObjectEv
    //   Language::metaObject() const;
    // 0x0026b5d4 (236 B) _ZN8Language18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   Language::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026b6c0 (16 B) _ZN8Language18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   Language::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b6d0 (34 B) _ZN8Language15confirmLanguageE13Language_Type
    //   Language::confirmLanguage(Language_Type);
    // 0x0026b6f4 (44 B) _ZN8Language11qt_metacastEPKc
    //   Language::qt_metacast(char const*);
    // 0x0026b720 (42 B) _ZN8Language11qt_metacallEN11QMetaObject4CallEiPPv
    //   Language::qt_metacall(QMetaObject::Call, int, void**);
};
// Offset-verified pins (real Qt bases; fail compile on drift).
// ILP32-only: LP64 hosts widen pointers and shift offsets.
// __builtin_offsetof on polymorphic Qt classes warns
// (-Winvalid-offsetof); diagnostic pragma localizes suppression.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char language_assert_qdialog_end[(sizeof(QDialog) == 0x14) ? 1 : -1];
typedef char language_assert_ui[( __builtin_offsetof(Language, ui) == 0x14) ? 1 : -1];
typedef char language_assert_ui_size[(sizeof(Ui::Language) == 0x3c) ? 1 : -1];
typedef char language_assert_size[(sizeof(Language) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

#endif // REBREW_SCAFFOLD_LANGUAGE_H

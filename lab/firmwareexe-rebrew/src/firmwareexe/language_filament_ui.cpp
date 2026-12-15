#include <stdint.h>
#include <stddef.h>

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

// Canonical Filament_Type (printer_dialogs.cpp, ff_batch9_moc18.cpp:
// confirmType(Filament_Type,int) _ZN14SelectFilament11confirmTypeE13Filament_Typei).
// Values proven by on_btn*_clicked asm stores to [this+0x1c]
// (PLA=1/220C @0x1195ec, PLA_CF=2/230C, ABS=3/240C, PETG=4/240C,
// PETG_CF=5/250C, TPU=7/230C, PC=8/270C, PA=6/270C).
enum Filament_Type {
    Filament_None = 0,
    Filament_PLA = 1,
    Filament_PLA_CF = 2,
    Filament_ABS = 3,
    Filament_PETG = 4,
    Filament_PETG_CF = 5,
    Filament_PA = 6,
    Filament_TPU = 7,
    Filament_PC = 8,
    Filament_PAHT = 9,
    Filament_PA_CF = 10,
    Filament_PET_CF = 11,
    Filament_Custom = 12
};

#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>) && __has_include(<QtGui/QToolButton>)
// Real Qt 4.8.6 headers (rebrew_functions.toml rows for this TU carry
// no include path, so this branch is taken only when the caller adds
// -I../../build/upstream-libs/qt-4.8.6/include; verified: all 37
// rows stay RELOC with the real QString, whose inline ~QString()
// (qstring.h:880) emits the same ldrex/strex deref the former local
// stub spelled with inline asm -- see ff_batch8_ui_dialogs.cpp).
#include <QtCore/QString>
#include <QtCore/QObject>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#include <QtGui/QToolButton>
#include <QtCore/QDebug>
#else
class QString {
public:
    // Stock Language TU inlines ~QString (atomic deref + free fallthrough
    // after each setStyleSheet in on_btn*_pressed; cf. ff_batch8_ui_dialogs.cpp
    // stub). Data::deref mirrors Qt 4.8.6 qatomic_armv6.h (no dmb emitted).
    // The inline ldrex/strex loop below is the stub spelling of
    // upstream qatomic_armv6.h; __atomic_sub_fetch collapses the
    // pressed bodies (74B vs 742B stock), so it is not equivalent here.
    struct Data {
        int ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
        inline bool deref() {
            register int newValue;
            register int result;
            asm volatile("0:\n"
                         "ldrex %[newValue], [%[_q_value]]\n"
                         "sub %[newValue], %[newValue], #1\n"
                         "strex %[result], %[newValue], [%[_q_value]]\n"
                         "teq %[result], #0\n"
                         "bne 0b\n"
                         : [newValue] "=&r" (newValue),
                           [result] "=&r" (result),
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            return newValue != 0;
        }
    };
    static Data shared_null;
    Data *d;
    static Data *fromAscii_helper(const char *str, int size = -1);
    inline QString(const char *ch) : d(fromAscii_helper(ch)) {}
    QString();
    QString(const QString &other);
    __attribute__((optimize("-fkeep-inline-functions"))) inline ~QString() { if (__builtin_expect(d->deref(), 0)) return; free(d); }
    static void free(Data *data);
    QString &operator=(const QString &other);
};
#endif

#if !(defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>) && __has_include(<QtGui/QToolButton>))
// Qt 4.8.6 QMetaObject is 16B (superdata/stringdata/data/extradata);
// stock _ZN<cls>16staticMetaObjectE symbols are size 16 in .rodata
// (cf. ff_batch10_ui_core.cpp stub).
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    enum Call { InvokeMetaMethod = 0, ReadProperty = 1, WriteProperty = 2,
                ResetProperty = 3, QueryPropertyDesignable = 4,
                QueryPropertyScriptable = 5, QueryPropertyStored = 6,
                QueryPropertyEditable = 7, QueryPropertyUser = 8,
                CreateInstance = 9 };
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Stock Qt 4.8.6 vtable order (_ZTV14SelectFilament @0x3db628
    // 264B/.rodata, slots 0/1/2 = metaObject/qt_metacast/qt_metacall,
    // slots 3/4 = D1/D0; ff_batch8_ui_dialogs.cpp canonical stub):
    // former ~QWidget-only stub put D1/D0 at slots 0/1, shifting
    // every inherited virtual by -3. The 8 QObject event fillers
    // (slots 5..12) then put QWidget::setVisible at stock slot 13.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    void *d_ptr;
    QObject(QObject *parent = 0);
};

class QWidget : public QObject {
public:
    // Stock slot 12 is QWidget::devType, slot 13 setVisible (+0x34;
    // SelectFilament ctor comment: btnPA setVisible vtable+0x34).
    virtual int devType() const;
    virtual void setVisible(bool visible);
    virtual ~QWidget();
    bool close();
    void setStyleSheet(const QString &styleSheet);
};

class QToolButton : public QWidget {
public:
    void setText(const QString &text);
};

class QDialog : public QWidget {
public:
    QDialog(QWidget *parent = 0);
    virtual void setVisible(bool visible);
};

#endif

// TU layout: single -O2 batch TU (local Qt stubs, no Qt -I path).
// Attribution: all 37 bodies are first-party FUNCTION (FlashForge
// SelectFilament/Language UI, .symtab FILE selectFilament.cpp/language.cpp),
// never LIBRARY. Toml rows 0x001248c0..0x00126ba0 (13 pressed handlers)
// are sourceless orphans (size+cflags+RELOC only, no file/kind/symbol/name):
// do NOT apply plain `rebrew source register` to this file without
// review: --dry-run currently reports 37 functions, but the orphans
// still lack file/kind/name/symbol, so any apply must first backfill
// those per VA from the SYMBOL annotation lines below (stock symtab
// symbols `_ZN8Language21on_btnChinese_pressedEv` etc.), not guessed
// names; do not match-lib these VAs against Qt/third_party.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only, at
// -O2 -std=gnu++11): 40 RELOC (10106B) = 24 bound FUNCTION rows
// here + the 13 pressed orphans above + 1 already-sourceless
// LIBRARY (_ZN7QStringD1Ev @0x0003ca10, 36B, note 'Qt 4.8.6')
// + 2 D0 dtors bound to ff_batch7_dtors.cpp (_ZN14SelectFilamentD0Ev
// @0x00119890 + _ZN8LanguageD0Ev @0x00127138, 18B each) -- emission
// overlap only, VA ownership stays with the sibling TU.
// 0 no-row candidates, 0 new LIBRARY rows: Qt 4.8.6 is DT_NEEDED
// and these VAs are first-party FUNCTION orphans, never LIBRARY.
// Toolchain-archive cross-check (Linaro 4.9.4 libstdc++.a): its
// only 5 target matches (170B) are already-recorded LIBRARY rows
// (@0x00033054/0x00033184 .part.2/.part.3, @0x00042fec, plus
// std::ctype do_widen/do_narrow @0x0005dbd0/0x001f3370 mis-noted
// 'Qt 4.8.6' in the toml -- toml owner to retag to libstdc++);
// libgcc.a matches 0 (lane-13 re-verified: libstdc++.a dry-run 5
// matched/170B, 0 no-row; libgcc.a 0). Upstream flag-grid probes
// (zlib -O3, qrencode -O2, rtmpdump -O2, tinyxml2 -O0 -fPIC
// -fno-exceptions) likewise hit only already-recorded LIBRARY
// rows, 0 FUNCTION conflicts (third_party sources now empty, so
// upstream probes cannot be re-run until `make setup-submodules`).
// The 13 orphans carry size+cflags+RELOC+similarity only (no
// file/kind/symbol/name); binding them is the toml owner's
// `source register`/rename lane from the SYMBOL anchors below.
// Bodies grouped class-owned in VA order: SelectFilament
// 0x001195d8..0x001196e4, then Language pressed+clicked
// 0x001248c0..0x00126f8c (pressed 0x001248c0..0x00126ba0 before
// clicked 0x00126e88..0x00126f8c, contiguous in language.cpp
// .symtab range; previously pressed bodies trailed clicked out
// of VA order). Unanchored Language dtor 0x00126f90 / ctor
// 0x00127154 trail on_toolButton_clicked 0x00126f8c.
// Original per-class TUs (.symtab FILE symbols): selectFilament.cpp
// (FUNC range covering 0x001195d8..0x001196e4) and language.cpp
// (0x001248c0..0x00126f8c); moc twins moc_selectFilament.cpp
// (qt_static_metacall.part.0 0x0026b29c) and moc_language.cpp
// (0x0026b5d4) stay separate moc TUs per ff_batch9_moc15.cpp policy.
// Cross-file consolidation blocked by file scope: splitting this
// file into selectfilament.cpp/language.cpp (or merging into
// moc_language.cpp) requires creating/rebinding files outside
// this run's allowed paths (rebrew source rehome), so bodies
// stay grouped class-owned here in VA order; no VA move is
// possible here without touching forbidden files. In-file
// grouping already matches stock: SelectFilament bodies
// 0x1195d8..0x1196e4 first, Language pressed+clicked
// 0x1248c0..0x126f8c second, both -O2 plain.
// Consolidation recheck 2026-12-15 (rebrew 6.154.0, lane 13):
// planner (cpp_elf_import.py consolidate) maps
// selectFilament.cpp->selectfilament.cpp (15 matched/19, 5
// movable, all -O2) and language.cpp->language.cpp (30
// matched/35, 3 movable, all -O2); live rehome 0x1195d8 to
// this file still errors "does not define
// SelectFilament::chooseFilamentFinished" and destinations
// stay outside this lane's writable scope, so bodies stay
// grouped class-owned VA-ordered here (37 anchors, all -O2).
// Inline asm in stub QString::Data::deref (default no-Qt path)
// mirrors upstream qatomic_armv6.h only; real-Qt path uses the
// stock header inline -- not counted as a bound body.

namespace Ui {
// Ui::SelectFilament layout per Ui_SelectFilament::setupUi
// @0x00119af8 (11 pointer slots, sizeof 0x2c): objectName stores
// onePagewidget +0x00 (@0x3a6278), btnPLA +0x04, btnABS +0x08,
// btnPETG +0x0c, btnTPU +0x10, btnPETG_CF +0x14, btnPLA_CF +0x18,
// defineType +0x1c, btnPC +0x20, btnPA +0x24, toolButton +0x28
// (.rodata names @0x3b04e0..0x3b0674 in store order).
class SelectFilament {
public:
    QWidget *onePagewidget; // +0x00
    QToolButton *btnPLA; // +0x04
    QToolButton *btnABS; // +0x08
    QToolButton *btnPETG; // +0x0c
    QToolButton *btnTPU; // +0x10
    QToolButton *btnPETG_CF; // +0x14
    QToolButton *btnPLA_CF; // +0x18
    QToolButton *defineType; // +0x1c
    QToolButton *btnPC; // +0x20
    QToolButton *btnPA; // +0x24
    QToolButton *toolButton; // +0x28
    void setupUi(QDialog *SelectFilament);
};
// Ui::Language layout per Ui_Language::setupUi @0x00127384:
// str r6,[r4,#off] after each QToolButton ctor + setObjectName:
// +0x00 QToolButton* setObjectName "btnPo" @0x3b1a90 (movw/movt
// @0x127442, str r6,[r4] @0x12744c, ctor PLT @0x12743e with r1 =
// dialog parent, size 0x14 @0x127430 -- same ctor+size pattern as
// btnChinese..btnPolish/toolButton below; stock .rodata literal is
// the truncated "btnPo", no longer name evidenced), then
// btnChinese +0x04 ("btnChinese" @0x3997f4, str @0x1274e6),
// btnEnglish +0x08 ("btnEnglish" @0x399940, str @0x127582),
// btnJapanese +0x0c, btnGerman +0x10, btnFrence +0x14,
// btnSpanish +0x18, btnKorean +0x1c, btnItaliano +0x20,
// btnPortuguese +0x24, btnTurkish +0x28, btnRussian +0x2c,
// btnChineseTra +0x30, btnPolish +0x34, toolButton +0x38
// (all QToolButton in setupUi).
// Language::on_btn*_pressed load ui->btn* at these offsets
// (ldr [ui,#off]); slot +0x00 never loaded there. Class definition
// (not forward decl) so pressed bodies in this TU can access members.
class Language {
public:
    QToolButton *btnPo; // +0x00 (setObjectName "btnPo" @0x3b1a90)
    QToolButton *btnChinese; // +0x04
    QToolButton *btnEnglish; // +0x08
    QToolButton *btnJapanese; // +0x0c
    QToolButton *btnGerman; // +0x10
    QToolButton *btnFrence; // +0x14
    QToolButton *btnSpanish; // +0x18
    QToolButton *btnKorean; // +0x1c
    QToolButton *btnItaliano; // +0x20
    QToolButton *btnPortuguese; // +0x24
    QToolButton *btnTurkish; // +0x28
    QToolButton *btnRussian; // +0x2c
    QToolButton *btnChineseTra; // +0x30
    QToolButton *btnPolish; // +0x34
    QToolButton *toolButton; // +0x38
    void setupUi(QDialog *Language);
};
}

// Verified by RTTI (_ZTI14SelectFilament base == _ZTI7QDialog).
// Ctor @0x001198ac: `movs r0,#44; _Znwj`, `str r0,[r4,#20]` stores
// the `new Ui::SelectFilament` at +0x14, then
// Ui_SelectFilament::setupUi(@0x00119af8) is called with
// `ldr r0,[r4,#20]` -- ui at +0x14 proven, typed pointer-only here.
class SelectFilament : public QDialog {
public:
    // +0x04..0x13: stub-QDialog-relative pad (stock Qt fields
    // unmodelled); no body in this TU accesses this range.
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
    // real QDialog is 0x14: ui lands at +0x14 with no pad
#else
    uint8_t pad0[0x14 - sizeof(QDialog)];
#endif
    Ui::SelectFilament *ui; // +0x14 (ctor str @0x1198d0, setupUi arg @0x1199c6)
    int m_temp;            // +0x18 (str [this+0x18] in on_btn*_clicked, e.g. 220 @0x1195f0)
    Filament_Type m_type;  // +0x1c (str [this+0x1c], e.g. 1 @0x1195f2); sizeof 0x20 (`movs r0,#32` @0x11f6be in UnloadFilament::on_showFilamentType_clicked)
    // _ZN14SelectFilament18instSelectFilamentE @0x006a2068 (.bss, 4B);
    // declaration-only here (printer_dialogs.cpp canonical decl).
    static SelectFilament *instSelectFilament;

    SelectFilament(QWidget *parent = 0);
    virtual ~SelectFilament();
    void confirmType(Filament_Type type, int temp);
    void chooseFilamentFinished(Filament_Type type);
    // Declared-only (bodies in ff_batch7_extra.cpp; mangled
    // _ZN14SelectFilament12getTempValueEi @0x001196b0 stores
    // [this,#24]/[this,#28] == m_temp/m_type, confirming offsets).
    void getTempValue(int temp);
    void on_defineType_clicked();

    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnTPU_clicked();
    void on_btnPC_clicked();
    void on_btnPA_clicked();
    void on_toolButton_clicked();
};

// Verified by RTTI (_ZTI8Language base == _ZTI7QDialog).
// Head per ff_batch8_ui_dialogs.cpp canonical decl: ui at +0x14.
// Ctor @0x00127154: `movs r0,#60; _Znwj` @0x12716a (sizeof
// Ui::Language == 15 pointers == 0x3c), `str r0,[r4,#20]`
// @0x127178 stores the `new Ui::Language` at +0x14, later loaded
// `ldr r0,[r4,#20]` @0x12726c for Ui_Language::setupUi. (The
// second `movs r0,#24` @0x12717a is a QString Data alloc for
// setWindowTitle, not Ui::Language; sizeof(Language)==0x18 is
// proven by the `movs r0,#24; _Znwj` @0x19d672 in
// MachineInfo::on_btnLanguage_clicked, cf. assert below.)
// Ui::Language defined above (pressed bodies access ui->btn*;
// clicked bodies do not).
class Language : public QDialog {
public:
    // +0x04..0x13: stock QDialog/QWidget interior (stub-QDialog-relative
    // pad; sibling canonical decl ff_batch8_ui_dialogs.cpp spells the
    // identical pad). No member in this range is accessed by any body
    // in this TU (pressed/clicked load only ui+0x14), so no evidenced
    // name can be recovered here without inventing one.
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
    // real QDialog is 0x14: ui lands at +0x14 with no pad
#else
    uint8_t pad0[0x14 - sizeof(QDialog)];
#endif
    Ui::Language *ui; // +0x14
    // _ZN8Language12instLanguageE @0x006a20c4 (.bss, 4B); storage
    // owned elsewhere, declaration-only here (ff_batch8_ui_dialogs.cpp
    // canonical decl).
    static Language *instLanguage;
    Language(QWidget *parent = 0);
    virtual ~Language();
    void confirmLanguage(Language_Type lang);
    void initWidget();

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
};

// Offset pins (stub-QDialog-relative pads keep these TU-local; they
// guard against accidental pad edits here). Language::ui asserted
// only on 32-bit targets: on 64-bit hosts void* alignment shifts it.
// static_assert needs C++11; these rows carry no toml cflags pin, so
// a default-flag compile (project -O2, no -std) rejects them even
// though the functions match. Guards emit no code, so the bytes are
// unchanged under either flag set (cf. machine_info.cpp).
#if __cplusplus >= 201103L
#if __SIZEOF_POINTER__ == 4
static_assert(offsetof(Language, ui) == 0x14, "Language::ui");
static_assert(sizeof(Language) == 0x18, "Language size (_Znwj 0x18 @0x19d672)");
#endif
/* SelectFilament inherits virtual QWidget: offsetof is
 * conditionally-supported (-Winvalid-offsetof) though layout is
 * pinned by stock str [this+0x18]/[this+0x1c] stores. Diagnostic
 * pragma emits no code; bytes unchanged. */
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
#if __SIZEOF_POINTER__ == 4
static_assert(offsetof(SelectFilament, ui) == 0x14, "SelectFilament::ui");
static_assert(offsetof(SelectFilament, m_temp) == 0x18, "SelectFilament::m_temp");
static_assert(offsetof(SelectFilament, m_type) == 0x1c, "SelectFilament::m_type");
#endif
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#if __SIZEOF_POINTER__ == 4
static_assert(sizeof(SelectFilament) == 0x20, "SelectFilament size");
#endif
#endif

// ============================================================
// SelectFilament (0x001195d8..0x001196e4, 10 bound bodies here;
// stock TU selectFilament.cpp, moc twin moc_selectFilament.cpp
// 0x0026b29c stays separate)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001195d8
// SYMBOL: _ZN14SelectFilament22chooseFilamentFinishedE13Filament_Type
void SelectFilament::chooseFilamentFinished(Filament_Type type)
{
    confirmType(type, m_temp);
    close();
}

// ADDRESS: FIRMWAREEXE 0x001195ec
// SYMBOL: _ZN14SelectFilament17on_btnPLA_clickedEv
void SelectFilament::on_btnPLA_clicked()
{
    m_temp = 220;
    m_type = Filament_PLA;
    chooseFilamentFinished(Filament_PLA);
}

// ADDRESS: FIRMWAREEXE 0x001195f8
// SYMBOL: _ZN14SelectFilament20on_btnPLA_CF_clickedEv
void SelectFilament::on_btnPLA_CF_clicked()
{
    m_temp = 230;
    m_type = Filament_PLA_CF;
    chooseFilamentFinished(Filament_PLA_CF);
}

// ADDRESS: FIRMWAREEXE 0x00119604
// SYMBOL: _ZN14SelectFilament17on_btnABS_clickedEv
void SelectFilament::on_btnABS_clicked()
{
    m_temp = 240;
    m_type = Filament_ABS;
    chooseFilamentFinished(Filament_ABS);
}

// ADDRESS: FIRMWAREEXE 0x00119610
// SYMBOL: _ZN14SelectFilament18on_btnPETG_clickedEv
void SelectFilament::on_btnPETG_clicked()
{
    m_temp = 240;
    m_type = Filament_PETG;
    chooseFilamentFinished(Filament_PETG);
}

// ADDRESS: FIRMWAREEXE 0x0011961c
// SYMBOL: _ZN14SelectFilament21on_btnPETG_CF_clickedEv
void SelectFilament::on_btnPETG_CF_clicked()
{
    m_temp = 250;
    m_type = Filament_PETG_CF;
    chooseFilamentFinished(Filament_PETG_CF);
}

// ADDRESS: FIRMWAREEXE 0x00119628
// SYMBOL: _ZN14SelectFilament17on_btnTPU_clickedEv
void SelectFilament::on_btnTPU_clicked()
{
    m_temp = 230;
    m_type = Filament_TPU;
    chooseFilamentFinished(Filament_TPU);
}

// ADDRESS: FIRMWAREEXE 0x00119634
// SYMBOL: _ZN14SelectFilament16on_btnPC_clickedEv
void SelectFilament::on_btnPC_clicked()
{
    m_temp = 270;
    m_type = Filament_PC;
    chooseFilamentFinished(Filament_PC);
}

// ADDRESS: FIRMWAREEXE 0x00119644
// SYMBOL: _ZN14SelectFilament16on_btnPA_clickedEv
void SelectFilament::on_btnPA_clicked()
{
    m_temp = 270;
    m_type = Filament_PA;
    chooseFilamentFinished(Filament_PA);
}

// ADDRESS: FIRMWAREEXE 0x001196e4
// SYMBOL: _ZN14SelectFilament21on_toolButton_clickedEv
void SelectFilament::on_toolButton_clicked()
{
    close();
}

// ~SelectFilament @0x001196e8 (D1, 416B, _ZN14SelectFilamentD1Ev;
// no ADDRESS anchor: unbound, cf. ff_batch7_extra.cpp dialog-D1
// pattern -- qDebug file+"~SelectFilament" (strings
// ../source/dialog/selectFilament.cpp @0x3b0700 / ~SelectFilament
// @0x3b0709), delete ui, instSelectFilament = 0, QDialog D2 tail).
SelectFilament::~SelectFilament()
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/dialog/selectFilament.cpp" << "~SelectFilament";
#endif
    instSelectFilament = 0;
    delete ui;
}

// SelectFilament ctor @0x001198ac (C1/C2, 588B,
// _ZN14SelectFilamentC1EP7QWidget; no ADDRESS anchor: unbound).
// Stock order: QDialog(parent), ui(new Ui::SelectFilament),
// qDebug, setupUi, setAttribute(WA_DeleteOnClose),
// setWindowFlags(FramelessWindowHint), setStyleSheet(fromAscii
// "background-color: rgba(0, 0, 0, 30);" @0x3a9748), move(0, 0),
// m_temp = 220 ([this,#0x18]), m_type = 0 ([this,#0x1c]),
// ui->btnPA->setVisible(true) (ui+0x24, vtable+0x34),
// ui->btnPC->setVisible(true) (ui+0x20).
SelectFilament::SelectFilament(QWidget *parent) : QDialog(parent), ui(new Ui::SelectFilament)
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/dialog/selectFilament.cpp" << "SelectFilament";
#endif
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet(QString::fromAscii("background-color: rgba(0, 0, 0, 30);"));
    move(0, 0);
#endif
    m_temp = 220;
    m_type = (Filament_Type)0;
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
    ui->btnPA->setVisible(true);
    ui->btnPC->setVisible(true);
#endif
}

// ============================================================
// Language (0x001248c0..0x00126f8c: 13 pressed 0x001248c0..0x00126ba0
// + 14 clicked 0x00126e88..0x00126f8c, one contiguous class block;
// stock TU language.cpp, moc twin moc_language.cpp 0x0026b5d4
// stays separate)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001248c0
// SYMBOL: _ZN8Language21on_btnChinese_pressedEv
void Language::on_btnChinese_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00124ba8
// SYMBOL: _ZN8Language21on_btnEnglish_pressedEv
void Language::on_btnEnglish_pressed()
{
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00124e90
// SYMBOL: _ZN8Language22on_btnJapanese_pressedEv
void Language::on_btnJapanese_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00125178
// SYMBOL: _ZN8Language20on_btnGerman_pressedEv
void Language::on_btnGerman_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00125460
// SYMBOL: _ZN8Language20on_btnFrence_pressedEv
void Language::on_btnFrence_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00125748
// SYMBOL: _ZN8Language21on_btnSpanish_pressedEv
void Language::on_btnSpanish_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00125a30
// SYMBOL: _ZN8Language20on_btnKorean_pressedEv
void Language::on_btnKorean_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00125d18
// SYMBOL: _ZN8Language22on_btnItaliano_pressedEv
void Language::on_btnItaliano_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00126000
// SYMBOL: _ZN8Language24on_btnPortuguese_pressedEv
void Language::on_btnPortuguese_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x001262e8
// SYMBOL: _ZN8Language21on_btnTurkish_pressedEv
void Language::on_btnTurkish_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x001265d0
// SYMBOL: _ZN8Language21on_btnRussian_pressedEv
void Language::on_btnRussian_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x001268b8
// SYMBOL: _ZN8Language24on_btnChineseTra_pressedEv
void Language::on_btnChineseTra_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPolish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x00126ba0
// SYMBOL: _ZN8Language20on_btnPolish_pressedEv
void Language::on_btnPolish_pressed()
{
    ui->btnEnglish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChinese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnGerman->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnJapanese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnFrence->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnSpanish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnKorean->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnItaliano->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnPortuguese->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnTurkish->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnChineseTra->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnRussian->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// Language clicked bodies (0x00126e88..0x00126f8c, 14 bound bodies)
// continue the pressed block above in the same stock TU
// language.cpp — one contiguous Language class block, VA-ordered.

// ADDRESS: FIRMWAREEXE 0x00126e88
// SYMBOL: _ZN8Language24on_btnPortuguese_clickedEv
void Language::on_btnPortuguese_clicked()
{
    confirmLanguage(LANG_PORTUGUESE);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126e9c
// SYMBOL: _ZN8Language22on_btnItaliano_clickedEv
void Language::on_btnItaliano_clicked()
{
    confirmLanguage(LANG_ITALIANO);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126eb0
// SYMBOL: _ZN8Language21on_btnChinese_clickedEv
void Language::on_btnChinese_clicked()
{
    confirmLanguage(LANG_CHINESE);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126ec4
// SYMBOL: _ZN8Language21on_btnEnglish_clickedEv
void Language::on_btnEnglish_clicked()
{
    confirmLanguage(LANG_ENGLISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126ed8
// SYMBOL: _ZN8Language22on_btnJapanese_clickedEv
void Language::on_btnJapanese_clicked()
{
    confirmLanguage(LANG_JAPANESE);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126eec
// SYMBOL: _ZN8Language20on_btnGerman_clickedEv
void Language::on_btnGerman_clicked()
{
    confirmLanguage(LANG_GERMAN);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f00
// SYMBOL: _ZN8Language20on_btnFrence_clickedEv
void Language::on_btnFrence_clicked()
{
    confirmLanguage(LANG_FRENCH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f14
// SYMBOL: _ZN8Language21on_btnSpanish_clickedEv
void Language::on_btnSpanish_clicked()
{
    confirmLanguage(LANG_SPANISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f28
// SYMBOL: _ZN8Language20on_btnKorean_clickedEv
void Language::on_btnKorean_clicked()
{
    confirmLanguage(LANG_KOREAN);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f3c
// SYMBOL: _ZN8Language21on_btnTurkish_clickedEv
void Language::on_btnTurkish_clicked()
{
    confirmLanguage(LANG_TURKISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f50
// SYMBOL: _ZN8Language21on_btnRussian_clickedEv
void Language::on_btnRussian_clicked()
{
    confirmLanguage(LANG_RUSSIAN);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f64
// SYMBOL: _ZN8Language24on_btnChineseTra_clickedEv
void Language::on_btnChineseTra_clicked()
{
    confirmLanguage(LANG_CHINESE_TRA);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f78
// SYMBOL: _ZN8Language20on_btnPolish_clickedEv
void Language::on_btnPolish_clicked()
{
    confirmLanguage(LANG_POLISH);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00126f8c
// SYMBOL: _ZN8Language21on_toolButton_clickedEv
void Language::on_toolButton_clicked()
{
    close();
}

// ~Language @0x00126f90 (D1, 416B, _ZN8LanguageD1Ev; no ADDRESS
// anchor: unbound, cf. ff_batch7_extra.cpp dialog-D1 pattern --
// qDebug file+"~Language" (strings ../source/dialog/language.cpp
// @0x3b1a98 / ~Language @0x3b1a6c), delete ui, instLanguage = 0,
// QDialog D2 tail).
Language::~Language()
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/dialog/language.cpp" << "~Language";
#endif
    instLanguage = 0;
    delete ui;
}

// Language ctor @0x00127154 (C1/C2, 560B, _ZN8LanguageC1EP7QWidget;
// no ADDRESS anchor: unbound). Stock order: QDialog(parent),
// ui(new Ui::Language), qDebug, setupUi, setAttribute
// (WA_DeleteOnClose), setWindowFlags(FramelessWindowHint),
// setStyleSheet(fromAscii "background-color: rgba(0, 0, 0, 30);"
// @0x3a9748), move(0, 0), initWidget().
Language::Language(QWidget *parent) : QDialog(parent), ui(new Ui::Language)
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/dialog/language.cpp" << "Language";
#endif
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet(QString::fromAscii("background-color: rgba(0, 0, 0, 30);"));
    move(0, 0);
#endif
    initWidget();
}

// TU boundary (consolidation review): moc_show_camera_picture.cpp,
// class-owned moc TU for ShowCameraPicture only (renamed from
// ff_batch9_moc21.cpp), -O2 per rebrew-functions.toml, VA-contiguous
// 0x0026ca6c (.part.0, 104B LOCAL) + 0x0026cad4 (qt_static_metacall,
// 8B HIDDEN) under STT_FILE moc_showCameraPicture.cpp; qt_metacall
// @0x0026cb28 is in the same original TU (bound VA row lives in
// moc_metacall.cpp). Already a single-class moc TU, kept separate
// from moc_language.cpp/camera_ui.cpp: merging distinct moc TUs or
// -O0/-O2-mismatched helpers would collapse the -O2 .part.0 split
// (see qt_metacall comment below). Rename done via rebrew source
// rehome short-name form per VA (file-only form refuses C++ method
// names; batched two-VA form refuses shared definition), then
// name/symbol restored to the qualified/mangled forms. Verified:
// rebrew test --no-promote here 2/2 (0x26ca6c RELOC, 0x26cad4 EXACT);
// qt_metacall @0x26cb28 row stays in moc_metacall.cpp (plain -O2,
// same flags; moving that row here would rewrite the toml binding
// for a definition that already lives out-of-line below as the
// .part.0 split caller -- duplicate-symbol risk, no TU gain).
// Keep separate.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (2 FUNCTION rows: .part.0 RELOC + qt_static_metacall EXACT, first-party moc);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.

#include <stdint.h>
#include <vector>

struct QMetaObject {
    // Stock: OBJECT size 16, .rodata (e.g.
    // _ZN17ShowCameraPicture16staticMetaObjectE @0x3de8f8:
    // {superdata@0x6a14c8 (_ZN7QDialog16staticMetaObjectE),
    // stringdata@0x3de908 (_ZL36qt_meta_stringdata_ShowCameraPicture
    // OBJECT 308 .rodata), data@0x3dea3c
    // (_ZL30qt_meta_data_ShowCameraPicture OBJECT 340 .rodata:
    // header [6,0,0,0,14,14,0,0,0,0,0,0,0,2], then
    // 2 signals at name offsets 19/40 -- indexes 0/1 below match
    // QMetaObject::activate calls and moc_ui_signals.cpp emitters),
    // extradata@0x3decb8
    // (_ZN17ShowCameraPicture25staticMetaObjectExtraDataE
    // {0, qt_static_metacall})}). Field
    // names/types per Qt 4.8.6 qobjectdefs.h QMetaObject::d
    // (superdata/stringdata/data/extradata, extradata const void*;
    // ff_batch9_moc20.cpp precedent) -- prior d_* names and the
    // void* static_metacall word contradicted both. Empty stub
    // would be size 1. No TU body accesses these words, so the
    // rename is codegen-neutral.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    // Qt 4.8.6 qobjectdefs.h Call order (InvokeMetaMethod..CreateInstance);
    // only InvokeMetaMethod is compared by bodies below, so spelling
    // the full enum is codegen-neutral (verified by rebrew test).
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    // Stock Qt 4.8.6 slot order (_ZTV17ShowCameraPicture @0x3debb0
    // OBJECT 264 .rodata, primary vtable words 2..6 =
    // metaObject _ZNK17ShowCameraPicture10metaObjectEv @0x26ca59,
    // qt_metacast @0x26cafd, qt_metacall @0x26cb29, D1 0x16d459,
    // D0 0x16d7c5; correctly qt_metacall is slot 2/+0x08, not
    // slot 0). This
    // qt_metacall-only stub intentionally keeps the former order:
    // reordering to the full spine (metaObject/qt_metacast added,
    // ~QObject last) flips the HIDDEN wrapper qt_static_metacall
    // 0x0026cad4 EXACT->NEAR_MATCHING (branch to .part.0 distance
    // changes, verified 2026-12-13) via IPA clone layout -- same
    // trap documented in moc_metacall.cpp. No tested body below
    // dispatches through this stub vtable (activate/slots +
    // QDialog::qt_metacall only), so codegen is unaffected.
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Canonical chain per moc_metacall.cpp/ff_batch9_qwidget_thunks.cpp:
// QDialog:QWidget:QObject (stub QWidget adds no data members, so
// mangling _ZN7QDialog11qt_metacall... is unchanged).
class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// Canonical data layout per camera_ui.cpp / ff_batch11_print_wifi.cpp
// (verified offsets; this moc TU's bodies dispatch slots only and
// touch no members, so naming the layout below is
// codegen-neutral except where noted).
// QWidget base is 0x14 in stock (ui at +0x20 under it); the stub
// QWidget above is vptr-only, so pad0 keeps derived offsets aligned.
// QList template stub below is layout-identical to camera_ui.cpp's
// single-Data* QList (4B; initWidgetShow clear at +0x18). The
// print_wifi warning is about the *real* Qt QList (dtor/cleanup
// emission in that TU's ctor/dtor bodies); this moc TU defines no
// ctor/dtor, so the stub twin is codegen-neutral here (verified by
// rebrew test). Forward-declared QPushButton/QCheckBox pointers are
// size-identical to the former void* arrays (moc bodies dispatch
// slots only).
class QPushButton;
class QCheckBox;
class QLabel;
// Qt 4.8.6 qpair.h: QPair<T1,T2> { T1 first; T2 second; }; only
// spelled here so QList<QPair<QString,QString>> below matches the
// canonical ShowCameraPicture.h m_pairList type (4B QList slot);
// this moc TU defines no ctor/dtor, so no QPair/QList code emits.
template <typename T1, typename T2>
struct QPair {
    T1 first;
    T2 second;
};
class QString {
public:
    struct Data *d; // +0x00 (4B, qstring.h Data *d)
    // Real Qt 4.8.6 qstring.h: QString(const char*) delegates to
    // fromAscii_helper(str,-1); ~QString() declared so the TU's
    // file-local ICON_PATH below earns the stock __aeabi_atexit
    // registration in _GLOBAL__sub_I (see ICON_PATH note). Bodies
    // below touch no QString member, so codegen is unchanged.
    static Data *fromAscii_helper(const char *str, int size);
    QString(const char *str) : d(fromAscii_helper(str, -1)) {}
    ~QString();
};
// Stock moc_showCameraPicture.cpp TU owns a file-local ICON_PATH
// (_ZL9ICON_PATH, 4B .bss; 173 copies in .symtab, no GLOBAL
// _Z9ICON_PATH) initialized from ":/res/icon/" (@0x397850) -- the
// sole dynamic initializer in _GLOBAL__sub_I
// _ZN17ShowCameraPicture18qt_static_metacall... @0x3a074 (54B:
// fromAscii_helper + str + __aeabi_atexit tail). Defined here so
// that initializer is emitted with the stock qt_static_metacall
// naming (first emitted symbol in this TU is qt_static_metacall
// below; ICON_PATH precedes it textually but is file-local, cf.
// ff_batch11_dialogs.cpp ICON_PATH precedent).
static QString ICON_PATH = QString(":/res/icon/");
template <typename T>
class QList {
public:
    // Qt 4.8.6 qlist.h: union { QListData p; QListData::Data *d; }
    // sole member (4B); named Data* per upstream (was void*).
    struct Data;
    struct QListData { Data *d; };
    union {
        QListData p;
        Data *d;
    };
};
struct Ui_ShowCameraPicture; // full layout in camera_ui.cpp/ff_batch11_print_wifi.cpp (+0x68)
struct CameraFileItem {
    uint8_t data[20]; // +0x00 (20B element; canonical camera_ui.cpp/ff_batch11_print_wifi.cpp)
};
enum ShowCameraImageVideo {
    ShowCamera_Image = 0,
    ShowCamera_Video = 1
};

class ShowCameraPicture : public QDialog { // _ZTI17ShowCameraPicture @0x3deba4 OBJECT 12 .rodata (words {__si_class_type_info vtable 0x6a1508, name 0x3deb90 "17ShowCameraPicture", base _ZTI7QDialog @0x6a17f0 OBJECT 12 .bss sec26})
public:
    static const QMetaObject staticMetaObject;
    // _ZN17ShowCameraPicture25staticMetaObjectExtraDataE @0x3decb8
    // 8B GLOBAL HIDDEN .rodata (SMO word3 extradata={0,0x26cad5}
    // = {0, qt_static_metacall Thumb+1}); real type per Qt 4.8.6
    // qobjectdefs.h is QMetaObjectExtraData {objects*, static_metacall}
    // (8B ARM32; ff_batch9_moc03.cpp precedent) -- a lone
    // `static const void*` would type it 4B. Decl-only (moc TU owns
    // definition); no body here touches it, codegen-neutral.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Singleton _ZN17ShowCameraPicture21instShowCameraPictureE
    // @0x6a2160 OBJECT 4 .bss (sec26): canonical spelling per
    // include/classes/ShowCameraPicture.h + camera_ui.cpp /
    // ff_batch11_kb_temp.cpp (ShowCameraPicture*). Decl-only here:
    // this moc TU's bodies dispatch slots only and touch no
    // statics, so adding the decl is codegen-neutral (verified by
    // rebrew test); prior absence misstated the class's global
    // storage vs every sibling TU.
    static ShowCameraPicture *instShowCameraPicture;
    uint8_t pad0[0x14];                 // +0x04..+0x17 (stub QObject vptr at +0x00; stock QWidget/QObject words)
    QList<QString> m_selectedList;      // +0x18 (4B; camera_ui.cpp initWidgetShow QList::clear)
    QList<QPair<QString, QString> > m_pairList; // +0x1c (4B; canonical ShowCameraPicture.h: ctor shared_null @0x1726ec, QList<QPair<...>>D1 @0x172950/@0x16d750 -- was pad1 here, same slot)
    Ui_ShowCameraPicture *ui;           // +0x20
    std::vector<CameraFileItem> m_files; // +0x24 (12B)
    ShowCameraImageVideo m_mode;        // +0x30
    QString m_curPath;                  // +0x34 (4B; canonical ShowCameraPicture.h: shared_null str.w [this,#52] @0x17271e, QStringD1 cleanup @0x172970/dtor @0x16d69e -- was pad3 here, same slot)
    QPushButton *m_picBtns[4];          // +0x38 (canonical camera_ui.cpp/print_wifi TU)
    QCheckBox *m_checkBoxes[4];          // +0x48 (canonical camera_ui.cpp/print_wifi TU)
    QLabel *m_labels[4];                // +0x58 (16B; canonical ShowCameraPicture.h: ctor ui loads @0x1727fc..@0x172804, visibleBtn @0x16cc7c -- was pad4 head here, same span)
    uint8_t pad4[0x6c - 0x68];          // +0x68..+0x6b (canonical pad_68, ctor zero @0x17280c; unnamed)
    int m_page;                         // +0x6c
    uint8_t pad5[0x7c - 0x70];
    bool m_bSelectMode;                 // +0x7c
    bool m_bSelectAll;                  // +0x7d (on_selectAllBtn_clicked ldrb/strb [this,#0x7d] @0x16d0fa/@0x16d10c; on_back_clicked strb 0 @0x172176; include/classes/ShowCameraPicture.h canonical -- was implicit tail pad here)
    void on_back_clicked();
    void on_up_pressed();
    void on_down_pressed();
    void on_copyBtn_clicked();
    void slot_click_btn_clicked();
    void on_selectAllBtn_clicked();
    void on_deleteBtn_clicked();
    void slot_usbRemove();
    void on_select_clicked();
    void on_selectCancel_clicked();
    void slot_copySuccessful();
    void slot_copyFailed();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// Offset pins (canonical camera_ui.cpp / include/classes/
// ShowCameraPicture.h: m_selectedList +0x18, ui +0x20 under the 0x14
// real QDialog base, m_page +0x6c, m_bSelectMode +0x7c, sizeof 0x80;
// typedef-char form kept because this TU's stub QObject is vptr-only
// so pins must fail loudly if the stub pad0 ever drifts -- the
// canonical pins in ShowCameraPicture.h cannot compile here).
typedef char ShowCameraPicture_m_selectedList_at_0x18[__builtin_offsetof(ShowCameraPicture, m_selectedList) == 0x18 ? 1 : -1];
typedef char ShowCameraPicture_m_pairList_at_0x1c[__builtin_offsetof(ShowCameraPicture, m_pairList) == 0x1c ? 1 : -1];
typedef char ShowCameraPicture_m_curPath_at_0x34[__builtin_offsetof(ShowCameraPicture, m_curPath) == 0x34 ? 1 : -1];
typedef char ShowCameraPicture_m_labels_at_0x58[__builtin_offsetof(ShowCameraPicture, m_labels) == 0x58 ? 1 : -1];
typedef char ShowCameraPicture_ui_at_0x20[__builtin_offsetof(ShowCameraPicture, ui) == 0x20 ? 1 : -1];
typedef char ShowCameraPicture_m_mode_at_0x30[__builtin_offsetof(ShowCameraPicture, m_mode) == 0x30 ? 1 : -1];
typedef char ShowCameraPicture_m_picBtns_at_0x38[__builtin_offsetof(ShowCameraPicture, m_picBtns) == 0x38 ? 1 : -1];
typedef char ShowCameraPicture_m_checkBoxes_at_0x48[__builtin_offsetof(ShowCameraPicture, m_checkBoxes) == 0x48 ? 1 : -1];
typedef char ShowCameraPicture_m_page_at_0x6c[__builtin_offsetof(ShowCameraPicture, m_page) == 0x6c ? 1 : -1];
typedef char ShowCameraPicture_m_bSelectMode_at_0x7c[__builtin_offsetof(ShowCameraPicture, m_bSelectMode) == 0x7c ? 1 : -1];
typedef char ShowCameraPicture_m_bSelectAll_at_0x7d[__builtin_offsetof(ShowCameraPicture, m_bSelectAll) == 0x7d ? 1 : -1];
typedef char ShowCameraPicture_size_0x80[sizeof(ShowCameraPicture) == 0x80 ? 1 : -1];
// ADDRESS: FIRMWAREEXE 0x0026ca6c
// SYMBOL: _ZN17ShowCameraPicture18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026cad4
// SYMBOL: _ZN17ShowCameraPicture18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ShowCameraPicture::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ShowCameraPicture *_t = static_cast<ShowCameraPicture *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: _t->on_back_clicked(); break;
        case 3: _t->on_up_pressed(); break;
        case 4: _t->on_down_pressed(); break;
        case 5: _t->on_copyBtn_clicked(); break;
        case 6: _t->slot_click_btn_clicked(); break;
        case 7: _t->on_selectAllBtn_clicked(); break;
        case 8: _t->on_deleteBtn_clicked(); break;
        case 9: _t->slot_usbRemove(); break;
        case 10: _t->on_select_clicked(); break;
        case 11: _t->on_selectCancel_clicked(); break;
        case 12: _t->slot_copySuccessful(); break;
        case 13: _t->slot_copyFailed(); break;
        default: ;
        }
    }
}
// ShowCameraPicture::qt_metacall (stock 0x0026cb28, moc_showCameraPicture.cpp
// .symtab TU; bound VA row lives in moc_metacall.cpp) must stay defined
// out-of-line HERE: rebinding proves this by compiling THIS file alone, and
// the -O2 partial-inline split that yields the bound .part.0 (0x0026ca6c,
// 104B) + HIDDEN wrapper qt_static_metacall (0x0026cad4, 8B) only occurs
// when the in-TU qt_metacall caller calls qt_static_metacall. Deleting it
// collapses the split (single 106B symbol, EXTRACT_ERROR/SIZE_MISMATCH).
// Same mechanism as moc_language.cpp. The duplicate mangled definition
// across moc TUs is never linked together by rebrew (per-function compare).
int ShowCameraPicture::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0) return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14) qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}

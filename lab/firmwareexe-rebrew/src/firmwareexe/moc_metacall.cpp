#include <string>
#include <stdint.h>

// TU layout: moc qt_metacall dispatchers in VA (0x00267xxx..0x00272xxx)
// order, one class block each. qt_static_metacall bodies for individual
// classes live in their ff_batch9_mocNN.cpp / moc_*.cpp units (e.g.
// GuiderStart ff_batch9_moc07.cpp, PlayCameraVideo ff_batch9_moc22.cpp,
// AppClient moc_app_client.cpp; SetTempDialog's static body is in
// ff_batch7_moc.cpp); do not fold them in here. The one exception is
// HttpCmdManager::qt_static_metacall @0x0026fee0 below, kept with its
// in-class qt_metacall (see VA-order note at that definition).
// UpdateMainDialog is the
// canonical split: qt_metacall @0x0026d078 below (VA-ordered between
// UpdateFirmwareDialog @0x0026cf3c and Scanner @0x0026d248), while
// qt_static_metacall @0x0026cf78/.part.1 + 0x0026d004 stays in
// ff_batch9_moc23.cpp -- its _b9_seed pins the .part.1 clone numbering
// (see that TU) and the inline body here must not be folded in. All
// bound rows use the project -O2 default per rebrew-functions.toml;
// bodies unchanged. Attribution: bound rows here are first-party
// FUNCTION, not LIBRARY (HttpCmdManager::qt_static_metacall
// @0x0026fee0 is sourceless pending a FUNCTION bind; see its note).
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, match-lib
// --dry-run only): zero LIBRARY rows bound here (74 FUNCTION/
// RELOC first-party moc rows, 2662B, plus sourceless
// HttpCmdManager::qt_static_metacall @0x0026fee0 pending FUNCTION
// bind, never LIBRARY; toolchain-archive probes libstdc++.a
// 5/170B already LIBRARY, libc_nonshared.a 5/96B not yet tomled
// (__libc_csu_init @0x003975d0 64B RELOC, __libc_csu_fini
// @0x00397610 2B EXACT, __stat/__fstat/stat64 @0x00397614/
// 0x00397620/0x0039762c 10B RELOC each -- toml-owner --apply,
// out of this TU's scope), libgcc.a/libsupc++.a 0; upstream
// source-dir dry-runs zlib 29/-O3 15392B, libqrencode 32/-O2
// 3350B, librtmp 56/-O2 6798B, paho-mqtt-c 156/-O3 -fPIC 22264B
// -- all already LIBRARY) touch none of this TU's VAs.
// Do not hand-edit toml.
// Bases/super-calls follow ff_batch9_qwidget_thunks.cpp (59f6d5c: _ZTI +
// staticMetaObject superdata vs firmwareExe): QDialog/QWidget/QMainWindow/
// QApplication-derived classes dispatch via that base's qt_metacall, not
// QObject:: directly. QObject-derived remains for the rest.
// Decl-only class blocks here (no body in this TU; do not fold the
// bodies in -- they stay bound in their sibling moc units, same -O2
// default, rehome needs the rebrew lane): SelectDialog @0x00269908 and
// NetworkEth @0x0026aeec and GuiderPrintState @0x0026d7e0 in
// moc_metacast.cpp; ProgressDialog @0x00269b58, ShowFirmwareLogs
// @0x0026d0ec, GuiderComplete @0x0026d858, AutoCloseDialog @0x0026d8cc,
// GlobalApplication @0x0026e054, LcdProtect @0x0026e0c8, ResumeDialog
// @0x00271c84, WaitMovieBtn @0x002720bc in ff_batch7_moc.cpp. The
// decls are super-calls of later classes in this TU (e.g. GuiderWifi
// via GuiderPrintState), so they stay declaration-only here.

// Stock Qt 4.8.6 QMetaObject is 16B: _ZN16UpdateMainDialog16staticMetaObjectE
// @0x3dfaf0 OBJECT sec15 16B; real qobjectdefs.h nests the four words
// in private `d` (superdata/stringdata/data/extradata, data is
// `const uint*`), same offsets/size (moc_meta_object.cpp canonical
// stub). Former flat `void *extraData` tail conflicted with that type
// across TUs (dropping const on extradata). This TU only passes
// QMetaObject* around; the typed tail keeps sizeof honest and is
// codegen-neutral for qt_metacall (cf. ff_batch9_moc03.cpp).
struct QMetaObject {
    // Qt 4.8.6 qobjectdefs.h Call enumerators in order (canonical
    // ff_batch9_moc03.cpp / ff_batch9_moc07.cpp stubs); this TU
    // only compares InvokeMetaMethod, so completing the enum is
    // codegen-neutral and keeps the shared type identical across TUs.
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
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    // Stock Qt 4.8.6 vtable order per moc_meta_object.cpp canonical stub
    // and ff_batch9_moc03.cpp _ZTV11FlashConfig @0x3dc0f8 (252B, .rodata):
    // slot0 metaObject, slot1 qt_metacast, slot2 qt_metacall (+0x08 from
    // vptr), slot3 D1, slot4 D0. Former "~QObject first" spine placed
    // qt_metacall at slot1 (wrong offset). Declaring metaObject/
    // qt_metacast (defined in moc_meta_object.cpp, not emitted here)
    // restores slot2; this TU owns no vtable (key function metaObject
    // lives there), so emitted qt_metacall bodies are unchanged.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
};

class QWidget : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QMainWindow : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QApplication : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// No _Z*qt_static_metacall_part0* symbol exists in firmwareExe .symtab
// (grep count 0): stock qt_metacall calls the class-local
// _ZN<Klass>18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// clone directly (Home @0x267a38 -> 0x267988, Filament @0x2681fc ->
// 0x268194). These are TU-local shims in the ff_batch9_moc10.cpp
// pattern: defining them here (never extern) keeps -O2 IPA emitting
// the .part.0 clone; they are not symbols of the binary.
void qt_static_metacall_part0(QObject *_o, int _id);
void qt_static_metacall_part0_a(QObject *_o, int _id, void **_a);

class MainWindow : public QMainWindow {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~MainWindow();
// ADDRESS: FIRMWAREEXE 0x00267944
// SYMBOL: _ZN10MainWindow11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QMainWindow::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 149)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 149;
        }
        return _id;
    }
};
MainWindow::~MainWindow() {}

class Home : public QDialog {
public:
    virtual ~Home();
// ADDRESS: FIRMWAREEXE 0x00267a18
// SYMBOL: _ZN4Home11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 14, 1))
                qt_static_metacall_part0_a(this, _id, _a);
            _id -= 14;
        }
        return _id;
    }
};
Home::~Home() {}

class ShowFileList : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~ShowFileList();
// ADDRESS: FIRMWAREEXE 0x00267cac
// SYMBOL: _ZN12ShowFileList11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 31)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 31;
        }
        return _id;
    }
};
ShowFileList::~ShowFileList() {}

class Filament : public QDialog {
public:
    virtual ~Filament();
// ADDRESS: FIRMWAREEXE 0x002681e0
// SYMBOL: _ZN8Filament11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
Filament::~Filament() {}

class MoreInfo : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~MoreInfo();
// ADDRESS: FIRMWAREEXE 0x002685e0
// SYMBOL: _ZN8MoreInfo11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 100)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 100;
        }
        return _id;
    }
};
MoreInfo::~MoreInfo() {}

class PreBuild : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~PreBuild();
// ADDRESS: FIRMWAREEXE 0x00268c3c
// SYMBOL: _ZN8PreBuild11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 15)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 15;
        }
        return _id;
    }
};
PreBuild::~PreBuild() {}

class PrintList : public QObject {
public:
    virtual ~PrintList();
// ADDRESS: FIRMWAREEXE 0x00268cb0
// SYMBOL: _ZN9PrintList11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
PrintList::~PrintList() {}

class Serial : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~Serial();
// ADDRESS: FIRMWAREEXE 0x00268d90
// SYMBOL: _ZN6Serial11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 1)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 1;
        }
        return _id;
    }
};
Serial::~Serial() {}

class SerialObject : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~SerialObject();
// ADDRESS: FIRMWAREEXE 0x002696f8
// SYMBOL: _ZN12SerialObject11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 34)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 34;
        }
        return _id;
    }
};
SerialObject::~SerialObject() {}

class HotPlug : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~HotPlug();
// ADDRESS: FIRMWAREEXE 0x00269880
// SYMBOL: _ZN7HotPlug11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 3)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 3;
        }
        return _id;
    }
};
HotPlug::~HotPlug() {}

class SelectDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class ConfirmDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~ConfirmDialog();
// ADDRESS: FIRMWAREEXE 0x002699a4
// SYMBOL: _ZN13ConfirmDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
ConfirmDialog::~ConfirmDialog() {}

class PrintCompleteDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~PrintCompleteDialog();
// ADDRESS: FIRMWAREEXE 0x00269a94
// SYMBOL: _ZN19PrintCompleteDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 6)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 6;
        }
        return _id;
    }
};
PrintCompleteDialog::~PrintCompleteDialog() {}

class WaitMovieDialog : public QDialog {
public:
    virtual ~WaitMovieDialog();
// ADDRESS: FIRMWAREEXE 0x00269b08
// SYMBOL: _ZN15WaitMovieDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
WaitMovieDialog::~WaitMovieDialog() {}

class ProgressDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~Wifi();
// ADDRESS: FIRMWAREEXE 0x00269f90
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 13)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 13;
        }
        return _id;
    }
};
} // namespace WIFINAMESPACE
WIFINAMESPACE::Wifi::~Wifi() {}

class NetworkWifi : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~NetworkWifi();
// ADDRESS: FIRMWAREEXE 0x0026a210
// SYMBOL: _ZN11NetworkWifi11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 23)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 23;
        }
        return _id;
    }
};
NetworkWifi::~NetworkWifi() {}

class OneLableDialog : public QDialog {
public:
    virtual ~OneLableDialog();
// ADDRESS: FIRMWAREEXE 0x0026a284
// SYMBOL: _ZN14OneLableDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
OneLableDialog::~OneLableDialog() {}

class NetworkEth : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class NetworkHot : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~NetworkHot();
// ADDRESS: FIRMWAREEXE 0x0026aff4
// SYMBOL: _ZN10NetworkHot11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 5)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 5;
        }
        return _id;
    }
};
NetworkHot::~NetworkHot() {}

class NetworkStatic : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~NetworkStatic();
// ADDRESS: FIRMWAREEXE 0x0026b0dc
// SYMBOL: _ZN13NetworkStatic11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 4)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 4;
        }
        return _id;
    }
};
NetworkStatic::~NetworkStatic() {}

class SetTempDialog : public QDialog {
public:
    virtual ~SetTempDialog();
// ADDRESS: FIRMWAREEXE 0x0026b234
// SYMBOL: _ZN13SetTempDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 20, 1))
                qt_static_metacall_part0_a(this, _id, _a);
            _id -= 20;
        }
        return _id;
    }
};
SetTempDialog::~SetTempDialog() {}

class SelectFilament : public QDialog {
public:
    virtual ~SelectFilament();
// ADDRESS: FIRMWAREEXE 0x0026b32c
// SYMBOL: _ZN14SelectFilament11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 12, 1))
                qt_static_metacall_part0_a(this, _id, _a);
            _id -= 12;
        }
        return _id;
    }
};
SelectFilament::~SelectFilament() {}

class LoadFilament : public QWidget {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~LoadFilament();
// ADDRESS: FIRMWAREEXE 0x0026b3d4
// SYMBOL: _ZN12LoadFilament11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QWidget::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 8)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 8;
        }
        return _id;
    }
};
LoadFilament::~LoadFilament() {}

class UnloadFilament : public QWidget {
public:
    virtual ~UnloadFilament();
// ADDRESS: FIRMWAREEXE 0x0026b4c4
// SYMBOL: _ZN14UnloadFilament11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QWidget::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 18, 1))
                qt_static_metacall_part0_a(this, _id, _a);
            _id -= 18;
        }
        return _id;
    }
};
UnloadFilament::~UnloadFilament() {}

class ClearFilament : public QWidget {
public:
    virtual ~ClearFilament();
// ADDRESS: FIRMWAREEXE 0x0026b534
// SYMBOL: _ZN13ClearFilament11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QWidget::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
ClearFilament::~ClearFilament() {}

class FlashConfig : public QWidget {
public:
    virtual ~FlashConfig();
// ADDRESS: FIRMWAREEXE 0x0026b598
// SYMBOL: _ZN11FlashConfig11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QWidget::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
FlashConfig::~FlashConfig() {}

class Language : public QDialog {
public:
    virtual ~Language();
// ADDRESS: FIRMWAREEXE 0x0026b720
// SYMBOL: _ZN8Language11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 28, 1))
                qt_static_metacall_part0_a(this, _id, _a);
            _id -= 28;
        }
        return _id;
    }
};
Language::~Language() {}

class SetParameter : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~SetParameter();
// ADDRESS: FIRMWAREEXE 0x0026b808
// SYMBOL: _ZN12SetParameter11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 5)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 5;
        }
        return _id;
    }
};
SetParameter::~SetParameter() {}

class CloudDownLoadProgress : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~CloudDownLoadProgress();
// ADDRESS: FIRMWAREEXE 0x0026b894
// SYMBOL: _ZN21CloudDownLoadProgress11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
CloudDownLoadProgress::~CloudDownLoadProgress() {}

class ClientAPI : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~ClientAPI();
// ADDRESS: FIRMWAREEXE 0x0026c244
// SYMBOL: _ZN9ClientAPI11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 1)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 1;
        }
        return _id;
    }
};
ClientAPI::~ClientAPI() {}

class PolarConfig : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~PolarConfig();
// ADDRESS: FIRMWAREEXE 0x0026c40c
// SYMBOL: _ZN11PolarConfig11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 7)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 7;
        }
        return _id;
    }
};
PolarConfig::~PolarConfig() {}

class ShowCameraPicture : public QDialog {
public:
    virtual ~ShowCameraPicture();
// ADDRESS: FIRMWAREEXE 0x0026cb28
// SYMBOL: _ZN17ShowCameraPicture11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 14, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 14;
        }
        return _id;
    }
};
ShowCameraPicture::~ShowCameraPicture() {}

class ShowBigPicture : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~ShowBigPicture();
// ADDRESS: FIRMWAREEXE 0x0026cbf8
// SYMBOL: _ZN14ShowBigPicture11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 7)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 7;
        }
        return _id;
    }
};
ShowBigPicture::~ShowBigPicture() {}

class PlayCameraVideo : public QDialog {
public:
    virtual ~PlayCameraVideo();
// ADDRESS: FIRMWAREEXE 0x0026ccdc
// SYMBOL: _ZN15PlayCameraVideo11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 8, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 8;
        }
        return _id;
    }
};
PlayCameraVideo::~PlayCameraVideo() {}

class CustomTemp : public QDialog {
public:
    virtual ~CustomTemp();
// ADDRESS: FIRMWAREEXE 0x0026ce28
// SYMBOL: _ZN10CustomTemp11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 19, 1))
                qt_static_metacall_part0_a(this, _id, _a);
            _id -= 19;
        }
        return _id;
    }
};
CustomTemp::~CustomTemp() {}

class WaitTempArrive : public QDialog {
public:
    virtual ~WaitTempArrive();
// ADDRESS: FIRMWAREEXE 0x0026ceb4
// SYMBOL: _ZN14WaitTempArrive11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
WaitTempArrive::~WaitTempArrive() {}

class UpdateFirmwareDialog : public QDialog {
public:
    virtual ~UpdateFirmwareDialog();
// ADDRESS: FIRMWAREEXE 0x0026cf3c
// SYMBOL: _ZN20UpdateFirmwareDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
UpdateFirmwareDialog::~UpdateFirmwareDialog() {}

class UpdateMainDialog : public QDialog {
public:
    virtual ~UpdateMainDialog();
// ADDRESS: FIRMWAREEXE 0x0026d078
// SYMBOL: _ZN16UpdateMainDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 16, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 16;
        }
        return _id;
    }
};
UpdateMainDialog::~UpdateMainDialog() {}

class ShowFirmwareLogs : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class Scanner : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~Scanner();
// ADDRESS: FIRMWAREEXE 0x0026d248
// SYMBOL: _ZN7Scanner11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 5)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 5;
        }
        return _id;
    }
};
Scanner::~Scanner() {}

class WeightAdjust : public QDialog {
public:
    virtual ~WeightAdjust();
// ADDRESS: FIRMWAREEXE 0x0026d2f8
// SYMBOL: _ZN12WeightAdjust11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 9, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 9;
        }
        return _id;
    }
};
WeightAdjust::~WeightAdjust() {}

class DelayDialog : public QDialog {
public:
    virtual ~DelayDialog();
// ADDRESS: FIRMWAREEXE 0x0026d380
// SYMBOL: _ZN11DelayDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
DelayDialog::~DelayDialog() {}

class GuiderStart : public QDialog {
public:
    virtual ~GuiderStart();
// ADDRESS: FIRMWAREEXE 0x0026d408
// SYMBOL: _ZN11GuiderStart11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
GuiderStart::~GuiderStart() {}

class GuiderFilament : public QDialog {
public:
    virtual ~GuiderFilament();
// ADDRESS: FIRMWAREEXE 0x0026d4c4
// SYMBOL: _ZN14GuiderFilament11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 10, 1))
                qt_static_metacall_part0_a(this, _id, _a);
            _id -= 10;
        }
        return _id;
    }
};
GuiderFilament::~GuiderFilament() {}

class GuiderLevelPrint : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~GuiderLevelPrint();
// ADDRESS: FIRMWAREEXE 0x0026d758
// SYMBOL: _ZN16GuiderLevelPrint11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 25)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 25;
        }
        return _id;
    }
};
GuiderLevelPrint::~GuiderLevelPrint() {}

class GuiderPrintState : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class GuiderComplete : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class AutoCloseDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class License : public QDialog {
public:
    virtual ~License();
// ADDRESS: FIRMWAREEXE 0x0026d95c
// SYMBOL: _ZN7License11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 4, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 4;
        }
        return _id;
    }
};
License::~License() {}

class SetFanDialog : public QDialog {
public:
    virtual ~SetFanDialog();
// ADDRESS: FIRMWAREEXE 0x0026d9ec
// SYMBOL: _ZN12SetFanDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 4, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 4;
        }
        return _id;
    }
};
SetFanDialog::~SetFanDialog() {}

class MachineInfo : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~MachineInfo();
// ADDRESS: FIRMWAREEXE 0x0026de5c
// SYMBOL: _ZN11MachineInfo11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 84)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 84;
        }
        return _id;
    }
};
MachineInfo::~MachineInfo() {}

class ChangeFilament : public QWidget {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~ChangeFilament();
// ADDRESS: FIRMWAREEXE 0x0026df08
// SYMBOL: _ZN14ChangeFilament11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QWidget::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 8)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 8;
        }
        return _id;
    }
};
ChangeFilament::~ChangeFilament() {}

class MaintenanceDialog : public QDialog {
public:
    virtual ~MaintenanceDialog();
// ADDRESS: FIRMWAREEXE 0x0026df98
// SYMBOL: _ZN17MaintenanceDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
MaintenanceDialog::~MaintenanceDialog() {}

class MakeImg : public QDialog {
public:
    virtual ~MakeImg();
// ADDRESS: FIRMWAREEXE 0x0026e004
// SYMBOL: _ZN7MakeImg11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
MakeImg::~MakeImg() {}

class GlobalApplication : public QApplication {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class LcdProtect : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


struct Ui_QrencodeApp;
class QrencodeApp : public QWidget {
public:
    // Canonical slots per ff_batch9_moc22.cpp QrencodeApp meta
    // table (6 methods, verified vs _ZL24qt_meta_data_QrencodeApp
    // @0x3e3598, 180B sec15: 6 methods, 0 signals; _ZTI11QrencodeApp
    // @0x3e365c 12B base _ZTI7QWidget @0x6a1188, _ZTV11QrencodeApp
    // @0x3e3668 252B) + flashforge_ui.cpp
    // (ui @+0x14, ctor @0x1aea59 str [this,#20]). The former
    // m_isNetWork bool @+0x18 (.bss @0x6a1c94) had no .symtab
    // symbol at that VA and no DWARF member (instQrencodeApp
    // itself is @0x6a2308, 4B .bss sec26; ctor zeroes +0x1c,
    // never +0x18), so it is dropped: qt_metacall touches no
    // field, codegen-neutral. Declared-only here.
    // Offsets: stub QWidget carries vptr only (4B, no d_ptr/data
    // members), so pad0 is 0x10 to land ui at +0x14 -- the same
    // absolute offset the flat-head siblings reach. qt_metacall
    // (slot count 6) unchanged.
    uint8_t pad0[0x10];
    Ui_QrencodeApp *ui; // +0x14 (flashforge_ui.cpp)
    void showUserName(bool show);
    void showUserThum(bool show);
    void showNoNetwork();
    void connectLost();
    void onQrAutoRefresh();
    void on_back_clicked();
    void on_out_clicked();
    void on_refresh_clicked();
    void updateUserInfo();
    void onGetUserInfoResult(int res);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~QrencodeApp();
// ADDRESS: FIRMWAREEXE 0x0026e160
// SYMBOL: _ZN11QrencodeApp11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QWidget::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 6)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 6;
        }
        return _id;
    }
};
QrencodeApp::~QrencodeApp() {}

class AppClient : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~AppClient();
// ADDRESS: FIRMWAREEXE 0x0026fe9c
// SYMBOL: _ZN9AppClient11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 96)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 96;
        }
        return _id;
    }
};
AppClient::~AppClient() {}

class HttpCmdManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    inline void sigCmdMsg(std::string _t1)
    {
        void *_a[] = { 0, static_cast<void *>(&_t1) };
        QMetaObject::activate(this, &staticMetaObject, 0, _a);
    }
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~HttpCmdManager();
// ADDRESS: FIRMWAREEXE 0x00270000
// SYMBOL: _ZN14HttpCmdManager11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 1)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 1;
        }
        return _id;
    }
};
HttpCmdManager::~HttpCmdManager() {}

// VA-order note: this qt_static_metacall (0x0026fee0) precedes the
// inline qt_metacall anchor (0x00270000) inside the class above in
// firmwareExe, but the inline body must stay in-class; anchor order
// here is therefore class-block order, not strict VA order.
// Body below carries ADDRESS/SYMBOL annotations and byte-matches
// RELOC, but its rebrew-functions.toml row is file-less
// (no file/name/kind/symbol binding); bind it as FUNCTION via the
// rebrew metadata CLI (toml-owner work, never by hand-edit).
// Register probe (re-checked 2026-12-14, rebrew 6.154.0): `source
// register` derives _HttpCmdManager::qt_static_metacall (demangled,
// absent from obj) -> EXTRACT_ERROR under `test --all`; `source
// binding rebind 0x0026fee0 --name HttpCmdManager::qt_static_metacall
// --symbol _ZN14HttpCmdManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
// --dry-run` fails "outside the target/shared source discovery
// roots" (project source_ext unset -> .c-only discovery); rehome
// refuses C++ method names. Moving this body to its stock
// moc_HttpCmdManager.cpp TU also needs that TU (new file) plus a
// toml rebind, so it stays class-block-adjacent here.
// ADDRESS: FIRMWAREEXE 0x0026fee0
// SYMBOL: _ZN14HttpCmdManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void HttpCmdManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        HttpCmdManager *_t = static_cast<HttpCmdManager *>(_o);
        switch (_id) {
        case 0: _t->sigCmdMsg((*reinterpret_cast<std::string *>(_a[1]))); break;
        default: ;
        }
    }
}

class GlobalDomainManager : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~GlobalDomainManager();
// ADDRESS: FIRMWAREEXE 0x00270184
// SYMBOL: _ZN19GlobalDomainManager11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
GlobalDomainManager::~GlobalDomainManager() {}

class ExtruderTypeInfo : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~ExtruderTypeInfo();
// ADDRESS: FIRMWAREEXE 0x002702c0
// SYMBOL: _ZN16ExtruderTypeInfo11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 10)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 10;
        }
        return _id;
    }
};
ExtruderTypeInfo::~ExtruderTypeInfo() {}

class NetworkMode : public QDialog {
public:
    virtual ~NetworkMode();
// ADDRESS: FIRMWAREEXE 0x00270350
// SYMBOL: _ZN11NetworkMode11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 3, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 3;
        }
        return _id;
    }
};
NetworkMode::~NetworkMode() {}

class InputCamera : public QObject {
public:
    virtual ~InputCamera();
// ADDRESS: FIRMWAREEXE 0x0027154c
// SYMBOL: _ZN11InputCamera11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
InputCamera::~InputCamera() {}

class RTMPControl : public QObject {
public:
    virtual ~RTMPControl();
// ADDRESS: FIRMWAREEXE 0x00271594
// SYMBOL: _ZN11RTMPControl11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
RTMPControl::~RTMPControl() {}

class CameraControl : public QObject {
public:
    virtual ~CameraControl();
// ADDRESS: FIRMWAREEXE 0x002715dc
// SYMBOL: _ZN13CameraControl11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
CameraControl::~CameraControl() {}

class CameraFacade : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~CameraFacade();
// ADDRESS: FIRMWAREEXE 0x0027169c
// SYMBOL: _ZN12CameraFacade11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
CameraFacade::~CameraFacade() {}

class TestQrencode : public QDialog {
public:
    virtual ~TestQrencode();
// ADDRESS: FIRMWAREEXE 0x00271710
// SYMBOL: _ZN12TestQrencode11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
TestQrencode::~TestQrencode() {}

class CompletePrintDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~CompletePrintDialog();
// ADDRESS: FIRMWAREEXE 0x002717ac
// SYMBOL: _ZN19CompletePrintDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 4)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 4;
        }
        return _id;
    }
};
CompletePrintDialog::~CompletePrintDialog() {}

class ErrorDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~ErrorDialog();
// ADDRESS: FIRMWAREEXE 0x0027184c
// SYMBOL: _ZN11ErrorDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
ErrorDialog::~ErrorDialog() {}

class GuiderWifi : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~GuiderWifi();
// ADDRESS: FIRMWAREEXE 0x00271ad0
// SYMBOL: _ZN10GuiderWifi11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 24)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 24;
        }
        return _id;
    }
};
GuiderWifi::~GuiderWifi() {}

class GuiderQrencode : public QWidget {
public:
    virtual ~GuiderQrencode();
// ADDRESS: FIRMWAREEXE 0x00271b6c
// SYMBOL: _ZN14GuiderQrencode11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QWidget::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 5, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 5;
        }
        return _id;
    }
};
GuiderQrencode::~GuiderQrencode() {}

class DrawWidget : public QDialog {
public:
    virtual ~DrawWidget();
// ADDRESS: FIRMWAREEXE 0x00271c10
// SYMBOL: _ZN10DrawWidget11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (__builtin_expect(_id < 8, 1))
                qt_static_metacall_part0(this, _id);
            _id -= 8;
        }
        return _id;
    }
};
DrawWidget::~DrawWidget() {}

class ResumeDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class UncompressDialog : public QDialog {
public:
    virtual ~UncompressDialog();
// ADDRESS: FIRMWAREEXE 0x00271cf0
// SYMBOL: _ZN16UncompressDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
UncompressDialog::~UncompressDialog() {}

class UncompressPrint : public QDialog {
public:
    virtual ~UncompressPrint();
// ADDRESS: FIRMWAREEXE 0x00271d38
// SYMBOL: _ZN15UncompressPrint11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
UncompressPrint::~UncompressPrint() {}

class RecoveryProgressDialog : public QDialog {
public:
    virtual ~RecoveryProgressDialog();
// ADDRESS: FIRMWAREEXE 0x00271d80
// SYMBOL: _ZN22RecoveryProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
RecoveryProgressDialog::~RecoveryProgressDialog() {}

class CancelDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~CancelDialog();
// ADDRESS: FIRMWAREEXE 0x00271df4
// SYMBOL: _ZN12CancelDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
CancelDialog::~CancelDialog() {}

class NimManager : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~NimManager();
// ADDRESS: FIRMWAREEXE 0x00272040
// SYMBOL: _ZN10NimManager11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 9)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 9;
        }
        return _id;
    }
};
NimManager::~NimManager() {}

class WaitMovieBtn : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class OssLogUploader : public QObject {
public:
    virtual ~OssLogUploader();
// ADDRESS: FIRMWAREEXE 0x00272128
// SYMBOL: _ZN14OssLogUploader11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QObject::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
OssLogUploader::~OssLogUploader() {}

class CloudSliceQueueDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~CloudSliceQueueDialog();
// ADDRESS: FIRMWAREEXE 0x0027219c
// SYMBOL: _ZN21CloudSliceQueueDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
CloudSliceQueueDialog::~CloudSliceQueueDialog() {}

class CloudSliceProgressDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual ~CloudSliceProgressDialog();
// ADDRESS: FIRMWAREEXE 0x0027223c
// SYMBOL: _ZN24CloudSliceProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        if (_c == QMetaObject::InvokeMetaMethod) {
            if (_id < 2)
                qt_static_metacall(this, _c, _id, _a);
            _id -= 2;
        }
        return _id;
    }
};
CloudSliceProgressDialog::~CloudSliceProgressDialog() {}

class CloudTaskLoadingDialog : public QDialog {
public:
    virtual ~CloudTaskLoadingDialog();
// ADDRESS: FIRMWAREEXE 0x002722b0
// SYMBOL: _ZN22CloudTaskLoadingDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
CloudTaskLoadingDialog::~CloudTaskLoadingDialog() {}

class CloudDecompressingDialog : public QDialog {
public:
    virtual ~CloudDecompressingDialog();
// ADDRESS: FIRMWAREEXE 0x002722f8
// SYMBOL: _ZN24CloudDecompressingDialog11qt_metacallEN11QMetaObject4CallEiPPv
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a)
    {
        _id = QDialog::qt_metacall(_c, _id, _a);
        if (_id < 0)
            return _id;
        return _id;
    }
};
CloudDecompressingDialog::~CloudDecompressingDialog() {}

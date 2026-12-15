// TU: ff_batch9_qwidget_thunks.cpp - QWidget multiple-inheritance
// destructor thunk cluster (all -O2). Each class block defines an empty
// destructor whose compiler-emitted _ZThn8_ adjustment thunks are the
// matched bodies (D1/D0 pairs, 8B each); primary D1/D0/D2 bodies live in
// ff_batch7_dtors.cpp / moc_metacall.cpp and slot bodies in
// ff_batch7_ui2.cpp / ff_batch11_dialogs.cpp. Consolidation boundary
// (original-link .symtab VA): QWidget/QDialog/QMainWindow thunk pairs run
// @0x49128..0x265f20 strictly VA-ordered (each pair is the _ZThn8_
// emitted alongside its class's primary dtor in the defining TU, grouped
// here by thunk kind only). The ServerListener ffsdk
// CommServer::CommListener secondary-vtable analogue (dataReceived
// @0xfff28, cmdReceived @0x1020a0) sits at its VA home between the
// Keyboard pair (@0xe5a44) and NetworkEth pair (@0x10bf88); its primary
// bodies ServerListener::dataReceived @0xffc64 / cmdReceived @0x101d04
// bracket those VAs in .symtab. Its ffsdk::CommServer declaration follows
// the QWidget stubs below. No ADDRESS/SYMBOL anchors in this TU: an
// anchor binds the following primary definition (e.g.
// MainWindow::~MainWindow), which conflicts with the toml thunk record
// name ("non-virtual thunk to ...") and made every record skipped
// (per-file rebrew test exited 2, "Could not derive symbol"). Rows bind
// by their toml file/symbol/size instead; verify via rebrew test <this
// file> --no-promote. Re-verified 2026-12-14: all 146 rows share one -O2
// flag set (toml) and the file is strictly VA-ordered; a per-original-TU
// split (73 TUs) needs toml source-bound rebind, which refuses .cpp
// discovery (cf. ff_batch10_net_cloud.cpp), so the cluster stays
// consolidated here.
#include <stdint.h>
#include <string>

// Layout note (canonical vs stub): stock Qt 4.8.6
// `class QWidget : public QObject, public QPaintDevice`
// (qwidget.h:150) with `QWidgetData *data` as sole private member
// after the bases (qwidget.h:815) -- secondary base at +8 in the
// full layout too. The stubs below model only that MI shape
// (QObject primary at +0, QPaintDevice at +8) that yields the
// _ZThn8_ adjustment. Swapping in real <QtGui/QWidget> would
// change secondary-base offsets/sizes and regress the thunk
// matches, so keep stubs here (cf. ff_batch7_ui.cpp widget
// stubs); QObject d_ptr@+0x04 and QPaintDevice painters
// (ushort, qpaintdevice.h) are the offset-verified fragments.
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extraData;
    enum Call {
        InvokeMetaMethod, ReadProperty, WriteProperty, ResetProperty,
        QueryPropertyDesignable, QueryPropertyScriptable,
        QueryPropertyStored, QueryPropertyEditable, QueryPropertyUser,
        CreateInstance
    };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObjectData;
class QObject {
public:
    // Stock virtual order per _ZTV7QObject/_ZTV10MainWindow (and
    // ff_batch7_moc.cpp canonical stub; verified vs
    // classes-rtti.json ServerListener slots 0-4): metaObject,
    // qt_metacast, qt_metacall, D1, D0. Decl-only here (bodies in
    // Qt lib/moc TUs); dtor-only stub put D1/D0 at slots 0/1,
    // shifting every derived vtable slot in this TU's emitted
    // vtables. No virtual call in this TU goes through these
    // slots (only _ZThn8_ dtor thunks are anchored), so thunk
    // codegen must stay RELOC-identical -- verified by rebrew test.
    // Canonical 16B QMetaObject (superdata/stringdata/data/extraData)
    // + full Call enum: the former nested QMetaObjectStub::Call
    // mangled qt_metacall to the phantom
    // _ZN7QObject11qt_metacallENS_15QMetaObjectStub4CallEiPPv
    // (absent from firmwareExe .symtab; stock is
    // _ZN7QObject11qt_metacallEN11QMetaObject4CallEiPPv). d_ptr is
    // QObjectData* per Qt 4.8.6 qobject.h (was void* here, same 4B
    // slot at +0x04, conflicting type spelling vs mqtt_update_mgr.cpp
    // canonical stub).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *name);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    QObjectData *d_ptr; // +0x04 (qobject.h, after vptr)
};

class QPaintDevice {
public:
    // Qt 4.8.6 qpaintdevice.h:109 `ushort painters; // refcount`
    // (protected, after vptr; QPaintDevice itself is 8B). Was `int`
    // (4B) here, inflating every QWidget-derived size by 2B; no
    // member in this TU is accessed through QPaintDevice, so the
    // _ZThn8_ thunk codegen below is unaffected.
    uint16_t painters; // Qt `ushort`
    virtual ~QPaintDevice();
};

class QWidget : public QObject, public QPaintDevice {
public:
    // Qt 4.8.6 qwidget.h:815 sole private member after the bases.
    // Declared (not accessed in this TU) so the stub models the real
    // QWidget fragment; QPaintDevice base stays at +8, data follows
    // at +0x0c per qwidget.h order. Thunk codegen emits only the
    // _ZThn8_ adjusters, so this does not perturb them.
    void *data; // QWidgetData *data (qwidget.h:815)
    virtual ~QWidget();
};

class QDialog : public QWidget {
public:
    virtual ~QDialog();
};

class QMainWindow : public QWidget {
public:
    virtual ~QMainWindow();
};
// Consolidated thunk cluster: every block below is the same
// empty-dtor shape emitted beside its class's primary dtor in
// the defining TU; the macro expands identically (verified
// RELOC-identical per-symbol, -O2). ServerListener below is
// excluded from the macro (MI secondary-base thunks with
// primary slot bodies; those two thunk rows are part of the
// 146 bound here: 144 dtor thunks + 2 ServerListener thunks).
#define DEFINE_QWIDGET_THUNK_CLASS(Name, Base) \
    class Name : public Base { \
    public: \
        virtual ~Name(); \
    }; \
    Name::~Name() {}

// Consolidation plan (cpp_elf_import.py consolidate, read-only,
// 2026-12-13): per-original-TU movable thunks here (all -O2, plain
// cflags): moreInfo.cpp 0x92530/0x92538/0x9254c, guiderFilament.cpp
// 0x18de98/0x18deb4, cloudSliceProgressDialog.cpp 0x264c04/0x264c20,
// flashConfig.cpp 0x122574/0x12257c/0x122590, waitTempArrive.cpp
// 0x17fbc4/0x17fbe0, polarConfig.cpp 0x15cc18/0x15cc20/0x15cc34,
// clearFilament.cpp 0x121abc/0x121ac4/0x121ad8. Actual moves need
// rebrew source rehome per VA into new class TUs (moreinfo.cpp,
// guiderfilament.cpp, cloudsliceprogressdialog.cpp, flashconfig.cpp,
// waittemparrive.cpp, polarconfig.cpp, clearfilament.cpp) plus body
// moves -- blocked here because destinations and rebrew-functions.toml
// are outside this lane writable scope.
// TU boundary (consolidation review): thunk-kind batch TU, not one
// original class TU. Verified in firmwareExe .symtab (STT_FILE
// locals + nm -S): 146 thunks span 73 original TUs (mainWindow.cpp
// 0x49128..0x49144, home.cpp 0x62484..0x624a0, filament.cpp
// 0x8b634..0x8b650, ..., cloudDecompressingDialog.cpp
// 0x265f04..0x265f20), each emitted beside its class's primary
// dtor in the defining TU. Blocks are VA-ordered (Recovery-
// ProgressDialog 0x25341c precedes CancelDialog 0x253f98); all
// 146 rows share one -O2 flag set. Rejoining per class needs
// rebrew-functions.toml rebinding (outside this lane's writable
// scope); primary D1/D0/D2 bodies stay in ff_batch7_dtors.cpp.

// ============================================================
// QWidget / QDialog / QMainWindow multiple-inheritance destructor thunks
// Bases verified against firmwareExe _ZTI* (12B si_class_type_info) and
// staticMetaObject superdata: 64 classes are QDialog-derived (not QWidget),
// MainWindow is QMainWindow-derived; 7 classes are QWidget-derived
// (LoadFilament, UnloadFilament, ClearFilament, FlashConfig,
// ChangeFilament, QrencodeApp, GuiderQrencode).
// ============================================================

DEFINE_QWIDGET_THUNK_CLASS(MainWindow, QMainWindow) // _ZTI10MainWindow base _ZTI11QMainWindow; staticMetaObject superdata _ZN11QMainWindow16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(Home, QDialog) // _ZTI4Home base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ShowFileList, QDialog) // _ZTI12ShowFileList base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(Settings, QDialog) // _ZTI8Settings base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(Filament, QDialog) // _ZTI8Filament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(MoreInfo, QDialog) // _ZTI8MoreInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(PreBuild, QDialog) // _ZTI8PreBuild base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(SelectDialog, QDialog) // _ZTI12SelectDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ConfirmDialog, QDialog) // _ZTI13ConfirmDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(PrintCompleteDialog, QDialog) // _ZTI19PrintCompleteDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(WaitMovieDialog, QDialog) // _ZTI15WaitMovieDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ProgressDialog, QDialog) // _ZTI14ProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(NetworkWifi, QDialog) // _ZTI11NetworkWifi base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(OneLableDialog, QDialog) // _ZTI14OneLableDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(Keyboard, QDialog) // _ZTI8Keyboard base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

namespace ffsdk {
// Stock DeviceEvent is ffsdk::DeviceEvent (ffsdk.cpp:21 canonical),
// not nested in CommServer: binary
// _ZN5ffsdk10CommServer12CommListener11deviceEventERKNS_11DeviceEventE
// demangles to ffsdk::DeviceEvent const&. Nesting here mangled the
// CommListener deviceEvent slot as CommServer::DeviceEvent
// (cf. ff_batch10_small.cpp:85-90).
struct DeviceEvent; // forward-only: no fields evidenced in any TU
class CommServer {
public:
    // Binary _ZTVN5ffsdk10CommServer12CommListenerE @0x60aad8,
    // _ZTIN5ffsdk10CommServer12CommListenerE @0x60ab18 (8B):
    // slots D1(0), D0(0), cmdReceived, dataReceived(pure), deviceEvent,
    // cmd_default. ServerListener secondary vtable (@-8) mirrors this
    // order with _ZThn8_ thunks for cmdReceived/dataReceived.
    class CommListener {
    public:
        virtual ~CommListener();
        // Param names/types canonical per ffsdk.cpp CommListener
        // (ip/port/cmd/rsp/handled; mangling ERKSsiS3_RSsRb identical).
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        // int return per binary _ZN5ffsdk10CommServer12CommListener11cmd_defaultERKSsiS3_RSs
        // @0x272440 (ffsdk.cpp def); void here mangled same symbol with
        // conflicting return type across TUs. Vtable (32B @0x60aad8:
        // [0,TI,0,0,cmdReceived,pure_virtual,deviceEvent,cmd_default])
        // dataReceived slot holds __cxa_pure_virtual PLT @0x314dc.
        virtual int cmd_default(const std::string &ip, int port,
                                  const std::string &cmd, std::string &rsp);
    };
};
}

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    virtual ~ServerListener();
    virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
    virtual void dataReceived(const char *data, int len, bool &ok);
};

void ServerListener::dataReceived(const char *data, int len, bool &ok) { (void)data; (void)len; (void)ok; }
void ServerListener::cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled) { (void)ip; (void)port; (void)cmd; (void)rsp; (void)handled; }

DEFINE_QWIDGET_THUNK_CLASS(NetworkEth, QDialog) // _ZTI10NetworkEth base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(NetworkHot, QDialog) // _ZTI10NetworkHot base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(NetworkStatic, QDialog) // _ZTI13NetworkStatic base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(SetTempDialog, QDialog) // _ZTI13SetTempDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(SelectFilament, QDialog) // _ZTI14SelectFilament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(LoadFilament, QWidget) // _ZTI12LoadFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(UnloadFilament, QWidget) // _ZTI14UnloadFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ClearFilament, QWidget) // _ZTI13ClearFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(FlashConfig, QWidget) // _ZTI11FlashConfig base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(Language, QDialog) // _ZTI8Language base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(SetParameter, QDialog) // _ZTI12SetParameter base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CloudDownLoadProgress, QDialog) // _ZTI21CloudDownLoadProgress base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(Print, QDialog) // _ZTI5Print base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(PolarConfig, QDialog) // _ZTI11PolarConfig base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ShowCameraPicture, QDialog) // _ZTI17ShowCameraPicture base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ShowBigPicture, QDialog) // _ZTI14ShowBigPicture base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(PlayCameraVideo, QDialog) // _ZTI15PlayCameraVideo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CustomTemp, QDialog) // _ZTI10CustomTemp base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(WaitTempArrive, QDialog) // _ZTI14WaitTempArrive base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(UpdateFirmwareDialog, QDialog) // _ZTI20UpdateFirmwareDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(UpdateMainDialog, QDialog) // _ZTI16UpdateMainDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ShowFirmwareLogs, QDialog) // _ZTI16ShowFirmwareLogs base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(Scanner, QDialog) // _ZTI7Scanner base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(WeightAdjust, QDialog) // _ZTI12WeightAdjust base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(DelayDialog, QDialog) // _ZTI11DelayDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(GuiderStart, QDialog) // _ZTI11GuiderStart base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(GuiderFilament, QDialog) // _ZTI14GuiderFilament base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(GuiderLevelPrint, QDialog) // _ZTI16GuiderLevelPrint base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(GuiderPrintState, QDialog) // _ZTI16GuiderPrintState base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(GuiderComplete, QDialog) // _ZTI14GuiderComplete base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(AutoCloseDialog, QDialog) // _ZTI15AutoCloseDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(License, QDialog) // _ZTI7License base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(SetFanDialog, QDialog) // _ZTI12SetFanDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(MachineInfo, QDialog) // _ZTI11MachineInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ChangeFilament, QWidget) // _ZTI14ChangeFilament base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(MaintenanceDialog, QDialog) // _ZTI17MaintenanceDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(MakeImg, QDialog) // _ZTI7MakeImg base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(LcdProtect, QDialog) // _ZTI10LcdProtect base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(QrencodeApp, QWidget) // _ZTI11QrencodeApp base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ExtruderTypeInfo, QDialog) // _ZTI16ExtruderTypeInfo base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(NetworkMode, QDialog) // _ZTI11NetworkMode base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(TestQrencode, QDialog) // _ZTI12TestQrencode base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CompletePrintDialog, QDialog) // _ZTI19CompletePrintDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ErrorDialog, QDialog) // _ZTI11ErrorDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(GuiderWifi, QDialog) // _ZTI10GuiderWifi base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(GuiderQrencode, QWidget) // _ZTI14GuiderQrencode base _ZTI7QWidget; staticMetaObject superdata _ZN7QWidget16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(DrawWidget, QDialog) // _ZTI10DrawWidget base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(ResumeDialog, QDialog) // _ZTI12ResumeDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(UncompressDialog, QDialog) // _ZTI16UncompressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(UncompressPrint, QDialog) // _ZTI15UncompressPrint base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(RecoveryProgressDialog, QDialog) // _ZTI22RecoveryProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CancelDialog, QDialog) // _ZTI12CancelDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(WaitMovieBtn, QDialog) // _ZTI12WaitMovieBtn base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CloudSliceQueueDialog, QDialog) // _ZTI21CloudSliceQueueDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CloudSliceProgressDialog, QDialog) // _ZTI24CloudSliceProgressDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CloudTaskLoadingDialog, QDialog) // _ZTI22CloudTaskLoadingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE

DEFINE_QWIDGET_THUNK_CLASS(CloudDecompressingDialog, QDialog) // _ZTI24CloudDecompressingDialog base _ZTI7QDialog; staticMetaObject superdata _ZN7QDialog16staticMetaObjectE


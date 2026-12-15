// TU layout: residual -O2 first-party UI fragments in firmwareExe
// .symtab VA order; each class block below owns only the VAs cited
// (bodies/canon layouts live in sibling batch TUs named in situ).
// Consolidation audit 2026-12-13 (moc11/batch11 pattern): sibling-
// owned VA-contiguous blocks (GuiGuider*, Guider*, dialogs in
// ff_batch9/ff_batch11_*.cpp) stay separated — rejoining needs
// rebinding file= entries in rebrew-functions.toml (outside this
// lane's writable scope) and must not merge -O0 ffsdk TUs with
// -O2 Qt TUs. This TU keeps only its residual bound VAs, in strict
// VA order (verified monotonic: 57 ADDRESS anchors, no duplicates).
// Class blocks (original .o by .symtab STT_FILE/VA contiguity):
// MqttManager::MqttCallback residual (delivery_complete @0x3d1c8 is
// VA-interior to mqttManager.cpp's MqttManager span
// 0x3d478-0x42e40; ~MqttCallback @0x42ff8 follows
// mqtt::callback thunks @0x42fd8-0x42fe8), Home, ShowFileList,
// Serial, Print, Tool, ShowCameraPicture, MoreInfo (residual
// on_bed_stop_clicked @0x8ea28), Keyboard residual
// (on_hidePasswd_{pressed,released} @0xe56b8/0xe56bc, VA-interior
// to the Keyboard block in ff_batch11_kb_temp.cpp 0xe53c0-0xe6d58,
// same -O2 flags; kept here only because their toml binding is
// owned outside this lane — see that file's audit), FanRunInfo /
// SetFanDialog residual, LcdDisplay, AppClient residual
// (getAppConnection @0x1b1108) and Guider* residuals. None of
// these blocks may absorb sibling-bound VAs without a toml
// rehome; do not hand-edit toml or duplicate ADDRESS anchors.
// Flag audit (2026-12-14): this TU's 57 rows carry no per-row
// cflags in rebrew-functions.toml (project-default -O2 from
// rebrew-project.toml, no -ffunction-sections/-std pin), unlike
// ff_batch10_ui_core.cpp (-O2 -std=gnu++11 -ffunction-sections,
// 30 rows) whose MoreInfo (0x8edb4..0x901e8) and Print
// (0x12f334/0x131960) blocks VA-interleave with the MoreInfo/
// Print residuals here (0x8ea28..0x91350, 0x1305a8..0x131458).
// VA interleaving alone does not justify merging: flags differ
// and both bindings are toml-owned, so these blocks stay split
// until a rehome unifies flags and file= rows together.
// Planner audit (tools/cpp_elf_import.py consolidate, STT_FILE):
// this TU's blocks are each movable to a distinct original TU
// (updateFirmwareDialog.cpp 1 func @0x1804f0, Config.cpp 1,
// Serial.cpp 1, keyboard.cpp 2, showFileList.cpp 5, print.cpp 6,
// moreInfo.cpp 6 residual, appClient.cpp 2, mqttManager.cpp 2
// conflicted by -O2/-O3 mix there) - no single class target
// absorbs this file, and every move needs a toml rehome plus a
// new target file, both outside this lane's scope. Blocks stay
// in VA order here; do not absorb sibling blocks without rehome.
// AUTO_FIX consolidation (this lane, in-file only): planner
// audit above stands (re-run 2026-12-15): blocks here are each
// movable to a distinct original TU (updateFirmwareDialog.cpp
// 1 @0x1804f0, Config.cpp 1, Serial.cpp 1, keyboard.cpp 2,
// showFileList.cpp 5, print.cpp 6, moreInfo.cpp 6 residual,
// appClient.cpp 2, mqttManager.cpp 2) -- no single class target
// absorbs this file, every move needs a toml rehome plus a new
// target file, and the -ffunction-sections sibling
// ff_batch10_ui_core.cpp (-O2 -std=gnu++11) must not merge with
// this plain -O2 TU. In-TU consolidation already done by prior
// lanes (CopyProgressCBResult/CameraCopyProgressCB from
// ff_batch7_ui2.cpp, 2026-12-15) stays; no further cross-file
// move executed (targets + rebrew-functions.toml outside scope).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (57 FUNCTION first-party rows);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <termios.h>
#include <vector>

class QPaintEvent;
class QTimer;
class QMovie;
// Qt 4.8.6 qmutex.h:98 QMutexData *d (4B ARM32, fwd class at :58);
// value stub (no ctor/dtor declared so no bodies emit here) so
// Print::m_mutex below is the canonical QMutex value
// (print_ui.cpp:784, include/classes/Print.h:75), not uint8_t[4]
// or a pointer slot; offset/size identical, no body touches it.
class QMutexData;
class QMutex {
    QMutexData *d;
};
class SerialObject;
class Ui_Filament;
struct Ui_ShowFileList;
// Canonical ShowFileList::m_queue element (ff_batch11_print_wifi.cpp
// ffsdk::FileInfo: type@+0x00 size@+0x04 mtime@+0x08 name@+0x0c
// user@+0x10; getQueueListFile vector<FileInfo>& @0x68688). Fwd-decl
// suffices for the std::vector member spelling below (12B header).
namespace ffsdk {
struct FileInfo;
}
// Canonical ShowCameraPicture element/enum (camera_ui.cpp /
// include/classes/ShowCameraPicture.h: CameraFileItem 20B element,
// m_files vector<CameraFileItem> @+0x24; ShowCameraImageVideo
// m_mode @+0x30, Image=0/Video=1, currentRootPath cmp #1 @0x16cc4c).
struct CameraFileItem {
    uint8_t data[20];
};
enum ShowCameraImageVideo {
    ShowCamera_Image = 0,
    ShowCamera_Video = 1
};
// Qt 4.8.6 qstring.h:618 Data *d (struct Data :603, 4B) and
// qlist.h:118 union { QListData p; QListData::Data *d; } (4B).
// Trivial stub spellings (no ctor/dtor declared) so ShowFileList/
// ShowCameraPicture below carry the canonical QString/QList
// value types (include/classes/ShowFileList.h m_selectedList
// +0x14, m_curPath +0x38) instead of uint8_t[4]; same 4B slots,
// no body in this TU touches them. Cf. ff_batch7_ui2.cpp stub
// (moc_show_camera_picture.cpp QList union shape).
class QString {
    struct Data;
    Data *d;
};
template <typename T>
class QList {
    struct Data;
    struct QListData { Data *d; };
    union {
        QListData p;
        Data *d;
    };
};
// Qt 4.8.6 qpair.h:54 QPair<T1,T2> (first/second); trivial stub
// spelling (no ctor/dtor) needed only as QList element type for
// ShowFileList m_pairList below (include/classes/ShowFileList.h
// +0x18); 4B QList slot unchanged, no body touches it.
template <typename T1, typename T2>
struct QPair {
    T1 first;
    T2 second;
};

namespace std {
template <typename T>
class shared_ptr {
public:
    T *ptr;
};
}

namespace mqtt {
class delivery_token;
class message;
// Base per _ZTIN11MqttManager12MqttCallbackE @0x39842c base word
// +8 = 0x398180 _ZTIN4mqtt8callbackE (8B WEAK OBJECT .rodata) and
// canonical ff_batch7_extra.cpp mqtt::callback stub (inline-empty
// virtuals are stock 2B weak defaults @0x42fd8..0x42fe8; vtable
// slot connected points at mqtt::callback::connected @0x42fdd, no
// MqttCallback::connected symbol exists in .symtab).
class callback {
public:
    virtual ~callback() {}
    virtual void connected(const std::string &) {}
    virtual void connection_lost(const std::string &) {}
    virtual void message_arrived(std::shared_ptr<const message>) {}
    virtual void delivery_complete(std::shared_ptr<delivery_token>) {}
};
}

class QWidgetBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    // stock _ZTV4Home @0x3d4bb8 (264B, .rodata sec15): vptr+0x34 is
    // function slot 13 (metaObject=0, qt_metacast=1, qt_metacall=2,
    // D1/D0=3/4, ...), word15=0x31c1c=_ZN7QDialog10setVisibleEb (ldr
    // [r3,#52] in Home::on_back_clicked 0x61e2c). v0..v12 above place
    // setVisible at slot 13/+0x34, matching stock; slot 11/+0x2c is
    // word13=0x31cc8, not setVisible.
    virtual void setVisible(bool visible);
};

// ================================================================
// MqttManager (0x0003d1c8-0x00042ff8, 2 functions)
// ================================================================

class MqttManager {
public:
    // Binary _ZTVN11MqttManager12MqttCallbackE @0x398320 (32B OBJECT
    // .rodata sec15): words [offset-top=0, _ZTI @0x39842c, D1 0x42ff9,
    // D0 0x43005, connected 0x42fdd, connection_lost 0x42a1d,
    // message_arrived 0x42bf1, delivery_complete 0x3d1c9] (Thumb bit
    // set). Offsets from vptr (slot*4): D1=0, D0=+0x04, connected
    // =+0x08, connection_lost=+0x0c, message_arrived=+0x10,
    // delivery_complete=+0x14 (absolute vtable offsets +0x08..+0x1c).
    // _ZTIN11MqttManager12MqttCallbackE @0x39842c (12B OBJECT .rodata):
    // base word +8 = 0x398180 = _ZTIN4mqtt8callbackE (8B WEAK OBJECT
    // .rodata). Derived spelling per ff_batch7_extra.cpp canonical
    // (standalone here emitted a 28B vtable vs stock 32B; inline-
    // empty base virtuals keep D1/D2 at stock 2B).
    class MqttCallback : public mqtt::callback {
    public:
        void connection_lost(const std::string &cause);
        void message_arrived(std::shared_ptr<const mqtt::message> msg);
        void delivery_complete(std::shared_ptr<mqtt::delivery_token> tok);
        virtual ~MqttCallback();
    };
};

// ADDRESS: FIRMWAREEXE 0x0003d1c8
// SYMBOL: _ZN11MqttManager12MqttCallback17delivery_completeESt10shared_ptrIN4mqtt14delivery_tokenEE
void MqttManager::MqttCallback::delivery_complete(
    std::shared_ptr<mqtt::delivery_token>)
{
}

// ADDRESS: FIRMWAREEXE 0x00042ff8
// SYMBOL: _ZN11MqttManager12MqttCallbackD2Ev
MqttManager::MqttCallback::~MqttCallback()
{
}

struct Ui_Home {
    // Full layout per canonical ff_batch7_ui2.cpp Ui_Home
    // (Ui_Home::setupUi @0x65780 objectNames + ctor PLTs; +0x00/
    // +0x54 are the setVisible targets in Home::on_back_clicked
    // @0x61e20). Pointer spellings only here (QWidgetBase* vs
    // QWidget*/QLabel*/QToolButton* there), offsets identical, so
    // on_back_clicked codegen is unchanged. Tail +0x58 "widget_9" /
    // +0x5c "back" per ff_batch7_ui2.cpp (back corroborated by
    // ff_batch11_dialogs.cpp Ui::Home).
    QWidgetBase *widgetOne;       // +0x00 "widgetOne"
    QWidgetBase *widgetIdle;      // +0x04 "widgetIdle"
    QWidgetBase *btnMachine;      // +0x08 "btnMachine"
    QWidgetBase *btnMachineName;  // +0x0c "btnMachineName"
    QWidgetBase *fileList;        // +0x10 "fileList"
    QWidgetBase *remove;          // +0x14 "remove"
    QWidgetBase *ossInfo;         // +0x18 "ossInfo"
    QWidgetBase *widgetADMPRO;    // +0x1c "widgetADMPRO"
    QWidgetBase *platform;        // +0x20 "platform"
    QWidgetBase *extruderL;       // +0x24 "extruderL"
    QWidgetBase *led;             // +0x28 "led"
    QWidgetBase *info;            // +0x2c "info"
    QWidgetBase *fan;             // +0x30 "fan"
    QWidgetBase *extruderT;       // +0x34 "extruderT"
    QWidgetBase *bedT;            // +0x38 "bedT"
    QWidgetBase *widgetADM;       // +0x3c "widgetADM"
    QWidgetBase *platformAdm;     // +0x40 "platformAdm"
    QWidgetBase *extruderAdm;     // +0x44 "extruderAdm"
    QWidgetBase *infoAdm;         // +0x48 "infoAdm"
    QWidgetBase *extruderTAdm;    // +0x4c "extruderTAdm"
    QWidgetBase *bedTAdm;         // +0x50 "bedTAdm"
    QWidgetBase *widgetTwo;       // +0x54 "widgetTwo"
    QWidgetBase *widget_9;        // +0x58 "widget_9"
    QWidgetBase *back;            // +0x5c "back"
};

// _ZTI4Home @0x3d4bac (12B) base word +8 = 0x6a17f0 = _ZTI7QDialog;
// kept plain here (QDialog stub would shift the setVisible vtable
// slot, cf. ff_batch8_final_o2.cpp). ui at +0x14 matches the
// QDialog-derived layout (0x14 = QObject+QWidget/QPaintDevice data).
// ================================================================
// Home (0x00061e20-0x00061e20, 1 functions)
// ================================================================

enum SetTempTypeHome {
    TEMP_EXTRUDER_L_HOME = 2,
    TEMP_PLATFORM_HOME = 3
};

class Home {
public:
    // Tail carved per include/classes/Home.h (ctor @0x646f0:
    // getInstance store +0x18 @0x648a4, SetTempType 0 store +0x1c
    // @0x64884, QMovie new store +0x20 @0x648e6, TVOC shown strb
    // +0x24/+0x25; sizeof 0x28). Enum spelled locally (canonical
    // SetTempType values 2/3) to avoid colliding with sibling
    // SetTempDialog enum in co-included headers; 4B slot unchanged.
    uint8_t pad0[0x14];
    Ui_Home *ui;                // +0x14
    SerialObject *m_serial;     // +0x18
    SetTempTypeHome m_tempType; // +0x1c (4B)
    QMovie *m_movie;            // +0x20
    bool m_tvocOrangeShown;     // +0x24
    bool m_tvocGreenShown;      // +0x25
    uint8_t pad_26[2];          // +0x26..+0x27 (sizeof = 0x28)

    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00061e20
// SYMBOL: _ZN4Home15on_back_clickedEv
void Home::on_back_clicked()
{
    ui->widgetOne->setVisible(true);
    ui->widgetTwo->setVisible(false);
}

// ================================================================
// ShowFileList (0x00067920-0x000681e0, 5 functions)
// ================================================================

class ShowFileList : public QWidgetBase {
public:
    // Head carved per canonical ff_batch11_print_wifi.cpp /
    // ff_batch7_app.cpp ShowFileList (QDialog-derived, ui @+0x40):
    // m_selectedList @+0x14, m_queue @+0x20, m_fromWhere @+0x2c,
    // m_bSubDir @+0x32, m_bPreBuildCopy @+0x33, m_curPath @+0x38.
    // Vec/Ui types now spelled canonically (12B vector header, Ui*
    // @+0x40); bodies here touch only the +0x44.. arrays, so
    // spelling is size/offset-identical and codegen-neutral.
    // QWidgetBase vptr (+0x00..0x03) + pad0[0x10] makes the QDialog
    // head 0x14B total (stock _ZTI12ShowFileList base _ZTI7QDialog);
    // pad0[0x14] here shifted every head member +4 (m_selectedList
    // +0x18, ui slot swallowed at +0x44) while the +0x44 arrays
    // still landed right by coincidence. Head now matches canonical
    // ff_batch11_print_wifi.cpp offsets; accessed arrays unchanged.
    uint8_t pad0[0x10];
    QList<QString> m_selectedList; // +0x14 (QList<QString> value, 4B)
    // +0x18/+0x1c carved per include/classes/ShowFileList.h /
    // ff_batch11_print_wifi.cpp ShowFileList (ctor @0x6e24c:
    // QListData shared_null @0x6a17fc stored +0x18 @0x6e28c and
    // +0x1c @0x6e2a0; ctor cleanup QList<QPair<QString,QString>>D1
    // on +0x18 @0x6e64c, QList<QString>D1 on +0x1c @0x6e640).
    // Same 4B slots as pad18[8]; bodies here touch only +0x44..
    QList<QPair<QString, QString> > m_pairList; // +0x18 (4B)
    QList<QString> m_strList1c;            // +0x1c (4B)
    std::vector<ffsdk::FileInfo> m_queue; // +0x20 (12B header)
    int m_fromWhere;           // +0x2c
    uint8_t pad30[2];          // +0x30..+0x31
    bool m_bSubDir;            // +0x32
    bool m_bPreBuildCopy;      // +0x33
    uint8_t pad34[4];          // +0x34..+0x37
    QString m_curPath;         // +0x38 (QString value, 4B)
    // +0x3c/+0x3d carved per include/classes/ShowFileList.h /
    // ff_batch11_print_wifi.cpp (ctor strb 0 @0x6e3e0/@0x6e3a6);
    // same bytes as pad3c[4] split 2+2, offsets unchanged.
    bool m_flag3c;             // +0x3c (strb 0 @0x6e3e0)
    bool m_flag3d;             // +0x3d (strb 0 @0x6e3a6)
    uint8_t pad3e[2];          // +0x3e..+0x3f
    Ui_ShowFileList *ui;     // +0x40 (ctor new 0xac str @0x6e2e0)
    // Canonical per ff_batch11_print_wifi.cpp / ff_batch7_app.cpp
    // ShowFileList (QDialog-derived, ui at +0x40): m_clickBtns
    // QPushButton* +0x44, m_bgFrames QWidget* +0x5c, m_checkBox
    // QCheckBox* +0x74. Pointer spelling here is QWidgetBase*
    // (setVisible slot matches stock, cf. Ui_UpdateMainDialog note).
    QWidgetBase *m_clickBtns[6];   // +0x44 (canonical m_clickBtns; was m_btns)
    QWidgetBase *m_bgFrames[6]; // +0x5c (canonical m_bgFrames; was m_labels)
    QWidgetBase *m_checkBox[6];  // +0x74 (canonical m_checkBox; was m_boxes)

    void visibleBox(bool visible);
    void visibleBtn(bool visible);
    void showWidget();
    void on_listTime_released();
    void on_listChara_released();
    void copyProcess(int a, int b);
};

// ADDRESS: FIRMWAREEXE 0x00067920
// SYMBOL: _ZN12ShowFileList10visibleBoxEb
void ShowFileList::visibleBox(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(visible);
    }
}

// ADDRESS: FIRMWAREEXE 0x0006795c
// SYMBOL: _ZN12ShowFileList10visibleBtnEb
void ShowFileList::visibleBtn(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_clickBtns[i]->setVisible(visible);
        m_bgFrames[i]->setVisible(visible);
    }
}

// ADDRESS: FIRMWAREEXE 0x00067be4
// SYMBOL: _ZN12ShowFileList10showWidgetEv
void ShowFileList::showWidget()
{
    setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00068020
// SYMBOL: _ZN12ShowFileList20on_listTime_releasedEv
void ShowFileList::on_listTime_released()
{
}

// ADDRESS: FIRMWAREEXE 0x000681e0
// SYMBOL: _ZN12ShowFileList21on_listChara_releasedEv
void ShowFileList::on_listChara_released()
{
}

// Consolidated from ff_batch7_ui2.cpp (2026-12-15): free progress
// callback of this stock showFileList.cpp TU (VA 0x6ac68, same
// plain -O2 flag group as the ShowFileList block above; no
// per-row cflags pin on either). Loads TU-local ICON_PATH+16
// (extern _ZL9ICON_PATH anchor, defined extern so GCC emits
// movw/movt + ldr [r3,#16], never constant-folded).
extern QString g_iconPathAnchorShowFileList __asm__("_ZL9ICON_PATH");

// ADDRESS: FIRMWAREEXE 0x0006ac68
// SYMBOL: _Z20CopyProgressCBResultii
void CopyProgressCBResult(int a, int b)
{
    ShowFileList *inst = *reinterpret_cast<ShowFileList **>(reinterpret_cast<char *>(&g_iconPathAnchorShowFileList) + 16);
    inst->copyProcess(a, b);
}

// ================================================================
// Filament (0x0008b490-0x0008b490, 1 functions)
// ================================================================

class Filament {
public:
    // QDialog head 0x14 (vptr/d_ptr/QWidget data) + ui ptr @+0x14
    // per canonical Filament layouts (ff_batch10_ui_core.cpp
    // Filament pad to 0x1c total = ui@+0x14 + m_operationFilament
    // @+0x18, the sole evidenced data slot: setOperationFilament
    // strb [this,#0x18] @0x8b490 here, ff_batch9_moc02.cpp
    // canonical note). ui is Ui_Filament* per _ZN11Ui_Filament7setupUiEP7QDialog
    // @0x8c3bc (1640B WEAK) and ff_batch10_ui_core.cpp Filament;
    // plain class here (no QDialog base in this TU), byte span only.
    uint8_t pad0[0x14];
    Ui_Filament *ui; // +0x14 (Ui_Filament* there)
    bool m_operationFilament; // +0x18

    void setOperationFilament(bool op);
};

// ADDRESS: FIRMWAREEXE 0x0008b490
// SYMBOL: _ZN8Filament20setOperationFilamentEb
void Filament::setOperationFilament(bool op)
{
    m_operationFilament = op;
}

struct Ui_MoreInfo {
    // Canonical Ui::MoreInfo per ff_batch11_moreinfo.cpp setupUi
    // @0x950e8 (objectNames at each store): +0x00 tabWidget,
    // +0x04 debug, +0x08 textEdit, then button/label slots through
    // +0x1ac pidStart, +0x1b0 pidSave (slot_pidComplete here loads
    // [ui,#0x1b0] @0x90afc), +0x1b4 pid_val etc. Pointer spellings
    // only here (QWidgetBase* for every slot) so the setVisible
    // load at +0x1b0 emits identical codegen; the intervening
    // pointer slots are not named here beyond the head range, so
    // the pad is carved by ranges with the evidenced names at
    // both ends of the pad.
    QWidgetBase *tabWidget; // +0x00 "tabWidget"
    QWidgetBase *debug;     // +0x04 "debug"
    QWidgetBase *textEdit;  // +0x08 "textEdit"
    // Rest carved per canonical ff_batch11_moreinfo.cpp Ui::MoreInfo
    // (setupUi @0x950e8 stores to +0x204; only pidSave accessed here,
    // pointer spellings identical so codegen unchanged).
    QWidgetBase *restart; // +0x0c
    QWidgetBase *M112; // +0x10
    QWidgetBase *restart2; // +0x14
    QWidgetBase *chamberFan; // +0x18
    QWidgetBase *clearScreen; // +0x1c
    QWidgetBase *extruderHeaterFan; // +0x20
    QWidgetBase *saveconfig; // +0x24
    QWidgetBase *filter0Fan; // +0x28
    QWidgetBase *filter1Fan; // +0x2c
    QWidgetBase *filament; // +0x30
    QWidgetBase *pcbFan; // +0x34
    QWidgetBase *servo; // +0x38
    QWidgetBase *pid; // +0x3c
    QWidgetBase *switchEnv; // +0x40
    QWidgetBase *envLock; // +0x44
    QWidgetBase *zOffset; // +0x48
    QWidgetBase *setOffset; // +0x4c
    QWidgetBase *offset1; // +0x50
    QWidgetBase *offset2; // +0x54
    QWidgetBase *offset3; // +0x58
    QWidgetBase *box_extruderTest_2; // +0x5c
    QWidgetBase *h_nozzle_start; // +0x60
    QWidgetBase *h_nozzle_t; // +0x64
    QWidgetBase *h_nozzle_dec_t; // +0x68
    QWidgetBase *h_nozzle_inc_t; // +0x6c
    QWidgetBase *h_nozzle_stop; // +0x70
    QWidgetBase *manual; // +0x74
    QWidgetBase *btn0; // +0x78
    QWidgetBase *btn1; // +0x7c
    QWidgetBase *btn3; // +0x80
    QWidgetBase *btn2; // +0x84
    QWidgetBase *btn5; // +0x88
    QWidgetBase *btn4; // +0x8c
    QWidgetBase *btnPoint; // +0x90
    QWidgetBase *btn8; // +0x94
    QWidgetBase *btn7; // +0x98
    QWidgetBase *btn6; // +0x9c
    QWidgetBase *btn9; // +0xa0
    QWidgetBase *lineEdit; // +0xa4
    QWidgetBase *cmdLabel; // +0xa8
    QWidgetBase *textEdit2; // +0xac
    QWidgetBase *remove; // +0xb0
    QWidgetBase *negative; // +0xb4
    QWidgetBase *send; // +0xb8
    QWidgetBase *btnSpace; // +0xbc
    QWidgetBase *btnE; // +0xc0
    QWidgetBase *btnF; // +0xc4
    QWidgetBase *btnM; // +0xc8
    QWidgetBase *btnG; // +0xcc
    QWidgetBase *btnS; // +0xd0
    QWidgetBase *btnT; // +0xd4
    QWidgetBase *btnY; // +0xd8
    QWidgetBase *btnX; // +0xdc
    QWidgetBase *btnZ; // +0xe0
    QWidgetBase *test; // +0xe4
    QWidgetBase *box_platformTest; // +0xe8
    QWidgetBase *bed_tip; // +0xec
    QWidgetBase *bed_start; // +0xf0
    QWidgetBase *bed_count; // +0xf4
    QWidgetBase *bed_stop; // +0xf8
    QWidgetBase *bed_dec; // +0xfc
    QWidgetBase *bed_inc; // +0x100
    QWidgetBase *bed_val; // +0x104
    QWidgetBase *bed_t; // +0x108
    QWidgetBase *bed_dec_t; // +0x10c
    QWidgetBase *bed_inc_t; // +0x110
    QWidgetBase *box_extruderTest; // +0x114
    QWidgetBase *nozzle_tip; // +0x118
    QWidgetBase *nozzle_start; // +0x11c
    QWidgetBase *nozzle_count; // +0x120
    QWidgetBase *nozzle_stop; // +0x124
    QWidgetBase *nozzle_dec; // +0x128
    QWidgetBase *nozzle_inc; // +0x12c
    QWidgetBase *nozzle_val; // +0x130
    QWidgetBase *nozzle_t; // +0x134
    QWidgetBase *nozzle_dec_t; // +0x138
    QWidgetBase *nozzle_inc_t; // +0x13c
    QWidgetBase *tempLabel; // +0x140
    QWidgetBase *box_changeCfg; // +0x144
    QWidgetBase *getCfg; // +0x148
    QWidgetBase *putCfg; // +0x14c
    QWidgetBase *box_XYTest; // +0x150
    QWidgetBase *xyStart; // +0x154
    QWidgetBase *xyTip; // +0x158
    QWidgetBase *xyCount; // +0x15c
    QWidgetBase *xy_val; // +0x160
    QWidgetBase *xyDec; // +0x164
    QWidgetBase *xyInc; // +0x168
    QWidgetBase *xyStop; // +0x16c
    QWidgetBase *box_ZTest; // +0x170
    QWidgetBase *zStart; // +0x174
    QWidgetBase *zTip; // +0x178
    QWidgetBase *zCount; // +0x17c
    QWidgetBase *z_val; // +0x180
    QWidgetBase *zDec; // +0x184
    QWidgetBase *zInc; // +0x188
    QWidgetBase *zStop; // +0x18c
    QWidgetBase *box_filterFan; // +0x190
    QWidgetBase *internelFan; // +0x194
    QWidgetBase *external; // +0x198
    QWidgetBase *filter_val; // +0x19c
    QWidgetBase *filter_inc; // +0x1a0
    QWidgetBase *filter_dec; // +0x1a4
    QWidgetBase *box_PID; // +0x1a8
    QWidgetBase *pidStart; // +0x1ac
    QWidgetBase *pidSave; // +0x1b0 "pidSave" (QPushButton* there)
};

// _ZTI8MoreInfo @0x3d727c (12B) base word +8 = 0x6a17f0 =
// _ZTI7QDialog; kept plain here (QDialog stub would shift the
// setVisible vtable slot, cf. ff_batch8_final_o2.cpp). Bool block
// +0x1d..+0x24 names per ff_batch11_moreinfo.cpp canonical layout
// (consolidated across TUs; m_xyStop/m_zStop stores verified by
// on_xyStop_clicked/on_zStop_clicked below).
// ================================================================
// MoreInfo (0x0008ea28-0x00091350, 6 functions)
// ================================================================

class MoreInfo {
public:
    uint8_t pad0[0x14];
    Ui_MoreInfo *ui; // +0x14
    // +0x18/+0x1c carved per canonical ff_batch11_moreinfo.cpp
    // MoreInfo (0x8e1ee ldrb [r0,#0x1c] chamber-fan toggle; ctor
    // strb 1 [r4,#0x1c] @0x92f5c). SerialObject* spelling per
    // ff_batch11_moreinfo.cpp MoreInfo::m_serial; not accessed here.
    SerialObject *m_serial; // +0x18 (SerialObject* there)
    bool m_chamberFanOn; // +0x1c
    bool m_extruderHeaterFanOff; // +0x1d (ff_batch11_moreinfo.cpp)
    bool m_testPin;              // +0x1e
    bool m_filter0Fan;           // +0x1f
    bool m_filter1Fan;           // +0x20
    bool m_pcbFanOn;             // +0x21
    bool m_field22;            // +0x22 (ctor strb 0 @0x92f6a;
                               // ff_batch11_moreinfo.cpp spells
                               // m_field22, unnamed)
    bool m_xyStop;   // +0x23
    bool m_zStop;    // +0x24

    void on_bed_stop_clicked();
    void on_nozzle_stop_clicked();
    void on_xyStop_clicked();
    void on_zStop_clicked();
    void slot_pidComplete();
    void on_tempStart_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0008ea28
// SYMBOL: _ZN8MoreInfo19on_bed_stop_clickedEv
void MoreInfo::on_bed_stop_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x0008edb0
// SYMBOL: _ZN8MoreInfo22on_nozzle_stop_clickedEv
void MoreInfo::on_nozzle_stop_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x0008f528
// SYMBOL: _ZN8MoreInfo17on_xyStop_clickedEv
void MoreInfo::on_xyStop_clicked()
{
    m_xyStop = true;
}

// ADDRESS: FIRMWAREEXE 0x0008f870
// SYMBOL: _ZN8MoreInfo16on_zStop_clickedEv
void MoreInfo::on_zStop_clicked()
{
    m_zStop = true;
}

// ADDRESS: FIRMWAREEXE 0x00090afc
// SYMBOL: _ZN8MoreInfo16slot_pidCompleteEv
void MoreInfo::slot_pidComplete()
{
    ui->pidSave->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00091350
// SYMBOL: _ZN8MoreInfo20on_tempStart_clickedEv
void MoreInfo::on_tempStart_clicked()
{
}

// ================================================================
// PreBuild (0x000999f8-0x000999f8, 1 functions)
// ================================================================

class PreBuild {
public:
    void paintEvent(QPaintEvent *event);
};

// ADDRESS: FIRMWAREEXE 0x000999f8
// SYMBOL: _ZN8PreBuild10paintEventEP11QPaintEvent
void PreBuild::paintEvent(QPaintEvent *)
{
}

// ================================================================
// PrintList (0x000aa800-0x000aa800, 1 functions)
// ================================================================

class PrintList {
public:
    void initialize();
};

// ADDRESS: FIRMWAREEXE 0x000aa800
// SYMBOL: _ZN9PrintList10initializeEv
void PrintList::initialize()
{
}

// ================================================================
// Serial (0x000b2ea4-0x000b2ea4, 1 functions)
// ================================================================

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject;
// Canonical ::QMetaObject stub per moc_metacall.cpp/
// ff_batch9_dtors_extra.cpp: stock _ZN6Serial16staticMetaObjectE
// @0x3d7ae8 is 16B OBJECT .rodata sec15 ({superdata 0x6a14b8
// _ZN7QObject16staticMetaObjectE, stringdata, data, extraData});
// no other ::QMetaObject spelling exists in this TU to clash with.
// Former QMetaObject_SerialStub mangled Call as
// QMetaObject_SerialStub::Call, not stock N11QMetaObject4CallE.
struct QMetaObject {
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const unsigned int *data;       // +0x08
    const void *extradata;          // +0x0c
    enum Call { InvokeMetaMethod = 0, ReadProperty, WriteProperty,
                ResetProperty, QueryPropertyDesignable,
                QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
};

class Serial {
public:
    // Binary _ZTI6Serial @0x3d7b74 (12B OBJECT .rodata sec15) base
    // word +8 = 0x6a14d8 = _ZTI7QObject (8B OBJECT .bss sec26);
    // _ZTV6Serial @0x3d7b80 (56B OBJECT .rodata sec15) = 2 header
    // words + 12 slots: metaObject 0x268cb5, qt_metacast 0x268d65,
    // qt_metacall 0x268d91, D1 0xb30c9, D0 0xb31d5, then QObject UND
    // event 0x317e4/eventFilter 0x313c4/timerEvent 0x2f490/
    // childEvent 0x2f04c/customEvent 0x2f728/connectNotify 0x2fe9c/
    // disconnectNotify 0x31cc8 (raw .rodata words, even PLT addrs;
    // ff_batch9_dtors_extra.cpp canonical
    // QObject stub). Former lone ~Serial() placed D1/D0 at slots
    // 0/1 in this TU's spelling, contradicting the stock slots 3/4;
    // spelling all 12 slots (virtuals add no members, vptr still
    // at +0 inside pad0) is codegen-neutral for setShutDown, which
    // only stores +0xa8. Key function (metaObject) is defined in
    // moc_meta_object.cpp, so no vtable is emitted from this TU.
    // staticMetaObject declared-only per canonical moc stubs
    // (moc_main_window.cpp): stock _ZN6Serial16staticMetaObjectE
    // @0x3d7ae8 OBJECT 16 .rodata sec15 {super
    // _ZN7QObject16staticMetaObjectE @0x6a14b8,
    // _ZL25qt_meta_stringdata_Serial @0x3d7af8 OBJECT 34,
    // _ZL19qt_meta_data_Serial @0x3d7b1c OBJECT 80 (rev6, 1 signal
    // sig_bedMesh(QString) local index 0), extra
    // _ZN6Serial25staticMetaObjectExtraDataE @0x3d7bb8 OBJECT 8}.
    static const QMetaObject staticMetaObject;
    // _ZN6Serial25staticMetaObjectExtraDataE @0x3d7bb8 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall
    // @0x268cc9} (SMO word3; .rodata words verified). Real Qt 4.8.6
    // type is QMetaObjectExtraData {objects*, static_metacall}
    // (8B ARM32), matching ff_batch9_dtors_extra.cpp Serial.
    // Decl-only: definition lives in moc TU, no body touches it.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~Serial();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    // Head + members carved per canonical ff_batch9_dtors_extra.cpp
    // Serial (QObject head vptr@+0/d_ptr@+0x04, m_fd@+0x08 evidenced
    // by tcflush ldr [r0,#8] @0xb2eac, m_shutDown@+0xa8). Spellings
    // only between accessed slots; setShutDown stores +0xa8, unchanged.
    void *d_ptr;                // +0x04 (QObject d_ptr, qobject.h:320; canonical ff_batch9_dtors_extra.cpp)
    // Interior per canonical ff_batch9_dtors_extra.cpp Serial
    // (QObject head, m_fd @+0x08 tcflush ldr [r0,#8] @0xb2eac,
    // m_dev/m_s2/m_s3 string heads @+0x0c/+0x10/+0x14, termios pair
    // @+0x18/+0x54, m_buf @+0x90, buf counters, fd_set words,
    // m_shutDown @+0xa8). String/termios sub-objects are not
    // spelled here (setShutDown touches only +0xa8); byte spans
    // only via named pads so offsets are unchanged.
    int m_fd;                   // +0x08
    // Carved per canonical ff_batch9_dtors_extra.cpp Serial
    // (ff_batch10_serial_qtlog.cpp ctor): std::string heads
    // m_dev/m_s2/m_s3 @+0x0c/+0x10/+0x14 (4B COW strings), termios
    // pair 60B each @+0x18/+0x54, m_buf @+0x90. Typed spellings
    // match ff_batch9_dtors_extra.cpp 1:1 (same sizes/offsets);
    // setShutDown touches only +0xa8, so codegen is unchanged.
    std::string m_dev;   // +0x0c
    std::string m_s2;    // +0x10
    std::string m_s3;    // +0x14
    struct termios m_oldTermios; // +0x18 (60B)
    struct termios m_newTermios; // +0x54 (60B)
    char *m_buf;                 // +0x90
    int m_bufSize;            // +0x94 (ctor init 4096)
    int m_bufPos;             // +0x98 (recv consumed offset)
    int m_bufLen;             // +0x9c (recv buffered length)
    int m_fdSet0;             // +0xa0 (fd_set word 0, init 5)
    int m_fdSet1;             // +0xa4 (fd_set word 1)
    int m_shutDown;             // +0xa8

    void setShutDown(bool flag);
};

// ADDRESS: FIRMWAREEXE 0x000b2ea4
// SYMBOL: _ZN6Serial11setShutDownEb
void Serial::setShutDown(bool flag)
{
    m_shutDown = flag;
}

// ================================================================
// Keyboard (0x000e56b8-0x000e56bc, 2 functions)
// ================================================================

class Keyboard {
public:
    void on_hidePasswd_pressed();
    void on_hidePasswd_released();
};

// ADDRESS: FIRMWAREEXE 0x000e56b8
// SYMBOL: _ZN8Keyboard21on_hidePasswd_pressedEv
void Keyboard::on_hidePasswd_pressed()
{
}

// ADDRESS: FIRMWAREEXE 0x000e56bc
// SYMBOL: _ZN8Keyboard22on_hidePasswd_releasedEv
void Keyboard::on_hidePasswd_released()
{
}

// ================================================================
// Config (0x000ecba0-0x000ecba0, 1 functions)
// ================================================================

class Config {
public:
    // Canonical +0x2a8 is bool m_updateTestEnv (ff_batch7_controllers.cpp
    // Config, ff_batch8_config_set.cpp/ff_batch9_config_str.cpp same
    // offset/name). getUpdateConfig @0xecba0 is `add.w r0,r0,#0x2a8; bx lr`
    // (return &member), mangling carries no return type, so typed
    // bool* return is codegen-identical; former uint8_t[4] hid it.
    uint8_t pad0[0x2a8];
    bool m_updateTestEnv; // +0x2a8

    bool *getUpdateConfig();
};

// ADDRESS: FIRMWAREEXE 0x000ecba0
// SYMBOL: _ZN6Config15getUpdateConfigEv
bool *Config::getUpdateConfig()
{
    return &m_updateTestEnv;
}

// ================================================================
// GetConfigFile (0x000f82fc-0x000f8374, 2 functions)
// ================================================================

class GetConfigFile {
public:
    // Binary singleton is _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec26, 4B OBJECT); ctor @0xf8358 stores Config* at +0 and
    // configFile() @0xf8374 loads [this+0] (ff_batch9_config_str.cpp).
    // Return type is not in the mangling (_ZN13GetConfigFile10configFileEv),
    // so Config* vs void* is codegen-neutral: keep the typed form every
    // sibling TU uses (settings_ui/ff_batch10_ui_core/ff_batch11_dialogs).
    // Member name m_cfg is canonical across ff_batch7_controllers/
    // ff_batch7_extra/ff_batch9_config_str/ff_batch10_ui_core (sole
    // m_configFile spelling in the tree was this TU; rename is
    // offset-identical at +0x00, configFile() loads [this+0]).
    Config *m_cfg; // +0x00

    ~GetConfigFile();
    Config *configFile();
};

// ADDRESS: FIRMWAREEXE 0x000f82fc
// SYMBOL: _ZN13GetConfigFileD2Ev
GetConfigFile::~GetConfigFile()
{
}

// ADDRESS: FIRMWAREEXE 0x000f8374
// SYMBOL: _ZN13GetConfigFile10configFileEv
Config *GetConfigFile::configFile()
{
    return m_cfg;
}

struct Ui_Print {
    // Canonical per ff_batch11_print_wifi.cpp / print_ui.cpp
    // Ui_Print (setupUi @0x148ec0 objectNames): +0x00 widgetCalData,
    // +0x04 dataWidget, +0x08 min, +0x0c max, +0x10 dataInfo, ...
    // +0x98 before, +0xc0 progressBar, +0xc4 status, ... to
    // +0x13c extruderTAdm, +0x140 widgetTwo (on_back_clicked here
    // loads [ui,#0x140] @0x131458). Pointer spellings only here
    // (QWidgetBase* for every slot), offsets identical.
    QWidgetBase *widgetCalData; // +0x00 "widgetCalData"
    // Rest carved per canonical print_ui.cpp/ff_batch11_print_wifi.cpp
    // Ui_Print (setupUi @0x148ec0 objectNames + ctor PLTs to +0x1b4;
    // only widgetTwo accessed here, pointer spellings identical).
    QWidgetBase *dataWidget; // +0x04
    QWidgetBase *min; // +0x08
    QWidgetBase *max; // +0x0c
    QWidgetBase *dataInfo; // +0x10
    QWidgetBase *dataCancel; // +0x14
    QWidgetBase *dataReply; // +0x18
    QWidgetBase *widget; // +0x1c
    QWidgetBase *point4; // +0x20
    QWidgetBase *point5; // +0x24
    QWidgetBase *point1; // +0x28
    QWidgetBase *point3; // +0x2c
    QWidgetBase *point2; // +0x30
    QWidgetBase *point9; // +0x34
    QWidgetBase *point6; // +0x38
    QWidgetBase *point10; // +0x3c
    QWidgetBase *point8; // +0x40
    QWidgetBase *point7; // +0x44
    QWidgetBase *point11; // +0x48
    QWidgetBase *point12; // +0x4c
    QWidgetBase *point13; // +0x50
    QWidgetBase *point14; // +0x54
    QWidgetBase *point15; // +0x58
    QWidgetBase *point18; // +0x5c
    QWidgetBase *point17; // +0x60
    QWidgetBase *point19; // +0x64
    QWidgetBase *point16; // +0x68
    QWidgetBase *point20; // +0x6c
    QWidgetBase *point23; // +0x70
    QWidgetBase *point25; // +0x74
    QWidgetBase *point24; // +0x78
    QWidgetBase *point21; // +0x7c
    QWidgetBase *point22; // +0x80
    QWidgetBase *labelValueShow; // +0x84
    QWidgetBase *labelRealStep; // +0x88
    QWidgetBase *labelStepTotal; // +0x8c
    QWidgetBase *labelValue; // +0x90
    QWidgetBase *autoWarn; // +0x94
    QWidgetBase *before; // +0x98
    QWidgetBase *end; // +0x9c
    QWidgetBase *set; // +0xa0
    QWidgetBase *widgetAllPrint; // +0xa4
    QWidgetBase *widgetPrint; // +0xa8
    QWidgetBase *fileName; // +0xac
    QWidgetBase *pause; // +0xb0
    QWidgetBase *stop; // +0xb4
    QWidgetBase *thumbnail; // +0xb8
    QWidgetBase *resume; // +0xbc
    QWidgetBase *progressBar; // +0xc0
    QWidgetBase *status; // +0xc4
    QWidgetBase *showProgress; // +0xc8
    QWidgetBase *buildTimelabel; // +0xcc
    QWidgetBase *exclude; // +0xd0
    QWidgetBase *framePrePrint; // +0xd4
    QWidgetBase *prePrint; // +0xd8
    QWidgetBase *step1; // +0xdc
    QWidgetBase *step2; // +0xe0
    QWidgetBase *step3; // +0xe4
    QWidgetBase *step4; // +0xe8
    QWidgetBase *line; // +0xec
    QWidgetBase *step1_tip; // +0xf0
    QWidgetBase *step2_tip; // +0xf4
    QWidgetBase *step3_tip; // +0xf8
    QWidgetBase *step4_tip; // +0xfc
    QWidgetBase *line2; // +0x100
    QWidgetBase *line3; // +0x104
    QWidgetBase *widgetADMPRO; // +0x108
    QWidgetBase *platform; // +0x10c
    QWidgetBase *extruderL; // +0x110
    QWidgetBase *led; // +0x114
    QWidgetBase *info; // +0x118
    QWidgetBase *fan; // +0x11c
    QWidgetBase *extruderT; // +0x120
    QWidgetBase *bedT; // +0x124
    QWidgetBase *widgetADM; // +0x128
    QWidgetBase *platformAdm; // +0x12c
    QWidgetBase *extruderAdm; // +0x130
    QWidgetBase *infoAdm; // +0x134
    QWidgetBase *bedTAdm; // +0x138
    QWidgetBase *extruderTAdm; // +0x13c
    // +0x140, canonical Ui_Print field (print_ui.cpp
    // Ui_Print::widgetTwo_at_0x140, setupUi @0x148ec0 objectName
    // "widgetTwo" QWidget ctor; Print::on_info{,Adm}_clicked
    // 0x1314e8/0x131538 show() it in ff_batch11_print_wifi.cpp).
    // on_back_clicked @0x131458: ldr [ui,#0x140] then [vptr,#0x34]
    // setVisible(false) -- same slot as former infoPage spelling.
    QWidgetBase *widgetTwo; // +0x140 "widgetTwo" QWidget* (was infoPage)
};

// ================================================================
// Print (0x001305a8-0x00131458, 6 functions)
// ================================================================

class Print {
public:
    // Carved per canonical print_ui.cpp/ff_batch11_print_wifi.cpp
    // Print (QDialog head 0x14): m_recoveryTimer @+0x14, ui @+0x2c,
    // m_mutex @+0x50, m_serial @+0x60, m_bPrepared @+0x65,
    // m_autoCalibEveryPrint @+0x98, m_detailShown @+0x99,
    // m_dataReply @+0xa5, m_autoCalibClose_a6..a8 @+0xa6..+0xa8,
    // m_tvocMovie @+0xb0, m_tvoc{Orange,Green}Shown @+0xb4/+0xb5,
    // m_speed @+0xb8, m_zOffset @+0xbc, m_zOffsetBase @+0xc0,
    // m_progressValue @+0x100 (getProgressValue here). Spellings
    // only between accessed slots (QTimer*/SerialObject*/
    // QMovie* per print_ui.cpp, uint8_t for QMutex there); offsets/sizes identical.
    uint8_t pad0[0x14];
    QTimer *m_recoveryTimer; // +0x14 (QTimer* there)
    uint8_t pad1a[0x2c - 0x18];
    Ui_Print *ui;          // +0x2c
    uint8_t pad1[0x50 - 0x30];
    QMutex m_mutex;        // +0x50 QMutex value 4B (print_ui.cpp:784,
                           // include/classes/Print.h:75 canonical)
    uint8_t pad2[0x60 - 0x54];
    SerialObject *m_serial; // +0x60 (SerialObject* there)
    uint8_t pad3[0x65 - 0x64];
    bool m_bPrepared;      // +0x65
    uint8_t pad4[0x98 - 0x66];
    bool m_autoCalibEveryPrint; // +0x98
    bool m_detailShown;    // +0x99
    uint8_t pad5[0xa5 - 0x9a];
    bool m_dataReply;      // +0xa5
    bool m_autoCalibClose_a6; // +0xa6
    bool m_autoCalibClose_a7; // +0xa7
    bool m_autoCalibClose_a8; // +0xa8
    uint8_t pad6[0xb0 - 0xa9];
    QMovie *m_tvocMovie;     // +0xb0 (QMovie* there)
    bool m_tvocOrangeShown; // +0xb4
    bool m_tvocGreenShown;  // +0xb5
    uint8_t pad7[0xb8 - 0xb6];
    int m_speed;           // +0xb8
    float m_zOffset;       // +0xbc
    float m_zOffsetBase;   // +0xc0
    uint8_t pad8[0x100 - 0xc4];
    int m_progressValue;   // +0x100

    int getProgressValue();
    void doClearFanValue(float val);
    void printCompleteConfirm();
    void printCompleteNext();
    void printCompleteClose();
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001305a8
// SYMBOL: _ZN5Print16getProgressValueEv
int Print::getProgressValue()
{
    return m_progressValue;
}

// ADDRESS: FIRMWAREEXE 0x001305c4
// SYMBOL: _ZN5Print15doClearFanValueEf
void Print::doClearFanValue(float)
{
}

// ADDRESS: FIRMWAREEXE 0x00130c58
// SYMBOL: _ZN5Print20printCompleteConfirmEv
void Print::printCompleteConfirm()
{
}

// ADDRESS: FIRMWAREEXE 0x00130c5c
// SYMBOL: _ZN5Print17printCompleteNextEv
void Print::printCompleteNext()
{
}

// ADDRESS: FIRMWAREEXE 0x00130c60
// SYMBOL: _ZN5Print18printCompleteCloseEv
void Print::printCompleteClose()
{
}

// ADDRESS: FIRMWAREEXE 0x00131458
// SYMBOL: _ZN5Print15on_back_clickedEv
void Print::on_back_clicked()
{
    ui->widgetTwo->setVisible(false);
}

// ================================================================
// Tool (0x0015bb90-0x0015bb90, 1 functions)
// ================================================================

class Tool {
public:
    Tool();
};

// ADDRESS: FIRMWAREEXE 0x0015bb90
// SYMBOL: _ZN4ToolC2Ev
Tool::Tool()
{
}

// ================================================================
// ShowCameraPicture (0x0016cbf4-0x0016cc7c, 2 functions)
// ================================================================

struct Ui_ShowCameraPicture;

class ShowCameraPicture {
public:
    // Head carved per canonical ff_batch11_print_wifi.cpp
    // ShowCameraPicture (QDialog-derived, ui @+0x20):
    // m_selectedList @+0x18 (kept pad there: real QList regresses
    // rows, per that TU), m_files @+0x24 (12B), m_mode @+0x30.
    // Vec/enum types now spelled canonically (12B vector header,
    // ShowCameraImageVideo); bodies here touch only the +0x38..
    // arrays, so spelling is size/offset-identical, codegen-neutral.
    // Interior +0x1c/+0x20/+0x34 carved per include/classes/
    // ShowCameraPicture.h (ctor @0x1726ac: QList<QPair<QString,
    // QString>> shared_null store +0x1c @0x1726ec, ui alloc store
    // +0x20, QString shared_null store +0x34 @0x17271e + QStringD1
    // cleanup @0x172970; name m_curPath per ShowFileList.h
    // convention, m_pairList name unattested there). Same 4B
    // slots, offsets unchanged; no body here touches them.
    uint8_t pad0[0x18];
    QList<QString> m_selectedList; // +0x18 (QList<QString> value, 4B)
    QList<QPair<QString, QString> > m_pairList; // +0x1c (4B)
    Ui_ShowCameraPicture *ui;      // +0x20 (Ui::ShowCameraPicture*)
    std::vector<CameraFileItem> m_files; // +0x24 (12B header)
    ShowCameraImageVideo m_mode;         // +0x30
    QString m_curPath;                   // +0x34 (4B)
    // Canonical per ff_batch11_print_wifi.cpp / camera_ui.cpp /
    // moc_show_camera_picture.cpp ShowCameraPicture (QDialog-derived,
    // ui at +0x20): m_picBtns QPushButton* +0x38, m_checkBoxes
    // QCheckBox* +0x48. This TU's plain-class spelling starts at
    // +0x38 (vptr/base elided, same offsets for these arrays).
    QWidgetBase *m_picBtns[4];   // +0x38 (canonical m_picBtns; was m_btns)
    QWidgetBase *m_checkBoxes[4]; // +0x48 (canonical; was m_boxes)
    // +0x58: no member in canonical print_wifi/camera_ui spellings
    // (pad_58[0x6c-0x58] there, then m_page +0x6c). visibleBtn loop
    // reads/writes [this+0x58+4*i] setVisible here, so slot is real
    // but unnamed in every sibling TU; kept offset-named, not invented.
    QWidgetBase *m_labels[4]; // +0x58 (unnamed in sibling TUs; visibleBtn loop)

    void visibleBox(bool visible);
    void visibleBtn(bool visible);
    void copyProcess(int a, int b);
};

// ADDRESS: FIRMWAREEXE 0x0016cbf4
// SYMBOL: _ZN17ShowCameraPicture10visibleBoxEb
void ShowCameraPicture::visibleBox(bool visible)
{
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setVisible(visible);
    }
}

// ADDRESS: FIRMWAREEXE 0x0016cc7c
// SYMBOL: _ZN17ShowCameraPicture10visibleBtnEb
void ShowCameraPicture::visibleBtn(bool visible)
{
    for (int i = 0; i < 4; ++i) {
        m_picBtns[i]->setVisible(visible);
        m_labels[i]->setVisible(visible);
    }
}

// Consolidated from ff_batch7_ui2.cpp (2026-12-15): free progress
// callback of this stock showCameraPicture.cpp TU (VA 0x16f61c,
// same plain -O2 flag group as the ShowCameraPicture block above).
// Loads TU-local ICON_PATH+16 (extern _ZL9ICON_PATH anchor).
extern QString g_iconPathAnchorShowCameraPicture __asm__("_ZL9ICON_PATH");

// ADDRESS: FIRMWAREEXE 0x0016f61c
// SYMBOL: _Z20CameraCopyProgressCBii
void CameraCopyProgressCB(int a, int b)
{
    ShowCameraPicture *inst = *reinterpret_cast<ShowCameraPicture **>(reinterpret_cast<char *>(&g_iconPathAnchorShowCameraPicture) + 16);
    inst->copyProcess(a, b);
}

// ================================================================
// ShowBigPicture (0x001760b4-0x001760b4, 1 functions)
// ================================================================

class ShowBigPicture {
public:
    void copyProcess(int cur, int total);
};

// ADDRESS: FIRMWAREEXE 0x001760b4
// SYMBOL: _ZN14ShowBigPicture11copyProcessEii
void ShowBigPicture::copyProcess(int, int)
{
}

// ================================================================
// PlayCameraVideo (0x001787f0-0x001787f0, 1 functions)
// ================================================================

class PlayCameraVideo {
public:
    void copyProcess(int cur, int total);
};

// ADDRESS: FIRMWAREEXE 0x001787f0
// SYMBOL: _ZN15PlayCameraVideo11copyProcessEii
void PlayCameraVideo::copyProcess(int, int)
{
}

struct Ui_UpdateFirmwareDialog {
    // Full layout per Ui_UpdateFirmwareDialog::setupUi @0x180b0c
    // (setObjectName VA at each str [r4,#off]; canonical
    // ff_batch7_ui.cpp UiUpdateFirmware + tail there:
    // widget@+0x00, title@+0x04, cancel@+0x08 (@0x180d3e, VA
    // 0x3aad0c), ok@+0x0c (@0x180de4, VA 0x39881c), label@+0x10,
    // records@+0x14, description@+0x18, title_3@+0x1c,
    // forceUpgrade@+0x20 (@0x181450, VA 0x3b977c)). Formerly
    // w_08/w_0c/w_20; setForeUpgrade @0x1804f0 loads
    // [ui+8/+0xc/+0x20]. Pointer spellings only here
    // (QWidgetBase*), offsets identical; slots spelled per
    // canonical ff_batch7_ui.cpp UiUpdateFirmware
    // (widget/title/cancel/ok/label/records/description, then
    // title_3/forceUpgrade; all 4B pointers, offsets unchanged) so
    // the former pad0/pad1 spans no longer hide the setupUi stores.
    QWidgetBase *widget;       // +0x00 "widget"
    QWidgetBase *title;        // +0x04 "title"
    QWidgetBase *cancel;       // +0x08 "cancel"
    QWidgetBase *ok;           // +0x0c "ok"
    QWidgetBase *label;        // +0x10 "label"
    QWidgetBase *records;      // +0x14 "records"
    QWidgetBase *description;  // +0x18 "description"
    QWidgetBase *title_3;      // +0x1c "title_3"
    QWidgetBase *forceUpgrade; // +0x20 "forceUpgrade"
};

// ================================================================
// UpdateFirmwareDialog (0x001804f0-0x001804f0, 1 functions)
// ================================================================

class UpdateFirmwareDialog {
public:
    uint8_t pad0[0x14];
    Ui_UpdateFirmwareDialog *ui; // +0x14

    void setForeUpgrade(bool fore);
};

// ADDRESS: FIRMWAREEXE 0x001804f0
// SYMBOL: _ZN20UpdateFirmwareDialog14setForeUpgradeEb
void UpdateFirmwareDialog::setForeUpgrade(bool fore)
{
    ui->cancel->setVisible(!fore);
    ui->ok->setVisible(!fore);
    ui->forceUpgrade->setVisible(fore);
}

// Canonical Ui::UpdateMainDialog offsets/types per
// ff_batch11_dialogs.cpp Ui::UpdateMainDialog: widgetMain+0x00,
// labelMessage+0x04, progressBar+0x08, btnRecord/btnNo/btnUpdate/
// btnUpdateForce/btnLogs/widgetComplete+0x20 (setupUi
// _ZN19Ui_UpdateMainDialog7setupUiEP7QDialog @0x183844:
// str [r4,#32] @0x183e54, VA 0x3b9f20 "widgetComplete"; formerly
// w_20), widgetSearch+0x34.
// show/hideProgressBar (0x181a94/0x181acc) touch exactly
// +0x08/+0x34/+0x20/+0x00 via [vptr+0x34] setVisible; QWidgetBase
// here carries setVisible at slot13/+0x34 so pointer types emit
// identical loads. Names renamed from w_*/label_04 to canonical.
struct Ui_UpdateMainDialog {
    QWidgetBase *widgetMain;    // +0x00 QWidget*
    QWidgetBase *labelMessage;  // +0x04 QLabel*
    QWidgetBase *progressBar;   // +0x08 QProgressBar*
    QWidgetBase *btnRecord;     // +0x0c
    QWidgetBase *btnNo;         // +0x10
    QWidgetBase *btnUpdate;     // +0x14
    QWidgetBase *btnUpdateForce; // +0x18
    QWidgetBase *btnLogs;       // +0x1c
    QWidgetBase *widgetComplete; // +0x20 "widgetComplete" (was w_20)
    // +0x24..+0x34 carved per canonical ff_batch11_dialogs.cpp
    // Ui::UpdateMainDialog (setupUi @0x183844: title/restart/
    // completeTip/icon objectNames). Not accessed in this TU.
    QWidgetBase *title;        // +0x24 "title"
    QWidgetBase *restart;      // +0x28 "restart"
    QWidgetBase *completeTip;  // +0x2c "completeTip"
    QWidgetBase *icon;         // +0x30 "icon"
    QWidgetBase *widgetSearch;  // +0x34
};

// ================================================================
// UpdateMainDialog (0x00181a94-0x00181acc, 2 functions)
// ================================================================

class UpdateMainDialog {
public:
    uint8_t pad0[0x20];
    Ui_UpdateMainDialog *ui; // +0x20

    void showProgressBar();
    void hideProgressBar();
};

// ADDRESS: FIRMWAREEXE 0x00181a94
// SYMBOL: _ZN16UpdateMainDialog15showProgressBarEv
void UpdateMainDialog::showProgressBar()
{
    ui->progressBar->setVisible(true);
    ui->widgetSearch->setVisible(false);
    ui->widgetComplete->setVisible(false);
    ui->widgetMain->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00181acc
// SYMBOL: _ZN16UpdateMainDialog15hideProgressBarEv
void UpdateMainDialog::hideProgressBar()
{
    ui->progressBar->setVisible(false);
    ui->widgetSearch->setVisible(false);
    ui->widgetComplete->setVisible(false);
    ui->widgetMain->setVisible(true);
}

// ================================================================
// FanRunInfo (0x00184b8c-0x00184b8c, 1 functions)
// ================================================================

class FanRunInfo {
public:
    // b2 is FanInfo::chamberFan (ff_batch11_dialogs.cpp
    // getFanInfo()->chamberFan), b4 is FanInfo::light at +4
    // (ff_batch10_net_cloud.cpp getFanInfo()->light, tested RELOC 100%),
    // and b10 is FanInfoData::tvocFanOn at +0x0a
    // (ff_batch10_ui_core.cpp FanInfoData::tvocFanOn; ff_batch7_extra.cpp
    // b10 note); getFanInfo() returns this, so offsets are shared.
    // initFanInfo clears b0,b1,b2,b3,b5,b6,b7,b8,b9,b11 -- not b4/b10,
    // matching ctor in ff_batch7_extra.cpp (canonical FanRunInfo there;
    // remaining b* have no cross-TU name evidence, kept offset-named per
    // ff_batch7_extra.cpp). Do not rename/move without disassembly.
    bool b0;
    bool b1;
    bool chamberFan; // b2, +0x02
    bool b3;
    bool light; // +0x04 (b4) FanInfo::light (ff_batch10_net_cloud
                // getFanInfo()->light, RELOC-verified;
                // ff_batch7_extra.cpp canonical name; not cleared by
                // ctor/initFanInfo)
    bool b5;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn; // b10, +0x0a
    bool b11;

    void initFanInfo();
};

// ADDRESS: FIRMWAREEXE 0x00184b8c
// SYMBOL: _ZN10FanRunInfo11initFanInfoEv
void FanRunInfo::initFanInfo()
{
    chamberFan = false;
    b3 = false;
    b0 = false;
    b1 = false;
    b5 = false;
    b8 = false;
    b9 = false;
    b6 = false;
    b7 = false;
    b11 = false;
}

// ================================================================
// GuiderFilament (0x0018d4a8-0x0018dca8, 2 functions)
// ================================================================

class GuiderFilament {
public:
    void on_filamentType_clicked();
    void closeWidget();
};

// ADDRESS: FIRMWAREEXE 0x0018d4a8
// SYMBOL: _ZN14GuiderFilament23on_filamentType_clickedEv
void GuiderFilament::on_filamentType_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x0018dca8
// SYMBOL: _ZN14GuiderFilament11closeWidgetEv
void GuiderFilament::closeWidget()
{
}

// ================================================================
// GuiderLevelPrint (0x00191990-0x00191994, 2 functions)
// ================================================================

class GuiderLevelPrint {
public:
    void doRecommendX();
    void doRecommendY();
};

// ADDRESS: FIRMWAREEXE 0x00191990
// SYMBOL: _ZN16GuiderLevelPrint12doRecommendXEv
void GuiderLevelPrint::doRecommendX()
{
}

// ADDRESS: FIRMWAREEXE 0x00191994
// SYMBOL: _ZN16GuiderLevelPrint12doRecommendYEv
void GuiderLevelPrint::doRecommendY()
{
}

// ================================================================
// SetFanDialog (0x0019a3d0-0x0019a7e8, 2 functions)
// ================================================================

class SetFanDialog {
public:
    void initWidget();
    void on_clearFanSwitch_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0019a3d0
// SYMBOL: _ZN12SetFanDialog10initWidgetEv
void SetFanDialog::initWidget()
{
}

// ADDRESS: FIRMWAREEXE 0x0019a7e8
// SYMBOL: _ZN12SetFanDialog25on_clearFanSwitch_clickedEv
void SetFanDialog::on_clearFanSwitch_clicked()
{
}

// ================================================================
// LcdDisplay (0x001a9994-0x001a9998, 2 functions)
// ================================================================

class LcdDisplay {
public:
    LcdDisplay();
    ~LcdDisplay();
};

// ADDRESS: FIRMWAREEXE 0x001a9994
// SYMBOL: _ZN10LcdDisplayC1Ev
LcdDisplay::LcdDisplay()
{
}

// ADDRESS: FIRMWAREEXE 0x001a9998
// SYMBOL: _ZN10LcdDisplayD2Ev
LcdDisplay::~LcdDisplay()
{
}

struct Ui_QrencodeApp {
    // Canonical Ui::QrencodeApp per ff_batch9_utils_app.cpp
    // setupUi @0x1af599: +0x00 back, +0x04 qrcodeWidget, +0x08
    // qrcodeTip, +0x0c widget, +0x10 labelQrencode, +0x14 refresh
    // (registerTimeOut reads [ui+0x14] @0x1aa800), +0x18
    // noNetworkWidget, +0x1c noNetwork. Former generic "widget"
    // at +0x14 was the collapsed refresh slot. Slots
    // +0x00..+0x10 spelled here (all 4B pointers, offsets
    // unchanged) so the pad no longer hides the setupUi evidence;
    // only refresh is accessed in this TU. Pointer spellings only
    // here (QWidgetBase*), offsets identical.
    QWidgetBase *back;            // +0x00 "back"
    QWidgetBase *qrcodeWidget;    // +0x04 "qrcodeWidget"
    QWidgetBase *qrcodeTip;       // +0x08 "qrcodeTip"
    QWidgetBase *widget;          // +0x0c "widget"
    QWidgetBase *labelQrencode;   // +0x10 "labelQrencode"
    QWidgetBase *refresh;         // +0x14 "refresh"
    QWidgetBase *noNetworkWidget; // +0x18 "noNetworkWidget"
    QWidgetBase *noNetwork;       // +0x1c "noNetwork"
};

// ================================================================
// QrencodeApp (0x001aa7fc-0x001aa7fc, 1 functions)
// ================================================================

class QrencodeApp {
public:
    uint8_t pad0[0x14];
    Ui_QrencodeApp *ui; // +0x14

    void registerTimeOut();
};

// ADDRESS: FIRMWAREEXE 0x001aa7fc
// SYMBOL: _ZN11QrencodeApp15registerTimeOutEv
void QrencodeApp::registerTimeOut()
{
    ui->refresh->setVisible(true);
}

// ================================================================
// AppClient (0x001b1108-0x001b19d4, 2 functions)
// ================================================================

class AppClient {
public:
    // Interior carved per canonical app_client.cpp AppClient
    // (sole owner of the +0x204..+0x441 layout): m_isCnt @+0x08,
    // m_delayVideoInfo @+0x204 (0x14), m_nimBind/m_nimOnline
    // @+0x268/+0x269, m_nimManager @+0x270, m_mqttManager
    // @+0x298, m_httpCmdManager @+0x29c, m_strUploadStatus
    // @+0x2c8, m_downloadProgress @+0x2d4, m_quickPost @+0x2dc,
    // m_baseUrl @+0x2e0, m_domainMgr @+0x2fc, mutexes
    // @+0x2e4/+0x304/+0x334/+0x380, m_jobMutex @+0x3b0,
    // m_jobId @+0x3c8, m_sliceTaskId @+0x3d0, m_retryTimes
    // @+0x400, m_postStatusThreadExit @+0x404,
    // m_postStatusMutex @+0x408, m_connected @+0x440
    // (getAppConnection ldrb [r0,#0x440] @0x1b1108 here, app_client
    // appFastUpdateStatus), m_getUserInfoRunning @+0x441.
    // Member spellings below give those slots canonical types at
    // identical sizes (trivial 24B mutex / 4B string shims, App-
    // DelayVideoInfo 0x14 per app_client.cpp debug-string fields);
    // bodies touch only +0x3ec/+0x440, codegen unchanged. The
    // +0x3ec bool is canonical per ff_batch7_net.cpp AppClient
    // (setLocalFileUpdateStatus strb [r0,#0x3ec] @0x1b19d4)
    // inside app_client's reserved_3d4 span (+0x3d4..+0x400).
    struct StrShim { void *p; };                    // std::string 4B
    struct MutexShim { uint8_t bytes[0x18]; };      // pthread_mutex_t 24B
    struct DelayVideoShim { StrShim s[5]; };        // 0x14
    // Pointer members use canonical names/types via fwd shims
    // below; spelled as void* slots to keep mangling local.
    uint8_t pad0[0x08];
    bool m_isCnt;                       // +0x08
    uint8_t pad0a[0x204 - 0x09];
    DelayVideoShim m_delayVideoInfo;    // +0x204 (0x14)
    uint8_t pad218[0x268 - 0x218];
    bool m_nimBind;                     // +0x268
    bool m_nimOnline;                   // +0x269
    uint8_t pad26a[0x270 - 0x26a];
    void *m_nimManager;                 // +0x270 NimManager*
    uint8_t pad274[0x24];
    void *m_mqttManager;                // +0x298 MqttManager*
    void *m_httpCmdManager;             // +0x29c HttpCmdManager*
    uint8_t pad2a0[0x28];
    StrShim m_strUploadStatus;          // +0x2c8 std::string
    StrShim m_str2cc;                   // +0x2cc std::string
    uint8_t pad2d0[0x04];
    int m_downloadProgress;             // +0x2d4
    uint8_t pad2d8[0x04];
    bool m_quickPost;                   // +0x2dc
    uint8_t pad2dd[0x03];
    StrShim m_baseUrl;                  // +0x2e0 std::string
    MutexShim m_baseUrlMutex;           // +0x2e4 (0x18)
    void *m_domainMgr;                  // +0x2fc GlobalDomainManager*
    uint8_t pad300[0x04];
    MutexShim m_regMutex;               // +0x304 (0x18)
    uint8_t pad31c[0x18];
    MutexShim m_quickPostMutex;         // +0x334 (0x18)
    uint8_t pad34c[0x34];
    MutexShim m_downloadMutex;          // +0x380 (0x18)
    uint8_t pad398[0x18];
    MutexShim m_jobMutex;               // +0x3b0 (0x18)
    StrShim m_jobId;                    // +0x3c8 std::string
    uint8_t pad3cc[0x04];
    StrShim m_sliceTaskId;              // +0x3d0 std::string
    uint8_t pad3d4[0x3ec - 0x3d4];
    bool m_localFileUpdateStatus;       // +0x3ec (strb @0x1b19d4)
    uint8_t pad3ed[0x400 - 0x3ed];
    int m_retryTimes;                   // +0x400
    bool m_postStatusThreadExit;        // +0x404
    uint8_t pad405[0x03];
    MutexShim m_postStatusMutex;        // +0x408 (0x18)
    uint8_t pad420[0x20];
    bool m_connected;                   // +0x440
    bool m_getUserInfoRunning;          // +0x441

    bool getAppConnection();
    void setLocalFileUpdateStatus(bool status);
};

// ADDRESS: FIRMWAREEXE 0x001b1108
// SYMBOL: _ZN9AppClient16getAppConnectionEv
bool AppClient::getAppConnection()
{
    return m_connected;
}

// ADDRESS: FIRMWAREEXE 0x001b19d4
// SYMBOL: _ZN9AppClient24setLocalFileUpdateStatusEb
void AppClient::setLocalFileUpdateStatus(bool status)
{
    m_localFileUpdateStatus = status;
}

// ================================================================
// InputCamera (0x0021dec8-0x0021ded0, 2 functions)
// ================================================================

class InputCamera {
public:
    // Head carved per canonical camera_ui.cpp InputCamera
    // (QObject head 8B, m_rtmpStreamStatus @+0x20, m_rtmpMutex
    // @+0x24, m_fd @+0x58, m_fmtDesc @+0xcc, m_clientInfo
    // @+0x304, snap/open mutexes @+0x308/+0x320,
    // m_snapShot/m_cameraOpenStatus @+0x338/+0x339,
    // m_snapDir @+0x33c, m_snapFileName @+0x340,
    // m_cameraCaptureWaitTime @+0x344 ctor str 0x4e20 @0x21ec02).
    // Sub-object types are not spelled here (bodies touch only
    // +0x344); byte spans only via named pads, offsets identical.
    uint8_t pad0[0x33c];
    std::string m_snapDir;      // +0x33c (std::string value, 4B)
    std::string m_snapFileName; // +0x340 (std::string value, 4B)
    int m_cameraCaptureWaitTime; // +0x344

    int setCameraCaptureWaitTime(int time);
    int getCameraCaptureWaitTime();
};

// ADDRESS: FIRMWAREEXE 0x0021dec8
// SYMBOL: _ZN11InputCamera24setCameraCaptureWaitTimeEi
int InputCamera::setCameraCaptureWaitTime(int time)
{
    m_cameraCaptureWaitTime = time;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021ded0
// SYMBOL: _ZN11InputCamera24getCameraCaptureWaitTimeEv
int InputCamera::getCameraCaptureWaitTime()
{
    return m_cameraCaptureWaitTime;
}

// ================================================================
// OutputHttp (0x0022be2c-0x0022be30, 2 functions)
// ================================================================

class OutputHttp {
public:
    // +0x08 carved per ff_batch7_controllers.cpp OutputHttp
    // (server_early_exit @0x22be34: str r3,[r4,#8] clears int flag;
    // getUserBufferInfo @0x22be2c ldr [r0,#0x1c] here). Head
    // +0x00/+0x04 unattested pointer-width slots in both TUs;
    // decl-only here (no body touches m_running), same bytes.
    uint8_t pad0[8];       // +0x00..+0x07 (unattested)
    int m_running;         // +0x08 (server_early_exit @0x22be34)
    uint8_t pad1[0x10];    // +0x0c..+0x1b
    void *m_userBufferInfo; // +0x1c

    void *getUserBufferInfo();
    void getHttPrivateData();
};

// ADDRESS: FIRMWAREEXE 0x0022be2c
// SYMBOL: _ZN10OutputHttp17getUserBufferInfoEv
void *OutputHttp::getUserBufferInfo()
{
    return m_userBufferInfo;
}

// ADDRESS: FIRMWAREEXE 0x0022be30
// SYMBOL: _ZN10OutputHttp17getHttPrivateDataEv
void OutputHttp::getHttPrivateData()
{
}

// showAccountPage (0x23f328) touches +0x14/+0x1c/+0x00/+0x34;
// registerTimeOut (0x23f360) touches +0x10. Names from canonical
// Ui_GuiderQrencode::setupUi @0x242b90 (str r5,[r4,#off] after
// QString::fromUtf8 r1=VA): +0x00 qrcodeWidget @0x3bfcf0,
// +0x04 qrcodeTip, +0x08 widget, +0x0c labelQrencode, +0x10
// refresh @0x3c0248, +0x14 noNetworkWidget @0x3bfdb8, +0x18
// noNetwork, +0x1c accountWidget @0x3bd318, +0x20 accountIcon,
// +0x24 accountName, +0x28 out, +0x34 (after style string @0x3bfde0
// for +0x2c slot) -- only +0x00/+0x10/+0x14/+0x1c/+0x34 accessed
// here. All slots spelled (all 4B pointers, offsets unchanged);
// the former pad0/pad1/pad2 spans hid the qrcodeTip/widget/
// labelQrencode, noNetwork and accountIcon/accountName/out slots.
struct Ui_GuiderQrencode {
    // Full layout per Ui_GuiderQrencode::setupUi @0x242b90 (see
    // header above): +0x04 qrcodeTip, +0x08 widget, +0x0c
    // labelQrencode, +0x18 noNetwork, +0x20 accountIcon,
    // +0x24 accountName, +0x28 out, +0x2c slot before +0x34 drop
    // (style string @0x3bfde0 store; name unattested in sibling
    // TUs, kept as pad). Pointer spellings only, offsets identical.
    QWidgetBase *qrcodeWidget;    // +0x00 "qrcodeWidget"
    QWidgetBase *qrcodeTip;       // +0x04 "qrcodeTip"
    QWidgetBase *widget;          // +0x08 "widget"
    QWidgetBase *labelQrencode;   // +0x0c "labelQrencode"
    QWidgetBase *refresh;         // +0x10 "refresh"
    QWidgetBase *noNetworkWidget; // +0x14 "noNetworkWidget"
    QWidgetBase *noNetwork;       // +0x18 "noNetwork"
    QWidgetBase *accountWidget;   // +0x1c "accountWidget"
    QWidgetBase *accountIcon;     // +0x20 "accountIcon"
    QWidgetBase *accountName;     // +0x24 "accountName"
    QWidgetBase *out;             // +0x28 "out"
    // +0x2c/+0x30 stores in setupUi: new widget -> str [r4,#44]/
    // [r4,#48] then QString::fromUtf8 + setObjectName ("Next"
    // @0x399630 @0x243504, "title" @0x398a84 @0x2435b0), follow-up
    // setGeometry/setStyleSheet on each. The @0x3bfde0 out.png
    // style string belongs to +0x28 out above, not a +0x2c slot.
    QWidgetBase *next;            // +0x2c "Next"
    QWidgetBase *title;           // +0x30 "title"
    // +0x34 "drop" (setupUi @0x243650, VA 0x3999d8; was w_34)
    QWidgetBase *drop;            // +0x34
};

// ================================================================
// GuiderQrencode (0x0023f328-0x0023f360, 2 functions)
// ================================================================

class GuiderQrencode {
public:
    uint8_t pad0[0x14];
    Ui_GuiderQrencode *ui; // +0x14

    void showAccountPage();
    void registerTimeOut();
};

// ADDRESS: FIRMWAREEXE 0x0023f328
// SYMBOL: _ZN14GuiderQrencode15showAccountPageEv
void GuiderQrencode::showAccountPage()
{
    ui->noNetworkWidget->setVisible(false);
    ui->accountWidget->setVisible(true);
    ui->qrcodeWidget->setVisible(false);
    ui->drop->setVisible(false);
}

// ADDRESS: FIRMWAREEXE 0x0023f360
// SYMBOL: _ZN14GuiderQrencode15registerTimeOutEv
void GuiderQrencode::registerTimeOut()
{
    ui->refresh->setVisible(true);
}

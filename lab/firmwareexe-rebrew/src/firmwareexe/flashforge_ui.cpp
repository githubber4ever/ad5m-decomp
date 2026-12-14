// TU layout: residual -O2 first-party UI fragments in firmwareExe
// .symtab VA order; each class block below owns only the VAs cited
// (bodies/canon layouts live in sibling batch TUs named in situ).
// Consolidation audit 2026-12-13 (moc11/batch11 pattern): sibling-
// owned VA-contiguous blocks (GuiGuider*, Guider*, dialogs in
// ff_batch9/ff_batch11_*.cpp) stay separated — rejoining needs
// rebinding file= entries in rebrew-functions.toml (outside this
// lane's writable scope) and must not merge -O0 ffsdk TUs with
// -O2 Qt TUs. This TU keeps only its residual bound VAs, in strict
// VA order (verified monotonic: 55 ADDRESS anchors, no duplicates).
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
// Flag audit (2026-12-14): this TU's 55 rows carry no per-row
// cflags in rebrew-functions.toml (project-default -O2 from
// rebrew-project.toml, no -ffunction-sections/-std pin), unlike
// ff_batch10_ui_core.cpp (-O2 -std=gnu++11 -ffunction-sections,
// 30 rows) whose MoreInfo (0x8edb4..0x901e8) and Print
// (0x12f334/0x131960) blocks VA-interleave with the MoreInfo/
// Print residuals here (0x8ea28..0x91350, 0x1305a8..0x131458).
// VA interleaving alone does not justify merging: flags differ
// and both bindings are toml-owned, so these blocks stay split
// until a rehome unifies flags and file= rows together.
#include <stdint.h>
#include <stddef.h>
#include <string>

class QPaintEvent;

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
void MqttManager::MqttCallback::delivery_complete(std::shared_ptr<mqtt::delivery_token>)
{
}

// ADDRESS: FIRMWAREEXE 0x00042ff8
MqttManager::MqttCallback::~MqttCallback()
{
}

struct Ui_Home {
    // +0x00/+0x54 setVisible targets in Home::on_back_clicked
    // (0x61e20: ldr [ui], [ui,#0x54]). Names per ff_batch7_ui2.cpp
    // Ui_Home (setupUi @0x65780: setObjectName "widgetOne" str [r4]
    // @0x65848, "widgetTwo" str [r4,#0x54] @0x6654e); the +0x5c
    // "back" button in ff_batch11_dialogs.cpp Ui::Home is a
    // different field. Former w0/w54 hid this evidence.
    QWidgetBase *widgetOne; // +0x00 "widgetOne"
    uint8_t pad0[0x50];
    QWidgetBase *widgetTwo; // +0x54 "widgetTwo"
};

// _ZTI4Home @0x3d4bac (12B) base word +8 = 0x6a17f0 = _ZTI7QDialog;
// kept plain here (QDialog stub would shift the setVisible vtable
// slot, cf. ff_batch8_final_o2.cpp). ui at +0x14 matches the
// QDialog-derived layout (0x14 = QObject+QWidget/QPaintDevice data).
// ================================================================
// Home (0x00061e20-0x00061e20, 1 functions)
// ================================================================

class Home {
public:
    uint8_t pad0[0x14];
    Ui_Home *ui;          // +0x14

    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00061e20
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
    uint8_t pad0[0x40];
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
};

// ADDRESS: FIRMWAREEXE 0x00067920
void ShowFileList::visibleBox(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(visible);
    }
}

// ADDRESS: FIRMWAREEXE 0x0006795c
void ShowFileList::visibleBtn(bool visible)
{
    for (int i = 0; i < 6; ++i) {
        m_clickBtns[i]->setVisible(visible);
        m_bgFrames[i]->setVisible(visible);
    }
}

// ADDRESS: FIRMWAREEXE 0x00067be4
void ShowFileList::showWidget()
{
    setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00068020
void ShowFileList::on_listTime_released()
{
}

// ADDRESS: FIRMWAREEXE 0x000681e0
void ShowFileList::on_listChara_released()
{
}

// ================================================================
// Filament (0x0008b490-0x0008b490, 1 functions)
// ================================================================

class Filament {
public:
    uint8_t pad0[0x18];
    bool m_operationFilament; // +0x18

    void setOperationFilament(bool op);
};

// ADDRESS: FIRMWAREEXE 0x0008b490
void Filament::setOperationFilament(bool op)
{
    m_operationFilament = op;
}

struct Ui_MoreInfo {
    // Only +0x1b0 touched here (slot_pidComplete). Canonical
    // Ui::MoreInfo per ff_batch11_moreinfo.cpp setupUi @0x950e8:
    // +0x1b0 is pidSave (QPushButton*, objectName "pidSave");
    // +0x1b4 pid_val etc. follow. Former generic "widget" hid it.
    // Slot type is QPushButton* per ff_batch11_moreinfo.cpp Ui::MoreInfo;
    // spelled QWidgetBase* here (setVisible slot already matches, cf.
    // Ui_UpdateMainDialog note below) so no codegen change.
    uint8_t pad0[0x1b0];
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
    // strb 1 [r4,#0x1c] @0x92f5c). Pointer/bool spelling only;
    // no member is accessed in this TU, offsets unchanged.
    void *m_serial;      // +0x18 (SerialObject* there)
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
void MoreInfo::on_bed_stop_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x0008edb0
void MoreInfo::on_nozzle_stop_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x0008f528
void MoreInfo::on_xyStop_clicked()
{
    m_xyStop = true;
}

// ADDRESS: FIRMWAREEXE 0x0008f870
void MoreInfo::on_zStop_clicked()
{
    m_zStop = true;
}

// ADDRESS: FIRMWAREEXE 0x00090afc
void MoreInfo::slot_pidComplete()
{
    ui->pidSave->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00091350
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
    // event 0x317e5/eventFilter 0x313c5/timerEvent 0x2f491/
    // childEvent 0x2f04d/customEvent 0x2f729/connectNotify 0x2fe9d/
    // disconnectNotify 0x31cc9 (ff_batch9_dtors_extra.cpp canonical
    // QObject stub). Former lone ~Serial() placed D1/D0 at slots
    // 0/1 in this TU's spelling, contradicting the stock slots 3/4;
    // spelling all 12 slots (virtuals add no members, vptr still
    // at +0 inside pad0) is codegen-neutral for setShutDown, which
    // only stores +0xa8. Key function (metaObject) is defined in
    // moc_meta_object.cpp, so no vtable is emitted from this TU.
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
    uint8_t pad_head[0x04]; // +0x04..+0x08 (d_ptr; vptr occupies +0x00)
    int m_fd;               // +0x08
    uint8_t pad_mid[0xa8 - 0x0c];
    int m_shutDown;     // +0xa8

    void setShutDown(bool flag);
};

// ADDRESS: FIRMWAREEXE 0x000b2ea4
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
void Keyboard::on_hidePasswd_pressed()
{
}

// ADDRESS: FIRMWAREEXE 0x000e56bc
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
GetConfigFile::~GetConfigFile()
{
}

// ADDRESS: FIRMWAREEXE 0x000f8374
Config *GetConfigFile::configFile()
{
    return m_cfg;
}

struct Ui_Print {
    uint8_t pad0[0x140];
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
    // +0x14 carved per canonical print_ui.cpp/ff_batch11_print_wifi.cpp
    // Print (m_recoveryTimer QTimer* @+0x14, ui @+0x2c). Pointer
    // spelling only; not accessed in this TU, offsets unchanged.
    uint8_t pad0[0x14];
    void *m_recoveryTimer; // +0x14 (QTimer* there)
    uint8_t pad1a[0x2c - 0x18];
    Ui_Print *ui;       // +0x2c
    uint8_t pad1[0xd0];
    int m_progressValue;// +0x100

    int getProgressValue();
    void doClearFanValue(float val);
    void printCompleteConfirm();
    void printCompleteNext();
    void printCompleteClose();
    void on_back_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001305a8
int Print::getProgressValue()
{
    return m_progressValue;
}

// ADDRESS: FIRMWAREEXE 0x001305c4
void Print::doClearFanValue(float)
{
}

// ADDRESS: FIRMWAREEXE 0x00130c58
void Print::printCompleteConfirm()
{
}

// ADDRESS: FIRMWAREEXE 0x00130c5c
void Print::printCompleteNext()
{
}

// ADDRESS: FIRMWAREEXE 0x00130c60
void Print::printCompleteClose()
{
}

// ADDRESS: FIRMWAREEXE 0x00131458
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
Tool::Tool()
{
}

// ================================================================
// ShowCameraPicture (0x0016cbf4-0x0016cc7c, 2 functions)
// ================================================================

class ShowCameraPicture {
public:
    uint8_t pad0[0x38];
    // Canonical per ff_batch11_print_wifi.cpp / camera_ui.cpp /
    // moc_show_camera_picture.cpp ShowCameraPicture (QDialog-derived,
    // ui at +0x20): m_picBtns QPushButton* +0x38, m_checkBoxes
    // QCheckBox* +0x48. This TU's plain-class spelling starts at
    // +0x38 (vptr/base elided, same offsets for these arrays).
    QWidgetBase *m_picBtns[4];   // +0x38 (canonical m_picBtns; was m_btns)
    QWidgetBase *m_checkBoxes[4];  // +0x48 (canonical m_checkBoxes; was m_boxes)
    // +0x58: no member in canonical print_wifi/camera_ui spellings
    // (pad_58[0x6c-0x58] there, then m_page +0x6c). visibleBtn loop
    // reads/writes [this+0x58+4*i] setVisible here, so slot is real
    // but unnamed in every sibling TU; kept offset-named, not invented.
    QWidgetBase *m_labels[4]; // +0x58 (unnamed in sibling TUs; visibleBtn loop)

    void visibleBox(bool visible);
    void visibleBtn(bool visible);
};

// ADDRESS: FIRMWAREEXE 0x0016cbf4
void ShowCameraPicture::visibleBox(bool visible)
{
    for (int i = 0; i < 4; ++i) {
        m_checkBoxes[i]->setVisible(visible);
    }
}

// ADDRESS: FIRMWAREEXE 0x0016cc7c
void ShowCameraPicture::visibleBtn(bool visible)
{
    for (int i = 0; i < 4; ++i) {
        m_picBtns[i]->setVisible(visible);
        m_labels[i]->setVisible(visible);
    }
}

// ================================================================
// ShowBigPicture (0x001760b4-0x001760b4, 1 functions)
// ================================================================

class ShowBigPicture {
public:
    void copyProcess(int cur, int total);
};

// ADDRESS: FIRMWAREEXE 0x001760b4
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
void PlayCameraVideo::copyProcess(int, int)
{
}

struct Ui_UpdateFirmwareDialog {
    // Names per Ui_UpdateFirmwareDialog::setupUi @0x180b0c
    // (setObjectName VA at each str [r4,#off]): cancel +0x08
    // (@0x180d3e, VA 0x3aad0c), ok +0x0c (@0x180de4, VA 0x39881c),
    // forceUpgrade +0x20 (@0x181450, VA 0x3b977c). Formerly
    // w_08/w_0c/w_20; setForeUpgrade @0x1804f0 loads [ui+8/+0xc/+0x20].
    // Slots spelled per canonical ff_batch7_ui.cpp UiUpdateFirmware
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
void UpdateMainDialog::showProgressBar()
{
    ui->progressBar->setVisible(true);
    ui->widgetSearch->setVisible(false);
    ui->widgetComplete->setVisible(false);
    ui->widgetMain->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00181acc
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
void GuiderFilament::on_filamentType_clicked()
{
}

// ADDRESS: FIRMWAREEXE 0x0018dca8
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
void GuiderLevelPrint::doRecommendX()
{
}

// ADDRESS: FIRMWAREEXE 0x00191994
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
void SetFanDialog::initWidget()
{
}

// ADDRESS: FIRMWAREEXE 0x0019a7e8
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
LcdDisplay::LcdDisplay()
{
}

// ADDRESS: FIRMWAREEXE 0x001a9998
LcdDisplay::~LcdDisplay()
{
}

struct Ui_QrencodeApp {
    // +0x14 slot only touched here (registerTimeOut @0x1aa7fc).
    // Canonical Ui::QrencodeApp per ff_batch9_utils_app.cpp
    // setupUi @0x1af599: +0x00 back, +0x04 qrcodeWidget, +0x08
    // qrcodeTip, +0x0c widget, +0x10 labelQrencode, +0x14 refresh
    // (registerTimeOut reads [ui+0x14] @0x1aa800). Former generic
    // "widget" at +0x14 was the collapsed refresh slot. Slots
    // +0x00..+0x10 spelled here (all 4B pointers, offsets
    // unchanged) so the pad no longer hides the setupUi evidence;
    // only refresh is accessed in this TU.
    QWidgetBase *back;          // +0x00 "back"
    QWidgetBase *qrcodeWidget;  // +0x04 "qrcodeWidget"
    QWidgetBase *qrcodeTip;     // +0x08 "qrcodeTip"
    QWidgetBase *widget;        // +0x0c "widget"
    QWidgetBase *labelQrencode; // +0x10 "labelQrencode"
    QWidgetBase *refresh;       // +0x14 "refresh"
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
void QrencodeApp::registerTimeOut()
{
    ui->refresh->setVisible(true);
}

// ================================================================
// AppClient (0x001b1108-0x001b19d4, 2 functions)
// ================================================================

class AppClient {
public:
    uint8_t pad0[0x3ec];
    bool m_localFileUpdateStatus; // +0x3ec (setLocalFileUpdateStatus 0x1b19d4: strb [r0,#0x3ec])
    uint8_t pad1[0x53];
    bool m_connected;             // +0x440 (canonical per app_client.cpp;
                                  // getAppConnection 0x1b1108: ldrb [r0,#0x440])

    bool getAppConnection();
    void setLocalFileUpdateStatus(bool status);
};

// ADDRESS: FIRMWAREEXE 0x001b1108
bool AppClient::getAppConnection()
{
    return m_connected;
}

// ADDRESS: FIRMWAREEXE 0x001b19d4
void AppClient::setLocalFileUpdateStatus(bool status)
{
    m_localFileUpdateStatus = status;
}

// ================================================================
// InputCamera (0x0021dec8-0x0021ded0, 2 functions)
// ================================================================

class InputCamera {
public:
    uint8_t pad0[0x344];
    int m_cameraCaptureWaitTime; // +0x344

    int setCameraCaptureWaitTime(int time);
    int getCameraCaptureWaitTime();
};

// ADDRESS: FIRMWAREEXE 0x0021dec8
int InputCamera::setCameraCaptureWaitTime(int time)
{
    m_cameraCaptureWaitTime = time;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021ded0
int InputCamera::getCameraCaptureWaitTime()
{
    return m_cameraCaptureWaitTime;
}

// ================================================================
// OutputHttp (0x0022be2c-0x0022be30, 2 functions)
// ================================================================

class OutputHttp {
public:
    uint8_t pad0[0x1c];
    void *m_userBufferInfo; // +0x1c

    void *getUserBufferInfo();
    void getHttPrivateData();
};

// ADDRESS: FIRMWAREEXE 0x0022be2c
void *OutputHttp::getUserBufferInfo()
{
    return m_userBufferInfo;
}

// ADDRESS: FIRMWAREEXE 0x0022be30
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
    // +0x30..+0x34: style-string slot @+0x2c (@0x3bfde0) plus one
    // further unnamed word; drop at +0x34 pins both (former pad2 spanned +0x20..+0x34).
    uint8_t pad_2c[0x08];         // +0x2c..+0x34 (unnamed in setupUi evidence)
    QWidgetBase *drop;            // +0x34 "drop" (setupUi @0x243650, VA 0x3999d8; was w_34)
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
void GuiderQrencode::showAccountPage()
{
    ui->noNetworkWidget->setVisible(false);
    ui->accountWidget->setVisible(true);
    ui->qrcodeWidget->setVisible(false);
    ui->drop->setVisible(false);
}

// ADDRESS: FIRMWAREEXE 0x0023f360
void GuiderQrencode::registerTimeOut()
{
    ui->refresh->setVisible(true);
}

#include <stdint.h>
#include <stddef.h>

// Minimal QTimer stub shared with the other batch TUs. In real Qt 4.8.6
// (QTimer : public QObject, vptr at +0x00) the timer id lives at +0x08:
// vptr(4) + d_ptr(4) + id(4). isActive() is `id >= 0` in Qt source. The
// 8-byte pad below stands in for vptr+d_ptr so the offset matches without
// pulling in the full QObject hierarchy, which would change codegen here.
class QTimer {
public:
    uint8_t pad_00[0x08]; // vptr + d_ptr (QObject base, Qt 4.8.6)
    int m_id;           // +0x08

    bool isActive() const {
        return m_id >= 0;
    }
    void start(int msec);
    void stop();
};

// MachineInfo layout (QDialog-derived in the binary: _ZTI11MachineInfo
// -> _ZTI7QDialog, ff_batch11_moreinfo.cpp; see also
// ff_batch7_extra.cpp / ff_batch10_ui_core.cpp):
//   +0x14 Ui_MachineInfo *ui  (ff_batch10_ui_core.cpp `Ui::* *ui; // +0x14`
//        and ff_batch11_moreinfo.cpp `Ui::MachineInfo *ui; // 0x14`;
//        ff_batch7_extra.cpp pad0[0x10] after its 4B QWidget stub
//        base computes the same +0x14/+0x1c).
//   +0x1c QTimer *m_backTimer -- on_back_pressed/released here
//        access +0x1c; ff_batch7_extra.cpp slot_debug calls
//        m_backTimer->stop() at the same slot (canonical name
//        m_backTimer in ff_batch11_moreinfo.cpp too).
//   Rest of the class is QWidget storage never touched by the functions
//   below, so it stays opaque padding rather than invented fields.
// Ui::MachineInfo forward-declared so the member carries the
// canonical Qt Ui type (ff_batch11_moreinfo.cpp, ff_batch10_ui_core.cpp)
// instead of void*; no use of ui in this TU, offsets unchanged.
namespace Ui { class MachineInfo; }

class MachineInfo {
public:
    uint8_t pad_00[0x14];      // QDialog base storage before ui (stock _ZTI11MachineInfo->QDialog, ff_batch11_moreinfo.cpp)
    Ui::MachineInfo *ui;     // +0x14 (ff_batch11_moreinfo.cpp Ui::MachineInfo widgets)
    uint8_t pad_18[0x04];    // +0x18 slot before the timer pointer
    QTimer *m_backTimer;     // +0x1c

    void on_btnUpdate_pressed();
    void on_btnUpdate_released();
    void on_btnUpdate_clicked();
    void on_btnUpdate2_pressed();
    void on_btnUpdate2_released();
    void on_btnUpdate2_clicked();

    void sig_copySuccessful();
    void sig_copyFailed();
    void sig_uploadSuccessful();
    void sig_uploadFailed();
    void copySuccessful();
    void copyFailed();
    void uploadSuccessful();
    void uploadFailed();

    void on_btnName_pressed();
    void on_btnName_released();
    void on_btnName_clicked();
    void on_btnName2_pressed();
    void on_btnName2_released();
    void on_btnName2_clicked();

    void on_btnLanguage_pressed();
    void on_btnLanguage_released();
    void on_btnLanguage_clicked();
    void on_btnLanguage2_pressed();
    void on_btnLanguage2_released();
    void on_btnLanguage2_clicked();

    void on_btnReset_clicked();
    void on_btnAdmReset_clicked();

    void on_btnFilament_clicked();
    void on_btnFilamentSwitch_clicked();

    void on_btnPower_clicked();
    void on_btnPowerSwitch_clicked();

    void on_back_pressed();
    void on_back_released();

    void on_btnSound_clicked();
    void on_btnSoundSwitch_clicked();

    void on_btnLocal_pressed();
    void on_btnLocal_released();
    void on_btnLocal_clicked();
    void on_btnLocal2_pressed();
    void on_btnLocal2_released();
    void on_btnLocal2_clicked();

    void on_btnExtruderType_clicked();
    void on_btnExtruderType_pressed();
    void on_btnExtruderType_released();
    void on_btnExtruderType2_clicked();
    void on_btnExtruderType2_pressed();
    void on_btnExtruderType2_released();

    void on_btnLcd_clicked();
    void on_btnLcdSwitch_clicked();
};

// Offset guards (arm32, 4B pointers): ui/m_backTimer offsets are the
// canonical ones shared with ff_batch11_moreinfo.cpp (QDialog base
// 0x14) and ff_batch7_extra.cpp slot_debug (m_backTimer->stop()).
// Guarded for LP64 hosts where pointer size differs.
#if !defined(__LP64__) && !defined(_WIN64)
static_assert(offsetof(MachineInfo, ui) == 0x14, "MachineInfo ui +0x14");
static_assert(offsetof(MachineInfo, m_backTimer) == 0x1c, "MachineInfo m_backTimer +0x1c");
static_assert(offsetof(QTimer, m_id) == 0x08, "QTimer id +0x08");
#endif

// ADDRESS: FIRMWAREEXE 0x0019c570
void MachineInfo::on_btnUpdate2_pressed()
{
    on_btnUpdate_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019c640
void MachineInfo::on_btnUpdate2_released()
{
    on_btnUpdate_released();
}

// ADDRESS: FIRMWAREEXE 0x0019c804
void MachineInfo::on_btnUpdate2_clicked()
{
    on_btnUpdate_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019cb80
void MachineInfo::copySuccessful()
{
    sig_copySuccessful();
}

// ADDRESS: FIRMWAREEXE 0x0019cb84
void MachineInfo::copyFailed()
{
    sig_copyFailed();
}

// ADDRESS: FIRMWAREEXE 0x0019cb88
void MachineInfo::uploadSuccessful()
{
    sig_uploadSuccessful();
}

// ADDRESS: FIRMWAREEXE 0x0019cb8c
void MachineInfo::uploadFailed()
{
    sig_uploadFailed();
}

// ADDRESS: FIRMWAREEXE 0x0019d1b8
void MachineInfo::on_btnName2_pressed()
{
    on_btnName_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019d1bc
void MachineInfo::on_btnName2_released()
{
    on_btnName_released();
}

// ADDRESS: FIRMWAREEXE 0x0019d358
void MachineInfo::on_btnName2_clicked()
{
    on_btnName_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019d588
void MachineInfo::on_btnLanguage2_pressed()
{
    on_btnLanguage_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019d658
void MachineInfo::on_btnLanguage2_released()
{
    on_btnLanguage_released();
}

// ADDRESS: FIRMWAREEXE 0x0019d6b8
void MachineInfo::on_btnLanguage2_clicked()
{
    on_btnLanguage_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019e938
void MachineInfo::on_btnAdmReset_clicked()
{
    on_btnReset_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019ea60
void MachineInfo::on_btnFilamentSwitch_clicked()
{
    on_btnFilament_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019ed5c
void MachineInfo::on_btnPowerSwitch_clicked()
{
    on_btnPower_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019ed60
void MachineInfo::on_back_pressed()
{
    if (!m_backTimer->isActive()) {
        m_backTimer->start(10000);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019ed74
void MachineInfo::on_back_released()
{
    m_backTimer->stop();
}

// ADDRESS: FIRMWAREEXE 0x0019f2dc
void MachineInfo::on_btnSoundSwitch_clicked()
{
    on_btnSound_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019f7c0
void MachineInfo::on_btnLocal2_pressed()
{
    on_btnLocal_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019f7c4
void MachineInfo::on_btnLocal2_released()
{
    on_btnLocal_released();
}

// ADDRESS: FIRMWAREEXE 0x0019f960
void MachineInfo::on_btnLocal2_clicked()
{
    on_btnLocal_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019fc48
void MachineInfo::on_btnExtruderType2_clicked()
{
    on_btnExtruderType_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0019fc4c
void MachineInfo::on_btnExtruderType2_pressed()
{
    on_btnExtruderType_pressed();
}

// ADDRESS: FIRMWAREEXE 0x0019fc50
void MachineInfo::on_btnExtruderType2_released()
{
    on_btnExtruderType_released();
}

// ADDRESS: FIRMWAREEXE 0x0019fddc
void MachineInfo::on_btnLcdSwitch_clicked()
{
    on_btnLcd_clicked();
}

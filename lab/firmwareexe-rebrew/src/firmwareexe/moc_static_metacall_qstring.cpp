// Qt 4.8.6 moc qt_static_metacall dispatchers for Keyboard and ShowFileList.
// All method tables recovered from firmwareExe staticMetaObject (metadata/qt4-metaobjects.json).
// TU provenance (tools/cpp_elf_import.py consolidate, STT_FILE): Keyboard
// dispatcher @0x0026a29c is moc_keyboard.cpp and ShowFileList dispatcher
// @0x00267a58 is moc_showFileList.cpp -- VA ranges are not contiguous
// (other moc TUs interleave), so the two bodies cannot share one
// class-owned TU by VA order. Both rows are flag-homogeneous -O2, but
// neither VA has a rebrew-functions.toml row (`rehome`: no function row
// at FIRMWAREEXE.0x26a29c / 0x267a58, verified 2026-12-15), so they
// verify by anchor SYMBOL extraction only and cannot be rebound to
// moc_keyboard.cpp / moc_show_file_list.cpp (both outside this lane's
// writable scope) without first creating toml rows. Kept grouped here
// as the two QString-carrying moc dispatchers; do not merge with the
// -O0 ffsdk TUs.

#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>

// ---------------------------------------------------------------------------
// Keyboard (moc_keyboard.cpp)
// Canonical base is QDialog (include/classes/Keyboard.h: _ZTI base
// chain, super=QDialog); this TU spells QObject only because the
// dispatch bodies touch no members and emit no vtable (moc05
// precedent) -- base spelling here is codegen-neutral.
// ---------------------------------------------------------------------------
class Keyboard : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sendData(QString _t1) {
        void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
        QMetaObject::activate(this, &staticMetaObject, 0, _a);
    }
    void backDialog() {
        QMetaObject::activate(this, &staticMetaObject, 1, 0);
    }
    void on_digital_pressed();
    void on_letter_pressed();
    void on_sign_pressed();
    void on_toolButton_cap_pressed();
    void on_toolButton_del_pressed();
    void slot_click_btn_file();
    void on_pushButton_Enter_clicked();
    void on_toolButton_space_pressed();
    void on_hidePasswd_clicked();
    void on_hidePasswd_pressed();
    void on_hidePasswd_released();
    void on_back_clicked();
    void on_toolButton_1_clicked();
    void on_toolButton_2_clicked();
    void on_toolButton_3_clicked();
    void on_toolButton_4_clicked();
    void on_toolButton_5_clicked();
    void on_toolButton_6_clicked();
    void on_toolButton_7_clicked();
    void on_toolButton_8_clicked();
    void on_toolButton_9_clicked();
    void on_toolButton_0_clicked();
    void on_backNumber_clicked();
    void on_spaceNumber_clicked();
    void on_pointNumber_clicked();
    void on_toolButton_del_number_clicked();
    void on_singNumber_clicked();
    void on_special_letter_clicked();
    void on_specialSpace_clicked();
    void on_special_digital_clicked();
    void on_backSpecial_clicked();
    void on_specialDel_clicked();
    void on_specialUp_clicked();
    void on_specialDown_clicked();
    void slot_special_clicked();
    void on_point_clicked();
    void on_back2_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0026a29c
// SYMBOL: _ZN8Keyboard18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void Keyboard::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        Keyboard *_t = static_cast<Keyboard *>(_o);
        switch (_id) {
        case 0: _t->sendData((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 1: _t->backDialog(); break;
        case 2: _t->on_digital_pressed(); break;
        case 3: _t->on_letter_pressed(); break;
        case 4: _t->on_sign_pressed(); break;
        case 5: _t->on_toolButton_cap_pressed(); break;
        case 6: _t->on_toolButton_del_pressed(); break;
        case 7: _t->slot_click_btn_file(); break;
        case 8: _t->on_pushButton_Enter_clicked(); break;
        case 9: _t->on_toolButton_space_pressed(); break;
        case 10: _t->on_hidePasswd_clicked(); break;
        case 11: _t->on_hidePasswd_pressed(); break;
        case 12: _t->on_hidePasswd_released(); break;
        case 13: _t->on_back_clicked(); break;
        case 14: _t->on_toolButton_1_clicked(); break;
        case 15: _t->on_toolButton_2_clicked(); break;
        case 16: _t->on_toolButton_3_clicked(); break;
        case 17: _t->on_toolButton_4_clicked(); break;
        case 18: _t->on_toolButton_5_clicked(); break;
        case 19: _t->on_toolButton_6_clicked(); break;
        case 20: _t->on_toolButton_7_clicked(); break;
        case 21: _t->on_toolButton_8_clicked(); break;
        case 22: _t->on_toolButton_9_clicked(); break;
        case 23: _t->on_toolButton_0_clicked(); break;
        case 24: _t->on_backNumber_clicked(); break;
        case 25: _t->on_spaceNumber_clicked(); break;
        case 26: _t->on_pointNumber_clicked(); break;
        case 27: _t->on_toolButton_del_number_clicked(); break;
        case 28: _t->on_singNumber_clicked(); break;
        case 29: _t->on_special_letter_clicked(); break;
        case 30: _t->on_specialSpace_clicked(); break;
        case 31: _t->on_special_digital_clicked(); break;
        case 32: _t->on_backSpecial_clicked(); break;
        case 33: _t->on_specialDel_clicked(); break;
        case 34: _t->on_specialUp_clicked(); break;
        case 35: _t->on_specialDown_clicked(); break;
        case 36: _t->slot_special_clicked(); break;
        case 37: _t->on_point_clicked(); break;
        case 38: _t->on_back2_clicked(); break;
        default: ;
        }
    }
}

// ---------------------------------------------------------------------------
// ShowFileList (moc_showFileList.cpp)
// Canonical base QDialog (include/classes/ShowFileList.h); dispatch
// body touches no members, so base spelling is codegen-neutral.
// ---------------------------------------------------------------------------
class ShowFileList : public QDialog { // canonical: include/classes/ShowFileList.h (_ZTI -> _ZTI7QDialog)
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_copySuccessful() { QMetaObject::activate(this, &staticMetaObject, 0, 0); }
    void sig_copyFail() { QMetaObject::activate(this, &staticMetaObject, 1, 0); }
    void sig_endUncompress() { QMetaObject::activate(this, &staticMetaObject, 2, 0); }
    void doEndUncompress();
    void on_back_clicked();
    void on_up_pressed();
    void on_down_pressed();
    void on_copyBtn_clicked();
    void slot_click_btn_pressed();
    void slot_click_btn_released();
    void slot_click_btn_clicked();
    void on_selectAllBtn_clicked();
    void on_deleteBtn_clicked();
    void slot_usbRemove();
    void slot_copySuccessful();
    void slot_copyFail();
    void delayClose();
    void on_listTime_clicked();
    void on_listTime_pressed();
    void on_listTime_released();
    void on_listChara_clicked();
    void on_listChara_pressed();
    void on_listChara_released();
    void on_select_clicked();
    void preBuildPrint(QString, bool, int);
    void preBuildRemove(QString);
    void preBuildCopy(QString);
    void on_selectCancel_clicked();
    void on_local_clicked();
    void on_usb_clicked();
    void initLocalFileWidget();
};

// ADDRESS: FIRMWAREEXE 0x00267a58
// SYMBOL: _ZN12ShowFileList18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void ShowFileList::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a) {
    if (_c == QMetaObject::InvokeMetaMethod) {
        ShowFileList *_t = static_cast<ShowFileList *>(_o);
        switch (_id) {
        case 0: _t->sig_copySuccessful(); break;
        case 1: _t->sig_copyFail(); break;
        case 2: _t->sig_endUncompress(); break;
        case 3: _t->doEndUncompress(); break;
        case 4: _t->on_back_clicked(); break;
        case 5: _t->on_up_pressed(); break;
        case 6: _t->on_down_pressed(); break;
        case 7: _t->on_copyBtn_clicked(); break;
        case 8: _t->slot_click_btn_pressed(); break;
        case 9: _t->slot_click_btn_released(); break;
        case 10: _t->slot_click_btn_clicked(); break;
        case 11: _t->on_selectAllBtn_clicked(); break;
        case 12: _t->on_deleteBtn_clicked(); break;
        case 13: _t->slot_usbRemove(); break;
        case 14: _t->slot_copySuccessful(); break;
        case 15: _t->slot_copyFail(); break;
        case 16: _t->delayClose(); break;
        case 17: _t->on_listTime_clicked(); break;
        case 18: _t->on_listTime_pressed(); break;
        case 19: _t->on_listTime_released(); break;
        case 20: _t->on_listChara_clicked(); break;
        case 21: _t->on_listChara_pressed(); break;
        case 22: _t->on_listChara_released(); break;
        case 23: _t->on_select_clicked(); break;
        case 24: _t->preBuildPrint((*reinterpret_cast< QString(*)>(_a[1])), (*reinterpret_cast< bool(*)>(_a[2])), (*reinterpret_cast< int(*)>(_a[3]))); break;
        case 25: _t->preBuildRemove((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 26: _t->preBuildCopy((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 27: _t->on_selectCancel_clicked(); break;
        case 28: _t->on_local_clicked(); break;
        case 29: _t->on_usb_clicked(); break;
        case 30: _t->initLocalFileWidget(); break;
        default: ;
        }
    }
}

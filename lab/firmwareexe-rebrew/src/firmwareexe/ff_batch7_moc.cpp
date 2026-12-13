#include <string>

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QObject {
public:
    virtual ~QObject();
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QDialog : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QApplication : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

enum Filament_Type {};

extern void qt_static_metacall_part0(QObject *_o, int _id);

extern bool qRegisterResourceData(int version, const unsigned char *tree, const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree, const unsigned char *name, const unsigned char *data);
extern const unsigned char qt_resource_struct_res[];
extern const unsigned char qt_resource_name_res[];
extern const unsigned char qt_resource_data_res[];
extern const unsigned char qt_resource_struct_lang[];
extern const unsigned char qt_resource_name_lang[];
extern const unsigned char qt_resource_data_lang[];

// ============================================================
// Empty (2B) qt_static_metacall
// ============================================================

class PrintList : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00268c6c
void PrintList::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class WaitMovieDialog : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00269ac4
void WaitMovieDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class OneLableDialog : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026a240
void OneLableDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class ClearFilament : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026b4f0
void ClearFilament::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class MakeImg : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026dfc0
void MakeImg::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class InputCamera : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271508
void InputCamera::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class RTMPControl : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271550
void RTMPControl::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class CameraControl : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271598
void CameraControl::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class TestQrencode : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002716cc
void TestQrencode::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class UncompressDialog : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271cac
void UncompressDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class UncompressPrint : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271cf4
void UncompressPrint::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class RecoveryProgressDialog : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x00271d3c
void RecoveryProgressDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class OssLogUploader : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002720e4
void OssLogUploader::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class CloudTaskLoadingDialog : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0027226c
void CloudTaskLoadingDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

class CloudDecompressingDialog : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x002722b4
void CloudDecompressingDialog::qt_static_metacall(QObject *, QMetaObject::Call, int, void **) {}

// ============================================================
// Direct qt_static_metacall (1-slot, 2-slot, multi-slot)
// ============================================================

class ProgressDialog : public QDialog {
public:
    void on_ok_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00269b20
void ProgressDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ProgressDialog *_t = static_cast<ProgressDialog *>(_o);
        switch (_id) {
        case 0: _t->on_ok_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x00269b58
int ProgressDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

class ShowFirmwareLogs : public QDialog {
public:
    void on_back_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d0b4
void ShowFirmwareLogs::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ShowFirmwareLogs *_t = static_cast<ShowFirmwareLogs *>(_o);
        switch (_id) {
        case 0: _t->on_back_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026d0ec
int ShowFirmwareLogs::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

class GuiderComplete : public QDialog {
public:
    void on_home_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d820
void GuiderComplete::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GuiderComplete *_t = static_cast<GuiderComplete *>(_o);
        switch (_id) {
        case 0: _t->on_home_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026d858
int GuiderComplete::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

class AutoCloseDialog : public QDialog {
public:
    void autoClose();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d894
void AutoCloseDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        AutoCloseDialog *_t = static_cast<AutoCloseDialog *>(_o);
        switch (_id) {
        case 0: _t->autoClose(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026d8cc
int AutoCloseDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

class SetFanDialog : public QDialog {
public:
    void on_chamberDec_clicked();
    void on_chamberInc_clicked();
    void on_clearFanSwitch_clicked();
    void on_toolButton_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// ADDRESS: FIRMWAREEXE 0x0026d998
// SYMBOL: _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026d9b8
// SYMBOL: _ZN12SetFanDialog18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SetFanDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SetFanDialog *_t = static_cast<SetFanDialog *>(_o);
        switch (_id) {
        case 0: _t->on_chamberDec_clicked(); break;
        case 1: _t->on_chamberInc_clicked(); break;
        case 2: _t->on_clearFanSwitch_clicked(); break;
        case 3: _t->on_toolButton_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}
int SetFanDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class GlobalApplication : public QApplication {
public:
    void onTimeOut();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026e01c
void GlobalApplication::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        GlobalApplication *_t = static_cast<GlobalApplication *>(_o);
        switch (_id) {
        case 0: _t->onTimeOut(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026e054
int GlobalApplication::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QApplication::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

class LcdProtect : public QDialog {
public:
    void on_btnClose_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026e090
void LcdProtect::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        LcdProtect *_t = static_cast<LcdProtect *>(_o);
        switch (_id) {
        case 0: _t->on_btnClose_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x0026e0c8
int LcdProtect::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

class ResumeDialog : public QDialog {
public:
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271c4c
void ResumeDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ResumeDialog *_t = static_cast<ResumeDialog *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x00271c84
int ResumeDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

class WaitMovieBtn : public QDialog {
public:
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00272084
void WaitMovieBtn::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        WaitMovieBtn *_t = static_cast<WaitMovieBtn *>(_o);
        switch (_id) {
        case 0: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

// ADDRESS: FIRMWAREEXE 0x002720bc
int WaitMovieBtn::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}



// ============================================================
// Multi-slot qt_static_metacall
// ============================================================

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00269948
void ConfirmDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ConfirmDialog *_t = static_cast<ConfirmDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

class CloudDownLoadProgress : public QDialog {
public:
    void setMax(int v);
    void setValue(int v);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b84c
void CloudDownLoadProgress::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CloudDownLoadProgress *_t = static_cast<CloudDownLoadProgress *>(_o);
        switch (_id) {
        case 0: _t->setMax((*reinterpret_cast<int *>(_a[1]))); break;
        case 1: _t->setValue((*reinterpret_cast<int *>(_a[1]))); break;
        default: ;
        }
    }
}

class ErrorDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002717f0
void ErrorDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ErrorDialog *_t = static_cast<ErrorDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

class CancelDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271d98
void CancelDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CancelDialog *_t = static_cast<CancelDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_close_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

class CloudSliceQueueDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_btn_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00272140
void CloudSliceQueueDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CloudSliceQueueDialog *_t = static_cast<CloudSliceQueueDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_btn_cancel_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

class CloudSliceProgressDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_btn_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002721e0
void CloudSliceProgressDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CloudSliceProgressDialog *_t = static_cast<CloudSliceProgressDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: _t->on_btn_cancel_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

class CompletePrintDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_close_clicked();
    void on_next_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271728
void CompletePrintDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CompletePrintDialog *_t = static_cast<CompletePrintDialog *>(_o);
        switch (_id) {
        case 0: QMetaObject::activate(_t, &staticMetaObject, 0, 0); break;
        case 1: QMetaObject::activate(_t, &staticMetaObject, 1, 0); break;
        case 2: _t->on_close_clicked(); break;
        case 3: _t->on_next_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

class LoadFilament : public QDialog {
public:
    void doLoadProgress();
    void closeWidget();
    void on_start_clicked();
    void moveCenter();
    void on_close_clicked();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type type, int temp);
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b36c
void LoadFilament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        LoadFilament *_t = static_cast<LoadFilament *>(_o);
        switch (_id) {
        case 0: _t->closeWidget(); break;
        case 1: _t->doLoadProgress(); break;
        case 2: _t->on_close_clicked(); break;
        case 3: _t->moveCenter(); break;
        case 4: _t->on_showFilamentType_clicked(); break;
        case 5: _t->confirmType((*reinterpret_cast<Filament_Type *>(_a[1])), (*reinterpret_cast<int *>(_a[2]))); break;
        case 6: _t->on_start_clicked(); break;
        case 7: _t->on_again_clicked(); break;
        default: ;
        }
    }
}

class ChangeFilament : public QDialog {
public:
    void doLoadProgress();
    void closeWidget();
    void on_start_clicked();
    void moveCenter();
    void on_close_clicked();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type type, int temp);
    void on_again_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026dea0
void ChangeFilament::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        ChangeFilament *_t = static_cast<ChangeFilament *>(_o);
        switch (_id) {
        case 0: _t->closeWidget(); break;
        case 1: _t->doLoadProgress(); break;
        case 2: _t->on_close_clicked(); break;
        case 3: _t->moveCenter(); break;
        case 4: _t->on_showFilamentType_clicked(); break;
        case 5: _t->confirmType((*reinterpret_cast<Filament_Type *>(_a[1])), (*reinterpret_cast<int *>(_a[2]))); break;
        case 6: _t->on_start_clicked(); break;
        case 7: _t->on_again_clicked(); break;
        default: ;
        }
    }
}

// ============================================================
// Remaining Qt4 MOC std::string signal emitters
// ============================================================

class HttpCmdManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sigCmdMsg(std::string _t1);
};

// ADDRESS: FIRMWAREEXE 0x0026ffb4
void HttpCmdManager::sigCmdMsg(std::string _t1)
{
    void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sigDomainChanged(std::string _t1);
};

// ADDRESS: FIRMWAREEXE 0x00270128
void GlobalDomainManager::sigDomainChanged(std::string _t1)
{
    void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    void sigNimRecvMsg(std::string _t1);
};

// ADDRESS: FIRMWAREEXE 0x00271fb4
void NimManager::sigNimRecvMsg(std::string _t1)
{
    void *_a[] = { 0, const_cast<void *>(reinterpret_cast<const void *>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// TU layout: moc qt_metacall dispatchers in VA (0x00267xxx..0x00272xxx)
// order, one class block each. qt_static_metacall bodies for individual
// classes live in their ff_batch9_mocNN.cpp units (e.g. GuiderStart moc07,
// SetTempDialog moc25); do not fold them in here.
// Bases/super-calls follow ff_batch9_qwidget_thunks.cpp (59f6d5c: _ZTI +
// staticMetaObject superdata vs firmwareExe): QDialog/QWidget/QMainWindow/
// QApplication-derived classes dispatch via that base's qt_metacall, not
// QObject:: directly. QObject-derived remains for the rest.

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
};
class QObject {
public:
    virtual ~QObject();
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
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

extern void qt_static_metacall_part0(QObject *_o, int _id);
extern void qt_static_metacall_part0_a(QObject *_o, int _id, void **_a);

class MainWindow : public QMainWindow {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00267944
// SYMBOL: _ZN10MainWindow11qt_metacallEN11QMetaObject4CallEiPPv
int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class Home : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00267a18
// SYMBOL: _ZN4Home11qt_metacallEN11QMetaObject4CallEiPPv
int Home::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ShowFileList : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00267cac
// SYMBOL: _ZN12ShowFileList11qt_metacallEN11QMetaObject4CallEiPPv
int ShowFileList::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class Filament : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002681e0
// SYMBOL: _ZN8Filament11qt_metacallEN11QMetaObject4CallEiPPv
int Filament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class MoreInfo : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002685e0
// SYMBOL: _ZN8MoreInfo11qt_metacallEN11QMetaObject4CallEiPPv
int MoreInfo::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class PreBuild : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00268c3c
// SYMBOL: _ZN8PreBuild11qt_metacallEN11QMetaObject4CallEiPPv
int PreBuild::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class PrintList : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00268cb0
// SYMBOL: _ZN9PrintList11qt_metacallEN11QMetaObject4CallEiPPv
int PrintList::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class Serial : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00268d90
// SYMBOL: _ZN6Serial11qt_metacallEN11QMetaObject4CallEiPPv
int Serial::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class SerialObject : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002696f8
// SYMBOL: _ZN12SerialObject11qt_metacallEN11QMetaObject4CallEiPPv
int SerialObject::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class HotPlug : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00269880
// SYMBOL: _ZN7HotPlug11qt_metacallEN11QMetaObject4CallEiPPv
int HotPlug::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class SelectDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class ConfirmDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002699a4
// SYMBOL: _ZN13ConfirmDialog11qt_metacallEN11QMetaObject4CallEiPPv
int ConfirmDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class PrintCompleteDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00269a94
// SYMBOL: _ZN19PrintCompleteDialog11qt_metacallEN11QMetaObject4CallEiPPv
int PrintCompleteDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class WaitMovieDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00269b08
// SYMBOL: _ZN15WaitMovieDialog11qt_metacallEN11QMetaObject4CallEiPPv
int WaitMovieDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class ProgressDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x00269f90
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11qt_metacallEN11QMetaObject4CallEiPPv
int WIFINAMESPACE::Wifi::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class NetworkWifi : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026a210
// SYMBOL: _ZN11NetworkWifi11qt_metacallEN11QMetaObject4CallEiPPv
int NetworkWifi::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class OneLableDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026a284
// SYMBOL: _ZN14OneLableDialog11qt_metacallEN11QMetaObject4CallEiPPv
int OneLableDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class NetworkEth : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class NetworkHot : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026aff4
// SYMBOL: _ZN10NetworkHot11qt_metacallEN11QMetaObject4CallEiPPv
int NetworkHot::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class NetworkStatic : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b0dc
// SYMBOL: _ZN13NetworkStatic11qt_metacallEN11QMetaObject4CallEiPPv
int NetworkStatic::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class SetTempDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b234
// SYMBOL: _ZN13SetTempDialog11qt_metacallEN11QMetaObject4CallEiPPv
int SetTempDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class SelectFilament : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b32c
// SYMBOL: _ZN14SelectFilament11qt_metacallEN11QMetaObject4CallEiPPv
int SelectFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class LoadFilament : public QWidget {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b3d4
// SYMBOL: _ZN12LoadFilament11qt_metacallEN11QMetaObject4CallEiPPv
int LoadFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class UnloadFilament : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b4c4
// SYMBOL: _ZN14UnloadFilament11qt_metacallEN11QMetaObject4CallEiPPv
int UnloadFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ClearFilament : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b534
// SYMBOL: _ZN13ClearFilament11qt_metacallEN11QMetaObject4CallEiPPv
int ClearFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class FlashConfig : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b598
// SYMBOL: _ZN11FlashConfig11qt_metacallEN11QMetaObject4CallEiPPv
int FlashConfig::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class Language : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b720
// SYMBOL: _ZN8Language11qt_metacallEN11QMetaObject4CallEiPPv
int Language::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class SetParameter : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b808
// SYMBOL: _ZN12SetParameter11qt_metacallEN11QMetaObject4CallEiPPv
int SetParameter::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class CloudDownLoadProgress : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b894
// SYMBOL: _ZN21CloudDownLoadProgress11qt_metacallEN11QMetaObject4CallEiPPv
int CloudDownLoadProgress::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ClientAPI : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026c244
// SYMBOL: _ZN9ClientAPI11qt_metacallEN11QMetaObject4CallEiPPv
int ClientAPI::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class PolarConfig : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026c40c
// SYMBOL: _ZN11PolarConfig11qt_metacallEN11QMetaObject4CallEiPPv
int PolarConfig::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ShowCameraPicture : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026cb28
// SYMBOL: _ZN17ShowCameraPicture11qt_metacallEN11QMetaObject4CallEiPPv
int ShowCameraPicture::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ShowBigPicture : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026cbf8
// SYMBOL: _ZN14ShowBigPicture11qt_metacallEN11QMetaObject4CallEiPPv
int ShowBigPicture::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class PlayCameraVideo : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026ccdc
// SYMBOL: _ZN15PlayCameraVideo11qt_metacallEN11QMetaObject4CallEiPPv
int PlayCameraVideo::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class CustomTemp : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026ce28
// SYMBOL: _ZN10CustomTemp11qt_metacallEN11QMetaObject4CallEiPPv
int CustomTemp::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class WaitTempArrive : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026ceb4
// SYMBOL: _ZN14WaitTempArrive11qt_metacallEN11QMetaObject4CallEiPPv
int WaitTempArrive::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class UpdateFirmwareDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026cf3c
// SYMBOL: _ZN20UpdateFirmwareDialog11qt_metacallEN11QMetaObject4CallEiPPv
int UpdateFirmwareDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class UpdateMainDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d078
// SYMBOL: _ZN16UpdateMainDialog11qt_metacallEN11QMetaObject4CallEiPPv
int UpdateMainDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ShowFirmwareLogs : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class Scanner : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d248
// SYMBOL: _ZN7Scanner11qt_metacallEN11QMetaObject4CallEiPPv
int Scanner::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class WeightAdjust : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d2f8
// SYMBOL: _ZN12WeightAdjust11qt_metacallEN11QMetaObject4CallEiPPv
int WeightAdjust::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class DelayDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d380
// SYMBOL: _ZN11DelayDialog11qt_metacallEN11QMetaObject4CallEiPPv
int DelayDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class GuiderStart : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d408
// SYMBOL: _ZN11GuiderStart11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderStart::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class GuiderFilament : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d4c4
// SYMBOL: _ZN14GuiderFilament11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class GuiderLevelPrint : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d758
// SYMBOL: _ZN16GuiderLevelPrint11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderLevelPrint::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d95c
// SYMBOL: _ZN7License11qt_metacallEN11QMetaObject4CallEiPPv
int License::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class SetFanDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026d9ec
// SYMBOL: _ZN12SetFanDialog11qt_metacallEN11QMetaObject4CallEiPPv
int SetFanDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class MachineInfo : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026de5c
// SYMBOL: _ZN11MachineInfo11qt_metacallEN11QMetaObject4CallEiPPv
int MachineInfo::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ChangeFilament : public QWidget {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026df08
// SYMBOL: _ZN14ChangeFilament11qt_metacallEN11QMetaObject4CallEiPPv
int ChangeFilament::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class MaintenanceDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026df98
// SYMBOL: _ZN17MaintenanceDialog11qt_metacallEN11QMetaObject4CallEiPPv
int MaintenanceDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class MakeImg : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026e004
// SYMBOL: _ZN7MakeImg11qt_metacallEN11QMetaObject4CallEiPPv
int MakeImg::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class GlobalApplication : public QApplication {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class LcdProtect : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class QrencodeApp : public QWidget {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026e160
// SYMBOL: _ZN11QrencodeApp11qt_metacallEN11QMetaObject4CallEiPPv
int QrencodeApp::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class AppClient : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026fe9c
// SYMBOL: _ZN9AppClient11qt_metacallEN11QMetaObject4CallEiPPv
int AppClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class HttpCmdManager : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00270000
// SYMBOL: _ZN14HttpCmdManager11qt_metacallEN11QMetaObject4CallEiPPv
int HttpCmdManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class GlobalDomainManager : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00270184
// SYMBOL: _ZN19GlobalDomainManager11qt_metacallEN11QMetaObject4CallEiPPv
int GlobalDomainManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ExtruderTypeInfo : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002702c0
// SYMBOL: _ZN16ExtruderTypeInfo11qt_metacallEN11QMetaObject4CallEiPPv
int ExtruderTypeInfo::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class NetworkMode : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00270350
// SYMBOL: _ZN11NetworkMode11qt_metacallEN11QMetaObject4CallEiPPv
int NetworkMode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class InputCamera : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0027154c
// SYMBOL: _ZN11InputCamera11qt_metacallEN11QMetaObject4CallEiPPv
int InputCamera::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class RTMPControl : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271594
// SYMBOL: _ZN11RTMPControl11qt_metacallEN11QMetaObject4CallEiPPv
int RTMPControl::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class CameraControl : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002715dc
// SYMBOL: _ZN13CameraControl11qt_metacallEN11QMetaObject4CallEiPPv
int CameraControl::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class CameraFacade : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0027169c
// SYMBOL: _ZN12CameraFacade11qt_metacallEN11QMetaObject4CallEiPPv
int CameraFacade::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class TestQrencode : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271710
// SYMBOL: _ZN12TestQrencode11qt_metacallEN11QMetaObject4CallEiPPv
int TestQrencode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class CompletePrintDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002717ac
// SYMBOL: _ZN19CompletePrintDialog11qt_metacallEN11QMetaObject4CallEiPPv
int CompletePrintDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ErrorDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0027184c
// SYMBOL: _ZN11ErrorDialog11qt_metacallEN11QMetaObject4CallEiPPv
int ErrorDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class GuiderWifi : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271ad0
// SYMBOL: _ZN10GuiderWifi11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderWifi::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class GuiderQrencode : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271b6c
// SYMBOL: _ZN14GuiderQrencode11qt_metacallEN11QMetaObject4CallEiPPv
int GuiderQrencode::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (__builtin_expect(_id < 5, 1))
            qt_static_metacall_part0(this, _id);
        _id -= 5;
    }
    return _id;
}

class DrawWidget : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271c10
// SYMBOL: _ZN10DrawWidget11qt_metacallEN11QMetaObject4CallEiPPv
int DrawWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class ResumeDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class UncompressDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271cf0
// SYMBOL: _ZN16UncompressDialog11qt_metacallEN11QMetaObject4CallEiPPv
int UncompressDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class UncompressPrint : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271d38
// SYMBOL: _ZN15UncompressPrint11qt_metacallEN11QMetaObject4CallEiPPv
int UncompressPrint::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class RecoveryProgressDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271d80
// SYMBOL: _ZN22RecoveryProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
int RecoveryProgressDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class CancelDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00271df4
// SYMBOL: _ZN12CancelDialog11qt_metacallEN11QMetaObject4CallEiPPv
int CancelDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class NimManager : public QObject {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00272040
// SYMBOL: _ZN10NimManager11qt_metacallEN11QMetaObject4CallEiPPv
int NimManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class WaitMovieBtn : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};


class OssLogUploader : public QObject {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x00272128
// SYMBOL: _ZN14OssLogUploader11qt_metacallEN11QMetaObject4CallEiPPv
int OssLogUploader::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class CloudSliceQueueDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0027219c
// SYMBOL: _ZN21CloudSliceQueueDialog11qt_metacallEN11QMetaObject4CallEiPPv
int CloudSliceQueueDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class CloudSliceProgressDialog : public QDialog {
public:
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0027223c
// SYMBOL: _ZN24CloudSliceProgressDialog11qt_metacallEN11QMetaObject4CallEiPPv
int CloudSliceProgressDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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

class CloudTaskLoadingDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002722b0
// SYMBOL: _ZN22CloudTaskLoadingDialog11qt_metacallEN11QMetaObject4CallEiPPv
int CloudTaskLoadingDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

class CloudDecompressingDialog : public QDialog {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002722f8
// SYMBOL: _ZN24CloudDecompressingDialog11qt_metacallEN11QMetaObject4CallEiPPv
int CloudDecompressingDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}

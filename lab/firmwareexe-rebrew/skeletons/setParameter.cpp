// setParameter.cpp reconstruction (STT_FILE setParameter.cpp, 11 funcs):
// SetParameter dtor/ctor + Ui_SetParameter::setupUi, recovered from
// .text disassembly (PLT-resolved, .rodata strings veratim).
// Bound siblings (on_decrease/on_increase_clicked @0x128298/0x12832c)
// stay in ff_batch11_dialogs.cpp; D0/thunks stay in
// ff_batch7_dtors.cpp/ff_batch10_small.cpp. Layout per
// include/classes/SetParameter.h: QDialog head 0x14 (vtable @+0,
// QObject/QWidget/QDialog secondary @+8), ui @+0x14, m_max @+0x18,
// m_min @+0x1c, m_cur @+0x20. Ctor stores: ui=new Ui_SetParameter
// (32B alloc) BEFORE the qDebug() << "../source/dialog/setParameter.cpp"
// << "SetParameter" lines; setAttribute(WA_DeleteOnClose=55, implied
// true arg r2=1), setWindowFlags(0x800=FramelessWindowHint),
// setStyleSheet(bg rgba), move(0,0); type==5 (cmp r9,#5) sets
// label text tr("Print speed"), m_max=200, m_min=30, m_cur=(arg2?arg2:100)
// else value text QString::number(m_cur,10) with m_cur=arg2.
// Dtor qDebug lines + instSetParameter=0 (movw 0x20c8/movt 0x6a => @0x6a20c8? store [r3,#4] => 0x6a20cc) then delete ui.
#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

class Ui_SetParameter {
public:
    QWidget *widget;     // +0x00
    QLabel *title;       // +0x04
    QToolButton *cancel; // +0x08
    QToolButton *ok;     // +0x0c
    QLabel *label;       // +0x10
    QToolButton *decrease; // +0x14
    QToolButton *increase; // +0x18
    QLabel *value;       // +0x1c (sizeof 0x20; alloc 32B)
    void setupUi(QDialog *SetParameter);
    inline void retranslateUi(QDialog *SetParameter);
};

class SetParameter : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SetParameter *instSetParameter;
    Ui_SetParameter *ui; // +0x14
    int m_max;           // +0x18
    int m_min;           // +0x1c
    int m_cur;           // +0x20
    SetParameter(SetTempType type, int temp, QWidget *parent = 0);
    ~SetParameter();
};

inline void Ui_SetParameter::retranslateUi(QDialog *SetParameter)
{
    SetParameter->setWindowTitle(QApplication::translate("SetParameter", "Dialog", 0, QApplication::UnicodeUTF8));
    title->setText(QApplication::translate("SetParameter", "Print speed", 0, QApplication::UnicodeUTF8));
    cancel->setText(QApplication::translate("SetParameter", "Cancel", 0, QApplication::UnicodeUTF8));
    ok->setText(QApplication::translate("SetParameter", "Start", 0, QApplication::UnicodeUTF8));
    value->setText(QApplication::translate("SetParameter", "100", 0, QApplication::UnicodeUTF8));
}

// ADDRESS: FIRMWAREEXE 0x001283d8
// SYMBOL: _ZN12SetParameterD1Ev
SetParameter::~SetParameter()
{
    qDebug() << "../source/dialog/setParameter.cpp" << "~SetParameter";
    instSetParameter = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x0012859c
// SYMBOL: _ZN12SetParameterC1E11SetTempTypeiP7QWidget
SetParameter::SetParameter(SetTempType type, int temp, QWidget *parent)
    : QDialog(parent), ui(new Ui_SetParameter)
{
    qDebug() << "../source/dialog/setParameter.cpp" << "SetParameter";
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::FramelessWindowHint);
    setStyleSheet(QString::fromAscii("background-color: rgba(0, 0, 0, 30);"));
    move(0, 0);
    if (type == 5) {
        ui->label->setText(tr("Print speed"));
        m_max = 200;
        m_min = 30;
        if (temp) {
            m_cur = temp;
        } else {
            m_cur = 100;
        }
    } else {
        ui->value->setText(QString::number(m_cur, 10));
    }
}

// ADDRESS: FIRMWAREEXE 0x001288b0
// SYMBOL: _ZN15Ui_SetParameter7setupUiEP7QDialog
void Ui_SetParameter::setupUi(QDialog *SetParameter)
{
    if (SetParameter->objectName().isEmpty())
        SetParameter->setObjectName(QString::fromUtf8("SetParameter"));
    SetParameter->resize(800, 480);
    SetParameter->setStyleSheet(QString::fromUtf8("background-color: rgba(0, 0, 0,30);"));
    widget = new QWidget(SetParameter);
    widget->setObjectName(QString::fromUtf8("widget"));
    widget->setGeometry(QRect(150, 70, 649, 369));
    widget->setStyleSheet(QString::fromUtf8("background-color:#FFFFFF;\nborder:0px solid #596c80;\nborder-radius:15px;"));
    title = new QLabel(widget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(11, 2, 10, 1));
    QFont font;
    font.setWeight(50);
    font.setStyle(QFont::StyleNormal);
    font.setWeight(50);
    title->setFont(font);
    title->setAutoFillBackground(false);
    title->setStyleSheet(QString::fromUtf8("background:transparent;border:0px;color:rgb(0,0,0);font: 14px;"));
    title->setAlignment(Qt::AlignCenter);
    cancel = new QToolButton(widget);
    cancel->setObjectName(QString::fromUtf8("cancel"));
    cancel->setGeometry(QRect(250, 220, 499, 298));
    cancel->setFont(font);
    cancel->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:0px;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:0px;\nborder-bottom-right-radius:15px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n"));
    ok = new QToolButton(widget);
    ok->setObjectName(QString::fromUtf8("ok"));
    ok->setGeometry(QRect(0, 220, 249, 298));
    ok->setFont(font);
    ok->setStyleSheet(QString::fromUtf8("QToolButton{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#FFFFFF;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\nQToolButton:pressed{\ncolor:#328DFB;\nfont: 24px;\nbackground-color:#E5E5E5;\nborder-bottom:0px;\nborder-left:0px;\nborder-right:1px solid #EEEEEE;\nborder-top:1px solid #EEEEEE;\nborder-bottom-left-radius:15px;\nborder-bottom-right-radius:0px;\nborder-top-left-radius:0px;\nborder-top-right-radius:0px;\n}\n\n"));
    label = new QLabel(widget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(8, 20, 488, 80));
    {
        QPalette palette;
        QBrush brush(QColor(255, 0, 0, 0));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        QBrush brush2(QColor(0, 0, 0, 0));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush2);
        palette.setBrush(QPalette::Active, QPalette::Text, brush);
        palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Active, QPalette::Base, brush);
        palette.setBrush(QPalette::Active, QPalette::Window, brush);
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush2);
        palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush);
        palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush2);
        palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
        palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush);
        label->setPalette(palette);
        label->setFont(font);
    }
    label->setAutoFillBackground(false);
    label->setStyleSheet(QString::fromUtf8("background:transparent;\nborder:0px;\ncolor:#000000;\nfont: 22px;"));
    label->setAlignment(Qt::AlignCenter);
    decrease = new QToolButton(widget);
    decrease->setObjectName(QString::fromUtf8("decrease"));
    decrease->setGeometry(QRect(95, 110, 154, 169));
    decrease->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/reduce.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/reduce_c.png);\n}"));
    increase = new QToolButton(widget);
    increase->setObjectName(QString::fromUtf8("increase"));
    increase->setGeometry(QRect(355, 110, 414, 169));
    increase->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-image: url(:/res/icon/dialog/add.png);\n}\nQToolButton:pressed{\nbackground-image: url(:/res/icon/dialog/add_c.png);\n}"));
    value = new QLabel(widget);
    value->setObjectName(QString::fromUtf8("value"));
    value->setGeometry(QRect(170, 117, 319, 166));
    value->setStyleSheet(QString::fromUtf8("font:30px;\ncolor:#000000;"));
    value->setAlignment(Qt::AlignCenter);
    ok->raise();
    title->raise();
    cancel->raise();
    label->raise();
    decrease->raise();
    value->raise();
    increase->raise();
    retranslateUi(SetParameter);
    QMetaObject::connectSlotsByName(SetParameter);
}

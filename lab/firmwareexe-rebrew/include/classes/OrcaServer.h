#ifndef REBREW_SCAFFOLD_ORCASERVER_H
#define REBREW_SCAFFOLD_ORCASERVER_H

#include <stddef.h>
#include <string>
#include <QtCore/QObject>
#include <QtCore/QString>

// Icon_Type: unscoped enum named by mangling
// _ZN10OrcaServer32sig_cloudDownloadErrorDialogShowE9Icon_Type...
// enumerators attested in ConfirmDialog.h/ff_batch11_dialogs.cpp
// (Icon_Type_0/1/2). Spelled locally (not #included) so this
// header stays includable without ConfirmDialog.h's own
// ARM32-only offset asserts; do not redefine in includers.
// ConfirmDialog.h defines Icon_Type unguarded, so a local
// re-spelling collides in the Orca-first order. On ARM32 (its
// asserts' target) include it instead of respelling; elsewhere
// keep the local enum and skip when ConfirmDialog.h came first
// (its LP64 asserts fail standalone in any case).
#if !defined(REBREW_ICON_TYPE_DEFINED) && !defined(REBREW_SCAFFOLD_CONFIRMDIALOG_H)
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#include "ConfirmDialog.h"
#else
#define REBREW_ICON_TYPE_DEFINED
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};
#endif
#endif

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e5bac) & vtable (_ZTV @ 0x003e5bb8)
class OrcaServer : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5410, super=QObject)
public:
    // Canonical interior (orca_server.cpp, TU-local because it needs
    // httplib::Server + ffsdk::Mutex spans no header here spells):
    // QObject 8B, httplib::Server @+0x08..0x198, QString pair
    // @+0x198/+0x19c (initIPAddress @0x1e99cc target +0x198),
    // bool @+0x1a0, m_lanMode @+0x1a1 (setLanMode @0x1e8c8e),
    // int @+0x1a4, SerialObject* @+0x1a8, std::string x3
    // @+0x1ac/+0x1b0/+0x1b4, five ffsdk::Mutex 24B stride
    // @+0x1b8..0x218, m_downloadProgress @+0x218, m_progressMutex
    // @+0x21c (progress accessors below lock it; see
    // setCurrentDownloadProgress @0x1e8298/getCurrentDownloadProgress
    // @0x1e82b8 in .symtab). Interior bytes are NOT re-spelled here:
    // this header is the shared signal/slot + progress-accessor
    // contract for pointer-only callers (ff_batch8_settings_ui.cpp
    // connectOrcaServer, ff_batch10 moc cluster); spelling the
    // httplib span would change sizeof in includers that never
    // allocate OrcaServer. Icon_Type is spelled above (canonical
    // unscoped enum per ConfirmDialog.h; mangling below).
    static const QMetaObject staticMetaObject;
    // _ZN10OrcaServer25staticMetaObjectExtraDataE @0x003e5bf0,
    // 8B OBJECT GLOBAL HIDDEN .rodata = {0,
    // qt_static_metacall @0x00270661}; SMO word4 @0x003e5410+12.
    // Declared-only (ProgressDialog.h spelling).
    static const void *const staticMetaObjectExtraData[2];
    void sig_printStateClear(std::string _t1);
    void sig_printAction(std::string _t1);
    void sig_regSuccess();
    void emitStateControl(std::string _t1);
    void emitChangeUserInfo(std::string _t1, std::string _t2);
    void emitCameraControl(std::string _t1);
    void emitLightControl(std::string _t1);
    void emitReName(std::string _t1);
    void emitCalibration(std::string _t1, std::string _t2);
    void emitPowerOff(std::string _t1, int _t2);
    void emitCircleFanControl(std::string _t1, std::string _t2);
    void emitTemperatureControl(int _t1, int _t2, int _t3, int _t4);
    void emitPrintAction(std::string _t1, std::string _t2);
    void emitPrintSetControl(float _t1, int _t2, int _t3, int _t4);
    void sig_notifyWanBind();
    void sig_cloudDownloadProgressClose();
    void sig_cloudDownloadProgressShow(QString _t1, QString _t2, bool _t3);
    void sig_cloudDownloadErrorDialogShow(Icon_Type _t1, QString _t2);
    void sig_cloudstartprint(QString _t1, bool _t2, bool _t3, bool _t4);
    void doStateControl(std::string _t1);
    void doLightControl(std::string _t1);
    void doReName(std::string _t1);
    void doCalibration(std::string _t1, std::string _t2);
    void doPowerOff(std::string _t1, int _t2);
    void doCircleFanControl(std::string _t1, std::string _t2);
    void doTemperatureControl(int _t1, int _t2, int _t3, int _t4);
    void doPrintAction(std::string _t1, std::string _t2);
    void doPrintSetControl(float _t1, int _t2, int _t3, int _t4);
    void doCameraControl(std::string _t1);
    void doChangeUserInfo(std::string _t1, std::string _t2);
    void setUploadProgress(int cur, int total);
    void setCurrentDownloadProgress(int val);
    void getCurrentDownloadProgress(int &val);
    // Proven in .symtab block below + canonical TUs
    // (orca_server.cpp getStatusString body; main_window.cpp/
    // ff_batch11_mainwindow.cpp setLanMode/stopServer callers):
    // setLanMode(bool) @0x001e8c88, stopServer() @0x001e8d54,
    // getStatusString() @0x001e82d8 (std::string return).
    void setLanMode(bool lan);
    void stopServer();
    std::string getStatusString();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_printStateClear(std::string)
    //   signal: sig_printAction(std::string)
    //   signal: sig_regSuccess()
    //   signal: emitStateControl(std::string)
    //   signal: emitChangeUserInfo(std::string,std::string)
    //   signal: emitCameraControl(std::string)
    //   signal: emitLightControl(std::string)
    //   signal: emitReName(std::string)
    //   signal: emitCalibration(std::string,std::string)
    //   signal: emitPowerOff(std::string,int)
    //   signal: emitCircleFanControl(std::string,std::string)
    //   signal: emitTemperatureControl(int,int,int,int)
    //   signal: emitPrintAction(std::string,std::string)
    //   signal: emitPrintSetControl(float,int,int,int)
    //   signal: sig_notifyWanBind()
    //   signal: sig_cloudDownloadProgressClose()
    //   signal: sig_cloudDownloadProgressShow(QString,QString,bool)
    //   signal: sig_cloudDownloadErrorDialogShow(Icon_Type,QString)
    //   signal: sig_cloudstartprint(QString,bool,bool,bool)

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   doStateControl(std::string)
    //   slot:   doLightControl(std::string)
    //   slot:   doReName(std::string)
    //   slot:   doCalibration(std::string,std::string)
    //   slot:   doPowerOff(std::string,int)
    //   slot:   doCircleFanControl(std::string,std::string)
    //   slot:   doTemperatureControl(int,int,int,int)
    //   slot:   doPrintAction(std::string,std::string)
    //   slot:   doPrintSetControl(float,int,int,int)
    //   slot:   doCameraControl(std::string)
    //   slot:   doChangeUserInfo(std::string,std::string)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00270378: OrcaServer::metaObject() const
    // slot[ 1] @ 0x002714ac: OrcaServer::qt_metacast(char const*)
    // slot[ 2] @ 0x002714d8: OrcaServer::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001e8b38: OrcaServer::~OrcaServer()
    // slot[ 4] @ 0x001e8c74: OrcaServer::~OrcaServer()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x001e7fdc (262 B) _ZN10OrcaServer14doLightControlESs
    //   OrcaServer::doLightControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001e80e4 (142 B) _ZN10OrcaServer18doCircleFanControlESsSs
    //   OrcaServer::doCircleFanControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001e8174 (142 B) _ZN10OrcaServer13doCalibrationESsSs
    //   OrcaServer::doCalibration(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001e8204 (36 B) _ZN10OrcaServer8doReNameESs
    //   OrcaServer::doReName(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001e8228 (68 B) _ZN10OrcaServer17setUploadProgressEii
    //   OrcaServer::setUploadProgress(int, int);
    // 0x001e8298 (30 B) _ZN10OrcaServer26setCurrentDownloadProgressEi
    //   OrcaServer::setCurrentDownloadProgress(int);
    // 0x001e82b8 (32 B) _ZN10OrcaServer26getCurrentDownloadProgressERi
    //   OrcaServer::getCurrentDownloadProgress(int&);
    // 0x001e82d8 (360 B) _ZN10OrcaServer15getStatusStringEv
    //   OrcaServer::getStatusString();
    // 0x001e8484 (1688 B) _ZN10OrcaServerC2Ev
    //   OrcaServer::OrcaServer();
    // 0x001e8484 (1688 B) _ZN10OrcaServerC1Ev
    //   OrcaServer::OrcaServer();
    // 0x001e8b38 (316 B) _ZN10OrcaServerD2Ev
    //   OrcaServer::~OrcaServer();
    // 0x001e8b38 (316 B) _ZN10OrcaServerD1Ev
    //   OrcaServer::~OrcaServer();
    // 0x001e8c74 (18 B) _ZN10OrcaServerD0Ev
    //   OrcaServer::~OrcaServer();
    // 0x001e8c88 (204 B) _ZN10OrcaServer10setLanModeEb
    //   OrcaServer::setLanMode(bool);
    // 0x001e8d54 (308 B) _ZN10OrcaServer10stopServerEv
    //   OrcaServer::stopServer();
    // 0x001e8e88 (312 B) _ZN10OrcaServer15startOrcaServerEv
    //   OrcaServer::startOrcaServer();
    // 0x001e8fc0 (2436 B) _ZN10OrcaServer12doOrcaServerEv
    //   OrcaServer::doOrcaServer();
    // 0x001e99cc (176 B) _ZN10OrcaServer13initIPAddressE7QString
    //   OrcaServer::initIPAddress(QString);
    // 0x001e9a7c (1870 B) _ZN10OrcaServer15check_sn_accessERKN7httplib7RequestERNS0_8ResponseERSsb
    //   OrcaServer::check_sn_access(httplib::Request const&, httplib::Response&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, bool);
    // 0x001ea1cc (1620 B) _ZN10OrcaServer18request_check_codeERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_check_code(httplib::Request const&, httplib::Response&);
    // 0x001ea828 (4030 B) _ZN10OrcaServer15request_controlERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_control(httplib::Request const&, httplib::Response&);
    // 0x001eb7f0 (532 B) _ZN10OrcaServer20doTemperatureControlEiiii
    //   OrcaServer::doTemperatureControl(int, int, int, int);
    // 0x001eba04 (528 B) _ZN10OrcaServer17doPrintSetControlEfiii
    //   OrcaServer::doPrintSetControl(float, int, int, int);
    // 0x001ebc14 (480 B) _ZN10OrcaServer13doPrintActionESsSs
    //   OrcaServer::doPrintAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001ebdf4 (384 B) _ZN10OrcaServer10doPowerOffESsi
    //   OrcaServer::doPowerOff(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int);
    // 0x001ebf74 (352 B) _ZN10OrcaServer14doStateControlESs
    //   OrcaServer::doStateControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001ec0d4 (296 B) _ZN10OrcaServer15doCameraControlESs
    //   OrcaServer::doCameraControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001ec1fc (436 B) _ZN10OrcaServer16doChangeUserInfoESsSs
    //   OrcaServer::doChangeUserInfo(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x001ec3b0 (1416 B) _ZN10OrcaServer15request_productERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_product(httplib::Request const&, httplib::Response&);
    // 0x001ecd40 (2880 B) _ZN10OrcaServer16request_get_thumERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_get_thum(httplib::Request const&, httplib::Response&);
    // 0x001ed888 (162 B) _ZN10OrcaServer11getDiskFreeEv
    //   OrcaServer::getDiskFree();
    // 0x001ed92c (1744 B) _ZN10OrcaServer18getGcodeListDetailE13GcodeFileInfo
    //   OrcaServer::getGcodeListDetail(GcodeFileInfo);
    // 0x001edffc (2408 B) _ZN10OrcaServer18request_gcode_listERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_gcode_list(httplib::Request const&, httplib::Response&);
    // 0x001ee96c (1318 B) _ZN10OrcaServer21request_notifyWanBindERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_notifyWanBind(httplib::Request const&, httplib::Response&);
    // 0x001eee9c (7308 B) _ZN10OrcaServer14request_detailERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_detail(httplib::Request const&, httplib::Response&);
    // 0x001f0b30 (2022 B) _ZN10OrcaServer19request_print_gcodeERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_print_gcode(httplib::Request const&, httplib::Response&);
    // 0x001f1320 (4822 B) _ZN10OrcaServer20request_upload_gcodeERKN7httplib7RequestERNS0_8ResponseERKNS0_13ContentReaderE
    //   OrcaServer::request_upload_gcode(httplib::Request const&, httplib::Response&, httplib::ContentReader const&);
    // 0x001f2600 (3430 B) _ZN10OrcaServer19request_gcode_thumbERKN7httplib7RequestERNS0_8ResponseE
    //   OrcaServer::request_gcode_thumb(httplib::Request const&, httplib::Response&);
    // 0x00270378 (20 B) _ZNK10OrcaServer10metaObjectEv
    //   OrcaServer::metaObject() const;
    // 0x002703d4 (30 B) _ZN10OrcaServer19sig_printStateClearESs
    //   OrcaServer::sig_printStateClear(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x002703f4 (30 B) _ZN10OrcaServer15sig_printActionESs
    //   OrcaServer::sig_printAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00270414 (16 B) _ZN10OrcaServer14sig_regSuccessEv
    //   OrcaServer::sig_regSuccess();
    // 0x00270424 (30 B) _ZN10OrcaServer16emitStateControlESs
    //   OrcaServer::emitStateControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00270444 (32 B) _ZN10OrcaServer18emitChangeUserInfoESsSs
    //   OrcaServer::emitChangeUserInfo(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00270464 (30 B) _ZN10OrcaServer17emitCameraControlESs
    //   OrcaServer::emitCameraControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00270484 (30 B) _ZN10OrcaServer16emitLightControlESs
    //   OrcaServer::emitLightControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x002704a4 (30 B) _ZN10OrcaServer10emitReNameESs
    //   OrcaServer::emitReName(std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x002704c4 (32 B) _ZN10OrcaServer15emitCalibrationESsSs
    //   OrcaServer::emitCalibration(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x002704e4 (36 B) _ZN10OrcaServer12emitPowerOffESsi
    //   OrcaServer::emitPowerOff(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int);
    // 0x00270508 (32 B) _ZN10OrcaServer20emitCircleFanControlESsSs
    //   OrcaServer::emitCircleFanControl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00270528 (54 B) _ZN10OrcaServer22emitTemperatureControlEiiii
    //   OrcaServer::emitTemperatureControl(int, int, int, int);
    // 0x00270560 (32 B) _ZN10OrcaServer15emitPrintActionESsSs
    //   OrcaServer::emitPrintAction(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::basic_string<char, std::char_traits<char>, std::allocator<char> >);
    // 0x00270580 (54 B) _ZN10OrcaServer19emitPrintSetControlEfiii
    //   OrcaServer::emitPrintSetControl(float, int, int, int);
    // 0x002705b8 (16 B) _ZN10OrcaServer17sig_notifyWanBindEv
    //   OrcaServer::sig_notifyWanBind();
    // 0x002705c8 (16 B) _ZN10OrcaServer30sig_cloudDownloadProgressCloseEv
    //   OrcaServer::sig_cloudDownloadProgressClose();
    // 0x002705d8 (42 B) _ZN10OrcaServer29sig_cloudDownloadProgressShowE7QStringS0_b
    //   OrcaServer::sig_cloudDownloadProgressShow(QString, QString, bool);
    // 0x00270604 (36 B) _ZN10OrcaServer32sig_cloudDownloadErrorDialogShowE9Icon_Type7QString
    //   OrcaServer::sig_cloudDownloadErrorDialogShow(Icon_Type, QString);
    // 0x00270628 (54 B) _ZN10OrcaServer19sig_cloudstartprintE7QStringbbb
    //   OrcaServer::sig_cloudstartprint(QString, bool, bool, bool);
    // 0x00270660 (3658 B) _ZN10OrcaServer18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   OrcaServer::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002714ac (44 B) _ZN10OrcaServer11qt_metacastEPKc
    //   OrcaServer::qt_metacast(char const*);
    // 0x002714d8 (48 B) _ZN10OrcaServer11qt_metacallEN11QMetaObject4CallEiPPv
    //   OrcaServer::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_ORCASERVER_H

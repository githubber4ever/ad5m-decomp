/* Auto-scaffolded TU skeleton from STT_FILE 'playCameraVideo.cpp'
 * Total: 24 funcs (19,320 B), unmatched: 12 funcs */
// Canonical: include/classes/PlayCameraVideo.h. VA list below is
// the unmatched remainder of this original TU; matched
// decls/bodies live in src/firmwareexe TUs (see
// rebrew-functions.toml). Do not implement here without
// toml rebind (rehome truncates C++ names).
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): STT_FILE
// playCameraVideo.cpp (24 funcs, 12 matched per tu-coverage.txt);
// matched bodies live in camera_ui.cpp (PlayCameraVideo ctor/
// slots at 0x178xxx), signal emitters in moc_ui_signals.cpp and
// metacall halves in ff_batch9_moc*/moc_*.cpp. Remaining 12 VAs
// below (dtor/finishPlayVideo/playVideo/setupUi + _M_dispose
// clone) need first-party decompilation + rehome-per-VA toml
// writes, both outside this skeleton's scope. Canonical layout
// stays in include/classes/PlayCameraVideo.h. No move here.
#include "classes/PlayCameraVideo.h"



// LIBRARY (libstdc++ GCC 4.9.4): _M_dispose clone, not
// PlayCameraVideo first-party. No toml row at this VA yet
// (bound clones are .part.2/.part.3 @0x33054/0x33184);
// recording needs match-lib --apply on the toml (out of scope here).
// ADDRESS: FIRMWAREEXE 0x0003299c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00037c60
// SYMBOL: _GLOBAL__sub_I__Z25CameraVideoCopyProgressCBii
// DEMANGLED: _GLOBAL__sub_I__Z25CameraVideoCopyProgressCBii  (148 B)

// ADDRESS: FIRMWAREEXE 0x001785ec
// SYMBOL: _ZN15PlayCameraVideo19oneButtonDialogShowE9Icon_Type7QString
// DEMANGLED: PlayCameraVideo::oneButtonDialogShow(Icon_Type, QString)  (298 B)

// ADDRESS: FIRMWAREEXE 0x0017885c
// SYMBOL: _ZN15PlayCameraVideoD2Ev
// DEMANGLED: PlayCameraVideo::~PlayCameraVideo()  (448 B)

// ADDRESS: FIRMWAREEXE 0x00178a40
// SYMBOL: _ZN15PlayCameraVideo15finishPlayVideoEP15AVFormatContextP14AVCodecContextP7AVFrameS5_PhP8AVPacketP10SwsContext
// DEMANGLED: PlayCameraVideo::finishPlayVideo(AVFormatContext*, AVCodecContext*, AVFrame*, AVFrame*, unsigned char*, AVPacket*, SwsContext*)  (1480 B)

// ADDRESS: FIRMWAREEXE 0x00179008
// SYMBOL: _Z22pthreadCopyCameraVideoPv
// DEMANGLED: pthreadCopyCameraVideo(void*)  (2148 B)

// ADDRESS: FIRMWAREEXE 0x0017986c
// SYMBOL: _ZN15PlayCameraVideoC2E7QStringP7QWidget
// DEMANGLED: PlayCameraVideo::PlayCameraVideo(QString, QWidget*)  (2072 B)

// ADDRESS: FIRMWAREEXE 0x0017a084
// SYMBOL: _ZN15PlayCameraVideo20on_delectBtn_clickedEv
// DEMANGLED: PlayCameraVideo::on_delectBtn_clicked()  (1592 B)

// ADDRESS: FIRMWAREEXE 0x0017a6bc
// SYMBOL: _ZN15PlayCameraVideo20on_exportBtn_clickedEv
// DEMANGLED: PlayCameraVideo::on_exportBtn_clicked()  (1492 B)

// ADDRESS: FIRMWAREEXE 0x0017ac90
// SYMBOL: _ZN15PlayCameraVideo9playVideoEv
// DEMANGLED: PlayCameraVideo::playVideo()  (6490 B)

// ADDRESS: FIRMWAREEXE 0x0017c5ec
// SYMBOL: _ZN15PlayCameraVideo18on_playBtn_clickedEv
// DEMANGLED: PlayCameraVideo::on_playBtn_clicked()  (492 B)

// ADDRESS: FIRMWAREEXE 0x0017c7d8
// SYMBOL: _ZN18Ui_PlayCameraVideo7setupUiEP7QDialog
// DEMANGLED: Ui_PlayCameraVideo::setupUi(QDialog*)  (2236 B)

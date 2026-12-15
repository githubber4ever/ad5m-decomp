/* Auto-scaffolded TU skeleton from STT_FILE 'InputCamera.cpp'
 * Total: 45 funcs (35,346 B), unmatched: 23 funcs */
// Canonical layout: src/firmwareexe/camera_ui.cpp InputCamera (QObject base 0x08).
// TU consolidation (2026-12-15): InputCamera.cpp STT_FILE rows split
// across camera_ui.cpp (14, plain -O2 incl. sendVideoStreamError
// 0x21e690 + setRtmpStreamStatus 0x21e930 at -O2 -std=gnu++11
// -ffunction-sections), ff_batch10_camera.cpp (7,
// -O2 -std=gnu++11 -ffunction-sections incl. getCameraCaptureFps
// 0x21f274 below), flashforge_ui.cpp (2), ff_batch7_controllers.cpp
// (1), ff_batch7_dtors.cpp (1). Do not fold into one TU: the two
// flag groups would mix. camera_thread @0x225274 is a free function
// with no src/ body yet (see ff_batch10_camera.cpp TU note).
// LIBRARY attribution (re-verified 2026-12-15): _ZNSs4_Rep10_M_dispose
// clone @0x00032cfc (68 B, LOCAL .part.1) is libstdc++ (GCC 4.9.4)
// LIBRARY, never FUNCTION; _GLOBAL__sub_I @0x00038cf4 is compiler
// static-init glue. All InputCamera::* rows stay first-party FUNCTION.
// Audit note: 0x32cfc has no toml row yet (68B .part.1 clone variant;
// same TU-local clone caveat as qrencodeApp @0x32a24) -- register
// only via match-lib --apply from the owning InputCamera TU in the
// toml-owning lane; do not anchor as FUNCTION here.

// LIBRARY libstdc++ (GCC 4.9.4) std::string _Rep dispose clone -- never FUNCTION.
// ADDRESS: FIRMWAREEXE 0x00032cfc
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.1
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.1]  (68 B)

// ADDRESS: FIRMWAREEXE 0x00038cf4
// SYMBOL: _GLOBAL__sub_I__ZN11InputCameraC2EP21global_control_cameraP7QObject
// DEMANGLED: _GLOBAL__sub_I__ZN11InputCameraC2EP21global_control_cameraP7QObject  (150 B)

// ADDRESS: FIRMWAREEXE 0x0021e690
// SYMBOL: _ZN11InputCamera20sendVideoStreamErrorEv
// DEMANGLED: InputCamera::sendVideoStreamError()  (568 B)

// ADDRESS: FIRMWAREEXE 0x0021e930
// SYMBOL: _ZN11InputCamera19setRtmpStreamStatusEb
// DEMANGLED: InputCamera::setRtmpStreamStatus(bool)  (608 B)

// ADDRESS: FIRMWAREEXE 0x0021eb90
// SYMBOL: _ZN11InputCameraC1EP21global_control_cameraP7QObject
// DEMANGLED: InputCamera::InputCamera(global_control_camera*, QObject*)  (744 B)

// ADDRESS: FIRMWAREEXE 0x0021ee78
// SYMBOL: _ZN11InputCamera17closeCameraDeviceEv
// DEMANGLED: InputCamera::closeCameraDevice()  (1020 B)

// ADDRESS: FIRMWAREEXE 0x0021f274
// SYMBOL: _ZN11InputCamera19getCameraCaptureFpsEv
// DEMANGLED: InputCamera::getCameraCaptureFps()  (564 B)

// ADDRESS: FIRMWAREEXE 0x0021f4a8
// SYMBOL: _ZN11InputCamera22startCaptureImageErrorEv
// DEMANGLED: InputCamera::startCaptureImageError()  (672 B)

// ADDRESS: FIRMWAREEXE 0x0021f748
// SYMBOL: _ZN11InputCamera20getCameraFrameFormatEv
// DEMANGLED: InputCamera::getCameraFrameFormat()  (972 B)

// ADDRESS: FIRMWAREEXE 0x0021fb14
// SYMBOL: _ZN11InputCamera20setCameraFrameFormatEv
// DEMANGLED: InputCamera::setCameraFrameFormat()  (476 B)

// ADDRESS: FIRMWAREEXE 0x0021fcf0
// SYMBOL: _ZN11InputCamera21checkCameraCapabilityEv
// DEMANGLED: InputCamera::checkCameraCapability()  (1784 B)

// ADDRESS: FIRMWAREEXE 0x002203e8
// SYMBOL: _ZN11InputCamera16openCameraDeviceEv
// DEMANGLED: InputCamera::openCameraDevice()  (2072 B)

// ADDRESS: FIRMWAREEXE 0x00220c00
// SYMBOL: _ZN11InputCamera22detectingCameraDevicesEv
// DEMANGLED: InputCamera::detectingCameraDevices()  (1990 B)

// ADDRESS: FIRMWAREEXE 0x002213c8
// SYMBOL: _ZN11InputCamera19setCameraCaptureFpsEv
// DEMANGLED: InputCamera::setCameraCaptureFps()  (908 B)

// ADDRESS: FIRMWAREEXE 0x00221754
// SYMBOL: _ZN11InputCamera23stopCameraThreadAndWaitEv
// DEMANGLED: InputCamera::stopCameraThreadAndWait()  (1668 B)

// ADDRESS: FIRMWAREEXE 0x00221dd8
// SYMBOL: _ZN11InputCameraD2Ev
// DEMANGLED: InputCamera::~InputCamera()  (1308 B)

// ADDRESS: FIRMWAREEXE 0x00222308
// SYMBOL: _ZN11InputCamera16stopCaptureImageEv
// DEMANGLED: InputCamera::stopCaptureImage()  (3828 B)

// ADDRESS: FIRMWAREEXE 0x002231fc
// SYMBOL: _ZN11InputCamera10stopCameraEv
// DEMANGLED: InputCamera::stopCamera()  (1182 B)

// ADDRESS: FIRMWAREEXE 0x0022369c
// SYMBOL: _ZN11InputCamera17startCaptureImageEv
// DEMANGLED: InputCamera::startCaptureImage()  (2006 B)

// ADDRESS: FIRMWAREEXE 0x00223e74
// SYMBOL: _ZN11InputCamera31requestVideoBufferFromTheKernelEv
// DEMANGLED: InputCamera::requestVideoBufferFromTheKernel()  (912 B)

// ADDRESS: FIRMWAREEXE 0x00224204
// SYMBOL: _ZN11InputCamera25mapVideoBufferToUserSpaceEv
// DEMANGLED: InputCamera::mapVideoBufferToUserSpace()  (1924 B)

// ADDRESS: FIRMWAREEXE 0x00224988
// SYMBOL: _ZN11InputCamera9runCameraEv
// DEMANGLED: InputCamera::runCamera()  (2282 B)

// ADDRESS: FIRMWAREEXE 0x00225274
// SYMBOL: _Z13camera_threadPv
// DEMANGLED: camera_thread(void*)  (4896 B)

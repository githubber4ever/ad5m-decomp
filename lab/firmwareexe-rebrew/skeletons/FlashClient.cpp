/* Auto-scaffolded TU skeleton from STT_FILE 'FlashClient.cpp'
 * Total: 49 funcs (38,322 B), unmatched: 36 funcs */
// Canonical layout: include/classes/FlashClient.h (QObject 8B;
// std::string slots +0x0c..; m_downloadProgress@+0xe0;
// m_statusMutex@+0xe4; m_dlMutex@+0xfc; polar_flash_client.cpp
// ctor @0x00102b64). Bodies remain firstparty-matching lane.
// Attribution (2026-12-14, corrected 2026-12-15, re-verified
// 2026-12-15 lane 16): _M_dispose .part.1 below is libstdc++
// (GCC 4.9.4) library code, not a FlashClient member;
// `--archive libstdc++.a --dry-run` (rebrew 6.154.0) matches
// only 5 already-recorded rows (3 EXACT + 2 RELOC, 170B:
// _M_dispose .part.2 @0x00033054 + .part.3 @0x00033184,
// _Sp_counted_base _M_destroy @0x00042fec, ctype do_widen
// @0x0005dbd0/do_narrow @0x001f3370), not this VA
// (0x001020a8, no toml row, 70B), so registration needs a
// source-TU match, not the archive -- toml owner to apply.
// libgcc.a dry-run matches 0; libc_nonshared.a matches 5
// already-unrecorded rows (see lib_batch7_paho_mqtt.c note).
// All FlashClient::/thread/free rows are first-party.
// _GLOBAL__sub_I_g_arg is TU-init glue.

// ADDRESS: FIRMWAREEXE 0x0003707c
// SYMBOL: _GLOBAL__sub_I_g_arg
// DEMANGLED: _GLOBAL__sub_I_g_arg  (196 B)

// ADDRESS: FIRMWAREEXE 0x001020a8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.1
// DEMANGLED: std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.1]  (70 B)

// ADDRESS: FIRMWAREEXE 0x00102140
// SYMBOL: _ZN11FlashClient14delaySetStatusEv
// DEMANGLED: FlashClient::delaySetStatus()  (2246 B)

// ADDRESS: FIRMWAREEXE 0x00102b64
// SYMBOL: _ZN11FlashClientC1ERK11PrinterInfoRKSs
// DEMANGLED: FlashClient::FlashClient(PrinterInfo const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1022 B)

// ADDRESS: FIRMWAREEXE 0x00102f64
// SYMBOL: _ZN11FlashClientD1Ev
// DEMANGLED: FlashClient::~FlashClient()  (2788 B)

// ADDRESS: FIRMWAREEXE 0x00103a5c
// SYMBOL: _ZN11FlashClient5startEv
// DEMANGLED: FlashClient::start()  (1076 B)

// ADDRESS: FIRMWAREEXE 0x00103e90
// SYMBOL: _ZN11FlashClient12changeStatusEv
// DEMANGLED: FlashClient::changeStatus()  (2504 B)

// ADDRESS: FIRMWAREEXE 0x00104858
// SYMBOL: _ZN11FlashClient20machineStatusMonitorEv
// DEMANGLED: FlashClient::machineStatusMonitor()  (796 B)

// ADDRESS: FIRMWAREEXE 0x00104b74
// SYMBOL: _ZN11FlashClient8cloudRunEv
// DEMANGLED: FlashClient::cloudRun()  (1262 B)

// ADDRESS: FIRMWAREEXE 0x00105064
// SYMBOL: _ZN11FlashClient14startPrintFileE7QString
// DEMANGLED: FlashClient::startPrintFile(QString)  (428 B)

// ADDRESS: FIRMWAREEXE 0x00105210
// SYMBOL: _ZN11FlashClient18emitSigCloseCameraEv
// DEMANGLED: FlashClient::emitSigCloseCamera()  (396 B)

// ADDRESS: FIRMWAREEXE 0x0010539c
// SYMBOL: _ZN11FlashClient17emitSigOpenCameraEv
// DEMANGLED: FlashClient::emitSigOpenCamera()  (396 B)

// ADDRESS: FIRMWAREEXE 0x00105528
// SYMBOL: _ZN11FlashClient9setStatusEv
// DEMANGLED: FlashClient::setStatus()  (416 B)

// ADDRESS: FIRMWAREEXE 0x001056c8
// SYMBOL: _ZN11FlashClient9getStatusEv
// DEMANGLED: FlashClient::getStatus()  (416 B)

// ADDRESS: FIRMWAREEXE 0x00105868
// SYMBOL: _ZN11FlashClient14setPrinterBusyEv
// DEMANGLED: FlashClient::setPrinterBusy()  (460 B)

// ADDRESS: FIRMWAREEXE 0x00105a34
// SYMBOL: _ZN11FlashClient15setPrinterReadyEv
// DEMANGLED: FlashClient::setPrinterReady()  (460 B)

// ADDRESS: FIRMWAREEXE 0x00105c00
// SYMBOL: _ZN11FlashClient14doDownloadFileEP9StatusRsp
// DEMANGLED: FlashClient::doDownloadFile(StatusRsp*)  (920 B)

// ADDRESS: FIRMWAREEXE 0x00105f98
// SYMBOL: _Z11threadPrintPv
// DEMANGLED: threadPrint(void*)  (492 B)

// ADDRESS: FIRMWAREEXE 0x00106184
// SYMBOL: _ZN11FlashClient10doCmdPauseEv
// DEMANGLED: FlashClient::doCmdPause()  (484 B)

// ADDRESS: FIRMWAREEXE 0x00106368
// SYMBOL: _ZN11FlashClient24emitCloudRegisterSuccessEv
// DEMANGLED: FlashClient::emitCloudRegisterSuccess()  (412 B)

// ADDRESS: FIRMWAREEXE 0x00106504
// SYMBOL: _Z14cloudRegThreadPv
// DEMANGLED: cloudRegThread(void*)  (1788 B)

// ADDRESS: FIRMWAREEXE 0x00106c00
// SYMBOL: _ZN11FlashClient13completePrintEv
// DEMANGLED: FlashClient::completePrint()  (448 B)

// ADDRESS: FIRMWAREEXE 0x00106dc0
// SYMBOL: _ZN11FlashClient11doCmdResumeEv
// DEMANGLED: FlashClient::doCmdResume()  (484 B)

// ADDRESS: FIRMWAREEXE 0x00106fa4
// SYMBOL: _ZN11FlashClient10startPrintE7QString
// DEMANGLED: FlashClient::startPrint(QString)  (692 B)

// ADDRESS: FIRMWAREEXE 0x00107258
// SYMBOL: _ZN11FlashClient11doCmdCancelEv
// DEMANGLED: FlashClient::doCmdCancel()  (632 B)

// ADDRESS: FIRMWAREEXE 0x001074d0
// SYMBOL: _ZN11FlashClient17changePrintStatusE9StatusRsp
// DEMANGLED: FlashClient::changePrintStatus(StatusRsp)  (444 B)

// ADDRESS: FIRMWAREEXE 0x0010768c
// SYMBOL: _ZN11FlashClient20emitCloudPrintCancelEv
// DEMANGLED: FlashClient::emitCloudPrintCancel()  (612 B)

// ADDRESS: FIRMWAREEXE 0x001078f0
// SYMBOL: _ZN11FlashClient20emitCloudPrintResumeEv
// DEMANGLED: FlashClient::emitCloudPrintResume()  (612 B)

// ADDRESS: FIRMWAREEXE 0x00107b54
// SYMBOL: _ZN11FlashClient19emitCloudPrintPauseEv
// DEMANGLED: FlashClient::emitCloudPrintPause()  (612 B)

// ADDRESS: FIRMWAREEXE 0x00107db8
// SYMBOL: _Z6notifyPvP9StatusRsp
// DEMANGLED: notify(void*, StatusRsp*)  (3046 B)

// ADDRESS: FIRMWAREEXE 0x001089a0
// SYMBOL: _ZN11FlashClient9idlePrintEv
// DEMANGLED: FlashClient::idlePrint()  (568 B)

// ADDRESS: FIRMWAREEXE 0x00108bd8
// SYMBOL: _ZN11FlashClient17cancelthreadPrintEv
// DEMANGLED: FlashClient::cancelthreadPrint()  (744 B)

// ADDRESS: FIRMWAREEXE 0x00108ec0
// SYMBOL: _ZN11FlashClient10clouldStopEv
// DEMANGLED: FlashClient::clouldStop()  (568 B)

// ADDRESS: FIRMWAREEXE 0x001090f8
// SYMBOL: _ZN11FlashClient11handleErrorEi
// DEMANGLED: FlashClient::handleError(int)  (524 B)

// ADDRESS: FIRMWAREEXE 0x00109304
// SYMBOL: _Z18threadDownloadFilePv
// DEMANGLED: threadDownloadFile(void*)  (3466 B)

// ADDRESS: FIRMWAREEXE 0x0010a090
// SYMBOL: _Z15snapShotPicturePvRSs
// DEMANGLED: snapShotPicture(void*, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (1318 B)

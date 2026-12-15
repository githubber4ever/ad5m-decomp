/* Auto-scaffolded TU skeleton from STT_FILE 'RTMPControl.cpp'
 * Total: 21 funcs (22,720 B), unmatched: 17 funcs
 * Consolidation (2026-12-14, TU-boundary lane): STT_FILE RTMPControl.cpp
 * (@0x22666c..0x22ab50, incl. static rtmpLogCallback @0x22715c and
 * _GLOBAL__sub_I @0x38d8c) stays a separate unmatched TU. Its 17 entries
 * below have no rebrew-functions.toml row and no // ADDRESS: anchor in
 * src/firmwareexe/ (verified 2026-12-14); matched siblings
 * (get/setIsConnect @0x226594/@0x2265b0, X264Encode @0x2265d0 in
 * ff_batch7_net.cpp, qt_static_metacall @0x271550 in ff_batch7_moc.cpp,
 * qt_metacast @0x271568 in moc_metacast.cpp, qt_metacall @0x271594 in
 * moc_metacall.cpp) are already class-owned apart from these 17.
 * librtmp pieces (amf.c etc.) are a different library TU
 * family and must not merge with this -O2 Qt TU. Bodies owned by
 * firmwareexe-firstparty-matching; moving needs rebrew source rehome. */

// ADDRESS: FIRMWAREEXE 0x00038d8c
// SYMBOL: _GLOBAL__sub_I__ZN11RTMPControlC2Ev
// DEMANGLED: _GLOBAL__sub_I__ZN11RTMPControlC2Ev  (54 B)

// ADDRESS: FIRMWAREEXE 0x0022666c
// SYMBOL: _ZN11RTMPControl4stopEv
// DEMANGLED: RTMPControl::stop()  (406 B)

// ADDRESS: FIRMWAREEXE 0x00226804
// SYMBOL: _ZN11RTMPControl12setStreamUrlE7QString
// DEMANGLED: RTMPControl::setStreamUrl(QString)  (408 B)

// ADDRESS: FIRMWAREEXE 0x0022699c
// SYMBOL: _ZN11RTMPControl7releaseEv
// DEMANGLED: RTMPControl::release()  (432 B)

// ADDRESS: FIRMWAREEXE 0x00226b4c
// SYMBOL: _ZN11RTMPControlC1Ev
// DEMANGLED: RTMPControl::RTMPControl()  (616 B)

// ADDRESS: FIRMWAREEXE 0x00226db4
// SYMBOL: _ZN11RTMPControl12mjpegReleaseEv
// DEMANGLED: RTMPControl::mjpegRelease()  (936 B)

// ADDRESS: FIRMWAREEXE 0x0022715c
// SYMBOL: _ZL15rtmpLogCallbackiPKcSt9__va_list
// DEMANGLED: rtmpLogCallback(int, char const*, std::__va_list)  (1170 B)

// ADDRESS: FIRMWAREEXE 0x002275f0
// SYMBOL: _ZN11RTMPControl11X264ReleaseEv
// DEMANGLED: RTMPControl::X264Release()  (1070 B)

// ADDRESS: FIRMWAREEXE 0x00227a20
// SYMBOL: _ZN11RTMPControlD1Ev
// DEMANGLED: RTMPControl::~RTMPControl()  (484 B)

// ADDRESS: FIRMWAREEXE 0x00227c18
// SYMBOL: _ZN11RTMPControl14RTMPSendPacketEP4RTMPP10RTMPPacketi
// DEMANGLED: RTMPControl::RTMPSendPacket(RTMP*, RTMPPacket*, int)  (1492 B)

// ADDRESS: FIRMWAREEXE 0x002281ec
// SYMBOL: _ZN11RTMPControl13sendSpsPacketEP7sps_pps
// DEMANGLED: RTMPControl::sendSpsPacket(sps_pps*)  (1338 B)

// ADDRESS: FIRMWAREEXE 0x00228728
// SYMBOL: _ZN11RTMPControl16sendSetChunkSizeEj
// DEMANGLED: RTMPControl::sendSetChunkSize(unsigned int)  (1344 B)

// ADDRESS: FIRMWAREEXE 0x00228c68
// SYMBOL: _ZN11RTMPControl14sendH264PacketEPhjii
// DEMANGLED: RTMPControl::sendH264Packet(unsigned char*, unsigned int, int, int)  (1324 B)

// ADDRESS: FIRMWAREEXE 0x00229194
// SYMBOL: _ZN11RTMPControl15sendVideoByRtmpEPhii
// DEMANGLED: RTMPControl::sendVideoByRtmp(unsigned char*, int, int)  (1396 B)

// ADDRESS: FIRMWAREEXE 0x00229708
// SYMBOL: _ZN11RTMPControl9initMjpegEv
// DEMANGLED: RTMPControl::initMjpeg()  (1952 B)

// ADDRESS: FIRMWAREEXE 0x00229ea8
// SYMBOL: _ZN11RTMPControl8X264InitEv
// DEMANGLED: RTMPControl::X264Init()  (3240 B)

// ADDRESS: FIRMWAREEXE 0x0022ab50
// SYMBOL: _ZN11RTMPControl11connectRtmpEv
// DEMANGLED: RTMPControl::connectRtmp()  (4828 B)

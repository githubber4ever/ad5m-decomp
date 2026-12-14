#ifndef REBREW_SCAFFOLD_RTMPCONTROL_H
#define REBREW_SCAFFOLD_RTMPCONTROL_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e5d1c) & vtable (_ZTV @ 0x003e5d28)
class RTMPControl : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e5cb0, super=QObject)
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00271554: RTMPControl::metaObject() const
    // slot[ 1] @ 0x00271568: RTMPControl::qt_metacast(char const*)
    // slot[ 2] @ 0x00271594: RTMPControl::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00227a20: RTMPControl::~RTMPControl()
    // slot[ 4] @ 0x00227c04: RTMPControl::~RTMPControl()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x00226594 (28 B) _ZN11RTMPControl12getIsConnectEv
    //   RTMPControl::getIsConnect();
    // 0x002265b0 (30 B) _ZN11RTMPControl12setIsConnectEb
    //   RTMPControl::setIsConnect(bool);
    // 0x002265d0 (154 B) _ZN11RTMPControl10X264EncodeEPhPi
    //   RTMPControl::X264Encode(unsigned char*, int*);
    // 0x0022666c (406 B) _ZN11RTMPControl4stopEv
    //   RTMPControl::stop();
    // 0x00226804 (408 B) _ZN11RTMPControl12setStreamUrlE7QString
    //   RTMPControl::setStreamUrl(QString);
    // 0x0022699c (432 B) _ZN11RTMPControl7releaseEv
    //   RTMPControl::release();
    // 0x00226b4c (616 B) _ZN11RTMPControlC1Ev
    //   RTMPControl::RTMPControl();
    // 0x00226b4c (616 B) _ZN11RTMPControlC2Ev
    //   RTMPControl::RTMPControl();
    // 0x00226db4 (936 B) _ZN11RTMPControl12mjpegReleaseEv
    //   RTMPControl::mjpegRelease();
    // 0x002275f0 (1070 B) _ZN11RTMPControl11X264ReleaseEv
    //   RTMPControl::X264Release();
    // 0x00227a20 (484 B) _ZN11RTMPControlD1Ev
    //   RTMPControl::~RTMPControl();
    // 0x00227a20 (484 B) _ZN11RTMPControlD2Ev
    //   RTMPControl::~RTMPControl();
    // 0x00227c04 (18 B) _ZN11RTMPControlD0Ev
    //   RTMPControl::~RTMPControl();
    // 0x00227c18 (1492 B) _ZN11RTMPControl14RTMPSendPacketEP4RTMPP10RTMPPacketi
    //   RTMPControl::RTMPSendPacket(RTMP*, RTMPPacket*, int);
    // 0x002281ec (1338 B) _ZN11RTMPControl13sendSpsPacketEP7sps_pps
    //   RTMPControl::sendSpsPacket(sps_pps*);
    // 0x00228728 (1344 B) _ZN11RTMPControl16sendSetChunkSizeEj
    //   RTMPControl::sendSetChunkSize(unsigned int);
    // 0x00228c68 (1324 B) _ZN11RTMPControl14sendH264PacketEPhjii
    //   RTMPControl::sendH264Packet(unsigned char*, unsigned int, int, int);
    // 0x00229194 (1396 B) _ZN11RTMPControl15sendVideoByRtmpEPhii
    //   RTMPControl::sendVideoByRtmp(unsigned char*, int, int);
    // 0x00229708 (1952 B) _ZN11RTMPControl9initMjpegEv
    //   RTMPControl::initMjpeg();
    // 0x00229ea8 (3240 B) _ZN11RTMPControl8X264InitEv
    //   RTMPControl::X264Init();
    // 0x0022ab50 (4828 B) _ZN11RTMPControl11connectRtmpEv
    //   RTMPControl::connectRtmp();
    // 0x00271550 (2 B) _ZN11RTMPControl18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   RTMPControl::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00271554 (20 B) _ZNK11RTMPControl10metaObjectEv
    //   RTMPControl::metaObject() const;
    // 0x00271568 (44 B) _ZN11RTMPControl11qt_metacastEPKc
    //   RTMPControl::qt_metacast(char const*);
    // 0x00271594 (4 B) _ZN11RTMPControl11qt_metacallEN11QMetaObject4CallEiPPv
    //   RTMPControl::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_RTMPCONTROL_H

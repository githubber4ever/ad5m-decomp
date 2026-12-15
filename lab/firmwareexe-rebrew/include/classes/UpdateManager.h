#ifndef REBREW_SCAFFOLD_UPDATEMANAGER_H
#define REBREW_SCAFFOLD_UPDATEMANAGER_H

#include <stddef.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <QtCore/QObject>
#include <QtCore/QString>

// Five std::string slots (4B each on target); dtor
// _ZN15current_versionD1Ev @0x60588 decrefs [+0x10]..[+0x00] in
// reverse order. checkUpdate @0x15496c loads [ver+0x04]/[+0x08]/
// [+0x0c]/[+0x10] for versionDetail indices 0..3 (lr=0..3 stores),
// so no semantic name is evidenced -- s_N names stay positional.
struct current_version {
    std::string s_0; // +0x00
    std::string s_1; // +0x04 (versionDetail index 0)
    std::string s_2; // +0x08 (index 1)
    std::string s_3; // +0x0c (index 2)
    std::string s_4; // +0x10 (index 3)
};

enum update_firmware_process { UPDATE_IDLE = 0 };

namespace ffupserver {
enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};
struct PkgVersionInfo {
    PackageType type;
    int major;
    int minor;
    int patch;
    int appId;
    int platform;
    long buildTime;
};
struct CheckParam {
    std::string sn;
    std::string vid;
    std::string pid;
    std::string name;
    std::string oemName;
    PkgVersionInfo hardwareVersion;
    std::vector<PkgVersionInfo> versions;
};
struct PackageInfo {
    PackageType type;
    int forceUpdate;
    long buildTime;
    std::string ver;
    std::string md5;
    std::string url;
    std::string changelistZhCN;
    std::string changelistEn;
};
struct PackageUpdateInfo {
    int code;
    std::string msg;
    std::string sessionId;
    std::vector<PackageInfo> pkgs;
};
class UpdateServer {
public:
    struct ImplPtr { void *_ptr; void *_control; } m_impl;
    int stopDownload();
};
}

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003de018) & vtable (_ZTV @ 0x003de028)
class UpdateManager : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003ddf28, super=QObject)
public:
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_findNewVersion()
    //   signal: sig_isTheLatestVersion()
    //   signal: sig_upgradeCompleted()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026c270: UpdateManager::metaObject() const
    // slot[ 1] @ 0x0026c2e8: UpdateManager::qt_metacast(char const*)
    // slot[ 2] @ 0x0026c314: UpdateManager::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x001553dc: UpdateManager::~UpdateManager()
    // slot[ 4] @ 0x00155a74: UpdateManager::~UpdateManager()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // Attribution (2026-12-14): UpdateManager::* rows are first-party
    // FUNCTION (moc-generated dispatch included), never LIBRARY. Qt 4.8.6
    // weak/template helpers emitted by includers are LIBRARY candidates
    // for match-lib only; do not anchor them here.
    // --- Discovered methods (.symtab) ---
    // 0x00152d04 (26 B) _ZN13UpdateManager12errorOccuredEiRKSs
    //   UpdateManager::errorOccured(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x00152d68 (28 B) _ZN13UpdateManager31setCurrentFirmwareUpdateProcessE23update_firmware_process
    //   UpdateManager::setCurrentFirmwareUpdateProcess(update_firmware_process);
    // 0x00152d84 (30 B) _ZN13UpdateManager31getCurrentFirmwareUpdateProcessER23update_firmware_process
    //   UpdateManager::getCurrentFirmwareUpdateProcess(update_firmware_process&);
    // 0x00152da4 (30 B) _ZN13UpdateManager20setCheckUpdateStatusEb
    //   UpdateManager::setCheckUpdateStatus(bool);
    // 0x00152dc4 (28 B) _ZN13UpdateManager20getCheckUpdateStatusEv
    //   UpdateManager::getCheckUpdateStatus();
    // 0x00152de0 (166 B) _ZN13UpdateManager26checkUpdateFromUpdateSeverEv
    //   UpdateManager::checkUpdateFromUpdateSever();
    // 0x00152e88 (36 B) _ZN13UpdateManager22stopCheckUpdatePthreadEv
    //   UpdateManager::stopCheckUpdatePthread();
    // 0x00152eac (28 B) _ZN13UpdateManager19stopDownloadVersionEv
    //   UpdateManager::stopDownloadVersion();
    // 0x00152ec8 (34 B) _ZN13UpdateManager32setCurrentPacketDownloadProgressEN10ffupserver11PackageTypeEi
    //   UpdateManager::setCurrentPacketDownloadProgress(ffupserver::PackageType, int);
    // 0x00152eec (38 B) _ZN13UpdateManager32getCurrentPacketDownloadProgressERN10ffupserver11PackageTypeERi
    //   UpdateManager::getCurrentPacketDownloadProgress(ffupserver::PackageType&, int&);
    // 0x00152f14 (1492 B) _ZN13UpdateManager25decompressPacketToTempDirEv
    //   UpdateManager::decompressPacketToTempDir();
    // 0x001534e8 (1340 B) _ZN13UpdateManager25renameTempDirToVersionDirEv
    //   UpdateManager::renameTempDirToVersionDir();
    // 0x00153a24 (2796 B) _ZN13UpdateManager24upgradeFirewareToPrinterEv
    //   UpdateManager::upgradeFirewareToPrinter();
    // 0x00154510 (66 B) _ZN13UpdateManager20getPackageUpdateInfoERN10ffupserver17PackageUpdateInfoE
    //   UpdateManager::getPackageUpdateInfo(ffupserver::PackageUpdateInfo&);
    // 0x00154554 (718 B) _ZN13UpdateManager22buildUpdateDescriptionERKN10ffupserver17PackageUpdateInfoEb
    //   UpdateManager::buildUpdateDescription(ffupserver::PackageUpdateInfo const&, bool);
    // 0x00154824 (328 B) _ZN13UpdateManager13versionDetailERK7QStringRiS3_S3_
    //   UpdateManager::versionDetail(QString const&, int&, int&, int&);
    // 0x0015496c (738 B) _ZN13UpdateManager11checkUpdateER15current_version
    //   UpdateManager::checkUpdate(current_version&);
    // 0x00154d64 (536 B) _ZN13UpdateManager18downloadProgressCBEN10ffupserver11PackageTypeEdd
    //   UpdateManager::downloadProgressCB(ffupserver::PackageType, double, double);
    // 0x00154f7c (1118 B) _ZN13UpdateManager23startCheckUpdatePthreadEv
    //   UpdateManager::startCheckUpdatePthread();
    // 0x001553dc (1686 B) _ZN13UpdateManagerD2Ev
    //   UpdateManager::~UpdateManager();
    // 0x001553dc (1686 B) _ZN13UpdateManagerD1Ev
    //   UpdateManager::~UpdateManager();
    // 0x00155a74 (18 B) _ZN13UpdateManagerD0Ev
    //   UpdateManager::~UpdateManager();
    // 0x00155a88 (2428 B) _ZN13UpdateManagerC1Ev
    //   UpdateManager::UpdateManager();
    // 0x00155a88 (2428 B) _ZN13UpdateManagerC2Ev
    //   UpdateManager::UpdateManager();
    // 0x00156404 (570 B) _ZN13UpdateManager13getFileMD5SUMERSsS0_
    //   UpdateManager::getFileMD5SUM(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x00156640 (192 B) _ZN13UpdateManager17checkPacketDamageERSsS0_
    //   UpdateManager::checkPacketDamage(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&);
    // 0x00156700 (6536 B) _ZN13UpdateManager21downloadLatestVersionEv
    //   UpdateManager::downloadLatestVersion();
    // 0x00158088 (3648 B) _ZN13UpdateManager7checkCBEN10ffupserver17PackageUpdateInfoE
    //   UpdateManager::checkCB(ffupserver::PackageUpdateInfo);
    // 0x00158ec8 (624 B) _ZN13UpdateManager20checkAllPacketDamageEv
    //   UpdateManager::checkAllPacketDamage();
    // 0x00159138 (1026 B) _ZN13UpdateManager18downloadFinishedCBEiRKSs
    //   UpdateManager::downloadFinishedCB(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&);
    // 0x0015953c (3336 B) _ZN13UpdateManager29checkDecompressedPacketDamageEv
    //   UpdateManager::checkDecompressedPacketDamage();
    // 0x0015a244 (30 B) _ZN13UpdateManager25startInstallUpdatePacketsEv
    //   UpdateManager::startInstallUpdatePackets();
    // 0x0026c270 (20 B) _ZNK13UpdateManager10metaObjectEv
    //   UpdateManager::metaObject() const;
    // 0x0026c284 (50 B) _ZN13UpdateManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   UpdateManager::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026c2b8 (16 B) _ZN13UpdateManager18sig_findNewVersionEv
    //   UpdateManager::sig_findNewVersion();
    // 0x0026c2c8 (16 B) _ZN13UpdateManager22sig_isTheLatestVersionEv
    //   UpdateManager::sig_isTheLatestVersion();
    // 0x0026c2d8 (16 B) _ZN13UpdateManager20sig_upgradeCompletedEv
    //   UpdateManager::sig_upgradeCompleted();
    // 0x0026c2e8 (44 B) _ZN13UpdateManager11qt_metacastEPKc
    //   UpdateManager::qt_metacast(char const*);
    // 0x0026c314 (48 B) _ZN13UpdateManager11qt_metacallEN11QMetaObject4CallEiPPv
    //   UpdateManager::qt_metacall(QMetaObject::Call, int, void**);
    static const QMetaObject staticMetaObject;
    // _ZN13UpdateManager25staticMetaObjectExtraDataE @0x003de060, 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x0026c285}
    // (Qt4 moc extra-data block, SMO word3; real Qt 4.8.6
    // QMetaObjectExtraData type as in MoreInfo.h/ff_batch9_moc03.cpp).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // QObject base 0x08. Members per ctor @0x155a88 + twins
    // mqtt_update_mgr.cpp/ff_batch9_final_o2.cpp (canonical):
    // +0x08 m_packets, +0x14 m_pkgUpdateInfo (0x18), +0x2c m_pkgType,
    // +0x30 m_checkParam (0x3c; passed this+0x30 @0x152de0),
    // +0x6c m_process, +0x70/+0x88/+0xa0/+0xb8 mutexes (0x18 each,
    // pthread_mutex_init @0x155c92..), +0xd0 m_checkTid,
    // +0xd4 m_checkStatus, +0xd5 m_stopFlag, +0xd8 m_progress
    // (getPkgProg ldr [this+0xd8] @0x152eec), +0xdc m_updateServer.
    struct download_packet_info {
        int type;
        std::string path;
        std::string url;
        std::string md5;
    };
    std::vector<download_packet_info> m_packets;
    ffupserver::PackageUpdateInfo m_pkgUpdateInfo;
    ffupserver::PackageType m_pkgType;
    ffupserver::CheckParam m_checkParam;
    update_firmware_process m_process;
    pthread_mutex_t m_processMutex;
    pthread_mutex_t m_progressMutex;
    pthread_mutex_t m_checkMutex;
    pthread_mutex_t m_infoMutex;
    pthread_t m_checkTid;
    bool m_checkStatus;
    bool m_stopFlag;
    int m_progress;
    ffupserver::UpdateServer m_updateServer;
    void sig_findNewVersion();
    void sig_isTheLatestVersion();
    void sig_upgradeCompleted();
    // Remaining ordinary methods per .symtab (bodies in
    // mqtt_update_mgr.cpp/ff_batch9_final_o2.cpp/ff_batch10_net_cloud.cpp);
    // decl-only here: signatures from mangled names so this header
    // spells the full class surface (was 15 of 29 methods).
    void errorOccured(int code, const std::string &msg);
    void decompressPacketToTempDir();
    void renameTempDirToVersionDir();
    void upgradeFirewareToPrinter();
    void buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool flag);
    void downloadProgressCB(ffupserver::PackageType type, double dlTotal, double dlNow);
    void checkCB(ffupserver::PackageUpdateInfo info);
    void stopCheckUpdatePthread();
    void stopDownloadVersion();
    void startCheckUpdatePthread();
    void checkDecompressedPacketDamage();
    void checkAllPacketDamage();
    int getFileMD5SUM(std::string &path, std::string &md5);
    int checkPacketDamage(std::string &path, std::string &expectedMd5);
    void downloadFinishedCB(int code, const std::string &msg);
    void checkUpdate(current_version &ver);
    void versionDetail(const QString &version, int &major, int &minor, int &patch);
    void setCurrentFirmwareUpdateProcess(update_firmware_process val);
    void getCurrentFirmwareUpdateProcess(update_firmware_process &val);
    void setCheckUpdateStatus(bool val);
    bool getCheckUpdateStatus();
    void setCurrentPacketDownloadProgress(ffupserver::PackageType type, int progress);
    void getCurrentPacketDownloadProgress(ffupserver::PackageType &type, int &progress);
    void getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
    int startInstallUpdatePackets();
    void downloadLatestVersion();
    int checkUpdateFromUpdateSever();
};
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char updatemanager_assert_packets[(offsetof(UpdateManager, m_packets) == 0x08) ? 1 : -1];
typedef char updatemanager_assert_checkparam[(offsetof(UpdateManager, m_checkParam) == 0x30) ? 1 : -1];
typedef char updatemanager_assert_progress[(offsetof(UpdateManager, m_progress) == 0xd8) ? 1 : -1];
#pragma GCC diagnostic pop

#endif // REBREW_SCAFFOLD_UPDATEMANAGER_H

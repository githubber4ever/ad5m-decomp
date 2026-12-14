#ifndef REBREW_SCAFFOLD_UPDATEMANAGER_H
#define REBREW_SCAFFOLD_UPDATEMANAGER_H

#include <QtCore/QObject>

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
};

#endif // REBREW_SCAFFOLD_UPDATEMANAGER_H

#ifndef REBREW_SCAFFOLD_OSSLOGUPLOADER_H
#define REBREW_SCAFFOLD_OSSLOGUPLOADER_H

#include <QtCore/QObject>
#include <QtCore/QString>

// Canonical shared header (consolidated 2026-12-14, firmwareexe-qt-and-types
// lane): replaces the ad-hoc per-TU decls in ff_batch7_extra.cpp,
// ff_batch8_app_helpers.cpp, ff_batch7_moc.cpp, moc_metacall.cpp and
// moc_metacast.cpp (each declaring a different subset). Declarations
// below are the union of the .symtab method inventory; no TU defines
// them here, so including this header is codegen-neutral for existing
// EXACT/RELOC rows (verified: full rebrew test --all --no-promote).
// Verified .symtab: _ZTV14OssLogUploader @0x003e7bc8, 56B OBJECT GLOBAL
// .rodata (12 slots + offset/RTTI header); _ZTI14OssLogUploader
// @0x003e7bb8, 12B OBJECT GLOBAL .rodata; _ZN14OssLogUploader16staticMetaObjectE
// @0x003e7b48, 16B OBJECT GLOBAL .rodata = {super 0x006a14b8 (QObject),
// stringdata 0x003e7b58, data 0x003e7b68, extra 0x003e7c00};
// _ZN14OssLogUploader25staticMetaObjectExtraDataE @0x003e7c00, 8B OBJECT
// GLOBAL HIDDEN .rodata = {0, qt_static_metacall @0x002720e5};
// _ZL33qt_meta_stringdata_OssLogUploader @0x003e7b58, 16B LOCAL .rodata
// ("OssLogUploader\0\0"); _ZL27qt_meta_data_OssLogUploader @0x003e7b68,
// 60B LOCAL .rodata, rev=6, all counts 0 (0 signals, 0 slots).
// Prior comment conflated staticMetaObject VA with qt_meta_data VA.
// Layout: ctor @0x0025d71c (36B) and dtor @0x0025d740 (28B) touch only
// the QObject subobject (vptr store, no derived-member stores); every
// method body works on parameters/locals/globals. No derived member
// is evidenced, so none is declared -- sizeof == sizeof(QObject) == 8
// (vptr +0x00, d_ptr +0x04, Qt 4.8.6 qobject.h).
class OssLogUploader : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7b48, super=QObject)
public:
    static const QMetaObject staticMetaObject; // @0x003e7b48, 16B .rodata
    // Declared-only (8B {0, qt_static_metacall @0x002720e5}; SMO word4
    // @0x003e7b48+0x0c points here). Size pin matters for any TU that
    // odr-uses it; declaring does not emit it.
    static const void *const staticMetaObjectExtraData[2]; // @0x003e7c00, 8B .rodata
    OssLogUploader(QObject *parent = 0);
    virtual ~OssLogUploader();
    void cancel();
    void makeRequestData(const QString &);
    void uploadFileToOss(const QString &, const QString &);
    void notifyUploadSuccess(const QString &, const QString &, const QString &, QString);
    void requestEncryptConfig(const QString &, QString &, QString &, QString &, QString &);
    void uploadLogFile(const QString &, QString);
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *);
    int qt_metacall(QMetaObject::Call, int, void **);
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);

    // --- Virtual table slots ---
    // slot[ 0] @ 0x002720e8: OssLogUploader::metaObject() const
    // slot[ 1] @ 0x002720fc: OssLogUploader::qt_metacast(char const*)
    // slot[ 2] @ 0x00272128: OssLogUploader::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0025d740: OssLogUploader::~OssLogUploader()
    // slot[ 4] @ 0x0025d75c: OssLogUploader::~OssLogUploader()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x0025d71c (36 B) _ZN14OssLogUploaderC2EP7QObject
    //   OssLogUploader::OssLogUploader(QObject*);
    // 0x0025d71c (36 B) _ZN14OssLogUploaderC1EP7QObject
    //   OssLogUploader::OssLogUploader(QObject*);
    // 0x0025d740 (28 B) _ZN14OssLogUploaderD1Ev
    //   OssLogUploader::~OssLogUploader();
    // 0x0025d740 (28 B) _ZN14OssLogUploaderD2Ev
    //   OssLogUploader::~OssLogUploader();
    // 0x0025d75c (32 B) _ZN14OssLogUploaderD0Ev
    //   OssLogUploader::~OssLogUploader();
    // 0x0025d77c (3422 B) _ZN14OssLogUploader15makeRequestDataERK7QString
    //   OssLogUploader::makeRequestData(QString const&);
    // 0x0025e4dc (4518 B) _ZN14OssLogUploader15uploadFileToOssERK7QStringS2_
    //   OssLogUploader::uploadFileToOss(QString const&, QString const&);
    // 0x0025f684 (5380 B) _ZN14OssLogUploader19notifyUploadSuccessERK7QStringS2_S2_S0_
    //   OssLogUploader::notifyUploadSuccess(QString const&, QString const&, QString const&, QString);
    // 0x00260b88 (4024 B) _ZN14OssLogUploader20requestEncryptConfigERK7QStringRS0_S3_S3_S3_
    //   OssLogUploader::requestEncryptConfig(QString const&, QString&, QString&, QString&, QString&);
    // 0x00261b40 (1946 B) _ZN14OssLogUploader13uploadLogFileERK7QStringS0_
    //   OssLogUploader::uploadLogFile(QString const&, QString);
    // 0x002720e4 (2 B) _ZN14OssLogUploader18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   OssLogUploader::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x002720e8 (20 B) _ZNK14OssLogUploader10metaObjectEv
    //   OssLogUploader::metaObject() const;
    // 0x002720fc (44 B) _ZN14OssLogUploader11qt_metacastEPKc
    //   OssLogUploader::qt_metacast(char const*);
    // 0x00272128 (4 B) _ZN14OssLogUploader11qt_metacallEN11QMetaObject4CallEiPPv
    //   OssLogUploader::qt_metacall(QMetaObject::Call, int, void**);
};

// cancel() is not in the .symtab inventory above (no
// _ZN14OssLogUploader6cancelEv symbol in firmwareExe); it is the
// spelling ff_batch8_app_helpers.cpp uses for the dtor body's
// first blx @0x0025d748 (RELOC-proven there: D1/D0 both RELOC).
// Kept declared-only here, matching that TU's spelling; define
// it in its owning TU.
typedef char OssLogUploader_size_eq_QObject[sizeof(OssLogUploader) == sizeof(QObject) ? 1 : -1];
// Absolute arm pin (twin of SetTempDialog_size_0x24): the relative
// pin above cannot catch a Qt stub/base drift shifting both sides
// together; stock QObject subobject is 8B on ARM32 (vptr +0x00,
// d_ptr +0x04, Qt 4.8.6 qobject.h), so a derived-class member would
// also break this.
typedef char OssLogUploader_size_0x08[sizeof(OssLogUploader) == 0x08 ? 1 : -1];

#endif // REBREW_SCAFFOLD_OSSLOGUPLOADER_H

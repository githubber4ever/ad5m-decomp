#ifndef REBREW_SCAFFOLD_OSSLOGUPLOADER_H
#define REBREW_SCAFFOLD_OSSLOGUPLOADER_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e7bb8) & vtable (_ZTV @ 0x003e7bc8)
class OssLogUploader : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e7b48, super=QObject)
public:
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

#endif // REBREW_SCAFFOLD_OSSLOGUPLOADER_H

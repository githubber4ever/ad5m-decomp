#ifndef REBREW_SCAFFOLD_PRINTLIST_H
#define REBREW_SCAFFOLD_PRINTLIST_H

#include <QtCore/QObject>

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d7a9c) & vtable (_ZTV @ 0x003d7aa8)
class PrintList : public QObject /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d7a38, super=QObject)
public:
    // --- Virtual table slots ---
    // slot[ 0] @ 0x00268c70: PrintList::metaObject() const
    // slot[ 1] @ 0x00268c84: PrintList::qt_metacast(char const*)
    // slot[ 2] @ 0x00268cb0: PrintList::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x000aa510: PrintList::~PrintList()
    // slot[ 4] @ 0x000aa7ec: PrintList::~PrintList()
    // slot[ 5] @ 0x000317e4: QObject::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)

    // --- Discovered methods (.symtab) ---
    // 0x000aa510 (140 B) _ZN9PrintListD1Ev
    //   PrintList::~PrintList();
    // 0x000aa510 (140 B) _ZN9PrintListD2Ev
    //   PrintList::~PrintList();
    // 0x000aa764 (48 B) _ZN9PrintListC2Ev
    //   PrintList::PrintList();
    // 0x000aa764 (48 B) _ZN9PrintListC1Ev
    //   PrintList::PrintList();
    // 0x000aa794 (88 B) _ZN9PrintList11getInstanceEv
    //   PrintList::getInstance();
    // 0x000aa7ec (18 B) _ZN9PrintListD0Ev
    //   PrintList::~PrintList();
    // 0x000aa800 (2 B) _ZN9PrintList10initializeEv
    //   PrintList::initialize();
    // 0x000aa804 (356 B) _ZN9PrintList9printListEv
    //   PrintList::printList();
    // 0x000aa968 (468 B) _ZN9PrintList11getFileInfoE7QString
    //   PrintList::getFileInfo(QString);
    // 0x000aab3c (684 B) _ZN9PrintList6removeE7QString
    //   PrintList::remove(QString);
    // 0x000aade8 (186 B) _ZN9PrintList9listClearEv
    //   PrintList::listClear();
    // 0x000aaea4 (274 B) _ZN9PrintList7timeSumE7QString
    //   PrintList::timeSum(QString);
    // 0x000aafb8 (1678 B) _ZN9PrintList15creatSoltIdFileEv
    //   PrintList::creatSoltIdFile();
    // 0x000ab648 (1180 B) _ZN9PrintList9parseFileEv
    //   PrintList::parseFile();
    // 0x000abae4 (772 B) _ZN9PrintList13getFileSlotIdE7QString
    //   PrintList::getFileSlotId(QString);
    // 0x000abde8 (596 B) _ZN9PrintList16getFileIfsEnableE7QString
    //   PrintList::getFileIfsEnable(QString);
    // 0x000ac03c (900 B) _ZN9PrintList16deleteFileSlotIdE7QString
    //   PrintList::deleteFileSlotId(QString);
    // 0x000ac3c0 (3292 B) _ZN9PrintList19addFileSlotIdToJsonE7QStringPiib
    //   PrintList::addFileSlotIdToJson(QString, int*, int, bool);
    // 0x000ad09c (590 B) _ZN9PrintList13startFileScanEv
    //   PrintList::startFileScan();
    // 0x000ad2ec (2932 B) _ZN9PrintList22read3mfSliceConfigFileE7QString
    //   PrintList::read3mfSliceConfigFile(QString);
    // 0x000ade60 (2824 B) _ZN9PrintList17unZip3MfPrintFileE7QString
    //   PrintList::unZip3MfPrintFile(QString);
    // 0x000ae968 (5104 B) _ZN9PrintList16getGcodeFileInfoERK7QString
    //   PrintList::getGcodeFileInfo(QString const&);
    // 0x000afd58 (1694 B) _ZN9PrintList18getFileInfoOrParseERK7QString
    //   PrintList::getFileInfoOrParse(QString const&);
    // 0x000b03f8 (666 B) _ZN9PrintList3addE7QString
    //   PrintList::add(QString);
    // 0x000b0694 (410 B) _ZN9PrintList8addFrontE7QString
    //   PrintList::addFront(QString);
    // 0x000b0830 (4008 B) _ZN9PrintList10doFileScanEv
    //   PrintList::doFileScan();
    // 0x00268c6c (2 B) _ZN9PrintList18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   PrintList::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00268c70 (20 B) _ZNK9PrintList10metaObjectEv
    //   PrintList::metaObject() const;
    // 0x00268c84 (44 B) _ZN9PrintList11qt_metacastEPKc
    //   PrintList::qt_metacast(char const*);
    // 0x00268cb0 (4 B) _ZN9PrintList11qt_metacallEN11QMetaObject4CallEiPPv
    //   PrintList::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_PRINTLIST_H

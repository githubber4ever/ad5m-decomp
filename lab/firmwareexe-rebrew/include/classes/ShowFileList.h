#ifndef REBREW_SCAFFOLD_SHOWFILELIST_H
#define REBREW_SCAFFOLD_SHOWFILELIST_H

#include <stdint.h>
#include <QtCore/QString>
#include <QtCore/QList>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>
#include <vector>

// LIBRARY audit 2026-12-15 (lane 13): ShowFileList/Ui_ShowFileList
// are first-party FUNCTION (stock showFileList.cpp/ui), never
// LIBRARY; QList/std::vector weak rows stay sourceless LIBRARY
// (notes 'Qt 4.8.6' / 'libstdc++ (GCC 4.9.4)').
// ffsdk::FileInfo element type of m_queue below (canonical
// ff_batch11_print_wifi.cpp: type +0x00, size +0x04, mtime +0x08,
// name +0x0c, user +0x10; getQueueListFile(vector<FileInfo>&)
// _ZN12ShowFileList16getQueueListFileERSt6vectorIN5ffsdk8FileInfoESaIS2_EE
// @0x68688, 12B). Forward
// declaration suffices for the std::vector member spelling.
namespace ffsdk {
struct FileInfo;
}

// SHOW_FILES_LOCAL attested in ff_batch8_settings_ui.cpp +
// ff_batch10_ui_core.cpp siblings; other enumerators unattested.
// Guarded so PreBuild.h (same enum) can be co-included: single
// definition, either include order.
#ifndef REBREW_SHOW_FILES_FROM_WHERE_DEFINED
#define REBREW_SHOW_FILES_FROM_WHERE_DEFINED 1
enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};
#endif

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003d5250) & vtable (_ZTV @ 0x003d5260)
class ShowFileList : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003d4cc8, super=QDialog)
public:
    // _ZN12ShowFileList16staticMetaObjectE @0x003d4cc8, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL31qt_meta_stringdata_ShowFileList
    // @0x003d4cd8 (702B), data _ZL25qt_meta_data_ShowFileList
    // @0x003d4f98 (680B: rev6, methodCount 31 = 3 signals + 28 slots), extradata
    // _ZN12ShowFileList25staticMetaObjectExtraDataE @0x003d5368 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Canonical layout per ff_batch11_print_wifi.cpp /
    // ff_batch10_ui_core.cpp (sizeof 0xdc). Ctor @0x6e24c evidence:
    // QList<QString> m_selectedList data ptr 0x6a17fc stored
    // +0x14 (@0x6e270) with QString refcount bumps for slots
    // +0x18/+0x1c (@0x6e28c/@0x6e2a0, QStringData singleton);
    // vector m_queue zero words +0x20/+0x24/+0x28
    // (@0x6e2b8-@0x6e2c0); ctor arg m_fromWhere str.w [r4,#0x2c]
    // @0x6e2c2; QString m_curPath shared_null 0x6a1598 str
    // [r4,#0x38] @0x6e2c6 + refcount bump; new Ui (0xac)
    // str [r4,#0x40] @0x6e2e0; m_diskPath shared_null str
    // [r4,#0xc0] @0x6e2e2. disableBox @0x67904 walks the
    // m_checkBox array +0x74..+0x88; on_listTime_pressed
    // @0x67e68 loads m_sortType [r0,#0xbc]; on_select_clicked
    // @0x681e4 ldrb/strb m_bSelectMode +0xd8. QDialog base ends
    // +0x14 (real Qt 4.8.6 header included above).
    QList<QString> m_selectedList;        // +0x14
    // +0x18: QListData shared_null @0x6a17fc stored @0x6e28c (same
    // singleton as +0x14); ctor exception cleanup calls
    // QList<QPair<QString,QString>>D1 on this+0x18 (@0x6e64c) and
    // QList<QString>D1 on this+0x1c (@0x6e640). Member names
    // unattested; generic typed names per m_flag68 convention.
    QList<QPair<QString, QString> > m_pairList; // +0x18 (4B)
    QList<QString> m_strList1c;           // +0x1c (4B)
    std::vector<ffsdk::FileInfo> m_queue; // +0x20 (12B: zeroed @0x6e2b8)
    ShowFilesFromWhere m_fromWhere;       // +0x2c
    uint8_t pad_30[2];                    // +0x30
    bool m_bSubDir;                       // +0x32 (sibling bodies)
    bool m_bPreBuildCopy;                 // +0x33 (preBuildCopy sets)
    uint8_t pad_34[4];                    // +0x34
    QString m_curPath;                    // +0x38
    bool m_flag3c;                        // +0x3c (strb 0 @0x6e3e0)
    bool m_flag3d;                        // +0x3d (strb 0 @0x6e3a6)
    uint8_t pad_3e[2];                    // +0x3e
    // Stock Ui type is Ui_ShowFileList (_ZN15Ui_ShowFileList7setupUiEP7QDialog
    // @0x72d24, 6392B; canonical sibling ff_batch11_print_wifi.cpp member).
    struct Ui_ShowFileList;
    Ui_ShowFileList *ui;                  // +0x40 (Ui_ShowFileList*)
    QPushButton *m_clickBtns[6];          // +0x44
    QWidget *m_bgFrames[6];               // +0x5c
    QCheckBox *m_checkBox[6];             // +0x74 (disableBox walk)
    // Ctor copies six more Ui widget pointers to +0x8c..+0xa0 from
    // ui+0x64/+0x28/+0x40/+0x38/+0x68/+0x50 (@0x6e420-@0x6e440);
    // widget roles unattested, generic typed array. Ctor cleanup
    // calls vector<FileInfo>D1 on this+0xa4 (@0x6e678) and
    // this+0xb0 (@0x6e670); dtor walks both as 20B-elem vectors.
    QWidget *m_wdg8c[6];                  // +0x8c
    std::vector<ffsdk::FileInfo> m_queueA; // +0xa4 (12B)
    std::vector<ffsdk::FileInfo> m_queueB; // +0xb0 (12B, -> +0xbc)
    int m_sortType;                       // +0xbc
    QString m_diskPath;                   // +0xc0
    uint8_t pad_c4[0xd8 - 0xc4];          // +0xc4
    bool m_bSelectMode;                   // +0xd8
    bool m_flagd9;                        // +0xd9 (strb 0 @0x6e3b6)
    uint8_t pad_da[2];                    // +0xda (sizeof = 0xdc)
    // Singleton _ZN12ShowFileList16instShowFileListE
    // @0x006a18f8, 4B OBJECT GLOBAL sec26 (.bss) = ShowFileList*
    // (.symtab-verified; zero-init, decl-only in this header).
    static ShowFileList *instShowFileList;
    ShowFileList(ShowFilesFromWhere fromWhere, QWidget *parent = 0);
    virtual ~ShowFileList();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    void sig_copySuccessful();
    void sig_copyFail();
    void sig_endUncompress();
    void doEndUncompress();
    void on_back_clicked();
    void on_up_pressed();
    void on_down_pressed();
    void on_copyBtn_clicked();
    void slot_click_btn_pressed();
    void slot_click_btn_released();
    void slot_click_btn_clicked();
    void on_selectAllBtn_clicked();
    void on_deleteBtn_clicked();
    void slot_usbRemove();
    void slot_copySuccessful();
    void slot_copyFail();
    void delayClose();
    void on_listTime_clicked();
    void on_listTime_pressed();
    void on_listTime_released();
    void on_listChara_clicked();
    void on_listChara_pressed();
    void on_listChara_released();
    void on_select_clicked();
    void preBuildPrint(QString file, bool level, int count);
    void preBuildRemove(QString file);
    void preBuildCopy(QString file);
    void on_selectCancel_clicked();
    void on_local_clicked();
    void on_usb_clicked();
    void initLocalFileWidget();
    // Non-slot helpers (.symtab; NOT in staticMetaObject). Declared
    // only here; bound bodies live in sibling TUs with their own
    // layout spellings (DatetimeToString in ff_batch8_final_o2.cpp,
    // currentRootPath/copyDestRoot in ff_batch8_settings_ui.cpp,
    // getQueueListFile in ff_batch8_app_helpers.cpp), so this header
    // gains the signatures without redefining them. Return types:
    // QString helpers by value (sibling bodies); getMd5 by value
    // (_ZN12ShowFileList6getMd5E7QString @0x0007155c).
    QString currentRootPath();
    QString copyDestRoot();
    QString DatetimeToString(long datetime);
    QString getMd5(QString filePath);
    void getQueueListFile(std::vector<ffsdk::FileInfo> &out);
    // Remaining non-slot helpers (.symtab nm+c++filt; NOT in
    // staticMetaObject). Corroborated in sibling TUs:
    // refreshCheckBox(int,QString const&) in ff_batch8_final_o2.cpp,
    // visibleBox/visibleBtn/showWidget in flashforge_ui.cpp,
    // disableBox/selectBox in flashforge_app_extra.cpp. Declared
    // only; bodies unbound (inventory skeletons/showFileList.cpp).
    void disableBox();
    void visibleBox(bool visible);
    void selectBox(bool checked);
    void visibleBtn(bool visible);
    void showFileBusyDialog();
    void showWidget();
    void oneButtonDialogShow(QString msg, QString btnText);
    void initRecord();
    void startPthreadUncompress();
    void endUncompress();
    void buildCopyTaskList();
    void copyProcess(int cur, int total);
    void removeSelectItem(const QString &name);
    void startUncompress();
    void showFileMsgToWidget();
    void prepareShowWidget();
    void getDiskFileList(QString path);
    void initSearchFileList();
    void refreshCheckBox(int idx, const QString &name);
    void initReview(ShowFilesFromWhere from);
    void resetView();
    void refreshAfterDelete();
    // --- Qt4 signals (staticMetaObject) ---
    //   signal: sig_copySuccessful()
    //   signal: sig_copyFail()
    //   signal: sig_endUncompress()

    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   doEndUncompress()
    //   slot:   on_back_clicked()
    //   slot:   on_up_pressed()
    //   slot:   on_down_pressed()
    //   slot:   on_copyBtn_clicked()
    //   slot:   slot_click_btn_pressed()
    //   slot:   slot_click_btn_released()
    //   slot:   slot_click_btn_clicked()
    //   slot:   on_selectAllBtn_clicked()
    //   slot:   on_deleteBtn_clicked()
    //   slot:   slot_usbRemove()
    //   slot:   slot_copySuccessful()
    //   slot:   slot_copyFail()
    //   slot:   delayClose()
    //   slot:   on_listTime_clicked()
    //   slot:   on_listTime_pressed()
    //   slot:   on_listTime_released()
    //   slot:   on_listChara_clicked()
    //   slot:   on_listChara_pressed()
    //   slot:   on_listChara_released()
    //   slot:   on_select_clicked()
    //   slot:   preBuildPrint(QString,bool,int)
    //   slot:   preBuildRemove(QString)
    //   slot:   preBuildCopy(QString)
    //   slot:   on_selectCancel_clicked()
    //   slot:   on_local_clicked()
    //   slot:   on_usb_clicked()
    //   slot:   initLocalFileWidget()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x00267a44: ShowFileList::metaObject() const
    // slot[ 1] @ 0x00267c80: ShowFileList::qt_metacast(char const*)
    // slot[ 2] @ 0x00267cac: ShowFileList::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x00068694: ShowFileList::~ShowFileList()
    // slot[ 4] @ 0x00068aec: ShowFileList::~ShowFileList()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x00031f34: QDialog::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00031c1c: QDialog::setVisible(bool)
    // slot[14] @ 0x000305b8: QDialog::sizeHint() const
    // slot[15] @ 0x00032494: QDialog::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x00031fcc: QDialog::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0003086c: QDialog::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031b64: QDialog::closeEvent(QCloseEvent*)
    // slot[33] @ 0x0002ea5c: QDialog::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x000317fc: QDialog::showEvent(QShowEvent*)
    // slot[41] @ 0x00030460: QWidget::hideEvent(QHideEvent*)
    // slot[42] @ 0x0002e744: QWidget::qwsEvent(QWSEvent*)
    // slot[43] @ 0x0002fc78: QWidget::changeEvent(QEvent*)
    // slot[44] @ 0x00030cc0: QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // slot[45] @ 0x0002ee44: QWidget::inputMethodEvent(QInputMethodEvent*)
    // slot[46] @ 0x0002f848: QWidget::inputMethodQuery(Qt::InputMethodQuery) const
    // slot[47] @ 0x0002fff4: QWidget::focusNextPrevChild(bool)
    // slot[48] @ 0x0002eef0: QWidget::styleChange(QStyle&)
    // slot[49] @ 0x0003057c: QWidget::enabledChange(bool)
    // slot[50] @ 0x000322e4: QWidget::paletteChange(QPalette const&)
    // slot[51] @ 0x00030ac8: QWidget::fontChange(QFont const&)
    // slot[52] @ 0x0002e714: QWidget::windowActivationChange(bool)
    // slot[53] @ 0x00031838: QWidget::languageChange()
    // slot[54] @ 0x00030754: QDialog::done(int)
    // slot[55] @ 0x0002f3a8: QDialog::accept()
    // slot[56] @ 0x0002f8fc: QDialog::reject()
    // Secondary QWidget-base vtable group (offset-to-top -8,
    // RTTI _ZTI12ShowFileList @0x3d5250; _ZTV 264B = 8B header +
    // 57 primary + 8B secondary header + 5 entries):
    // slot[57] @ 0x00068ae4: non-virtual thunk to ShowFileList::~ShowFileList() (D1)
    // slot[58] @ 0x00068b00: non-virtual thunk to ShowFileList::~ShowFileList() (D0)
    // slot[59] @ 0x0002e6e4: non-virtual thunk to QWidget::devType() const
    // slot[60] @ 0x0002ebb8: non-virtual thunk to QWidget::paintEngine() const
    // slot[61] @ 0x000303e8: non-virtual thunk to QWidget::metric(QPaintDevice::PaintDeviceMetric) const
    // Secondary QPaintDevice vtable group (@ +0x08, offset -8):
    // header words 0xfffffff8, _ZTI12ShowFileList @0x003d5250,
    // then D1 thunk _ZThn8_N12ShowFileListD1Ev @0x00068ae4,
    // D0 thunk _ZThn8_N12ShowFileListD0Ev @0x00068b00,
    // QWidget devType/paintEngine/metric thunks
    // @0x0002e6e4/@0x0002ebb8/@0x000303e8 (not ~QWidget thunks).
    // (264B total: 2 header + 57 primary + 2 header + 5 secondary.)

    // --- Discovered methods (.symtab) ---
    // 0x00067904 (26 B) _ZN12ShowFileList10disableBoxEv
    //   ShowFileList::disableBox();
    // 0x00067920 (30 B) _ZN12ShowFileList10visibleBoxEb
    //   ShowFileList::visibleBox(bool);
    // 0x00067940 (28 B) _ZN12ShowFileList9selectBoxEb
    //   ShowFileList::selectBox(bool);
    // 0x0006795c (44 B) _ZN12ShowFileList10visibleBtnEb
    //   ShowFileList::visibleBtn(bool);
    // 0x00067988 (170 B) _ZN12ShowFileList22slot_click_btn_pressedEv
    //   ShowFileList::slot_click_btn_pressed();
    // 0x00067a34 (150 B) _ZN12ShowFileList23slot_click_btn_releasedEv
    //   ShowFileList::slot_click_btn_released();
    // 0x00067acc (280 B) _ZN12ShowFileList18showFileBusyDialogEv
    //   ShowFileList::showFileBusyDialog();
    // 0x00067be4 (8 B) _ZN12ShowFileList10showWidgetEv
    //   ShowFileList::showWidget();
    // 0x00067bec (244 B) _ZN12ShowFileList16DatetimeToStringEl
    //   ShowFileList::DatetimeToString(long);
    // 0x00067ce0 (76 B) _ZN12ShowFileList15currentRootPathEv
    //   ShowFileList::currentRootPath();
    // 0x00067d2c (76 B) _ZN12ShowFileList12copyDestRootEv
    //   ShowFileList::copyDestRoot();
    // 0x00067d78 (240 B) _ZN12ShowFileList19oneButtonDialogShowE7QStringS0_
    //   ShowFileList::oneButtonDialogShow(QString, QString);
    // 0x00067e68 (440 B) _ZN12ShowFileList19on_listTime_pressedEv
    //   ShowFileList::on_listTime_pressed();
    // 0x00068020 (2 B) _ZN12ShowFileList20on_listTime_releasedEv
    //   ShowFileList::on_listTime_released();
    // 0x00068024 (444 B) _ZN12ShowFileList20on_listChara_pressedEv
    //   ShowFileList::on_listChara_pressed();
    // 0x000681e0 (2 B) _ZN12ShowFileList21on_listChara_releasedEv
    //   ShowFileList::on_listChara_released();
    // 0x000681e4 (246 B) _ZN12ShowFileList17on_select_clickedEv
    //   ShowFileList::on_select_clicked();
    // 0x000682dc (324 B) _ZN12ShowFileList13slot_copyFailEv
    //   ShowFileList::slot_copyFail();
    // 0x00068420 (164 B) _ZN12ShowFileList23on_selectCancel_clickedEv
    //   ShowFileList::on_selectCancel_clicked();
    // 0x000684c4 (68 B) _ZN12ShowFileList15refreshCheckBoxEiRK7QString
    //   ShowFileList::refreshCheckBox(int, QString const&);
    // 0x00068508 (382 B) _ZN12ShowFileList23on_selectAllBtn_clickedEv
    //   ShowFileList::on_selectAllBtn_clicked();
    // 0x00068688 (12 B) _ZN12ShowFileList16getQueueListFileERSt6vectorIN5ffsdk8FileInfoESaIS2_EE
    //   ShowFileList::getQueueListFile(std::vector<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >&);
    // 0x00068694 (1104 B) _ZN12ShowFileListD1Ev
    //   ShowFileList::~ShowFileList();
    // 0x00068694 (1104 B) _ZN12ShowFileListD2Ev
    //   ShowFileList::~ShowFileList();
    // 0x00068ae4 (8 B) _ZThn8_N12ShowFileListD1Ev
    //   non-virtual thunk to ShowFileList::~ShowFileList();
    // 0x00068aec (18 B) _ZN12ShowFileListD0Ev
    //   ShowFileList::~ShowFileList();
    // 0x00068b00 (8 B) _ZThn8_N12ShowFileListD0Ev
    //   non-virtual thunk to ShowFileList::~ShowFileList();
    // 0x00068b08 (268 B) _ZN12ShowFileList10initRecordEv
    //   ShowFileList::initRecord();
    // 0x00068c14 (296 B) _ZN12ShowFileList14slot_usbRemoveEv
    //   ShowFileList::slot_usbRemove();
    // 0x00068d3c (740 B) _ZN12ShowFileList22startPthreadUncompressEv
    //   ShowFileList::startPthreadUncompress();
    // 0x00069020 (264 B) _ZN12ShowFileList13endUncompressEv
    //   ShowFileList::endUncompress();
    // 0x00069128 (2392 B) _ZN12ShowFileList17buildCopyTaskListEv
    //   ShowFileList::buildCopyTaskList();
    // 0x00069a80 (2172 B) _ZN12ShowFileList18on_copyBtn_clickedEv
    //   ShowFileList::on_copyBtn_clicked();
    // 0x0006a2fc (120 B) _ZN12ShowFileList12preBuildCopyE7QString
    //   ShowFileList::preBuildCopy(QString);
    // 0x0006a374 (302 B) _ZN12ShowFileList13preBuildPrintE7QStringbi
    //   ShowFileList::preBuildPrint(QString, bool, int);
    // 0x0006a4a4 (328 B) _ZN12ShowFileList8copyFailEv
    //   ShowFileList::copyFail();
    // 0x0006a5ec (272 B) _ZN12ShowFileList14copySuccessfulEv
    //   ShowFileList::copySuccessful();
    // 0x0006a6fc (896 B) _ZN12ShowFileList19slot_copySuccessfulEv
    //   ShowFileList::slot_copySuccessful();
    // 0x0006aa7c (492 B) _ZN12ShowFileList11copyProcessEii
    //   ShowFileList::copyProcess(int, int);
    // 0x0006ac7c (1922 B) _ZN12ShowFileList16removeSelectItemERK7QString
    //   ShowFileList::removeSelectItem(QString const&);
    // 0x0006b400 (2426 B) _ZN12ShowFileList15startUncompressEv
    //   ShowFileList::startUncompress();
    // 0x0006be8c (3246 B) _ZN12ShowFileList19showFileMsgToWidgetEv
    //   ShowFileList::showFileMsgToWidget();
    // 0x0006cb3c (1010 B) _ZN12ShowFileList17prepareShowWidgetEv
    //   ShowFileList::prepareShowWidget();
    // 0x0006cf30 (3876 B) _ZN12ShowFileList15getDiskFileListE7QString
    //   ShowFileList::getDiskFileList(QString);
    // 0x0006de54 (800 B) _ZN12ShowFileList18initSearchFileListEv
    //   ShowFileList::initSearchFileList();
    // 0x0006e174 (214 B) _ZN12ShowFileList19initLocalFileWidgetEv
    //   ShowFileList::initLocalFileWidget();
    // 0x0006e24c (1098 B) _ZN12ShowFileListC1E18ShowFilesFromWhereP7QWidget
    //   ShowFileList::ShowFileList(ShowFilesFromWhere, QWidget*);
    // 0x0006e24c (1098 B) _ZN12ShowFileListC2E18ShowFilesFromWhereP7QWidget
    //   ShowFileList::ShowFileList(ShowFilesFromWhere, QWidget*);
    // 0x0006e698 (4 B) _ZN12ShowFileList10delayCloseEv
    //   ShowFileList::delayClose();
    // 0x0006e69c (38 B) _ZN12ShowFileList16on_local_clickedEv
    //   ShowFileList::on_local_clicked();
    // 0x0006e6c4 (268 B) _ZN12ShowFileList17initUsbFileWidgetEv
    //   ShowFileList::initUsbFileWidget();
    // 0x0006e7d0 (10 B) _ZN12ShowFileList18flashUDiskFileListEb
    //   ShowFileList::flashUDiskFileList(bool);
    // 0x0006e7dc (38 B) _ZN12ShowFileList14on_usb_clickedEv
    //   ShowFileList::on_usb_clicked();
    // 0x0006e804 (392 B) _ZN12ShowFileList10initReviewE18ShowFilesFromWhere
    //   ShowFileList::initReview(ShowFilesFromWhere);
    // 0x0006e98c (444 B) _ZN12ShowFileList9resetViewEv
    //   ShowFileList::resetView();
    // 0x0006eb48 (1326 B) _ZN12ShowFileList22slot_click_btn_clickedEv
    //   ShowFileList::slot_click_btn_clicked();
    // 0x0006f078 (1036 B) _ZN12ShowFileList15on_back_clickedEv
    //   ShowFileList::on_back_clicked();
    // 0x0006f484 (394 B) _ZN12ShowFileList18refreshAfterDeleteEv
    //   ShowFileList::refreshAfterDelete();
    // 0x0006f610 (1476 B) _ZN12ShowFileList20on_deleteBtn_clickedEv
    //   ShowFileList::on_deleteBtn_clicked();
    // 0x0006fbd4 (114 B) _ZN12ShowFileList14preBuildRemoveE7QString
    //   ShowFileList::preBuildRemove(QString);
    // 0x0006fc48 (274 B) _ZN12ShowFileList19on_listTime_clickedEv
    //   ShowFileList::on_listTime_clicked();
    // 0x0006fd5c (280 B) _ZN12ShowFileList20on_listChara_clickedEv
    //   ShowFileList::on_listChara_clicked();
    // 0x0006fe74 (264 B) _ZN12ShowFileList15doEndUncompressEv
    //   ShowFileList::doEndUncompress();
    // 0x0006ff7c (3680 B) _ZN12ShowFileList15on_down_pressedEv
    //   ShowFileList::on_down_pressed();
    // 0x00070ddc (1920 B) _ZN12ShowFileList13on_up_pressedEv
    //   ShowFileList::on_up_pressed();
    // 0x0007155c (556 B) _ZN12ShowFileList6getMd5E7QString
    //   ShowFileList::getMd5(QString);
    // 0x00267a44 (20 B) _ZNK12ShowFileList10metaObjectEv
    //   ShowFileList::metaObject() const;
    // 0x00267a58 (502 B) _ZN12ShowFileList18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   ShowFileList::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x00267c50 (16 B) _ZN12ShowFileList18sig_copySuccessfulEv
    //   ShowFileList::sig_copySuccessful();
    // 0x00267c60 (16 B) _ZN12ShowFileList12sig_copyFailEv
    //   ShowFileList::sig_copyFail();
    // 0x00267c70 (16 B) _ZN12ShowFileList17sig_endUncompressEv
    //   ShowFileList::sig_endUncompress();
    // 0x00267c80 (44 B) _ZN12ShowFileList11qt_metacastEPKc
    //   ShowFileList::qt_metacast(char const*);
    // 0x00267cac (48 B) _ZN12ShowFileList11qt_metacallEN11QMetaObject4CallEiPPv
    //   ShowFileList::qt_metacall(QMetaObject::Call, int, void**);
};

// ILP32-only: LP64 hosts widen pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
typedef char ShowFileList_fromWhere_at_0x2c[__builtin_offsetof(ShowFileList, m_fromWhere) == 0x2c ? 1 : -1];
typedef char ShowFileList_ui_at_0x40[__builtin_offsetof(ShowFileList, ui) == 0x40 ? 1 : -1];
typedef char ShowFileList_curPath_at_0x38[__builtin_offsetof(ShowFileList, m_curPath) == 0x38 ? 1 : -1];
typedef char ShowFileList_sort_at_0xbc[__builtin_offsetof(ShowFileList, m_sortType) == 0xbc ? 1 : -1];
typedef char ShowFileList_pairList_at_0x18[__builtin_offsetof(ShowFileList, m_pairList) == 0x18 ? 1 : -1];
typedef char ShowFileList_queueA_at_0xa4[__builtin_offsetof(ShowFileList, m_queueA) == 0xa4 ? 1 : -1];
typedef char ShowFileList_queueB_at_0xb0[__builtin_offsetof(ShowFileList, m_queueB) == 0xb0 ? 1 : -1];
typedef char ShowFileList_mode_at_0xd8[__builtin_offsetof(ShowFileList, m_bSelectMode) == 0xd8 ? 1 : -1];
typedef char ShowFileList_size_dc[sizeof(ShowFileList) == 0xdc ? 1 : -1];

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

#endif // REBREW_SCAFFOLD_SHOWFILELIST_H

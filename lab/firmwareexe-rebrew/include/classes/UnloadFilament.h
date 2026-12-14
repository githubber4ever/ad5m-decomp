#ifndef REBREW_SCAFFOLD_UNLOADFILAMENT_H
#define REBREW_SCAFFOLD_UNLOADFILAMENT_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003dbd6c) & vtable (_ZTV @ 0x003dbd78)
class UnloadFilament : public QWidget /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003dba08, super=QWidget)
public:
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   closeWidget()
    //   slot:   doLoadProgress()
    //   slot:   on_close_clicked()
    //   slot:   moveCenter()
    //   slot:   on_showFilamentType_clicked()
    //   slot:   confirmType(Filament_Type,int)
    //   slot:   on_start_clicked()
    //   slot:   on_btnPLA_clicked()
    //   slot:   on_btnPLA_CF_clicked()
    //   slot:   on_btnABS_clicked()
    //   slot:   on_btnPETG_clicked()
    //   slot:   on_btnPETG_CF_clicked()
    //   slot:   on_btnPA_clicked()
    //   slot:   on_btnPAHT_clicked()
    //   slot:   on_btnPA_CF_clicked()
    //   slot:   on_btnPET_CF_clicked()
    //   slot:   on_defineType_clicked()
    //   slot:   getTempValue(int)

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026b404: UnloadFilament::metaObject() const
    // slot[ 1] @ 0x0026b498: UnloadFilament::qt_metacast(char const*)
    // slot[ 2] @ 0x0026b4c4: UnloadFilament::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0011f830: UnloadFilament::~UnloadFilament()
    // slot[ 4] @ 0x0011fa14: UnloadFilament::~UnloadFilament()
    // slot[ 5] @ 0x0002f33c: QWidget::event(QEvent*)
    // slot[ 6] @ 0x000313c4: QObject::eventFilter(QObject*, QEvent*)
    // slot[ 7] @ 0x0002f490: QObject::timerEvent(QTimerEvent*)
    // slot[ 8] @ 0x0002f04c: QObject::childEvent(QChildEvent*)
    // slot[ 9] @ 0x0002f728: QObject::customEvent(QEvent*)
    // slot[10] @ 0x0002fe9c: QObject::connectNotify(char const*)
    // slot[11] @ 0x00031cc8: QObject::disconnectNotify(char const*)
    // slot[12] @ 0x0002f668: QWidget::devType() const
    // slot[13] @ 0x00030cb4: QWidget::setVisible(bool)
    // slot[14] @ 0x0002f938: QWidget::sizeHint() const
    // slot[15] @ 0x0002f9a8: QWidget::minimumSizeHint() const
    // slot[16] @ 0x00030da0: QWidget::heightForWidth(int) const
    // slot[17] @ 0x0002f190: QWidget::paintEngine() const
    // slot[18] @ 0x00031e48: QWidget::mousePressEvent(QMouseEvent*)
    // slot[19] @ 0x0002efd4: QWidget::mouseReleaseEvent(QMouseEvent*)
    // slot[20] @ 0x0002fb4c: QWidget::mouseDoubleClickEvent(QMouseEvent*)
    // slot[21] @ 0x00032204: QWidget::mouseMoveEvent(QMouseEvent*)
    // slot[22] @ 0x0002ffdc: QWidget::wheelEvent(QWheelEvent*)
    // slot[23] @ 0x0002f1f0: QWidget::keyPressEvent(QKeyEvent*)
    // slot[24] @ 0x00031304: QWidget::keyReleaseEvent(QKeyEvent*)
    // slot[25] @ 0x00031ec8: QWidget::focusInEvent(QFocusEvent*)
    // slot[26] @ 0x0003125c: QWidget::focusOutEvent(QFocusEvent*)
    // slot[27] @ 0x00030aa4: QWidget::enterEvent(QEvent*)
    // slot[28] @ 0x0002f8cc: QWidget::leaveEvent(QEvent*)
    // slot[29] @ 0x0002e834: QWidget::paintEvent(QPaintEvent*)
    // slot[30] @ 0x00032350: QWidget::moveEvent(QMoveEvent*)
    // slot[31] @ 0x0002fb58: QWidget::resizeEvent(QResizeEvent*)
    // slot[32] @ 0x00031280: QWidget::closeEvent(QCloseEvent*)
    // slot[33] @ 0x00030a98: QWidget::contextMenuEvent(QContextMenuEvent*)
    // slot[34] @ 0x00031a64: QWidget::tabletEvent(QTabletEvent*)
    // slot[35] @ 0x0002f710: QWidget::actionEvent(QActionEvent*)
    // slot[36] @ 0x0002f448: QWidget::dragEnterEvent(QDragEnterEvent*)
    // slot[37] @ 0x0002e84c: QWidget::dragMoveEvent(QDragMoveEvent*)
    // slot[38] @ 0x00030d4c: QWidget::dragLeaveEvent(QDragLeaveEvent*)
    // slot[39] @ 0x000301d0: QWidget::dropEvent(QDropEvent*)
    // slot[40] @ 0x0002e8c4: QWidget::showEvent(QShowEvent*)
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

    // --- Discovered methods (.symtab) ---
    // 0x0011cb48 (7636 B) _ZN14UnloadFilament16showFilamentTypeE13Filament_Type
    //   UnloadFilament::showFilamentType(Filament_Type);
    // 0x0011e91c (2326 B) _ZN14UnloadFilament14doLoadProgressEv
    //   UnloadFilament::doLoadProgress();
    // 0x0011f234 (310 B) _ZN14UnloadFilament11closeWidgetEv
    //   UnloadFilament::closeWidget();
    // 0x0011f36c (566 B) _ZN14UnloadFilament16on_start_clickedEv
    //   UnloadFilament::on_start_clicked();
    // 0x0011f5a4 (256 B) _ZN14UnloadFilament10moveCenterEv
    //   UnloadFilament::moveCenter();
    // 0x0011f6a4 (4 B) _ZN14UnloadFilament16on_close_clickedEv
    //   UnloadFilament::on_close_clicked();
    // 0x0011f6a8 (90 B) _ZN14UnloadFilament27on_showFilamentType_clickedEv
    //   UnloadFilament::on_showFilamentType_clicked();
    // 0x0011f704 (52 B) _ZN14UnloadFilament11confirmTypeE13Filament_Typei
    //   UnloadFilament::confirmType(Filament_Type, int);
    // 0x0011f738 (10 B) _ZN14UnloadFilament17on_btnPLA_clickedEv
    //   UnloadFilament::on_btnPLA_clicked();
    // 0x0011f744 (10 B) _ZN14UnloadFilament20on_btnPLA_CF_clickedEv
    //   UnloadFilament::on_btnPLA_CF_clicked();
    // 0x0011f750 (10 B) _ZN14UnloadFilament17on_btnABS_clickedEv
    //   UnloadFilament::on_btnABS_clicked();
    // 0x0011f75c (10 B) _ZN14UnloadFilament18on_btnPETG_clickedEv
    //   UnloadFilament::on_btnPETG_clicked();
    // 0x0011f768 (10 B) _ZN14UnloadFilament21on_btnPETG_CF_clickedEv
    //   UnloadFilament::on_btnPETG_CF_clicked();
    // 0x0011f774 (12 B) _ZN14UnloadFilament16on_btnPA_clickedEv
    //   UnloadFilament::on_btnPA_clicked();
    // 0x0011f780 (12 B) _ZN14UnloadFilament18on_btnPAHT_clickedEv
    //   UnloadFilament::on_btnPAHT_clicked();
    // 0x0011f78c (12 B) _ZN14UnloadFilament19on_btnPA_CF_clickedEv
    //   UnloadFilament::on_btnPA_CF_clicked();
    // 0x0011f798 (12 B) _ZN14UnloadFilament20on_btnPET_CF_clickedEv
    //   UnloadFilament::on_btnPET_CF_clicked();
    // 0x0011f7a4 (90 B) _ZN14UnloadFilament21on_defineType_clickedEv
    //   UnloadFilament::on_defineType_clicked();
    // 0x0011f800 (48 B) _ZN14UnloadFilament12getTempValueEi
    //   UnloadFilament::getTempValue(int);
    // 0x0011f830 (476 B) _ZN14UnloadFilamentD1Ev
    //   UnloadFilament::~UnloadFilament();
    // 0x0011f830 (476 B) _ZN14UnloadFilamentD2Ev
    //   UnloadFilament::~UnloadFilament();
    // 0x0011fa0c (8 B) _ZThn8_N14UnloadFilamentD1Ev
    //   non-virtual thunk to UnloadFilament::~UnloadFilament();
    // 0x0011fa14 (18 B) _ZN14UnloadFilamentD0Ev
    //   UnloadFilament::~UnloadFilament();
    // 0x0011fa28 (8 B) _ZThn8_N14UnloadFilamentD0Ev
    //   non-virtual thunk to UnloadFilament::~UnloadFilament();
    // 0x0011fa30 (1510 B) _ZN14UnloadFilament10initWidgetEv
    //   UnloadFilament::initWidget();
    // 0x00120018 (640 B) _ZN14UnloadFilamentC2E12ExtruderTypeP7QWidget
    //   UnloadFilament::UnloadFilament(ExtruderType, QWidget*);
    // 0x00120018 (640 B) _ZN14UnloadFilamentC1E12ExtruderTypeP7QWidget
    //   UnloadFilament::UnloadFilament(ExtruderType, QWidget*);
    // 0x0026b404 (20 B) _ZNK14UnloadFilament10metaObjectEv
    //   UnloadFilament::metaObject() const;
    // 0x0026b418 (112 B) _ZN14UnloadFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
    //   UnloadFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.0];
    // 0x0026b488 (16 B) _ZN14UnloadFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   UnloadFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026b498 (44 B) _ZN14UnloadFilament11qt_metacastEPKc
    //   UnloadFilament::qt_metacast(char const*);
    // 0x0026b4c4 (42 B) _ZN14UnloadFilament11qt_metacallEN11QMetaObject4CallEiPPv
    //   UnloadFilament::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_UNLOADFILAMENT_H

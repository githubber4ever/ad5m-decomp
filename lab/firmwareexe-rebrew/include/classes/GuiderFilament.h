#ifndef REBREW_SCAFFOLD_GUIDERFILAMENT_H
#define REBREW_SCAFFOLD_GUIDERFILAMENT_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003e0bf4) & vtable (_ZTV @ 0x003e0c00)
class GuiderFilament : public QDialog /* +0x0 */ {
    // Q_OBJECT (Qt4 QMetaObject rev=6 @ 0x003e09e8, super=QDialog)
public:
    // _ZN14GuiderFilament16staticMetaObjectE @0x003e09e8, 16B OBJECT
    // GLOBAL sec15 (.rodata) = {superdata _ZN7QDialog16staticMetaObjectE
    // @0x006a14c8, stringdata _ZL33qt_meta_stringdata_GuiderFilament
    // @0x003e09f8 (227B), data _ZL27qt_meta_data_GuiderFilament
    // @0x003e0adc (260B: rev6, methodCount 10 = 0 signals + 10 slots),
    // extradata _ZN14GuiderFilament25staticMetaObjectExtraDataE @0x003e0d08 (8B)}.
    // Declared-only here (scaffold header, no definition).
    static const QMetaObject staticMetaObject;
    // Singleton _ZN14GuiderFilament18instGuiderFilamentE
    // @0x006a2228, 4B OBJECT GLOBAL sec26 (.bss) = GuiderFilament*
    // (.symtab-verified; zero-init, decl-only in this header).
    static GuiderFilament *instGuiderFilament;
    // --- Qt4 slots (staticMetaObject) ---
    //   slot:   closeWidget()
    //   slot:   confirmType(Filament_Type,int)
    //   slot:   on_filamentType_clicked()
    //   slot:   on_load_clicked()
    //   slot:   on_cancel_clicked()
    //   slot:   doLoadProgress()
    //   slot:   on_back_clicked()
    //   slot:   on_drop_clicked()
    //   slot:   on_back2_clicked()
    //   slot:   on_print_clicked()

    // --- Virtual table slots ---
    // slot[ 0] @ 0x0026d430: GuiderFilament::metaObject() const
    // slot[ 1] @ 0x0026d498: GuiderFilament::qt_metacast(char const*)
    // slot[ 2] @ 0x0026d4c4: GuiderFilament::qt_metacall(QMetaObject::Call, int, void**)
    // slot[ 3] @ 0x0018dcd8: GuiderFilament::~GuiderFilament()
    // slot[ 4] @ 0x0018dea0: GuiderFilament::~GuiderFilament()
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

    // --- Discovered methods (.symtab) ---
    // 0x0018d238 (550 B) _ZN14GuiderFilament10initWidgetEv
    //   GuiderFilament::initWidget();
    // 0x0018d460 (68 B) _ZN14GuiderFilament15on_back_clickedEv
    //   GuiderFilament::on_back_clicked();
    // 0x0018d4a4 (4 B) _ZN14GuiderFilament16on_back2_clickedEv
    //   GuiderFilament::on_back2_clicked();
    // 0x0018d4a8 (2 B) _ZN14GuiderFilament23on_filamentType_clickedEv
    //   GuiderFilament::on_filamentType_clicked();
    // 0x0018d4ac (992 B) _ZN14GuiderFilament16showFilamentTypeE13Filament_Type
    //   GuiderFilament::showFilamentType(Filament_Type);
    // 0x0018d88c (52 B) _ZN14GuiderFilament11confirmTypeE13Filament_Typei
    //   GuiderFilament::confirmType(Filament_Type, int);
    // 0x0018d8c0 (830 B) _ZN14GuiderFilament15on_load_clickedEv
    //   GuiderFilament::on_load_clicked();
    // 0x0018dc00 (166 B) _ZN14GuiderFilament17on_cancel_clickedEv
    //   GuiderFilament::on_cancel_clicked();
    // 0x0018dca8 (2 B) _ZN14GuiderFilament11closeWidgetEv
    //   GuiderFilament::closeWidget();
    // 0x0018dcac (42 B) _ZN14GuiderFilament15on_drop_clickedEv
    //   GuiderFilament::on_drop_clicked();
    // 0x0018dcd8 (448 B) _ZN14GuiderFilamentD2Ev
    //   GuiderFilament::~GuiderFilament();
    // 0x0018dcd8 (448 B) _ZN14GuiderFilamentD1Ev
    //   GuiderFilament::~GuiderFilament();
    // 0x0018de98 (8 B) _ZThn8_N14GuiderFilamentD1Ev
    //   non-virtual thunk to GuiderFilament::~GuiderFilament();
    // 0x0018dea0 (18 B) _ZN14GuiderFilamentD0Ev
    //   GuiderFilament::~GuiderFilament();
    // 0x0018deb4 (8 B) _ZThn8_N14GuiderFilamentD0Ev
    //   non-virtual thunk to GuiderFilament::~GuiderFilament();
    // 0x0018debc (2008 B) _ZN14GuiderFilament14doLoadProgressEv
    //   GuiderFilament::doLoadProgress();
    // 0x0018e694 (660 B) _ZN14GuiderFilamentC1EP7QWidget
    //   GuiderFilament::GuiderFilament(QWidget*);
    // 0x0018e694 (660 B) _ZN14GuiderFilamentC2EP7QWidget
    //   GuiderFilament::GuiderFilament(QWidget*);
    // 0x0018e928 (350 B) _ZN14GuiderFilament16on_print_clickedEv
    //   GuiderFilament::on_print_clicked();
    // 0x0026d430 (20 B) _ZNK14GuiderFilament10metaObjectEv
    //   GuiderFilament::metaObject() const;
    // 0x0026d444 (68 B) _ZN14GuiderFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.1
    //   GuiderFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**) [clone .part.1];
    // 0x0026d488 (16 B) _ZN14GuiderFilament18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
    //   GuiderFilament::qt_static_metacall(QObject*, QMetaObject::Call, int, void**);
    // 0x0026d498 (44 B) _ZN14GuiderFilament11qt_metacastEPKc
    //   GuiderFilament::qt_metacast(char const*);
    // 0x0026d4c4 (42 B) _ZN14GuiderFilament11qt_metacallEN11QMetaObject4CallEiPPv
    //   GuiderFilament::qt_metacall(QMetaObject::Call, int, void**);
};

#endif // REBREW_SCAFFOLD_GUIDERFILAMENT_H

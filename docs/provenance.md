# Provenance

## 2026-12-28

The project maintainer requested continued stock matching for `firmwareExe`. `TreeRemoveKey` now assembles its short branch against a local copy of the Paho helper and matches all 4 bytes. The httplib append assertion clone matches all 32 bytes after relocation masking. Its four audited operands agree with stock.

`MachineInfo::~MachineInfo` and `VideoNetwork::get` matched 384 and 310 bytes after relocation masking. The operand audit found no differences. The destructor's section-relative store was checked separately against the object and stock symbol tables. Both stores address `MachineInfo::instMachineInfo`.

The two string disposal clones at `0x0020fdf0` and `0x00216ad4` each matched 68 bytes after relocation masking. Limiting basic-block copying reproduced the stock branch layout. The operand audit checked 104 operands across the translation unit with no differences or unresolved operands.

`SerialObject::checkLevelPinStatus` matched 616 bytes after relocation masking. The reconstruction uses the stock call ABI and reproduces which QString cleanups are inlined. All 52 audited operands agreed with stock.

`MainWindow::checkAppTip` matched 276 bytes after relocation masking. The dialog allocation path was moved after the shared show path to reproduce the stock cleanup order. All 23 audited operands agreed with stock.

Thirteen more `firmwareExe` functions matched after relocation masking, covering 10,280 bytes. The matches include the printing-info snapshot, file-list setup, three print routines, camera timeout, serial boot, deque cleanup, three MoreInfo launchers, the Orca file-list response and the MachineInfo name receiver.

The new matches passed operand inspection. The camera timeout now uses the stock camera singleton members. The existing MoreInfo constructor now calls `Ui_MoreInfo::setupUi`. Its anchor plus 16 resolves to `MoreInfo::instMoreInfo` in the stock and rebuilt symbol tables.

`MachineInfo::receiveLocal` matched another 648 bytes after relocation masking. Its trimmed name uses the stock out-of-line QString destructor. All 113 operands checked in the translation unit agreed with stock.

`Settings::doCameraOpFinished` matched 766 bytes after relocation masking. The operand audit checked both camera handlers. The four reported anchors resolve to the Settings `ICON_PATH` at offset zero.

`UpdateMainDialog::findNewFirmware` matched 898 bytes after relocation masking. All 582 operands checked across the translation unit agreed with stock.

`CameraControl::suspendForEncode` matched 588 bytes after relocation masking. All 81 operands checked across its translation unit agreed with stock.

`MainWindow::doNotifyWanBind` matched 456 bytes after relocation masking. All 35 audited operands agreed with stock.

`appRegThread` matched 296 bytes after relocation masking. All 19 audited operands agreed with stock.

`PlayerThreadHandler` matched 570 bytes after relocation masking. All 52 audited operands agreed with stock.

`Settings::on_video_clicked` matched 706 bytes after relocation masking. All 50 audited operands and both manually resolved `ICON_PATH` references agreed with stock.

`Settings::on_move_test_clicked` matched 1,056 bytes after relocation masking. All 62 audited operands agreed with stock.

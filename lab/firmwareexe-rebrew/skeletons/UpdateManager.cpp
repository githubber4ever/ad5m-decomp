/* Auto-scaffolded TU skeleton from STT_FILE 'UpdateManager.cpp'
 * Total: 51 funcs (36,600 B), unmatched: 28 funcs (328 B matched)
 * versionDetail 0x00154824 (328B) matched RELOC
 * (mqtt_update_mgr.cpp) and was removed 2026-12-14.
 *
 * TU boundary (consolidation review): stock UpdateManager.cpp is
 * 21/51 matched (33,410/36,600B, tu-coverage.txt), all -O2.
 * Bound siblings stay where bound (no VA moved; physical rehome
 * needs a toml rebind + destination edit out of scope):
 * mqtt_update_mgr.cpp owns the 0x00152d04..0x00152eec accessor run,
 * getPackageUpdateInfo @0x00154510, versionDetail @0x00154824,
 * startInstallUpdatePackets @0x0015a244 and the moc block
 * 0x0026c270..0x0026c314 (decl-only remainder there lists
 * ff_batch9_final_o2.cpp/ff_batch10_net_cloud.cpp for the rest;
 * no src/firmwareexe/update_manager.cpp exists -- re-verified
 * 2026-12-15, moc block anchored @0x0026c270 in mqtt_update_mgr.cpp);
 * dtor @0x001553dc's tail
 * (~UpdateManager D1/D0) is in ff_batch7_dtors.cpp. Unmatched
 * bodies below (decompressPacketToTempDir @0x00152f14,
 * renameTempDirToVersionDir @0x001534e8, upgradeFirewareToPrinter
 * @0x00153a24, buildUpdateDescription @0x00154554, checkUpdate
 * @0x0015496c, checkUpdatePthread @0x00154c50, downloadProgressCB
 * @0x00154d64, startCheckUpdatePthread @0x00154f7c) belong to this
 * same TU/flags -- consolidate here only via rehome; do not merge
 * -O0 ffsdk bodies in.
 *
 * LIBRARY cluster audit 2026-12-14: the std::/QList weak symbols
 * below (QList<QString>::free.isra.20 @0x00152d20,
 * std::_Function_base::_Base_manager/_Function_handler
 * @0x0015a264..0x0015a6b0, std::vector<...>::~vector/operator=/
 * _M_emplace_back_aux @0x0015ae8c..0x0015b948) have no toml rows
 * at all (sourceless, unaccounted) -- they are weak STL/Qt
 * instantiations of first-party UpdateManager/ffupserver types,
 * i.e. LIBRARY candidates for the toml lane via match-lib against
 * libstdc++.a / Qt 4.8.6 headers, never first-party FUNCTION.
 * Do not bind them here; recording needs match-lib --apply (toml
 * outside this lane). libstdc++.a dry-run this run matched only
 * the 5 already-bound rows (see lib_batch9_oss_dtors_pic.cpp),
 * none of these UpdateManager-specific instantiations.
 * LIBRARY re-audit 2026-12-15: same result (libstdc++.a 5/170B
 * already-bound, libgcc.a 0, libc_nonshared.a 5/96B sourceless);
 * QList/std::Function/vector rows below still have no toml rows
 * -- toml-lane match-lib --apply only, never FUNCTION here. */

// ADDRESS: FIRMWAREEXE 0x00037950
// SYMBOL: _GLOBAL__sub_I__ZN13UpdateManagerC2Ev
// DEMANGLED: _GLOBAL__sub_I__ZN13UpdateManagerC2Ev  (80 B)

// ADDRESS: FIRMWAREEXE 0x00152d20
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.20
// DEMANGLED: QList<QString>::free(QListData::Data*) [clone .isra.20]  (70 B)

// ADDRESS: FIRMWAREEXE 0x00152f14
// SYMBOL: _ZN13UpdateManager25decompressPacketToTempDirEv
// DEMANGLED: UpdateManager::decompressPacketToTempDir()  (1492 B)

// ADDRESS: FIRMWAREEXE 0x001534e8
// SYMBOL: _ZN13UpdateManager25renameTempDirToVersionDirEv
// DEMANGLED: UpdateManager::renameTempDirToVersionDir()  (1340 B)

// ADDRESS: FIRMWAREEXE 0x00153a24
// SYMBOL: _ZN13UpdateManager24upgradeFirewareToPrinterEv
// DEMANGLED: UpdateManager::upgradeFirewareToPrinter()  (2796 B)

// ADDRESS: FIRMWAREEXE 0x00154554
// SYMBOL: _ZN13UpdateManager22buildUpdateDescriptionERKN10ffupserver17PackageUpdateInfoEb
// DEMANGLED: UpdateManager::buildUpdateDescription(ffupserver::PackageUpdateInfo const&, bool)  (718 B)

// ADDRESS: FIRMWAREEXE 0x0015496c
// SYMBOL: _ZN13UpdateManager11checkUpdateER15current_version
// DEMANGLED: UpdateManager::checkUpdate(current_version&)  (738 B)

// ADDRESS: FIRMWAREEXE 0x00154c50
// SYMBOL: _Z18checkUpdatePthreadPv
// DEMANGLED: checkUpdatePthread(void*)  (276 B)

// ADDRESS: FIRMWAREEXE 0x00154d64
// SYMBOL: _ZN13UpdateManager18downloadProgressCBEN10ffupserver11PackageTypeEdd
// DEMANGLED: UpdateManager::downloadProgressCB(ffupserver::PackageType, double, double)  (536 B)

// ADDRESS: FIRMWAREEXE 0x00154f7c
// SYMBOL: _ZN13UpdateManager23startCheckUpdatePthreadEv
// DEMANGLED: UpdateManager::startCheckUpdatePthread()  (1118 B)

// ADDRESS: FIRMWAREEXE 0x001553dd
// SYMBOL: _ZN13UpdateManagerD2Ev
// DEMANGLED: UpdateManager::~UpdateManager()  (1686 B; nm .symtab D1/D2 @0x001553dd, D0 @0x00155a75 -- Thumb LSB set)

// ADDRESS: FIRMWAREEXE 0x00155a88
// SYMBOL: _ZN13UpdateManagerC1Ev
// DEMANGLED: UpdateManager::UpdateManager()  (2428 B)

// ADDRESS: FIRMWAREEXE 0x00156404
// SYMBOL: _ZN13UpdateManager13getFileMD5SUMERSsS0_
// DEMANGLED: UpdateManager::getFileMD5SUM(std::basic_string<char, std::char_traits<char>, std::allocator<char> >&, std::basic_string<char, std::char_traits<char>, std::allocator<char> >&)  (570 B)

// ADDRESS: FIRMWAREEXE 0x00156700
// SYMBOL: _ZN13UpdateManager21downloadLatestVersionEv
// DEMANGLED: UpdateManager::downloadLatestVersion()  (6536 B)

// ADDRESS: FIRMWAREEXE 0x00158088
// SYMBOL: _ZN13UpdateManager7checkCBEN10ffupserver17PackageUpdateInfoE
// DEMANGLED: UpdateManager::checkCB(ffupserver::PackageUpdateInfo)  (3648 B)

// ADDRESS: FIRMWAREEXE 0x00159138
// SYMBOL: _ZN13UpdateManager18downloadFinishedCBEiRKSs
// DEMANGLED: UpdateManager::downloadFinishedCB(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1026 B)

// ADDRESS: FIRMWAREEXE 0x0015953c
// SYMBOL: _ZN13UpdateManager29checkDecompressedPacketDamageEv
// DEMANGLED: UpdateManager::checkDecompressedPacketDamage()  (3336 B)

// ADDRESS: FIRMWAREEXE 0x0015a264
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM13UpdateManagerFviRKSsEEPS3_St12_PlaceholderILi1EESA_ILi2EEEEE10_M_managerERSt9_Any_dataRKSG_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<std::_Bind<std::_Mem_fn<void (UpdateManager::*)(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)> (UpdateManager*, std::_Placeholder<1>, std::_Placeholder<2>)> >::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (72 B)

// ADDRESS: FIRMWAREEXE 0x0015a2f4
// SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM13UpdateManagerFvN10ffupserver11PackageTypeEddEEPS3_St12_PlaceholderILi1EESA_ILi2EESA_ILi3EEEEE10_M_managerERSt9_Any_dataRKSH_St18_Manager_operation
// DEMANGLED: std::_Function_base::_Base_manager<std::_Bind<std::_Mem_fn<void (UpdateManager::*)(ffupserver::PackageType, double, double)> (UpdateManager*, std::_Placeholder<1>, std::_Placeholder<2>, std::_Placeholder<3>)> >::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)  (72 B)

// ADDRESS: FIRMWAREEXE 0x0015a33c
// SYMBOL: _ZNSt17_Function_handlerIFviRKSsESt5_BindIFSt7_Mem_fnIM13UpdateManagerFviS1_EEPS5_St12_PlaceholderILi1EESA_ILi2EEEEE9_M_invokeERKSt9_Any_dataiS1_
// DEMANGLED: std::_Function_handler<void (int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&), std::_Bind<std::_Mem_fn<void (UpdateManager::*)(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)> (UpdateManager*, std::_Placeholder<1>, std::_Placeholder<2>)> >::_M_invoke(std::_Any_data const&, int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (36 B)

// ADDRESS: FIRMWAREEXE 0x0015a360
// SYMBOL: _ZNSt17_Function_handlerIFvN10ffupserver11PackageTypeEddESt5_BindIFSt7_Mem_fnIM13UpdateManagerFvS1_ddEEPS5_St12_PlaceholderILi1EESA_ILi2EESA_ILi3EEEEE9_M_invokeERKSt9_Any_dataS1_dd
// DEMANGLED: std::_Function_handler<void (ffupserver::PackageType, double, double), std::_Bind<std::_Mem_fn<void (UpdateManager::*)(ffupserver::PackageType, double, double)> (UpdateManager*, std::_Placeholder<1>, std::_Placeholder<2>, std::_Placeholder<3>)> >::_M_invoke(std::_Any_data const&, ffupserver::PackageType, double, double)  (70 B)

// ADDRESS: FIRMWAREEXE 0x0015a6b0
// SYMBOL: _ZNSt17_Function_handlerIFvRKN10ffupserver17PackageUpdateInfoEESt5_BindIFSt7_Mem_fnIM13UpdateManagerFvS1_EEPS7_St12_PlaceholderILi1EEEEE9_M_invokeERKSt9_Any_dataS3_
// DEMANGLED: std::_Function_handler<void (ffupserver::PackageUpdateInfo const&), std::_Bind<std::_Mem_fn<void (UpdateManager::*)(ffupserver::PackageUpdateInfo)> (UpdateManager*, std::_Placeholder<1>)> >::_M_invoke(std::_Any_data const&, ffupserver::PackageUpdateInfo const&)  (1038 B)

// ADDRESS: FIRMWAREEXE 0x0015ae8c
// SYMBOL: _ZNSt6vectorIN13UpdateManager20download_packet_infoESaIS1_EED2Ev
// DEMANGLED: std::vector<UpdateManager::download_packet_info, std::allocator<UpdateManager::download_packet_info> >::~vector()  (276 B)

// ADDRESS: FIRMWAREEXE 0x0015afa0
// SYMBOL: _ZNSt8functionIFviRKSsEEC1ISt5_BindIFSt7_Mem_fnIM13UpdateManagerFviS1_EEPS7_St12_PlaceholderILi1EESC_ILi2EEEEvEET_
// DEMANGLED: std::function<void (int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)>::function<std::_Bind<std::_Mem_fn<void (UpdateManager::*)(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)> (UpdateManager*, std::_Placeholder<1>, std::_Placeholder<2>)>, void>(std::_Bind<std::_Mem_fn<void (UpdateManager::*)(int, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)> (UpdateManager*, std::_Placeholder<1>, std::_Placeholder<2>)>)  (72 B)

// ADDRESS: FIRMWAREEXE 0x0015afe8
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EEaSERKS3_
// DEMANGLED: std::vector<ffupserver::PackageInfo, std::allocator<ffupserver::PackageInfo> >::operator=(std::vector<ffupserver::PackageInfo, std::allocator<ffupserver::PackageInfo> > const&)  (1626 B)

// ADDRESS: FIRMWAREEXE 0x0015b644
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
// DEMANGLED: void std::vector<ffupserver::PkgVersionInfo, std::allocator<ffupserver::PkgVersionInfo> >::_M_emplace_back_aux<ffupserver::PkgVersionInfo const&>(ffupserver::PkgVersionInfo const&)  (186 B)

// ADDRESS: FIRMWAREEXE 0x0015b700
// SYMBOL: _ZNSt6vectorIN13UpdateManager20download_packet_infoESaIS1_EE19_M_emplace_back_auxIIRKS1_EEEvDpOT_
// DEMANGLED: void std::vector<UpdateManager::download_packet_info, std::allocator<UpdateManager::download_packet_info> >::_M_emplace_back_aux<UpdateManager::download_packet_info const&>(UpdateManager::download_packet_info const&)  (584 B)

// ADDRESS: FIRMWAREEXE 0x0015b948
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
// DEMANGLED: void std::vector<ffupserver::PkgDownloadInfo, std::allocator<ffupserver::PkgDownloadInfo> >::_M_emplace_back_aux<ffupserver::PkgDownloadInfo const&>(ffupserver::PkgDownloadInfo const&)  (584 B)

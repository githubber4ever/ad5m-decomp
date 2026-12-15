/* Auto-scaffolded TU skeleton from STT_FILE 'DownLoadFile.cpp'
 * Total: 13 funcs (3,488 B), unmatched: 6 funcs
 * Sync note 2026-12-15: unanchored (untested, no toml row) bodies for
 * ~DownLoadFile @0x0016c088 and the ctor @0x0016c21c already live in
 * src/firmwareexe/ff_batch8_final_o2.cpp (kept there so a future toml
 * row can bind them without rewriting that TU); they stay listed here
 * because they are still unmatched -- do not duplicate them. The
 * TU's only bound body is downloadSaveToStr @0x0016be24 (RELOC there).
 * Sync note: dropped the _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
 * row -- the STT_FILE-attributed copy at 0x00032915 (68 B, .text
 * sec13, LOCAL FUNC per .symtab) is a compiler clone emitted in
 * nearly every TU (40+ copies), not a DownLoadFile function, so
 * it must not be bound/reconstructed as one
 * LIBRARY attribution (re-verified 2026-12-15, nm -S + toml scan):
 * all 6 VAs below are first-party FUNCTION-class (DownLoadFile::*
 * T symbols + _GLOBAL__sub_I t @0x00037ae8), none has a toml row;
 * the _M_dispose.part.0 clone note above is the only LIBRARY
 * cluster in this TU -- libstdc++ (GCC 4.9.4), never FUNCTION.
 * Do not match-lib these 6 VAs. */

// ADDRESS: 0x00037ae8
// SYMBOL: _GLOBAL__sub_I__ZN12DownLoadFileC2Ell
// DEMANGLED: _GLOBAL__sub_I__ZN12DownLoadFileC2Ell  (80 B)

// ADDRESS: 0x0016c088
// SYMBOL: _ZN12DownLoadFileD1Ev
// DEMANGLED: DownLoadFile::~DownLoadFile()  (402 B)

// ADDRESS: 0x0016c21c
// SYMBOL: _ZN12DownLoadFileC1Ell
// DEMANGLED: DownLoadFile::DownLoadFile(long, long)  (440 B)

// ADDRESS: 0x0016c3d4
// SYMBOL: _ZN12DownLoadFile17abortDownloadFileEb
// DEMANGLED: DownLoadFile::abortDownloadFile(bool)  (464 B)

// ADDRESS: 0x0016c5a4
// SYMBOL: _ZN12DownLoadFile15write_func_fileEPvjjS0_
// DEMANGLED: DownLoadFile::write_func_file(void*, unsigned int, unsigned int, void*)  (512 B)

// ADDRESS: 0x0016c7a4
// SYMBOL: _ZN12DownLoadFile18downloadSaveToFileERKSsS1_PFiPvddddES2_
// DEMANGLED: DownLoadFile::downloadSaveToFile(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int (*)(void*, double, double, double, double), void*)  (852 B)

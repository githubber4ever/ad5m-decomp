/* Auto-scaffolded TU skeleton from STT_FILE 'ZipImpl.cpp'
 * Total: 13 funcs (5,394 B), unmatched: 3 funcs (tu-coverage 10/13)
 * Consolidation (lane-17, re-verified 2026-12-14): compress/
 * compressFile/uncompressFile below are the void*-handle overloads
 * (0x27c554/0x27c98c/0x27ce68), distinct from the string overloads
 * (compress @0x27c2c4, uncompress @0x27cdac) bound in
 * src/firmwareexe/ff_batch10_o0_sdk.cpp (-O0 ffsdk TU). These 3 have
 * no src/ body yet -- first-party-matching lane owns them; do not
 * merge -O0 ffsdk TUs with -O2 Qt TUs. */

// ADDRESS: 0x0027c554
// SYMBOL: _ZN5ffsdk7ZipImpl8compressEPvRKSsS3_S3_
// DEMANGLED: ffsdk::ZipImpl::compress(void*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1078 B)

// ADDRESS: 0x0027c98c
// SYMBOL: _ZN5ffsdk7ZipImpl12compressFileEPvRKSsS3_S3_b
// DEMANGLED: ffsdk::ZipImpl::compressFile(void*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, bool)  (1056 B)

// ADDRESS: 0x0027ce68
// SYMBOL: _ZN5ffsdk7ZipImpl14uncompressFileEPvRKSsS3_
// DEMANGLED: ffsdk::ZipImpl::uncompressFile(void*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1628 B)

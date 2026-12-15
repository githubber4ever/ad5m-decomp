/* Auto-scaffolded TU skeleton from STT_FILE 'ZipImpl.cpp'
 * Total: 13 funcs (5,394 B), unmatched: 3 funcs (tu-coverage 10/13)
 * Consolidation (lane-17, re-verified 2026-12-14): compress/
 * compressFile bodies below live in ff_batch10_o0_sdk.cpp (-O0
 * -std=gnu++11 ffsdk TU, VA-anchored there): compress(void*,...)
 * @0x27c554 toml SIZE_MISMATCH (1074B row, no file= bind),
 * compressFile @0x27c98c RELOC without file= bind; uncompressFile
 * @0x27ce68 has no toml row and no src/ body (only a decl + call
 * site in ff_batch10_o0_sdk.cpp) -- firmwareexe-near-miss lane
 * owns the SIZE_MISMATCH diff, first-party-matching owns
 * uncompressFile. String overloads compress @0x27c2c4 /
 * uncompress @0x27cdac in the same -O0 TU; do not merge -O0
 * ffsdk TUs with -O2 Qt TUs.
 * Re-verified lane-17 2026-12-15: ff_batch10_o0_sdk.cpp anchors
 * compress @0x27c554 / compressFile @0x27c98c / compress(3-str)
 * @0x27c2c4 / uncompress @0x27cdac; uncompressFile @0x27ce68
 * decl+call only there (no body). No move taken. */

// ADDRESS: FIRMWAREEXE 0x0027c554
// SYMBOL: _ZN5ffsdk7ZipImpl8compressEPvRKSsS3_S3_
// DEMANGLED: ffsdk::ZipImpl::compress(void*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1074 B, nm -S 0x436=1078 incl. trailing nop padding; toml SIZE_MISMATCH row size=1074)

// ADDRESS: FIRMWAREEXE 0x0027c98c
// SYMBOL: _ZN5ffsdk7ZipImpl12compressFileEPvRKSsS3_S3_b
// DEMANGLED: ffsdk::ZipImpl::compressFile(void*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, bool)  (1056 B)

// ADDRESS: FIRMWAREEXE 0x0027ce68
// SYMBOL: _ZN5ffsdk7ZipImpl14uncompressFileEPvRKSsS3_
// DEMANGLED: ffsdk::ZipImpl::uncompressFile(void*, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)  (1628 B)

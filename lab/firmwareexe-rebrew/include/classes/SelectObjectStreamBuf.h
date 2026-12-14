#ifndef REBREW_SCAFFOLD_SELECTOBJECTSTREAMBUF_H
#define REBREW_SCAFFOLD_SELECTOBJECTSTREAMBUF_H

#include <iosfwd>

// Forward-declared for selectObject* signatures below (.symtab
// _ZN21SelectObjectStreamBuf23selectObjectDepackFrameE...P17SelectObjectFrame);
// layout not recovered in this lab, pointer-only use here.
struct SelectObjectFrame;

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e424) & vtable (_ZTV @ 0x0069e350)
// _ZTI21SelectObjectStreamBuf @0x69e424 12B OBJECT WEAK .data.rel.ro
// sec22 (single-inheritance -> basic_streambuf_proxy<char,...> @+0x0);
// _ZTV21SelectObjectStreamBuf @0x69e350 64B OBJECT WEAK sec22 =
// 2 header words + 14 slots below (slot0/1 = D1/D0 @0x36802c/0x368068,
// slot12 = own xsputn @0x36752c, rest inherited proxy slots).
// Ctor _ZN21SelectObjectStreamBufC1ERSdi @0x3671bc (96B):
// SelectObjectStreamBuf(std::basic_iostream<char,...>&, int).
// Scaffold only: no OSS streambuf header exists in this lab, so
// no valid base-class definition can be spelled here (forward-
// declaring the base still leaves it incomplete for derivation).
// Keep the RTTI-derived base in this comment only; the class is
// declared without the base until an OSS header is reconstructed.
// Former code derived from the undeclared base and did not parse.
class SelectObjectStreamBuf /* : public AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> > */ {
public:
    // Own members per .symtab: ctor takes
    // (std::basic_iostream<char,...>&, int) @0x3671bc -- the stream
    // ref + flag are stored in the base-proxy subobject, not here,
    // so no member is declared in this derived header until the
    // proxy layout is recovered. xsputn is the sole own override
    // (vtable slot 12 @0x36752c); LastStatus/selectObject* are
    // non-virtual helpers listed in Discovered below.
    SelectObjectStreamBuf(std::basic_iostream<char, std::char_traits<char> > &stream, int flag);
    ~SelectObjectStreamBuf();
    int LastStatus();
    int selectObjectDepackFrame(const char *buf, int len, int *p1, int *p2, char **out, SelectObjectFrame *frame);
    int selectObjectTransferContent(SelectObjectFrame *frame, const char *buf, int len);
    std::streamsize xsputn(const char *s, std::streamsize n);
    // --- Virtual table slots ---
    // slot[ 0] @ 0x0036802c: SelectObjectStreamBuf::~SelectObjectStreamBuf()
    // slot[ 1] @ 0x00368068: SelectObjectStreamBuf::~SelectObjectStreamBuf()
    // slot[ 2] @ 0x00368228: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::imbue(std::locale const&)
    // slot[ 3] @ 0x00368254: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::setbuf(char*, int)
    // slot[ 4] @ 0x00368278: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::seekoff(long long, std::_Ios_Seekdir, std::_Ios_Openmode)
    // slot[ 5] @ 0x003682a4: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::seekpos(std::fpos<__mbstate_t>, std::_Ios_Openmode)
    // slot[ 6] @ 0x003682ec: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::sync()
    // slot[ 7] @ 0x00368308: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::showmanyc()
    // slot[ 8] @ 0x00368324: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::xsgetn(char*, int)
    // slot[ 9] @ 0x00368348: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::underflow()
    // slot[10] @ 0x00368364: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::uflow()
    // slot[11] @ 0x00368380: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::pbackfail(int)
    // slot[12] @ 0x0036752c: SelectObjectStreamBuf::xsputn(char const*, int)
    // slot[13] @ 0x003683a4: AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >::overflow(int)

    // --- Discovered methods (.symtab) ---
    // 0x003671bc (96 B) _ZN21SelectObjectStreamBufC1ERSdi
    //   SelectObjectStreamBuf::SelectObjectStreamBuf(std::basic_iostream<char, std::char_traits<char> >&, int);
    // 0x003671bc (96 B) _ZN21SelectObjectStreamBufC2ERSdi
    //   SelectObjectStreamBuf::SelectObjectStreamBuf(std::basic_iostream<char, std::char_traits<char> >&, int);
    // 0x0036721c (24 B) _ZN21SelectObjectStreamBuf10LastStatusEv
    //   SelectObjectStreamBuf::LastStatus();
    // 0x00367234 (410 B) _ZN21SelectObjectStreamBuf23selectObjectDepackFrameEPKciPiS2_PPcP17SelectObjectFrame
    //   SelectObjectStreamBuf::selectObjectDepackFrame(char const*, int, int*, int*, char**, SelectObjectFrame*);
    // 0x003673d0 (346 B) _ZN21SelectObjectStreamBuf27selectObjectTransferContentEP17SelectObjectFramePKci
    //   SelectObjectStreamBuf::selectObjectTransferContent(SelectObjectFrame*, char const*, int);
    // 0x0036752c (72 B) _ZN21SelectObjectStreamBuf6xsputnEPKci
    //   SelectObjectStreamBuf::xsputn(char const*, int);
    // 0x0036802c (60 B) _ZN21SelectObjectStreamBufD1Ev
    //   SelectObjectStreamBuf::~SelectObjectStreamBuf();
    // 0x0036802c (60 B) _ZN21SelectObjectStreamBufD2Ev
    //   SelectObjectStreamBuf::~SelectObjectStreamBuf();
    // 0x00368068 (30 B) _ZN21SelectObjectStreamBufD0Ev
    //   SelectObjectStreamBuf::~SelectObjectStreamBuf();
};

#endif // REBREW_SCAFFOLD_SELECTOBJECTSTREAMBUF_H

#ifndef REBREW_SCAFFOLD_SELECTOBJECTSTREAMBUF_H
#define REBREW_SCAFFOLD_SELECTOBJECTSTREAMBUF_H

#include <iosfwd>
#include <stdint.h>
#include <streambuf>

// Forward-declared for selectObject* signatures below (.symtab
// _ZN21SelectObjectStreamBuf23selectObjectDepackFrameE...P17SelectObjectFrame);
// layout not recovered in this lab, pointer-only use here.
struct SelectObjectFrame;

namespace AlibabaCloud {
namespace OSS {
// Upstream third_party/aliyun-oss-cpp-sdk/sdk/src/utils/StreamBuf.h
// layout, spelled here (that header is not on this lab's include
// path): std::basic_streambuf<char> subobject +0x00..+0x1f (32B,
// Linaro 4.9.4 sizeof verified), then _Stream +0x20, _Sbuf +0x24
// (proxy sizeof 0x28 verified). Virtuals in upstream order give
// the 14-slot _ZTV below with xsputn as the derived override.
template <class _Elem, class _Traits>
class basic_streambuf_proxy : public std::basic_streambuf<_Elem, _Traits> {
public:
    virtual ~basic_streambuf_proxy();
protected:
    basic_streambuf_proxy(std::basic_iostream<_Elem, _Traits> &stream);
    virtual void imbue(const std::locale &);
    virtual std::basic_streambuf<_Elem, _Traits> *setbuf(_Elem *, std::streamsize);
    virtual typename _Traits::pos_type seekoff(typename _Traits::off_type, std::ios_base::seekdir, std::ios_base::openmode);
    virtual typename _Traits::pos_type seekpos(typename _Traits::pos_type, std::ios_base::openmode);
    virtual int sync();
    virtual std::streamsize showmanyc();
    virtual std::streamsize xsgetn(_Elem *, std::streamsize);
    virtual typename _Traits::int_type underflow();
    virtual typename _Traits::int_type uflow();
    virtual typename _Traits::int_type pbackfail(typename _Traits::int_type);
    virtual std::streamsize xsputn(const _Elem *, std::streamsize);
    virtual typename _Traits::int_type overflow(typename _Traits::int_type);
private:
    std::basic_iostream<_Elem, _Traits> *_Stream;   // +0x20 (proxy tail)
    std::basic_streambuf<_Elem, _Traits> *_Sbuf;    // +0x24 (proxy tail)
};
} // namespace OSS
} // namespace AlibabaCloud

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e424) & vtable (_ZTV @ 0x0069e350)
// _ZTI21SelectObjectStreamBuf @0x69e424 12B OBJECT WEAK .data.rel.ro
// sec22 (single-inheritance -> basic_streambuf_proxy<char,...> @+0x0);
// _ZTV21SelectObjectStreamBuf @0x69e350 64B OBJECT WEAK sec22 =
// 2 header words + 14 slots below (slot0/1 = D1/D0 @0x36802c/0x368068,
// slot12 = own xsputn @0x36752c, rest inherited proxy slots).
// Ctor _ZN21SelectObjectStreamBufC1ERSdi @0x3671bc (96B):
// SelectObjectStreamBuf(std::basic_iostream<char,...>&, int).
class SelectObjectStreamBuf : public AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> > {
public:
    // Derived layout (proxy ends +0x28): xsputn @0x36752c passes
    // this+0x28 as the SelectObjectFrame* arg to
    // selectObjectTransferContent @0x3673d0 and stores #0x18ac5
    // at this+0x15c on error; ctor @0x3671bc zero-stores
    // +0x15c/+0x154, stores flag arg at +0x2c and zeros
    // +0x30/+0x34/+0x38 (all inside the +0x28 frame storage);
    // LastStatus @0x36721c returns ldr [this+0x15c]. Frame type
    // layout is not recovered here, so +0x28..+0x15b stays one
    // opaque storage member sized to the evidenced end offset.
    uint8_t field_0x28[0x15c - 0x28]; // +0x28..+0x15b (frame storage)
    int m_status;                      // +0x15c (LastStatus return)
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

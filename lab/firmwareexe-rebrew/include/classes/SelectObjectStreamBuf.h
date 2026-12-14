#ifndef REBREW_SCAFFOLD_SELECTOBJECTSTREAMBUF_H
#define REBREW_SCAFFOLD_SELECTOBJECTSTREAMBUF_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x0069e424) & vtable (_ZTV @ 0x0069e350)
class SelectObjectStreamBuf : public AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> > /* +0x0 */ {
public:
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

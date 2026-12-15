#ifndef REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_HTTPLIB_CONTENTREADER_CONST_4_H
#define REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_HTTPLIB_CONTENTREADER_CONST_4_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003c64a8, 8B OBJECT LOCAL
// sec15 .rodata: _ZTIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS0_8ResponseERKNS0_13ContentReaderEE2_)
// & vtable (_ZTV @ 0x00000000, none in .symtab for this lambda;
// classes-rtti.json vtable_va=0/vtable_size=0, rtti_va=3957928 =
// 0x3c64a8). GNU lambda closure types are non-polymorphic
// per-lambda types with no vtable, only _ZTI/_ZTS. Former scaffold
// emitted the demangled closure name as a class name, which does
// not parse (stray '#'/'::'/'()'). The closure is only describable
// inside OrcaServer::doOrcaServer(); no declaration is emitted
// here (cf. sibling #5/#11 headers).
#include <string>

namespace httplib {
class Request;
class Response;
class ContentReader;
} // namespace httplib

// Forward declaration only: the canonical OrcaServer class
// (include/classes/OrcaServer.h; TU orca_server.cpp) declares
// no doOrcaServer() member (bodies unmatched elsewhere), so
// defining a stub class here collided with that header. The
// closure is described by the record-only tag struct below.
class OrcaServer;
// Closure type #4 for doOrcaServer() (by order of appearance:
// #1 Response&, #2 Response&+errmsg&, #3 Response&, #4
// Response&+ContentReader&). No captures: _ZTI @0x3c64a8 is a
// plain __si_class_type_info w/o base; sibling lambda#2 binding
// (this+Request*/Response* only) confirms captureless shape.
struct OrcaServer_doOrcaServer_lambda_httplib_Request_const_httplib_Response_httplib_ContentReader_const_4_tag {
public:
    // Captureless lambda#4 closure (operator()(Request const&,
    // Response&, ContentReader const&) const; _Function_handler
    // _M_invoke @0x001f25f8 and _Base_manager _M_manager @0x001e7b98
    // in .symtab (_ZZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS0_8ResponseERKNS0_13ContentReaderEE2_*
    // closure symbols; body binding is firstparty-matching lane).
    void operator()(const httplib::Request &, httplib::Response &,
                    const httplib::ContentReader &) const;
};

#endif // REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_HTTPLIB_CONTENTREADER_CONST_4_H

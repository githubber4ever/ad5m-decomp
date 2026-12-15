#ifndef REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_2_H
#define REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_2_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003c6498) & vtable (_ZTV @ 0x00000000)
// _ZTIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS0_8ResponseEE0_
// @0x3c6498 (8B OBJECT LOCAL .rodata): {vtable-for-__class_type_info
// @0x6a1360 (word +8 of _ZTVN10__cxxabiv117__class_type_infoE
// @0x6a1358 44B .bss; objdump word @0x3c6498 == 0x006a1360, not the
// __si_class_type_info vtable @0x6a1508), _ZTSZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS0_8ResponseEE0_
// @0x3c70c8 (73B OBJECT LOCAL .rodata, "*ZN10OrcaServer12doOrcaServer...")}. No _ZTV* symbol exists for this
// lambda (0x0 above is correct): GNU lambda closures are non-polymorphic
// per-lambda types with no vtable, only _ZTI/_ZTS (cf. #1 EE_ @0x3c6490,
// #3 EE3_ @0x3c64b0; EE0_ here is the first closure, demangled #1).
// "Response&" (EE0_) vs the EE2_ ContentReader overload
// are distinct lambdas; this _2 file is the EE0_ one per classes-rtti.json.
// Spelled as a valid named tag struct (GNU lambda closure types have
// no source-level name; EE0_ above is the mangled discriminator).
// Siblings #1/#5/#7/#8/#9/#11 use *_tag names (lambdaN_tag) and
// carry no capture member; this file's former non-_tag name
// collided with the filename-derived scaffold name and implied a
// declarable closure type. No TU odr-uses this tag (grep-verified
// 2026-12-15), so renaming cannot break a TU.
// Captures: none evidenced. Sibling lambda closures in this family
// (#1/#3/#5..) carry no _M_parent/capture member in their canonical
// headers either, and no .symtab body accesses a capture slot for
// this EE0_ lambda (its operator() is the httplib handler registered
// on `this`, cf. OrcaServer::doOrcaServer). Keep the closure empty
// (sizeof 1, GNU lambda minimum) rather than inventing a capture.
// Attribution: this closure is first-party FlashForge code
// (OrcaServer::doOrcaServer body), not cpp-httplib LIBRARY;
// httplib::Request/Response are reference parameters only. Its
// std::function glue is LIBRARY territory -- register only via
// `rebrew match-lib` in the toml lane, never retag this closure
// FUNCTION/LIBRARY here. Cf. sibling #3/#7 headers.
struct OrcaServer_doOrcaServer_lambda_httplib_Request_const_httplib_Response_2_tag {
public:
};

#endif // REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_2_H

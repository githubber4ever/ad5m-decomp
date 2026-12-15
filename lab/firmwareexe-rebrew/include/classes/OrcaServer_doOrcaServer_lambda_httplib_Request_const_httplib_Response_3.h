#ifndef REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_3_H
#define REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_3_H

// Auto-scaffolded from ELF RTTI (_ZTI @ 0x003c64b0, 8B OBJECT LOCAL sec15
// _ZTIZN10OrcaServer12doOrcaServerEvEUlRKN7httplib7RequestERNS0_8ResponseEE3_)
// & vtable (_ZTV @ 0x00000000; _ZTVZ...EE3_ absent in .symtab)
// Prior _ZTI @ 0x003c64a0 is lambda #1's typeinfo, not #3.
// Lambda closure OrcaServer::doOrcaServer()::{lambda(httplib::Request
// const&, httplib::Response&)#3} is not a declarable class name; the
// importer (emit_class_headers) skips such closures, so no class body
// is emitted here. RTTI/vtable evidence stays in the JSON catalog.
// nm -S (firmwareExe, re-verified this run): _ZTIZN10OrcaServer12do-
// OrcaServerEvEUlRKN7httplib7RequestERNS0_8ResponseEE3_ @0x003c64b0
// 8B OBJECT local sec15 (.rodata, 8B not 12B: lambda closure has no
// base-class slot), _ZTS...EE3_ @0x003c71c0 73B OBJECT local sec15
// (0x49). No _ZTV...EE3_ symbol in .symtab (vtable for the
// std::function manager only:
// _ZNSt14_Function_base13_Base_managerI...EE3_E10_M_manager
// @0x001e7bd8, local t). Capture layout is not recovered here:
// no .symtab field evidence and no src/ TU odr-uses this closure
// type, so inventing capture members would be guessing. Do not
// emit a declarable class body.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): this lambda #3 closure's
// std::function glue (manager @0x001e7bd8, local t) is cpp-httplib/std::function LIBRARY
// instantiation territory (cf. sibling headers: @0x1e79f0 78B LIBRARY, never FUNCTION;
// register only via `rebrew match-lib` in toml-owning lane). OrcaServer::doOrcaServer itself
// stays first-party FUNCTION in its own TU; no body is anchored from this header.

#endif // REBREW_SCAFFOLD_ORCASERVER_DOORCASERVER_LAMBDA_HTTPLIB_REQUEST_CONST_HTTPLIB_RESPONSE_3_H

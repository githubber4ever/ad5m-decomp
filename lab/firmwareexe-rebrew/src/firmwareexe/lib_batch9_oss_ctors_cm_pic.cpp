// Consolidation re-verified 2026-12-15 (rebrew --no-promote per-file
// pass: 47 RELOC; tools/cpp_elf_import.py consolidate read-only plan
// for OssClientImpl.cc/OssClient.cc re-run same day, 0 conflicts):
// single PIC copy/move-ctor TU (47 anchored bodies, VA-ordered
// 0x002ea380-0x00352854, all VAs unique across src/firmwareexe).
// 46 toml rows bound here as LIBRARY/RELOC with one -O0
// -std=gnu++11 -fno-exceptions -fPIC cflags set; the 47th body
// (GetBucketStatResult @0x00317dc0) has a RELOC row with cflags only
// and no file=/kind=/symbol= yet (see Metadata lag note below) --
// no rebrew CLI sets LIBRARY+file for it without a toml-writing
// scope, so it stays anchored here and passes per-file test.
// No merge here: sibling lib_batch9_oss_ctors_cm.cpp is the non-PIC
// variant (out of scope this run) and PIC/non-PIC must stay
// separate; merging would mix flag families. Bodies stay put, no
// VA moved, no duplicate VA. STT_FILE for these ctors is
// OssClientImpl.cc/OssClient.cc (tus, re-verified 2026-12-15):
// folding this file into one ossclient*.cc target would need a
// per-VA `rebrew source rehome` plus moving every body to that
// (out-of-scope) target -- not done from this file alone.
// VA gap 0x002eb7c8..0x0031658c is other OSS TUs in .symtab, not a
// missing cluster in this PIC copy/move-ctor TU.
// STT_FILE sections inside this file (tus + consolidate plan
// re-run 2026-12-15, 0 conflicts): OssClient.cc bodies
// 0x002ea380..0x002eb7c8 (9), OssClientImpl.cc bodies
// 0x0031658c..0x0031ad70 (36), ResumableCopier.cc body
// 0x00333358 (1), HttpMessage.cc body 0x00352854 (1) -- banners
// below mark each boundary. Folding into ossclient.cc/
// ossclientimpl.cc/resumablecopier.cc/httpmessage.cc targets
// needs per-VA `rebrew source rehome` (never hand-edit toml)
// plus moving bodies to out-of-scope targets -- not done from
// this file alone. All 47 share one -O0 -fPIC cflags set
// (toml verification, incl. the unbound 0x00317dc0 row); never
// merge the non-PIC sibling or any -O2 TU here.
#include <stdint.h>
#include <stddef.h>
#include <utility>

// PIC copy/move-ctor layout stubs for AlibabaCloud::OSS (aliyun-oss-cpp-sdk).
// All 47 anchored bodies in this TU are third-party LIBRARY symbols
// (AlibabaCloud::OSS copy/move ctors), not first-party FlashForge code.
// Metadata lag: rebrew-functions.toml classifies 46 of the 47 rows as
// LIBRARY for this file; 0x00317dc0 (GetBucketStatResult move ctor,
// WEAK 92B in .symtab) has RELOC + cflags but no kind/file/symbol
// fields yet (verified 2026-12-14: toml block ["FIRMWAREEXE.0x00317dc0"] carries size/
// cflags/status only; `rebrew match-lib --source-dir <this TU>
// --dry-run` with the PIC cflags above RELOC-matches it, and
// `rebrew test --no-promote <this TU>` passes it, so the body below
// is byte-correct regardless). No rebrew CLI sets LIBRARY kind for a
// C++ VA that already has a RELOC row (`match-lib --apply` skips
// existing VAs, `source register` tags FUNCTION, `library
// bind-source` rejects non-C symbols); classify it via a future CLI
// run whose writable scope includes the toml. Body stays correct.
// _MC<N> = N-byte copyable member, _MM<N> = N-byte movable member,
// _VBaseC<N>/_VBaseM<N> = polymorphic base with N bytes payload after vptr.
// Field splits are
// sized so each ctor emits the stock memcpy/move sequence; do not rename
// or merge fields without re-verifying every ctor in this TU.
// Flags: -O0 -std=gnu++11 -fno-exceptions -fPIC (rebrew-functions.toml).
// Sibling lib_batch9_oss_ctors_cm.cpp is the non-PIC variant; keep PIC
// and non-PIC ctor TUs separate, do not merge.
// Canonical class hierarchy (ServiceRequest pure virtuals, OssRequest
// slots) lives in lib_batch9_oss_ctors_def_pic.cpp; this TU's _VBaseC/
// _VBaseM splits are codegen shims for the PIC copy/move ctors only and
// do not restate member names/types, so no field is renamed here
// without re-verifying every ctor below (offsets are evidence, names
// are not attested in .symtab for these members). Sizes pinned by
// static_assert below where the binary attests sizeof directly
// (ServiceRequest 48B via default-ctor str [this,#44] @0x2dd65e and
// HttpMessage 36B via shared_ptr @+28 @0x35288a; see per-class notes).
namespace AlibabaCloud {
namespace OSS {

template<size_t N> struct _MC { uint8_t d_[N]; _MC(); _MC(const _MC&); };
template<size_t N> struct _MM { uint8_t d_[N]; _MM(); _MM(const _MM&); _MM(_MM&&); };
template<size_t N> class _VBaseC { public: _VBaseC(); _VBaseC(const _VBaseC&); virtual ~_VBaseC(); private: uint8_t d_[N]; };
template<size_t N> class _VBaseM { public: _VBaseM(); _VBaseM(const _VBaseM&); _VBaseM(_VBaseM&&); virtual ~_VBaseM(); private: uint8_t d_[N]; };

class ServiceRequest {
public:
    ServiceRequest(const ServiceRequest&);
    virtual ~ServiceRequest();
private:
    uint32_t f0_;
    _MC<4> f1_;
    _MC<16> f2_;
    // TransferProgress @+28 (copy ctor @0x2ea358: std::function
    // 16B + word @+16) is 20B, so sizeof(ServiceRequest)==48 as in
    // lib_batch9_oss_ctors_def_pic.cpp (p0_[44] past vptr) and the
    // default ctor str [this,#44] @0x2dd65e; _MC<4> here sized it 32.
    // Copy-ctor call offset (+28) unchanged.
    _MC<20> f3_;
};
// ============================================================
// OssClient.cc (STT_FILE OssClient.cc, 9 bodies here:
// 0x002ea380..0x002eb7c8; target ossclient.cc needs per-VA
// rehome + body move -- out of scope, stay under this banner)
// ============================================================
static_assert(sizeof(ServiceRequest) == 48, "ServiceRequest sizeof pinned: default-ctor str [this,#44] @0x2dd65e");
// Vtable/typeinfo pins (.symtab, audit 2026-12-14): _ZTVN12AlibabaCloud3OSS14ServiceRequestE
// @0x3c0478, 28B sec15 (.rodata) WEAK = 2 hdr + D1/D0 + 3 pure slots; _ZTIN...14ServiceRequestE
// @0x3c02bc, 8B sec15 = __class_type_info (root, no base). _ZTV...10OssRequestE @0x69c738,
// 44B sec22 (.data.rel.ro) = 9 entries (D1/D0 + 7); its _ZTI @0x69c794, 12B, base=ServiceRequest.
// This TU's _VBaseC<> shims declare only ~_VBaseC, so they emit no vtable here (RELOC ctors only).
// ADDRESS: FIRMWAREEXE 0x002ea380
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequestC1ERKS1_
AlibabaCloud::OSS::ServiceRequest::ServiceRequest(const ServiceRequest& o) : f0_(o.f0_), f1_(o.f1_), f2_(o.f2_), f3_(o.f3_) {}

class OssRequest : public _VBaseC<44> {
public:
    OssRequest(const OssRequest&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x002ea3e8
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestC1ERKS1_
AlibabaCloud::OSS::OssRequest::OssRequest(const OssRequest& o) : _VBaseC<44>(o), f0_(o.f0_), f1_(o.f1_) {}

class OssBucketRequest : public _VBaseC<52> {
public:
    OssBucketRequest(const OssBucketRequest&);
private:
    // Stock base is OssRequest (56B: ServiceRequest 48B +
    // bucket@+48/key@+52 string ctors @0x2ea41a/@0x2ea42c in
    // OssRequest copy ctor @0x2ea3e8); this copy ctor @0x2ea444
    // only calls OssRequest copy ctor + sets vptr, no own members.
    // Former _VBaseC0 (4B) understated sizeof; body bytes unchanged.
};
static_assert(sizeof(AlibabaCloud::OSS::OssBucketRequest) == 56, "OssBucketRequest sizeof 56: OssRequest base @0x2ea45a");
// _ZTV...16OssBucketRequestE @0x69c708, 44B sec22 (9 entries); _ZTI @0x69c788, 12B,
// base _ZTIN...10OssRequestE (audit 2026-12-14). Same 44B/9-entry shape as OssRequest above.
// ADDRESS: FIRMWAREEXE 0x002ea444
// SYMBOL: _ZN12AlibabaCloud3OSS16OssBucketRequestC1ERKS1_
AlibabaCloud::OSS::OssBucketRequest::OssBucketRequest(const OssBucketRequest& o) : _VBaseC<52>(o) {}

class OssObjectRequest : public _VBaseC<52> {
public:
    OssObjectRequest(const OssObjectRequest&);
private:
    uint32_t f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x002ea5e8
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequestC1ERKS1_
AlibabaCloud::OSS::OssObjectRequest::OssObjectRequest(const OssObjectRequest& o) : _VBaseC<52>(o), f0_(o.f0_), f1_(o.f1_) {}

// _ZTV...16OssObjectRequestE @0x69c6d8, 44B sec22 (9 entries); _ZTI @0x69c77c, 12B,
// base _ZTIN...10OssRequestE (audit 2026-12-14). OssObjectRequest has own f0_/f1_ below.
// Same 44B/9-entry request shape: _ZTV...16PutObjectRequestE @0x69c5d0, 44B sec22;
// _ZTI @0x69c5fc, 12B, base _ZTIN...16OssObjectRequestE (classes-rtti.json, .symtab).
class PutObjectRequest : public _VBaseC<60> {
public:
    PutObjectRequest(const PutObjectRequest&);
private:
    _MC<8> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x002ea73c
// SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequestC1ERKS1_
AlibabaCloud::OSS::PutObjectRequest::PutObjectRequest(const PutObjectRequest& o) : _VBaseC<60>(o), f0_(o.f0_), f1_(o.f1_) {}

class ListObjectsResult : public _VBaseC<8> {
public:
    ListObjectsResult(ListObjectsResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<4> f3_;
    _MM<4> f4_;
    _MM<4> f5_;
    uint8_t f6_;
    uint32_t f7_;
    _MM<12> f8_;
    _MM<4> f9_;
};
// ADDRESS: FIRMWAREEXE 0x002eb38c
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultC1EOS1_
AlibabaCloud::OSS::ListObjectsResult::ListObjectsResult(ListObjectsResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)), f3_(static_cast<_MM<4>&&>(o.f3_)), f4_(static_cast<_MM<4>&&>(o.f4_)), f5_(static_cast<_MM<4>&&>(o.f5_)), f6_(o.f6_), f7_(o.f7_), f8_(static_cast<_MM<12>&&>(o.f8_)), f9_(static_cast<_MM<4>&&>(o.f9_)) {}

class OssObjectResult : public _VBaseC<8> {
public:
    OssObjectResult(const OssObjectResult&);
private:
    _MC<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x002eb4cc
// SYMBOL: _ZN12AlibabaCloud3OSS15OssObjectResultC1ERKS1_
AlibabaCloud::OSS::OssObjectResult::OssObjectResult(const OssObjectResult& o) : _VBaseC<8>(o), f0_(o.f0_) {}

class GetObjectResult : public _VBaseC<12> {
public:
    GetObjectResult(GetObjectResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<48> f2_;
    _MM<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x002eb548
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultC1EOS1_
AlibabaCloud::OSS::GetObjectResult::GetObjectResult(GetObjectResult&& o) : _VBaseC<12>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<48>&&>(o.f2_)), f3_(static_cast<_MM<4>&&>(o.f3_)) {}

class UploadPartCopyResult : public _VBaseC<12> {
public:
    UploadPartCopyResult(UploadPartCopyResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
};
// ADDRESS: FIRMWAREEXE 0x002eb7c8
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultC1EOS1_
AlibabaCloud::OSS::UploadPartCopyResult::UploadPartCopyResult(UploadPartCopyResult&& o) : _VBaseC<12>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)) {}

// ============================================================
// OssClientImpl.cc (STT_FILE OssClientImpl.cc, 36 bodies here:
// 0x0031658c..0x0031ad70; target ossclientimpl.cc needs per-VA
// rehome + body move -- out of scope, stay under this banner)
// ============================================================
// _ZTV...22MultiCopyObjectRequestE @0x69dc50, 44B sec22 (9 entries: D1/D0 + 7);
// _ZTI @0x69dc7c, 12B, base _ZTIN...23OssResumableBaseRequestE @0x69c770
// (classes-rtti.json: OssResumableBaseRequest -> OssRequest). _VBaseC<104>
// shim (108B incl. vptr) stands for that chain here, as for OssRequest above.
class MultiCopyObjectRequest : public _VBaseC<104> {
public:
    MultiCopyObjectRequest(const MultiCopyObjectRequest&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    _MC<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x0031658c
// SYMBOL: _ZN12AlibabaCloud3OSS22MultiCopyObjectRequestC1ERKS1_
AlibabaCloud::OSS::MultiCopyObjectRequest::MultiCopyObjectRequest(const MultiCopyObjectRequest& o) : _VBaseC<104>(o), f0_(o.f0_), f1_(o.f1_), f2_(o.f2_), f3_(o.f3_) {}

class ServiceResult {
public:
    ServiceResult(const ServiceResult&);
    virtual ~ServiceResult();
private:
    _MC<4> f0_;
    _MC<8> f1_;
    _MC<24> f2_;
    uint32_t f3_;
};
// sizeof 44 (vptr 4 + 4/8/24/4): canonical tail per
// lib_batch7_oss_sdk.cpp/lib_batch9_oss_ctors_def_pic.cpp
// (m_responseCode @+0x28, setResponseCode str [r3,#40] @0x315e18).
static_assert(sizeof(AlibabaCloud::OSS::ServiceResult) == 44, "ServiceResult sizeof 44: m_responseCode @+0x28 @0x315e18");
// _ZTVN12AlibabaCloud3OSS13ServiceResultE @0x69d9d0, 16B sec22 WEAK = D1/D0 only;
// _ZTI @0x69dc44, 8B sec22 WEAK = __class_type_info (root, no base) (.symtab, audit 2026-12-14).
// ADDRESS: FIRMWAREEXE 0x003168f0
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResultC1ERKS1_
AlibabaCloud::OSS::ServiceResult::ServiceResult(const ServiceResult& o) : f0_(o.f0_), f1_(o.f1_), f2_(o.f2_), f3_(o.f3_) {}

class ListBucketsResult : public _VBaseC<8> {
public:
    ListBucketsResult(ListBucketsResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    uint8_t f3_;
    uint32_t f4_;
    _MM<4> f5_;
};
// ADDRESS: FIRMWAREEXE 0x003172e8
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultC1EOS1_
AlibabaCloud::OSS::ListBucketsResult::ListBucketsResult(ListBucketsResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)), f3_(o.f3_), f4_(o.f4_), f5_(static_cast<_MM<4>&&>(o.f5_)) {}

class VoidResult : public _VBaseC<8> {
public:
    VoidResult(const VoidResult&);
private:
    // Stock base is OssResult (12B: vptr + parseDone@+4 +
    // requestId string@+8, copy ctor @0x2eb2f4); this copy ctor
    // @0x317534 only calls OssResult copy ctor + sets vptr, no own
    // members. Former _VBaseC0 (4B) understated sizeof.
};
static_assert(sizeof(AlibabaCloud::OSS::VoidResult) == 12, "VoidResult sizeof 12: OssResult base @0x31754a");
// OssResult chain (.symtab, audit 2026-12-14): _ZTV...9OssResultE @0x3c0498, 16B sec15
// WEAK (D1/D0 only); _ZTI...9OssResultE @0x3c02ec, 8B root. _ZTV...15OssObjectResultE
// @0x3c04a8, 16B WEAK; _ZTI...15OssObjectResultE @0x3c0314, 12B, base=OssResult.
// ADDRESS: FIRMWAREEXE 0x00317534
// SYMBOL: _ZN12AlibabaCloud3OSS10VoidResultC1ERKS1_
AlibabaCloud::OSS::VoidResult::VoidResult(const VoidResult& o) : _VBaseC<8>(o) {}

class GetBucketAclResult : public _VBaseC<8> {
public:
    GetBucketAclResult(GetBucketAclResult&&);
private:
    _MM<8> f0_;
    uint32_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x003175e0
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultC1EOS1_
AlibabaCloud::OSS::GetBucketAclResult::GetBucketAclResult(GetBucketAclResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<8>&&>(o.f0_)), f1_(o.f1_) {}

class GetBucketLocationResult : public _VBaseC<8> {
public:
    GetBucketLocationResult(GetBucketLocationResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x003176e8
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultC1EOS1_
AlibabaCloud::OSS::GetBucketLocationResult::GetBucketLocationResult(GetBucketLocationResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class GetBucketInfoResult : public _VBaseC<8> {
public:
    GetBucketInfoResult(GetBucketInfoResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<4> f3_;
    _MM<4> f4_;
    uint32_t f5_;
    uint32_t f6_;
    _MM<8> f7_;
    uint32_t f8_;
    _MM<4> f9_;
    uint32_t f10_;
    _MM<4> f11_;
    uint32_t f12_;
};
// ADDRESS: FIRMWAREEXE 0x003177e8
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketInfoResultC1EOS1_
AlibabaCloud::OSS::GetBucketInfoResult::GetBucketInfoResult(GetBucketInfoResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)), f3_(static_cast<_MM<4>&&>(o.f3_)), f4_(static_cast<_MM<4>&&>(o.f4_)), f5_(o.f5_), f6_(o.f6_), f7_(static_cast<_MM<8>&&>(o.f7_)), f8_(o.f8_), f9_(static_cast<_MM<4>&&>(o.f9_)), f10_(o.f10_), f11_(static_cast<_MM<4>&&>(o.f11_)), f12_(o.f12_) {}

class GetBucketLoggingResult : public _VBaseC<8> {
public:
    GetBucketLoggingResult(GetBucketLoggingResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00317990
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultC1EOS1_
AlibabaCloud::OSS::GetBucketLoggingResult::GetBucketLoggingResult(GetBucketLoggingResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)) {}

class GetBucketWebsiteResult : public _VBaseC<8> {
public:
    GetBucketWebsiteResult(GetBucketWebsiteResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00317aa4
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultC1EOS1_
AlibabaCloud::OSS::GetBucketWebsiteResult::GetBucketWebsiteResult(GetBucketWebsiteResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)) {}

class GetBucketRefererResult : public _VBaseC<8> {
public:
    GetBucketRefererResult(GetBucketRefererResult&&);
private:
    _MM<12> f0_;
    uint8_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x00317bb8
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultC1EOS1_
AlibabaCloud::OSS::GetBucketRefererResult::GetBucketRefererResult(GetBucketRefererResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<12>&&>(o.f0_)), f1_(o.f1_) {}

class GetBucketLifecycleResult : public _VBaseC<8> {
public:
    GetBucketLifecycleResult(GetBucketLifecycleResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00317cc0
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultC1EOS1_
AlibabaCloud::OSS::GetBucketLifecycleResult::GetBucketLifecycleResult(GetBucketLifecycleResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class GetBucketStatResult : public _VBaseC<8> {
public:
    GetBucketStatResult(GetBucketStatResult&&);
private:
    // Stock move @0x317dc0: ldrd/strd pairs at +0x10/+0x18/+0x20
    // (3 uint64_t words past the 12B _VBaseC<8> OssResult base,
    // 4B alignment pad at +0x0c..+0x0f). Layout-only pin below;
    // no field rename (upstream names live in outcome TU).
    uint64_t f0_;
    uint64_t f1_;
    uint64_t f2_;
};
// Pin via sizeof: _VBaseC<8> 12B + 4B align pad + 3x8B = 40B.
static_assert(sizeof(AlibabaCloud::OSS::GetBucketStatResult) == 40, "GetBucketStatResult sizeof 40: ldrd @+0x10/+0x18/+0x20 @0x317de6");
// ADDRESS: FIRMWAREEXE 0x00317dc0
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketStatResultC1EOS1_
AlibabaCloud::OSS::GetBucketStatResult::GetBucketStatResult(GetBucketStatResult&& o) : _VBaseC<8>(o), f0_(o.f0_), f1_(o.f1_), f2_(o.f2_) {}

class GetBucketCorsResult : public _VBaseC<8> {
public:
    GetBucketCorsResult(GetBucketCorsResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00317ed4
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultC1EOS1_
AlibabaCloud::OSS::GetBucketCorsResult::GetBucketCorsResult(GetBucketCorsResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class GetBucketPolicyResult : public _VBaseC<8> {
public:
    GetBucketPolicyResult(GetBucketPolicyResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x003180d0
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultC1EOS1_
AlibabaCloud::OSS::GetBucketPolicyResult::GetBucketPolicyResult(GetBucketPolicyResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class GetBucketPaymentResult : public _VBaseC<8> {
public:
    GetBucketPaymentResult(GetBucketPaymentResult&&);
private:
    uint32_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x003181d0
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultC1EOS1_
AlibabaCloud::OSS::GetBucketPaymentResult::GetBucketPaymentResult(GetBucketPaymentResult&& o) : _VBaseC<8>(o), f0_(o.f0_) {}

class GetBucketEncryptionResult : public _VBaseC<8> {
public:
    GetBucketEncryptionResult(GetBucketEncryptionResult&&);
private:
    uint32_t f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x003182c8
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultC1EOS1_
AlibabaCloud::OSS::GetBucketEncryptionResult::GetBucketEncryptionResult(GetBucketEncryptionResult&& o) : _VBaseC<8>(o), f0_(o.f0_), f1_(static_cast<_MM<4>&&>(o.f1_)) {}

class GetBucketTaggingResult : public _VBaseC<8> {
public:
    GetBucketTaggingResult(GetBucketTaggingResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x0031840c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultC1EOS1_
AlibabaCloud::OSS::GetBucketTaggingResult::GetBucketTaggingResult(GetBucketTaggingResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class GetBucketVersioningResult : public _VBaseC<8> {
public:
    GetBucketVersioningResult(GetBucketVersioningResult&&);
private:
    uint32_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318720
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultC1EOS1_
AlibabaCloud::OSS::GetBucketVersioningResult::GetBucketVersioningResult(GetBucketVersioningResult&& o) : _VBaseC<8>(o), f0_(o.f0_) {}

class GetBucketInventoryConfigurationResult : public _VBaseC<8> {
public:
    GetBucketInventoryConfigurationResult(GetBucketInventoryConfigurationResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318990
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultC1EOS1_
AlibabaCloud::OSS::GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult(GetBucketInventoryConfigurationResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class InitiateBucketWormResult : public _VBaseC<8> {
public:
    InitiateBucketWormResult(InitiateBucketWormResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318bac
// SYMBOL: _ZN12AlibabaCloud3OSS24InitiateBucketWormResultC1EOS1_
AlibabaCloud::OSS::InitiateBucketWormResult::InitiateBucketWormResult(InitiateBucketWormResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class GetBucketWormResult : public _VBaseC<8> {
public:
    GetBucketWormResult(GetBucketWormResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    uint32_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x00318c74
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultC1EOS1_
AlibabaCloud::OSS::GetBucketWormResult::GetBucketWormResult(GetBucketWormResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)), f3_(o.f3_) {}

class DeleteObjectResult : public _VBaseC<12> {
public:
    DeleteObjectResult(DeleteObjectResult&&);
private:
    uint8_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x003192cc
// SYMBOL: _ZN12AlibabaCloud3OSS18DeleteObjectResultC1EOS1_
AlibabaCloud::OSS::DeleteObjectResult::DeleteObjectResult(DeleteObjectResult&& o) : _VBaseC<12>(o), f0_(o.f0_) {}

class GetObjectAclResult : public _VBaseC<12> {
public:
    GetObjectAclResult(GetObjectAclResult&&);
private:
    _MM<8> f0_;
    uint32_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x0031961c
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultC1EOS1_
AlibabaCloud::OSS::GetObjectAclResult::GetObjectAclResult(GetObjectAclResult&& o) : _VBaseC<12>(o), f0_(static_cast<_MM<8>&&>(o.f0_)), f1_(o.f1_) {}

class CopyObjectResult : public _VBaseC<12> {
public:
    CopyObjectResult(CopyObjectResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
};
// ADDRESS: FIRMWAREEXE 0x0031982c
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultC1EOS1_
AlibabaCloud::OSS::CopyObjectResult::CopyObjectResult(CopyObjectResult&& o) : _VBaseC<12>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)) {}

class GetSymlinkResult : public _VBaseC<12> {
public:
    GetSymlinkResult(GetSymlinkResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00319918
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultC1EOS1_
AlibabaCloud::OSS::GetSymlinkResult::GetSymlinkResult(GetSymlinkResult&& o) : _VBaseC<12>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)) {}

class RestoreObjectResult : public _VBaseC<12> {
public:
    RestoreObjectResult(RestoreObjectResult&&);
private:
    // Stock base is OssObjectResult (16B: OssResult 12B +
    // versionId@+12, copy ctor @0x2eb4cc); this move ctor
    // @0x3199f4 only calls OssObjectResult copy ctor + sets vptr,
    // no own members. Former _VBaseC0 (4B) understated sizeof.
};
static_assert(sizeof(AlibabaCloud::OSS::RestoreObjectResult) == 16, "RestoreObjectResult sizeof 16: OssObjectResult base @0x319a0a");
// ADDRESS: FIRMWAREEXE 0x003199f4
// SYMBOL: _ZN12AlibabaCloud3OSS19RestoreObjectResultC1EOS1_
AlibabaCloud::OSS::RestoreObjectResult::RestoreObjectResult(RestoreObjectResult&& o) : _VBaseC<12>(o) {}

class CreateSymlinkResult : public _VBaseC<12> {
public:
    CreateSymlinkResult(CreateSymlinkResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00319aac
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultC1EOS1_
AlibabaCloud::OSS::CreateSymlinkResult::CreateSymlinkResult(CreateSymlinkResult&& o) : _VBaseC<12>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class SetObjectAclResult : public _VBaseC<12> {
public:
    SetObjectAclResult(SetObjectAclResult&&);
private:
    // Stock base OssObjectResult 16B (see RestoreObjectResult);
    // move ctor @0x319b74 only calls its copy ctor + sets vptr.
};
static_assert(sizeof(AlibabaCloud::OSS::SetObjectAclResult) == 16, "SetObjectAclResult sizeof 16: OssObjectResult base @0x319b8a");
// ADDRESS: FIRMWAREEXE 0x00319b74
// SYMBOL: _ZN12AlibabaCloud3OSS18SetObjectAclResultC1EOS1_
AlibabaCloud::OSS::SetObjectAclResult::SetObjectAclResult(SetObjectAclResult&& o) : _VBaseC<12>(o) {}

class SetObjectTaggingResult : public _VBaseC<12> {
public:
    SetObjectTaggingResult(SetObjectTaggingResult&&);
private:
    // Stock base OssObjectResult 16B (see RestoreObjectResult);
    // move ctor @0x319da4 only calls its copy ctor + sets vptr.
};
static_assert(sizeof(AlibabaCloud::OSS::SetObjectTaggingResult) == 16, "SetObjectTaggingResult sizeof 16: OssObjectResult base @0x319dba");
// ADDRESS: FIRMWAREEXE 0x00319da4
// SYMBOL: _ZN12AlibabaCloud3OSS22SetObjectTaggingResultC1EOS1_
AlibabaCloud::OSS::SetObjectTaggingResult::SetObjectTaggingResult(SetObjectTaggingResult&& o) : _VBaseC<12>(o) {}

class DeleteObjectTaggingResult : public _VBaseC<12> {
public:
    DeleteObjectTaggingResult(DeleteObjectTaggingResult&&);
private:
    // Stock base OssObjectResult 16B (see RestoreObjectResult);
    // move ctor @0x319e5c only calls its copy ctor + sets vptr.
};
static_assert(sizeof(AlibabaCloud::OSS::DeleteObjectTaggingResult) == 16, "DeleteObjectTaggingResult sizeof 16: OssObjectResult base @0x319e72");
// ADDRESS: FIRMWAREEXE 0x00319e5c
// SYMBOL: _ZN12AlibabaCloud3OSS25DeleteObjectTaggingResultC1EOS1_
AlibabaCloud::OSS::DeleteObjectTaggingResult::DeleteObjectTaggingResult(DeleteObjectTaggingResult&& o) : _VBaseC<12>(o) {}

class GetObjectTaggingResult : public _VBaseC<12> {
public:
    GetObjectTaggingResult(GetObjectTaggingResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00319f14
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultC1EOS1_
AlibabaCloud::OSS::GetObjectTaggingResult::GetObjectTaggingResult(GetObjectTaggingResult&& o) : _VBaseC<12>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class InitiateMultipartUploadResult : public _VBaseC<8> {
public:
    InitiateMultipartUploadResult(InitiateMultipartUploadResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x0031a0c0
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultC1EOS1_
AlibabaCloud::OSS::InitiateMultipartUploadResult::InitiateMultipartUploadResult(InitiateMultipartUploadResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)), f3_(static_cast<_MM<4>&&>(o.f3_)) {}

class PutLiveChannelResult : public _VBaseC<8> {
public:
    PutLiveChannelResult(PutLiveChannelResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x0031a780
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultC1EOS1_
AlibabaCloud::OSS::PutLiveChannelResult::PutLiveChannelResult(PutLiveChannelResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)) {}

class GetVodPlaylistResult : public _VBaseC<8> {
public:
    GetVodPlaylistResult(GetVodPlaylistResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x0031a8e4
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultC1EOS1_
AlibabaCloud::OSS::GetVodPlaylistResult::GetVodPlaylistResult(GetVodPlaylistResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class GetLiveChannelHistoryResult : public _VBaseC<8> {
public:
    GetLiveChannelHistoryResult(GetLiveChannelHistoryResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x0031ac70
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultC1EOS1_
AlibabaCloud::OSS::GetLiveChannelHistoryResult::GetLiveChannelHistoryResult(GetLiveChannelHistoryResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)) {}

class ListLiveChannelResult : public _VBaseC<8> {
public:
    ListLiveChannelResult(ListLiveChannelResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<12> f3_;
    uint32_t f4_;
    uint8_t f5_;
};
// ADDRESS: FIRMWAREEXE 0x0031ad70
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultC1EOS1_
AlibabaCloud::OSS::ListLiveChannelResult::ListLiveChannelResult(ListLiveChannelResult&& o) : _VBaseC<8>(o), f0_(static_cast<_MM<4>&&>(o.f0_)), f1_(static_cast<_MM<4>&&>(o.f1_)), f2_(static_cast<_MM<4>&&>(o.f2_)), f3_(static_cast<_MM<12>&&>(o.f3_)), f4_(o.f4_), f5_(o.f5_) {}

// ============================================================
// ResumableCopier.cc (STT_FILE ResumableCopier.cc, 1 body here:
// 0x00333358 HeadObjectRequest; target resumablecopier.cc needs
// per-VA rehome + body move -- out of scope)
// ============================================================

class HeadObjectRequest : public _VBaseC<60> {
public:
    HeadObjectRequest(const HeadObjectRequest&);
private:
    // No own members: stock base is OssObjectRequest (64B:
    // OssRequest 56B + word@+56 + string@+60, copy ctor
    // @0x2ea5e8); copy ctor @0x333358 only calls its copy ctor +
    // sets vptr. Former _VBaseC0 (4B) understated sizeof.
};
static_assert(sizeof(AlibabaCloud::OSS::HeadObjectRequest) == 64, "HeadObjectRequest sizeof 64: OssObjectRequest base @0x33336e");
// _ZTV...17HeadObjectRequestE @0x69cba0, 44B sec22 WEAK (9 entries);
// _ZTI @0x69cd0c, 12B sec22 WEAK, base _ZTIN...16OssObjectRequestE (.symtab).
// Shim emits no vtable here (copy ctor only, as for OssRequest above).
// ADDRESS: FIRMWAREEXE 0x00333358
// SYMBOL: _ZN12AlibabaCloud3OSS17HeadObjectRequestC1ERKS1_
AlibabaCloud::OSS::HeadObjectRequest::HeadObjectRequest(const HeadObjectRequest& o) : _VBaseC<60>(o) {}

// ============================================================
// HttpMessage.cc (STT_FILE HttpMessage.cc, 1 body here:
// 0x00352854 HttpMessage copy ctor; target httpmessage.cc
// needs per-VA rehome + body move -- out of scope)
// ============================================================

class HttpMessage {
public:
    HttpMessage(const HttpMessage&);
    virtual ~HttpMessage();
private:
    _MC<24> f0_;
    // std::shared_ptr<std::string> @+28 (copy ctor @0x35288a,
    // default ctor @0x35283e) is 8B (cf. ServiceResult shared_ptr
    // @+8 with map @+16), so sizeof(HttpMessage)==36; _MC<4> here
    // sized it 32. Copy-ctor call offset (+28) unchanged.
    _MC<8> f1_;
};
static_assert(sizeof(HttpMessage) == 36, "HttpMessage sizeof pinned: shared_ptr @+28 @0x35288a");
// ADDRESS: FIRMWAREEXE 0x00352854
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessageC1ERKS1_
AlibabaCloud::OSS::HttpMessage::HttpMessage(const HttpMessage& o) : f0_(o.f0_), f1_(o.f1_) {}

} // namespace OSS
} // namespace AlibabaCloud

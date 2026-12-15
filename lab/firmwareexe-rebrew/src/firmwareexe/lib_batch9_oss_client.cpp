// LIBRARY aliyun-oss-cpp-sdk (master, AlibabaCloud::OSS::OssClient):
// all 131 rows bound to this file in rebrew-functions.toml are
// kind="LIBRARY" (note "aliyun-oss-cpp-sdk (master)"), -O0
// -std=gnu++11 -fno-exceptions; third-party code, not first-party
// FlashForge FUNCTION (cf. oss_sdk.cpp/lib_batch7_oss_sdk.cpp headers).
// TU layout (consolidation anchor): OssClient library TU, 131 rows
// VA-ordered 0x002de1fc..0x002e161c (all RELOC); keep whole. Stock
// TU starts earlier (ctors/dtor @0x002de04c..0x002de1dc are sourceless
// match-lib LIBRARY rows, no file binding) and interleaved Async
// lambda bodies (e.g. @0x002e01e4) are likewise sourceless LIBRARY
// rows, so the 131 bound VAs are ordered but not gap-free.
// Six further anchors in this TU have no toml rows yet (cf.
// print_ui.cpp 0x0013b0bc stale row): GetObject(shared_ptr)
// @0x002df3e1 (.symtab, Thumb bit set; 138B), GetObject(file)
// @0x002df4e1 (138B), GeneratePresignedUrl x3 @0x002dfc95 (60B) /
// @0x002dfcd1 (76B) / @0x002dfd1d (76B, sizes from firmwareExe
// .symtab), and GetObjectByUrl(url,file) @0x002dfe4d (134B) -- upstream
// OssClient.cc bodies, -O0 flags above. `rebrew source register
// --dry-run` on this file reports 137 functions (131 bound + 6
// unbound); binding the 6 needs a metadata write to
// rebrew-functions.toml, outside this pass's scope.
// Verified 2026-12-14 via explicit --symbol/--va/--size test
// with the -O0 flags above: presigned x3 RELOC 100% (60/60,
// 76/76, 76/76); the three lambda parents NEAR_MATCHING
// (GetObject x2 135/138B, GetObjectByUrl 131/134B; sole diff =
// local std::function ctor BL offset bytes, no reloc there).
// Root cause of the lambda-parent diff: the std::function ctor
// instantiation is a local `t` symbol (assembler-resolved BL, no
// reloc), so its offset depends on TU layout. Appending
// -ffunction-sections to the -O0 flags puts each function in its
// own section, the BL gains a reloc, and all three parents match
// RELOC 100% (138/138, 138/138, 134/134) with the 131 bound rows
// unchanged RELOC; binding them under those cflags is a toml
// write for the metadata owner. The three parents below instead
// carry __attribute__((section(".text.oss_lambda_parent"))), so
// they also match RELOC 100% under the plain -O0 flags recorded
// for the 131 bound rows (138/138, 138/138, 134/134; 131/131 bound
// rows remain RELOC, re-verified 2026-12-14), letting the metadata
// owner bind all 137 under one cflags set.
// Re-verified 2026-12-14: `rebrew source register` on this file
// followed by explicit --symbol/--va/--size `rebrew test` with
// the -ffunction-sections flags above promotes all 6 to RELOC
// (60/60, 76/76, 76/76, 138/138 x2, 134/134) with the 131 bound
// rows unchanged; until the metadata owner runs that, the toml
// rows stay unbound (no hand edit). Note the 131 bound rows do
// not need -ffunction-sections: they already match RELOC under
// the plain -O0 -std=gnu++11 -fno-exceptions flags recorded in
// their toml rows (verified 2026-12-14, file test with those
// cflags: 131/131 RELOC); only the 3 lambda parents above need
// the extra flag to turn the local std::function ctor BL into
// a reloc. Binding the 6 under mixed cflags within one TU is
// therefore a per-row toml write for the metadata owner, not
// a whole-file flag change.
// File-level `rebrew test <this .cpp>` without --cflags falls
// back to project -O2 (no -std=gnu++11) and fails to compile
// (std::shared_ptr/make_shared via <memory> needs gnu++11);
// use `rebrew test --all --no-promote` (131/131 RELOC bound
// here) or explicit --cflags/-va/--size/--symbol tests.
// Re-verified 2026-12-14 (LIBRARY attribution lane): file test
// with the -O0 -std=gnu++11 -fno-exceptions cflags above =
// 131/131 RELOC; the 6 unbound anchors have no toml rows yet
// (grep 0 hits for their VAs), so they stay unbound LIBRARY
// bodies in this TU until a metadata `match-lib --apply` /
// `source register` write binds them -- never hand-edit toml,
// never retag FUNCTION.
// Re-verified 2026-12-15 (LIBRARY lane, this TU): explicit
// --symbol/--va/--size test of all 6 under the plain -O0
// -std=gnu++11 -fno-exceptions flags (no -ffunction-sections;
// the section attribute above supplies the reloc) = RELOC
// 138/138, 138/138, 60/60, 76/76, 76/76, 134/134; file test
// then reports 137/137 RELOC. They remain unbound in this TU:
// a promoting `rebrew test` writes verification-only rows
// (no kind=/file=/note=, so status still counts them as
// first-party), and `library bind-source` refuses C++
// (.c-only), so binding them as kind="LIBRARY" still needs a
// metadata-owner write -- never hand-edit toml, never retag
// FUNCTION.
// Print initPrintStep/trim in print_ui.cpp stay bound to ff_batch10_ui_core.cpp pending rehome.
// Consolidation re-verified 2026-12-14 (rebrew test --all
// --no-promote: 131/131 RELOC bound here; the 6 further anchors
// below have no toml rows yet): single class-owned TU (stock
// STT_FILE OssClient.cc), bodies in strict VA order, no VA
// moved, no duplicate VA. Flags: -O0 -std=gnu++11
// -fno-exceptions for every row bound here; NOT merged with
// any -O2 Qt TU nor the -fPIC lib_batch9_oss_*_pic siblings.
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <fstream>
#include <functional>
#include <map>

namespace AlibabaCloud {
namespace OSS {

enum StorageClass { StorageClass_Default = 0 };
enum CannedAccessControlList { CannedAccessControlList_Default = 0 };
namespace Http { enum Method { Method_Default = 0 }; }
// Canonical ObjectMetaData (lib_batch9_oss_methods.cpp: C1
// @0x2d7dac two caseInsensitive maps, D1 @0x2d7dd0 destroys both;
// UserMetaData() @0x2da738 this+0x00, HttpMetaData() @0x2da654
// this+0x18; 48B). Completes the former incomplete decl used only
// by-value in PutObjectByUrlRequest/PutObjectRequest below.
struct caseInsensitiveLessClient {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseInsensitiveLessClient> HeaderCollectionClient;
class ObjectMetaData {
private:
    HeaderCollectionClient m_userMetaData; // +0x00 (24B)
    HeaderCollectionClient m_httpMetaData; // +0x18 (24B)
}; // 48B
class ServiceRequest;
class HttpResponse;
class HttpRequest;

struct DummyOutcome {
    uint32_t data_[4];
    ~DummyOutcome();
};

class AbortBucketWormRequest;
class AbortMultipartUploadRequest;
class AppendObjectRequest;
class CompleteBucketWormRequest;
class CompleteMultipartUploadRequest;
class CopyObjectRequest;
// Canonical OSS request hierarchy (lib_batch9_oss_methods.cpp
// ServiceRequest C1 @0x2dd5f0 / OssRequest C1 @0x2dc0c4 and
// lib_batch9_oss_dtors_pic.cpp TI bases): ServiceRequest 0x30
// (vptr+flags+path+factory+TransferProgress), OssRequest +0x30
// bucket_/key_ strings = 0x38, OssBucketRequest/OssObjectRequest
// (+0x38 payer/versionId) derive from it. The *Request classes
// below keep their former total sizes as derived tail pads on
// the evidenced base, so temporaries in this -O0 TU keep their
// stack slots; only the opaque 14/16-word pads become typed.
// Bases here are non-polymorphic size placeholders
// (dtors_pic/methods TUs own the stock vtables); do not add
// virtuals here without re-verifying every OssClient body.
typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;
// Canonical ServiceRequest span (lib_batch9_oss_methods.cpp:
// C1 @0x2dd5f0 vptr+0x00, flags+0x04, path string+0x08, factory
// function+0x0c (16B), TransferProgress+0x1c (20B) -> +0x30).
// This TU keeps the non-polymorphic 0x30 placeholder (dtors_pic/
// methods own the stock 28B vtable); typed sub-spans below are
// size-identical to the former srv_pad0_[12] words.
struct caseSensitiveLessClient {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseSensitiveLessClient> ParameterCollectionClient;
class ServiceRequest {
public:
    void setResponseStreamFactory(const IOStreamFactory &factory);
protected:
    void *m_vptrPlaceholder; // +0x00 (stock vptr; placeholder here)
    int m_flags;             // +0x04
    std::string m_path;      // +0x08
    IOStreamFactory m_responseStreamFactory; // +0x0c (16B -> +0x1c)
    uint8_t m_transferProgress[20]; // +0x1c..+0x2f (handler+userData)
};
typedef ServiceRequest ServiceRequestBase;
class OssRequestBase : public ServiceRequestBase {
protected:
    std::string m_bucket; // +0x30
    std::string m_key;    // +0x34
};
class OssBucketRequestBase : public OssRequestBase {
};
class OssObjectRequestBase : public OssRequestBase {
protected:
    uint32_t m_requestPayer; // +0x38
    std::string m_versionId; // +0x3c
};
class CreateBucketRequest : public OssBucketRequestBase {
public:
    CreateBucketRequest(std::string const&, StorageClass);
    CreateBucketRequest(std::string const&, StorageClass, CannedAccessControlList);
    ~CreateBucketRequest();
private:
    // Ctor @0x303400 (bucket base-call 0x2e9674): StorageClass arg
    // ->[this+0x38], acl arg ->[this+0x3c], 0->[this+0x40]. Rebased
    // on OssBucketRequestBase (dtors_pic OssBucketRequest base) with
    // the 3-word evidenced tail; former standalone 17-word pad was
    // 0x44 = 0x38 base span + this tail, total unchanged.
    StorageClass m_storageClass; // +0x38
    CannedAccessControlList m_acl; // +0x3c
    uint32_t m_reserved40; // +0x40 (ctor-zeroed tail word)
};
class CreateSelectObjectMetaRequest;
class CreateSymlinkRequest;
class DeleteBucketCorsRequest : public OssBucketRequestBase {
public:
    DeleteBucketCorsRequest(std::string const&);
    ~DeleteBucketCorsRequest();
};
class DeleteBucketEncryptionRequest;
class DeleteBucketInventoryConfigurationRequest;
class DeleteBucketLifecycleRequest : public OssBucketRequestBase {
public:
    DeleteBucketLifecycleRequest(std::string const&);
    ~DeleteBucketLifecycleRequest();
};
class DeleteBucketLoggingRequest : public OssBucketRequestBase {
public:
    DeleteBucketLoggingRequest(std::string const&);
    ~DeleteBucketLoggingRequest();
};
class DeleteBucketPolicyRequest;
class DeleteBucketQosInfoRequest;
class DeleteBucketRequest : public OssBucketRequestBase {
public:
    DeleteBucketRequest(std::string const&);
    ~DeleteBucketRequest();
};
class DeleteBucketTaggingRequest;
class DeleteBucketWebsiteRequest : public OssBucketRequestBase {
public:
    DeleteBucketWebsiteRequest(std::string const&);
    ~DeleteBucketWebsiteRequest();
};
class DeleteLiveChannelRequest;
class DeleteObjectRequest : public OssObjectRequestBase {
public:
    DeleteObjectRequest(std::string const&, std::string const&);
    ~DeleteObjectRequest();
};
class DeleteObjectTaggingRequest;
class DeleteObjectVersionsRequest;
class DeleteObjectsRequest;
class DownloadObjectRequest;
class ExtendBucketWormRequest;
class GeneratePresignedUrlRequest {
public:
    GeneratePresignedUrlRequest(std::string const&, std::string const&);
    GeneratePresignedUrlRequest(std::string const&, std::string const&, Http::Method);
    ~GeneratePresignedUrlRequest();
    void setExpires(int64_t expires);
private:
    // C1 @0x30ac44 (lib_batch9_oss_methods.cpp): bucket+0x00,
    // key+0x04, method+0x08, ObjectMetaData C1+0x0c (48B),
    // caseSensitive map C1+0x3c (24B) -> +0x54. Total unchanged.
    std::string m_bucket; // +0x00 (lib_batch9_oss_methods.cpp)
    std::string m_key;    // +0x04
    Http::Method m_method; // +0x08
    ObjectMetaData m_metaData; // +0x0c (48B)
    ParameterCollectionClient m_parameters; // +0x3c (24B -> +0x54)
};
class GenerateRTMPSignedUrlRequest;
class GetBucketAclRequest : public OssBucketRequestBase {
public:
    GetBucketAclRequest(std::string const&);
    ~GetBucketAclRequest();
};
class GetBucketCorsRequest : public OssBucketRequestBase {
public:
    GetBucketCorsRequest(std::string const&);
    ~GetBucketCorsRequest();
};
class GetBucketEncryptionRequest;
class GetBucketInfoRequest : public OssBucketRequestBase {
public:
    GetBucketInfoRequest(std::string const&);
    ~GetBucketInfoRequest();
};
class GetBucketInventoryConfigurationRequest;
class GetBucketLifecycleRequest : public OssBucketRequestBase {
public:
    GetBucketLifecycleRequest(std::string const&);
    ~GetBucketLifecycleRequest();
};
class GetBucketLocationRequest : public OssBucketRequestBase {
public:
    GetBucketLocationRequest(std::string const&);
    ~GetBucketLocationRequest();
};
class GetBucketLoggingRequest : public OssBucketRequestBase {
public:
    GetBucketLoggingRequest(std::string const&);
    ~GetBucketLoggingRequest();
};
class GetBucketPolicyRequest;
class GetBucketQosInfoRequest;
class GetBucketRefererRequest : public OssBucketRequestBase {
public:
    GetBucketRefererRequest(std::string const&);
    ~GetBucketRefererRequest();
};
class GetBucketRequestPaymentRequest;
class GetBucketStatRequest : public OssBucketRequestBase {
public:
    GetBucketStatRequest(std::string const&);
    ~GetBucketStatRequest();
};
class GetBucketStorageCapacityRequest : public OssBucketRequestBase {
public:
    GetBucketStorageCapacityRequest(std::string const&);
    ~GetBucketStorageCapacityRequest();
};
class GetBucketTaggingRequest;
class GetBucketVersioningRequest;
class GetBucketWebsiteRequest : public OssBucketRequestBase {
public:
    GetBucketWebsiteRequest(std::string const&);
    ~GetBucketWebsiteRequest();
};
class GetBucketWormRequest;
class GetLiveChannelHistoryRequest;
class GetLiveChannelInfoRequest;
class GetLiveChannelStatRequest;
class GetObjectAclRequest;
class GetObjectByUrlRequest : public ServiceRequestBase {
public:
    GetObjectByUrlRequest(std::string const&);
    ~GetObjectByUrlRequest();
private:
    // Sole string ctor arg: url_ at +0x30 (lib_batch9_oss_dtors_pic.cpp
    // D1 @0x2f1f60). Total unchanged (0x30 base + 12 words).
    std::string m_url; // +0x30
    uint32_t m_reserved34[11]; // +0x34..+0x5f
};
class GetObjectMetaRequest : public OssObjectRequestBase {
public:
    GetObjectMetaRequest(std::string const&, std::string const&);
    ~GetObjectMetaRequest();
};
class alignas(8) GetObjectRequest : public OssObjectRequestBase {
public:
    GetObjectRequest(std::string const&, std::string const&);
    ~GetObjectRequest();
private:
    // Ctor @0x307dec (OssObjectRequest base-call 0x2d7cc4): strb
    // 0->[this+0x50]; string ctors +0x54/+0x58; vector<string>
    // default ctors +0x5c/+0x68 (0x27571c); string copy ctor
    // +0x74 (PLT 0x2e8ac, 4th-arg string); map<string,string>
    // default ctor +0x78 (0x29be89, 24B); strd 0->[this+0x90]
    // (trafficLimit u64); strb 0->[this+0x98]; string ctor +0x9c.
    // D1 @0x2f1d80 confirms: string dtors at +0x9c/+0x74/+0x58/
    // +0x54, vector dtors at +0x68/+0x5c (0x608f5), map dtor at
    // +0x78 (0x299bb1). Typed size-identically to former 24w pad.
    // Names per dtors_pic/lib_batch7 upstream spelling and the
    // binary setters above (matching/nonmatching ETag vectors,
    // process_ string).
    int64_t m_rangeStart; // +0x40 (range_[0])
    int64_t m_rangeEnd;   // +0x48 (range_[1])
    bool m_hasRange;      // +0x50
    uint8_t m_reserved51[3];
    std::string m_modifiedSince; // +0x54
    std::string m_unmodifiedSince; // +0x58
    std::vector<std::string> m_matchingETags; // +0x5c (setMatchingETagConstraints @0x308021)
    std::vector<std::string> m_nonmatchingETags; // +0x68 (setNonmatchingETagConstraints @0x308059)
    std::string m_process; // +0x74 (setProcess @0x308090 stores +0x74)
    std::map<std::string, std::string> m_responseHeaderParameters; // +0x78 (24B)
    uint64_t m_trafficLimit; // +0x90 (strd-zeroed in ctor)
    bool m_rangeIsStandardMode; // +0x98
    uint8_t m_reserved99[3];
    std::string m_userAgent; // +0x9c
};
class GetObjectTaggingRequest;
class GetSymlinkRequest;
class GetUserQosInfoRequest;
class GetVodPlaylistRequest;
class HeadObjectRequest : public OssObjectRequestBase {
public:
    HeadObjectRequest(std::string const&, std::string const&);
    ~HeadObjectRequest();
};
class InitiateBucketWormRequest;
class InitiateMultipartUploadRequest;
class ListBucketInventoryConfigurationsRequest;
class ListBucketsRequest : public OssRequestBase {
public:
    ListBucketsRequest();
    ~ListBucketsRequest();
private:
    // Upstream ListBucketsRequest.h (dtors_pic D1 @0x2f1538):
    // prefix_ +0x38, marker_ +0x40 (each string+4B int/bool span),
    // tag_ Tag{key_,value_} +0x50. Total unchanged (0x38 + 9 words).
    // Flags/maxKeys proven by C1Esi @0x303075 (strb 1 @+0x3c/+0x44,
    // str arg3.tf ->[+0x48], strb 1 @+0x4c, strb 0 @+0x58) and
    // specialParameters @0x3030f5 ("prefix" gated on +0x3c reading
    // +0x38, "marker" on +0x44/+0x40, "max-keys" on +0x4c reading
    // +0x48, "tag-key" on +0x58/+0x50).
    std::string m_prefix; // +0x38
    bool m_prefixSet; // +0x3c
    uint8_t m_reserved3d[3];
    std::string m_marker; // +0x40
    bool m_markerSet; // +0x44
    uint8_t m_reserved45[3];
    int m_maxKeys; // +0x48
    bool m_maxKeysSet; // +0x4c
    uint8_t m_reserved4d[3];
    std::string m_tagKey; // +0x50 (Tag key_)
    std::string m_tagValue; // +0x54 (Tag value_)
    bool m_tagSet; // +0x58
};
class ListLiveChannelRequest;
class ListMultipartUploadsRequest;
class ListObjectVersionsRequest : public OssBucketRequestBase {
public:
    ListObjectVersionsRequest(std::string const&);
    ~ListObjectVersionsRequest();
private:
    // Upstream (dtors_pic D1 @0x2f1388): delimiter_ +0x38,
    // keyMarker_ +0x40, prefix_ +0x50, encodingType_ +0x58,
    // versionIdMarker_ +0x60 (each string+pad span). Total
    // unchanged (0x38 + 12 words = 0x68).
    std::string m_delimiter; // +0x38
    bool m_delimiterSet; // +0x3c (C1 strb 0 @0x2e985c; specialParameters gate)
    uint8_t m_reserved3d[3];
    std::string m_keyMarker; // +0x40
    bool m_keyMarkerSet; // +0x44 (C1 strb 0 @0x2e986e)
    uint8_t m_reserved45[3];
    int m_maxKeys; // +0x48 (specialParameters ldr @0x2e9a3c gated on +0x4c)
    bool m_maxKeysSet; // +0x4c (C1 strb 0 @0x2e9876)
    uint8_t m_reserved4d[3];
    std::string m_prefix; // +0x50 (setPrefix @0x2e98d0 stores string here)
    bool m_prefixSet; // +0x54 (setPrefix strb 1 @0x2e98de)
    uint8_t m_reserved55[3];
    std::string m_encodingType; // +0x58 ("encoding-type" on +0x5c gate)
    bool m_encodingTypeSet; // +0x5c (C1 strb 0 @0x2e989a)
    uint8_t m_reserved5d[3];
    std::string m_versionIdMarker; // +0x60 ("version-id-marker" on +0x64)
    bool m_versionIdMarkerSet; // +0x64 (C1 strb 0 @0x2e98ac; total 0x38+12 words = 0x68)
};
class ListObjectsRequest : public OssBucketRequestBase {
public:
    ListObjectsRequest(std::string const&);
    ~ListObjectsRequest();
private:
    // C1 @0x2e977c: string C1 at +0x38/+0x40/+0x50/+0x58 with
    // strb 0 at +0x3c/+0x44/+0x4c/+0x54/+0x5c and str 0 at +0x60.
    // Assignment proven by specialParameters @0x2db351: +0x3c gate
    // -> "delimiter" (string +0x38), +0x44 -> "marker" (+0x40),
    // +0x4c -> "max-keys" (int +0x48, ldr @0x2db43e), +0x54 ->
    // "prefix" (+0x50; setPrefix @0x2e9814 stores +0x50/+0x54),
    // +0x5c -> "encoding-type" (+0x58). +0x60 (C1 str 0) compared
    // ==2 in specialHeaders @0x2db53d (request-payer mode word);
    // formerly mis-split as m_maxKeys @+0x60 / m_prefix @+0x38.
    // Total unchanged (0x38+11 words).
    std::string m_delimiter; // +0x38
    bool m_delimiterSet;     // +0x3c
    uint8_t m_reserved3d[3];
    std::string m_marker; // +0x40
    bool m_markerSet;     // +0x44
    uint8_t m_reserved45[3];
    int m_maxKeys; // +0x48
    bool m_maxKeysSet; // +0x4c
    uint8_t m_reserved4d[3];
    std::string m_prefix; // +0x50
    bool m_prefixSet;  // +0x54
    uint8_t m_reserved55[3];
    std::string m_encodingType; // +0x58
    bool m_encodingTypeSet; // +0x5c
    uint8_t m_reserved5d[3];
    int m_requestPayerMode; // +0x60 (C1 str 0; specialHeaders cmp ==2)
};
class ListObjectsV2Request;
class ListPartsRequest;
class MultiCopyObjectRequest;
class PostVodPlaylistRequest;
class ProcessObjectRequest;
class PutLiveChannelRequest;
class PutLiveChannelStatusRequest;
class PutObjectByUrlRequest : public ServiceRequestBase {
public:
    PutObjectByUrlRequest(std::string const&, std::shared_ptr<std::iostream > const&);
    PutObjectByUrlRequest(std::string const&, std::shared_ptr<std::iostream > const&, ObjectMetaData const&);
    ~PutObjectByUrlRequest();
private:
    // Ctor (url, body[, meta]) per lib_batch9_oss_dtors_pic.cpp
    // D1 @0x2f1fc8: url_ string +0x30, body_ shared_ptr 8B span
    // +0x34..+0x3b. Total unchanged (0x30 base + 14 words = 0x68);
    // trailing words stay reserved (meta stored in body ctor).
    std::string m_url; // +0x30
    std::shared_ptr<std::iostream> m_body; // +0x34 (8B)
    uint32_t m_reserved3c[11]; // +0x3c..+0x67 (total 0x30+14 words)
};
class PutObjectRequest : public OssObjectRequestBase {
public:
    PutObjectRequest(std::string const&, std::string const&, std::shared_ptr<std::iostream > const&);
    ~PutObjectRequest();
private:
    // lib_batch7_oss_sdk.cpp (upstream PutObjectRequest.h):
    // content_ shared_ptr @+0x40, metaData_ ObjectMetaData @+0x48
    // (MetaData @0x2d7810 adds #72). OssObjectRequestBase ends
    // +0x40; total unchanged 0x78 (0x40 + 8B + 48B).
    std::shared_ptr<std::iostream> m_content; // +0x40 (8B)
    ObjectMetaData m_metaData; // +0x48 (48B -> +0x78)
};
class RestoreObjectRequest : public OssObjectRequestBase {
public:
    RestoreObjectRequest(std::string const&, std::string const&);
    ~RestoreObjectRequest();
private:
    // Ctor @0x308c20 (OssObjectRequest base-call 0x2d7cc4):
    // str 1->[this+0x40] (days=1), strb 0->[this+0x48]. lib_batch7:
    // m_days@+0x40 (setDays); lib_batch8_oss_sdk: m_tierType@+0x44
    // + m_hasTierType@+0x48 (setTierType inits has=false). 3 words.
    uint32_t m_days; // +0x40
    uint32_t m_tierType; // +0x44 (TierType enum word; unnamed enum here)
    bool m_hasTierType; // +0x48
    uint8_t m_reserved49[3];
};
class SelectObjectRequest;
class SetBucketAclRequest : public OssBucketRequestBase {
public:
    SetBucketAclRequest(std::string const&, CannedAccessControlList);
    ~SetBucketAclRequest();
private:
    // Ctor @0x30392c: acl arg ->[this+0x38] (lib_batch8_oss_sdk
    // setAcl @0x303968 same slot). Former 1-word pad.
    CannedAccessControlList m_acl; // +0x38
};
class SetBucketCorsRequest;
class SetBucketEncryptionRequest;
class SetBucketInventoryConfigurationRequest;
class SetBucketLifecycleRequest;
class SetBucketLoggingRequest : public OssBucketRequestBase {
public:
    SetBucketLoggingRequest(std::string const&, std::string const&, std::string const&);
    ~SetBucketLoggingRequest();
private:
    // Ctor @0x303d68: string ctors at +0x38 (arg2) and +0x3c
    // (arg3) (dtors_pic logging-config _M pair). Former 2-word pad.
    std::string m_targetBucket; // +0x38
    std::string m_loggingConfig; // +0x3c (nested config head word)
};
class SetBucketPolicyRequest;
class SetBucketQosInfoRequest;
class SetBucketRefererRequest : public OssBucketRequestBase {
public:
    SetBucketRefererRequest(std::string const&, std::vector<std::string, std::allocator<std::string > > const&, bool);
    ~SetBucketRefererRequest();
private:
    // Ctor @0x306e54: bool arg ->[this+0x38], vector copy-ctor at
    // +0x3c (PLT 0x2e8ac, 12B -> +0x48). dtors_pic m_blockReferer_/
    // m_refererList_. Former 4-word pad.
    bool m_blockReferer; // +0x38
    uint8_t m_reserved39[3];
    std::vector<std::string> m_refererList; // +0x3c (12B)
};
class SetBucketRequestPaymentRequest;
class SetBucketStorageCapacityRequest : public OssBucketRequestBase {
public:
    SetBucketStorageCapacityRequest(std::string const&, long long);
    ~SetBucketStorageCapacityRequest();
private:
    // Ctor @0x302910: strd (i64 arg) ->[this+0x38]. Former 2-word pad.
    int64_t m_storageCapacity; // +0x38
};
class SetBucketTaggingRequest;
class SetBucketVersioningRequest;
class SetBucketWebsiteRequest;
class SetObjectAclRequest;
class SetObjectTaggingRequest;
class UploadObjectRequest;
class UploadPartCopyRequest;
class UploadPartRequest;

// Stock _ZTIN12AlibabaCloud3OSS6ClientE @0x69e1e0, 8B .data.rel.ro
// sec22 (__class_type_info: vtable @0x6a1360 + name @0x624dd8);
// its vtable _ZTVN12AlibabaCloud3OSS6ClientE @0x69e1c8, 24B sec22:
// [0, _ZTI, 0, 0, __cxa_pure_virtual @0x314dc, hasResponseError
// @0x350b80]; slots 0/1 null = no D1/D0 in abstract Client vtable.
class Client {
public:
    virtual ~Client();
    virtual std::shared_ptr<HttpRequest> buildHttpRequest(std::string const&, ServiceRequest const&, Http::Method) const = 0;
    virtual bool hasResponseError(std::shared_ptr<HttpResponse> const&) const;
};

class OssClientImpl : public Client {
public:
    // Stock _ZTVN12AlibabaCloud3OSS13OssClientImplE @0x69d6a0, .data.rel.ro
    // sec22, 24B: [0, _ZTI @0x69d6b8, D1@0x30c578, D0@0x30c5dc,
    // buildHttpRequest@0x30c640, hasResponseError@0x30c774] (Thumb
    // bit clear; .symtab FUNC VAs are odd). _ZTI base is
    // _ZTIN12AlibabaCloud3OSS6ClientE @0x69e1e0 (Client, abstract: its own
    // vtable @0x69e1c8 has D1/D0=0 + __cxa_pure_virtual + hasResponseError).
    // _ZTIN12AlibabaCloud3OSS13OssClientImplE @0x69d6b8, 12B sec22
    // __si_class_type_info with base _ZTI...6ClientE (word 2=0x69e1e0).
    virtual ~OssClientImpl();
    virtual std::shared_ptr<HttpRequest> buildHttpRequest(std::string const&, ServiceRequest const&, Http::Method) const; // stock _ZNK...16buildHttpRequestERKSs... @0x30c641 + upstream OssClientImpl.h:177: shared_ptr<HttpRequest> (return type not in mangling, but vtable slot identity/ABI must match Client base)
    virtual bool hasResponseError(std::shared_ptr<HttpResponse> const&) const;
    DummyOutcome AbortBucketWorm(const AbortBucketWormRequest &) const;
    DummyOutcome AbortMultipartUpload(const AbortMultipartUploadRequest &) const;
    DummyOutcome AppendObject(const AppendObjectRequest &) const;
    DummyOutcome CompleteBucketWorm(const CompleteBucketWormRequest &) const;
    DummyOutcome CompleteMultipartUpload(const CompleteMultipartUploadRequest &) const;
    DummyOutcome CopyObject(const CopyObjectRequest &) const;
    DummyOutcome CreateBucket(const CreateBucketRequest &) const;
    DummyOutcome CreateSelectObjectMeta(const CreateSelectObjectMetaRequest &) const;
    DummyOutcome CreateSymlink(const CreateSymlinkRequest &) const;
    DummyOutcome DeleteBucket(const DeleteBucketRequest &) const;
    DummyOutcome DeleteBucketCors(const DeleteBucketCorsRequest &) const;
    DummyOutcome DeleteBucketEncryption(const DeleteBucketEncryptionRequest &) const;
    DummyOutcome DeleteBucketInventoryConfiguration(const DeleteBucketInventoryConfigurationRequest &) const;
    DummyOutcome DeleteBucketLifecycle(const DeleteBucketLifecycleRequest &) const;
    DummyOutcome DeleteBucketLogging(const DeleteBucketLoggingRequest &) const;
    DummyOutcome DeleteBucketPolicy(const DeleteBucketPolicyRequest &) const;
    DummyOutcome DeleteBucketQosInfo(const DeleteBucketQosInfoRequest &) const;
    DummyOutcome DeleteBucketTagging(const DeleteBucketTaggingRequest &) const;
    DummyOutcome DeleteBucketWebsite(const DeleteBucketWebsiteRequest &) const;
    DummyOutcome DeleteLiveChannel(const DeleteLiveChannelRequest &) const;
    DummyOutcome DeleteObject(const DeleteObjectRequest &) const;
    DummyOutcome DeleteObjectTagging(const DeleteObjectTaggingRequest &) const;
    DummyOutcome DeleteObjectVersions(const DeleteObjectVersionsRequest &) const;
    DummyOutcome DeleteObjects(const DeleteObjectsRequest &) const;
    void DisableRequest();
    void EnableRequest();
    DummyOutcome ExtendBucketWormWorm(const ExtendBucketWormRequest &) const;
    DummyOutcome GeneratePresignedUrl(const GeneratePresignedUrlRequest &) const;
    DummyOutcome GenerateRTMPSignedUrl(const GenerateRTMPSignedUrlRequest &) const;
    DummyOutcome GetBucketAcl(const GetBucketAclRequest &) const;
    DummyOutcome GetBucketCors(const GetBucketCorsRequest &) const;
    DummyOutcome GetBucketEncryption(const GetBucketEncryptionRequest &) const;
    DummyOutcome GetBucketInfo(const GetBucketInfoRequest &) const;
    DummyOutcome GetBucketInventoryConfiguration(const GetBucketInventoryConfigurationRequest &) const;
    DummyOutcome GetBucketLifecycle(const GetBucketLifecycleRequest &) const;
    DummyOutcome GetBucketLocation(const GetBucketLocationRequest &) const;
    DummyOutcome GetBucketLogging(const GetBucketLoggingRequest &) const;
    DummyOutcome GetBucketPolicy(const GetBucketPolicyRequest &) const;
    DummyOutcome GetBucketQosInfo(const GetBucketQosInfoRequest &) const;
    DummyOutcome GetBucketReferer(const GetBucketRefererRequest &) const;
    DummyOutcome GetBucketRequestPayment(const GetBucketRequestPaymentRequest &) const;
    DummyOutcome GetBucketStat(const GetBucketStatRequest &) const;
    DummyOutcome GetBucketStorageCapacity(const GetBucketStorageCapacityRequest &) const;
    DummyOutcome GetBucketTagging(const GetBucketTaggingRequest &) const;
    DummyOutcome GetBucketVersioning(const GetBucketVersioningRequest &) const;
    DummyOutcome GetBucketWebsite(const GetBucketWebsiteRequest &) const;
    DummyOutcome GetBucketWorm(const GetBucketWormRequest &) const;
    DummyOutcome GetLiveChannelHistory(const GetLiveChannelHistoryRequest &) const;
    DummyOutcome GetLiveChannelInfo(const GetLiveChannelInfoRequest &) const;
    DummyOutcome GetLiveChannelStat(const GetLiveChannelStatRequest &) const;
    DummyOutcome GetObject(const GetObjectRequest &) const;
    DummyOutcome GetObjectAcl(const GetObjectAclRequest &) const;
    DummyOutcome GetObjectByUrl(const GetObjectByUrlRequest &) const;
    DummyOutcome GetObjectMeta(const GetObjectMetaRequest &) const;
    DummyOutcome GetObjectTagging(const GetObjectTaggingRequest &) const;
    DummyOutcome GetSymlink(const GetSymlinkRequest &) const;
    DummyOutcome GetUserQosInfo(const GetUserQosInfoRequest &) const;
    DummyOutcome GetVodPlaylist(const GetVodPlaylistRequest &) const;
    DummyOutcome HeadObject(const HeadObjectRequest &) const;
    DummyOutcome InitiateBucketWorm(const InitiateBucketWormRequest &) const;
    DummyOutcome InitiateMultipartUpload(const InitiateMultipartUploadRequest &) const;
    DummyOutcome ListBucketInventoryConfigurations(const ListBucketInventoryConfigurationsRequest &) const;
    DummyOutcome ListBuckets(const ListBucketsRequest &) const;
    DummyOutcome ListLiveChannel(const ListLiveChannelRequest &) const;
    DummyOutcome ListMultipartUploads(const ListMultipartUploadsRequest &) const;
    DummyOutcome ListObjectVersions(const ListObjectVersionsRequest &) const;
    DummyOutcome ListObjects(const ListObjectsRequest &) const;
    DummyOutcome ListObjectsV2(const ListObjectsV2Request &) const;
    DummyOutcome ListParts(const ListPartsRequest &) const;
    DummyOutcome PostVodPlaylist(const PostVodPlaylistRequest &) const;
    DummyOutcome ProcessObject(const ProcessObjectRequest &) const;
    DummyOutcome PutLiveChannel(const PutLiveChannelRequest &) const;
    DummyOutcome PutLiveChannelStatus(const PutLiveChannelStatusRequest &) const;
    DummyOutcome PutObject(const PutObjectRequest &) const;
    DummyOutcome PutObjectByUrl(const PutObjectByUrlRequest &) const;
    DummyOutcome RestoreObject(const RestoreObjectRequest &) const;
    DummyOutcome ResumableCopyObject(const MultiCopyObjectRequest &) const;
    DummyOutcome ResumableDownloadObject(const DownloadObjectRequest &) const;
    DummyOutcome ResumableUploadObject(const UploadObjectRequest &) const;
    DummyOutcome SelectObject(const SelectObjectRequest &) const;
    DummyOutcome SetBucketAcl(const SetBucketAclRequest &) const;
    DummyOutcome SetBucketCors(const SetBucketCorsRequest &) const;
    DummyOutcome SetBucketEncryption(const SetBucketEncryptionRequest &) const;
    DummyOutcome SetBucketInventoryConfiguration(const SetBucketInventoryConfigurationRequest &) const;
    DummyOutcome SetBucketLifecycle(const SetBucketLifecycleRequest &) const;
    DummyOutcome SetBucketLogging(const SetBucketLoggingRequest &) const;
    DummyOutcome SetBucketPolicy(const SetBucketPolicyRequest &) const;
    DummyOutcome SetBucketQosInfo(const SetBucketQosInfoRequest &) const;
    DummyOutcome SetBucketReferer(const SetBucketRefererRequest &) const;
    DummyOutcome SetBucketRequestPayment(const SetBucketRequestPaymentRequest &) const;
    DummyOutcome SetBucketStorageCapacity(const SetBucketStorageCapacityRequest &) const;
    DummyOutcome SetBucketTagging(const SetBucketTaggingRequest &) const;
    DummyOutcome SetBucketVersioning(const SetBucketVersioningRequest &) const;
    DummyOutcome SetBucketWebsite(const SetBucketWebsiteRequest &) const;
    DummyOutcome SetObjectAcl(const SetObjectAclRequest &) const;
    DummyOutcome SetObjectTagging(const SetObjectTaggingRequest &) const;
    DummyOutcome UploadPart(const UploadPartRequest &) const;
    DummyOutcome UploadPartCopy(const UploadPartCopyRequest &) const;
};

class OssClient {
public:
    // Stock _ZTVN12AlibabaCloud3OSS9OssClientE @0x69c860, .data.rel.ro
    // sec22, 16B: [0, _ZTIN12AlibabaCloud3OSS9OssClientE @0x69c870,
    // D1@0x2de19c, D0@0x2de1dc] -- destructor slots only, no other
    // virtuals. _ZTI @0x69c870, 8B sec22 __class_type_info (no base).
    virtual ~OssClient();
    DummyOutcome ListBuckets() const;
    DummyOutcome ListBuckets(const ListBucketsRequest &request) const;
    DummyOutcome ListBucketInventoryConfigurations(const ListBucketInventoryConfigurationsRequest &request) const;
    DummyOutcome CreateBucket(std::string const& a0, StorageClass a1) const;
    DummyOutcome CreateBucket(std::string const& a0, StorageClass a1, CannedAccessControlList a2) const;
    DummyOutcome CreateBucket(const CreateBucketRequest &request) const;
    DummyOutcome SetBucketAcl(std::string const& a0, CannedAccessControlList a1) const;
    DummyOutcome SetBucketAcl(const SetBucketAclRequest &request) const;
    DummyOutcome SetBucketLogging(std::string const& a0, std::string const& a1, std::string const& a2) const;
    DummyOutcome SetBucketLogging(const SetBucketLoggingRequest &request) const;
    DummyOutcome SetBucketWebsite(const SetBucketWebsiteRequest &request) const;
    DummyOutcome SetBucketReferer(std::string const& a0, std::vector<std::string, std::allocator<std::string > > const& a1, bool a2) const;
    DummyOutcome SetBucketReferer(const SetBucketRefererRequest &request) const;
    DummyOutcome SetBucketLifecycle(const SetBucketLifecycleRequest &request) const;
    DummyOutcome SetBucketCors(const SetBucketCorsRequest &request) const;
    DummyOutcome SetBucketStorageCapacity(std::string const& a0, long long a1) const;
    DummyOutcome SetBucketStorageCapacity(const SetBucketStorageCapacityRequest &request) const;
    DummyOutcome SetBucketPolicy(const SetBucketPolicyRequest &request) const;
    DummyOutcome SetBucketRequestPayment(const SetBucketRequestPaymentRequest &request) const;
    DummyOutcome SetBucketEncryption(const SetBucketEncryptionRequest &request) const;
    DummyOutcome SetBucketTagging(const SetBucketTaggingRequest &request) const;
    DummyOutcome SetBucketQosInfo(const SetBucketQosInfoRequest &request) const;
    DummyOutcome DeleteBucketPolicy(const DeleteBucketPolicyRequest &request) const;
    DummyOutcome SetBucketVersioning(const SetBucketVersioningRequest &request) const;
    DummyOutcome SetBucketInventoryConfiguration(const SetBucketInventoryConfigurationRequest &request) const;
    DummyOutcome DeleteBucket(std::string const& a0) const;
    DummyOutcome DeleteBucket(const DeleteBucketRequest &request) const;
    DummyOutcome DeleteBucketLogging(std::string const& a0) const;
    DummyOutcome DeleteBucketLogging(const DeleteBucketLoggingRequest &request) const;
    DummyOutcome DeleteBucketWebsite(std::string const& a0) const;
    DummyOutcome DeleteBucketWebsite(const DeleteBucketWebsiteRequest &request) const;
    DummyOutcome DeleteBucketLifecycle(std::string const& a0) const;
    DummyOutcome DeleteBucketLifecycle(const DeleteBucketLifecycleRequest &request) const;
    DummyOutcome DeleteBucketCors(std::string const& a0) const;
    DummyOutcome DeleteBucketCors(const DeleteBucketCorsRequest &request) const;
    DummyOutcome DeleteBucketEncryption(const DeleteBucketEncryptionRequest &request) const;
    DummyOutcome DeleteBucketTagging(const DeleteBucketTaggingRequest &request) const;
    DummyOutcome DeleteBucketQosInfo(const DeleteBucketQosInfoRequest &request) const;
    DummyOutcome DeleteBucketInventoryConfiguration(const DeleteBucketInventoryConfigurationRequest &request) const;
    DummyOutcome GetBucketAcl(std::string const& a0) const;
    DummyOutcome GetBucketAcl(const GetBucketAclRequest &request) const;
    DummyOutcome GetBucketLocation(std::string const& a0) const;
    DummyOutcome GetBucketLocation(const GetBucketLocationRequest &request) const;
    DummyOutcome GetBucketInfo(std::string const& a0) const;
    DummyOutcome GetBucketInfo(const GetBucketInfoRequest &request) const;
    DummyOutcome GetBucketLogging(std::string const& a0) const;
    DummyOutcome GetBucketLogging(const GetBucketLoggingRequest &request) const;
    DummyOutcome GetBucketWebsite(std::string const& a0) const;
    DummyOutcome GetBucketWebsite(const GetBucketWebsiteRequest &request) const;
    DummyOutcome GetBucketReferer(std::string const& a0) const;
    DummyOutcome GetBucketReferer(const GetBucketRefererRequest &request) const;
    DummyOutcome GetBucketLifecycle(std::string const& a0) const;
    DummyOutcome GetBucketLifecycle(const GetBucketLifecycleRequest &request) const;
    DummyOutcome GetBucketStat(std::string const& a0) const;
    DummyOutcome GetBucketStat(const GetBucketStatRequest &request) const;
    DummyOutcome GetBucketCors(std::string const& a0) const;
    DummyOutcome GetBucketCors(const GetBucketCorsRequest &request) const;
    DummyOutcome GetBucketStorageCapacity(std::string const& a0) const;
    DummyOutcome GetBucketStorageCapacity(const GetBucketStorageCapacityRequest &request) const;
    DummyOutcome GetBucketPolicy(const GetBucketPolicyRequest &request) const;
    DummyOutcome GetBucketRequestPayment(const GetBucketRequestPaymentRequest &request) const;
    DummyOutcome GetBucketEncryption(const GetBucketEncryptionRequest &request) const;
    DummyOutcome GetBucketTagging(const GetBucketTaggingRequest &request) const;
    DummyOutcome GetBucketQosInfo(const GetBucketQosInfoRequest &request) const;
    DummyOutcome GetUserQosInfo(const GetUserQosInfoRequest &request) const;
    DummyOutcome GetBucketVersioning(const GetBucketVersioningRequest &request) const;
    DummyOutcome GetBucketInventoryConfiguration(const GetBucketInventoryConfigurationRequest &request) const;
    DummyOutcome InitiateBucketWorm(const InitiateBucketWormRequest &request) const;
    DummyOutcome AbortBucketWorm(const AbortBucketWormRequest &request) const;
    DummyOutcome CompleteBucketWorm(const CompleteBucketWormRequest &request) const;
    DummyOutcome ExtendBucketWormWorm(const ExtendBucketWormRequest &request) const;
    DummyOutcome GetBucketWorm(const GetBucketWormRequest &request) const;
    DummyOutcome ListObjects(std::string const& a0) const;
    DummyOutcome ListObjects(const ListObjectsRequest &request) const;
    DummyOutcome ListObjectsV2(const ListObjectsV2Request &request) const;
    DummyOutcome ListObjectVersions(std::string const& a0) const;
    DummyOutcome ListObjectVersions(const ListObjectVersionsRequest &request) const;
    DummyOutcome GetObject(std::string const& a0, std::string const& a1) const;
    DummyOutcome GetObject(std::string const& a0, std::string const& a1, std::shared_ptr<std::iostream > const& a2) const;
    DummyOutcome GetObject(std::string const& a0, std::string const& a1, std::string const& a2) const;
    DummyOutcome GetObject(const GetObjectRequest &request) const;
    DummyOutcome PutObject(std::string const& a0, std::string const& a1, std::shared_ptr<std::iostream > const& a2) const;
    DummyOutcome PutObject(const PutObjectRequest &request) const;
    DummyOutcome DeleteObject(std::string const& a0, std::string const& a1) const;
    DummyOutcome DeleteObject(const DeleteObjectRequest &request) const;
    DummyOutcome DeleteObjects(const DeleteObjectsRequest &request) const;
    DummyOutcome DeleteObjectVersions(const DeleteObjectVersionsRequest &request) const;
    DummyOutcome HeadObject(std::string const& a0, std::string const& a1) const;
    DummyOutcome HeadObject(const HeadObjectRequest &request) const;
    DummyOutcome GetObjectMeta(std::string const& a0, std::string const& a1) const;
    DummyOutcome GetObjectMeta(const GetObjectMetaRequest &request) const;
    DummyOutcome GetObjectAcl(const GetObjectAclRequest &request) const;
    DummyOutcome AppendObject(const AppendObjectRequest &request) const;
    DummyOutcome CopyObject(const CopyObjectRequest &request) const;
    DummyOutcome GetSymlink(const GetSymlinkRequest &request) const;
    DummyOutcome ProcessObject(const ProcessObjectRequest &request) const;
    DummyOutcome RestoreObject(std::string const& a0, std::string const& a1) const;
    DummyOutcome RestoreObject(const RestoreObjectRequest &request) const;
    DummyOutcome CreateSymlink(const CreateSymlinkRequest &request) const;
    DummyOutcome SetObjectAcl(const SetObjectAclRequest &request) const;
    DummyOutcome SelectObject(const SelectObjectRequest &request) const;
    DummyOutcome CreateSelectObjectMeta(const CreateSelectObjectMetaRequest &request) const;
    DummyOutcome SetObjectTagging(const SetObjectTaggingRequest &request) const;
    DummyOutcome DeleteObjectTagging(const DeleteObjectTaggingRequest &request) const;
    DummyOutcome GetObjectTagging(const GetObjectTaggingRequest &request) const;
    DummyOutcome GeneratePresignedUrl(const GeneratePresignedUrlRequest &request) const;
    DummyOutcome GeneratePresignedUrl(std::string const& a0, std::string const& a1) const;
    DummyOutcome GeneratePresignedUrl(std::string const& a0, std::string const& a1, int64_t a2) const;
    DummyOutcome GeneratePresignedUrl(std::string const& a0, std::string const& a1, int64_t a2, Http::Method a3) const;
    DummyOutcome GetObjectByUrl(const GetObjectByUrlRequest &request) const;
    DummyOutcome GetObjectByUrl(std::string const& a0) const;
    DummyOutcome GetObjectByUrl(std::string const& a0, std::string const& a1) const;
    DummyOutcome PutObjectByUrl(const PutObjectByUrlRequest &request) const;
    DummyOutcome PutObjectByUrl(std::string const& a0, std::shared_ptr<std::iostream > const& a1) const;
    DummyOutcome PutObjectByUrl(std::string const& a0, std::shared_ptr<std::iostream > const& a1, ObjectMetaData const& a2) const;
    DummyOutcome InitiateMultipartUpload(const InitiateMultipartUploadRequest &request) const;
    DummyOutcome UploadPart(const UploadPartRequest &request) const;
    DummyOutcome UploadPartCopy(const UploadPartCopyRequest &request) const;
    DummyOutcome CompleteMultipartUpload(const CompleteMultipartUploadRequest &request) const;
    DummyOutcome AbortMultipartUpload(const AbortMultipartUploadRequest &request) const;
    DummyOutcome ListMultipartUploads(const ListMultipartUploadsRequest &request) const;
    DummyOutcome ListParts(const ListPartsRequest &request) const;
    DummyOutcome PutLiveChannelStatus(const PutLiveChannelStatusRequest &request) const;
    DummyOutcome PutLiveChannel(const PutLiveChannelRequest &request) const;
    DummyOutcome PostVodPlaylist(const PostVodPlaylistRequest &request) const;
    DummyOutcome GetVodPlaylist(const GetVodPlaylistRequest &request) const;
    DummyOutcome GetLiveChannelStat(const GetLiveChannelStatRequest &request) const;
    DummyOutcome GetLiveChannelInfo(const GetLiveChannelInfoRequest &request) const;
    DummyOutcome GetLiveChannelHistory(const GetLiveChannelHistoryRequest &request) const;
    DummyOutcome ListLiveChannel(const ListLiveChannelRequest &request) const;
    DummyOutcome DeleteLiveChannel(const DeleteLiveChannelRequest &request) const;
    DummyOutcome GenerateRTMPSignedUrl(const GenerateRTMPSignedUrlRequest &request) const;
    void DisableRequest();
    void EnableRequest();
    DummyOutcome ResumableUploadObject(const UploadObjectRequest &request) const;
    DummyOutcome ResumableCopyObject(const MultiCopyObjectRequest &request) const;
    DummyOutcome ResumableDownloadObject(const DownloadObjectRequest &request) const;
private:
    std::shared_ptr<OssClientImpl> client_;
};

} // namespace OSS
} // namespace AlibabaCloud

// ============================================================
// OssClient bodies (upstream OssClient.cc, -O0; VA-ordered)
// ============================================================
// 131 toml-bound RELOC rows + 6 unbound anchors interleaved in
// VA order (see header). Decls above stay in VA order; the
// SetBucketVersioning decl at OssClient.h:584 sits between
// DeleteBucketPolicy and SetBucketInventoryConfiguration,
// matching body VAs 0x2de7b8/0x2de7e4, so no decl moves.

// ADDRESS: FIRMWAREEXE 0x002de1fc
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient11ListBucketsEv
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListBuckets() const {
    return client_->ListBuckets(ListBucketsRequest());
}

// ADDRESS: FIRMWAREEXE 0x002de23c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient11ListBucketsERKNS0_18ListBucketsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListBuckets(const AlibabaCloud::OSS::ListBucketsRequest &request) const {
    return client_->ListBuckets(request);
}

// ADDRESS: FIRMWAREEXE 0x002de268
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient33ListBucketInventoryConfigurationsERKNS0_40ListBucketInventoryConfigurationsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListBucketInventoryConfigurations(const AlibabaCloud::OSS::ListBucketInventoryConfigurationsRequest &request) const {
    return client_->ListBucketInventoryConfigurations(request);
}

// ADDRESS: FIRMWAREEXE 0x002de294
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12CreateBucketERKSsNS0_12StorageClassE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CreateBucket(std::string const& a0, AlibabaCloud::OSS::StorageClass a1) const {
    return client_->CreateBucket(CreateBucketRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002de2dc
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12CreateBucketERKSsNS0_12StorageClassENS0_23CannedAccessControlListE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CreateBucket(std::string const& a0, AlibabaCloud::OSS::StorageClass a1, AlibabaCloud::OSS::CannedAccessControlList a2) const {
    return client_->CreateBucket(CreateBucketRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002de324
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12CreateBucketERKNS0_19CreateBucketRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CreateBucket(const AlibabaCloud::OSS::CreateBucketRequest &request) const {
    return client_->CreateBucket(request);
}

// ADDRESS: FIRMWAREEXE 0x002de350
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12SetBucketAclERKSsNS0_23CannedAccessControlListE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketAcl(std::string const& a0, AlibabaCloud::OSS::CannedAccessControlList a1) const {
    return client_->SetBucketAcl(SetBucketAclRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002de398
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12SetBucketAclERKNS0_19SetBucketAclRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketAcl(const AlibabaCloud::OSS::SetBucketAclRequest &request) const {
    return client_->SetBucketAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002de3c4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetBucketLoggingERKSsS3_S3_
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketLogging(std::string const& a0, std::string const& a1, std::string const& a2) const {
    return client_->SetBucketLogging(SetBucketLoggingRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002de40c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetBucketLoggingERKNS0_23SetBucketLoggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketLogging(const AlibabaCloud::OSS::SetBucketLoggingRequest &request) const {
    return client_->SetBucketLogging(request);
}

// ADDRESS: FIRMWAREEXE 0x002de4ec
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetBucketWebsiteERKNS0_23SetBucketWebsiteRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketWebsite(const AlibabaCloud::OSS::SetBucketWebsiteRequest &request) const {
    return client_->SetBucketWebsite(request);
}

// ADDRESS: FIRMWAREEXE 0x002de518
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetBucketRefererERKSsRKSt6vectorISsSaISsEEb
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketReferer(std::string const& a0, std::vector<std::string, std::allocator<std::string > > const& a1, bool a2) const {
    return client_->SetBucketReferer(SetBucketRefererRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002de564
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetBucketRefererERKNS0_23SetBucketRefererRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketReferer(const AlibabaCloud::OSS::SetBucketRefererRequest &request) const {
    return client_->SetBucketReferer(request);
}

// ADDRESS: FIRMWAREEXE 0x002de590
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18SetBucketLifecycleERKNS0_25SetBucketLifecycleRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketLifecycle(const AlibabaCloud::OSS::SetBucketLifecycleRequest &request) const {
    return client_->SetBucketLifecycle(request);
}

// ADDRESS: FIRMWAREEXE 0x002de610
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13SetBucketCorsERKNS0_20SetBucketCorsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketCors(const AlibabaCloud::OSS::SetBucketCorsRequest &request) const {
    return client_->SetBucketCors(request);
}

// ADDRESS: FIRMWAREEXE 0x002de63c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient24SetBucketStorageCapacityERKSsx
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketStorageCapacity(std::string const& a0, long long a1) const {
    return client_->SetBucketStorageCapacity(SetBucketStorageCapacityRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002de684
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient24SetBucketStorageCapacityERKNS0_31SetBucketStorageCapacityRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketStorageCapacity(const AlibabaCloud::OSS::SetBucketStorageCapacityRequest &request) const {
    return client_->SetBucketStorageCapacity(request);
}

// ADDRESS: FIRMWAREEXE 0x002de6b0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient15SetBucketPolicyERKNS0_22SetBucketPolicyRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketPolicy(const AlibabaCloud::OSS::SetBucketPolicyRequest &request) const {
    return client_->SetBucketPolicy(request);
}

// ADDRESS: FIRMWAREEXE 0x002de6dc
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient23SetBucketRequestPaymentERKNS0_30SetBucketRequestPaymentRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketRequestPayment(const AlibabaCloud::OSS::SetBucketRequestPaymentRequest &request) const {
    return client_->SetBucketRequestPayment(request);
}

// ADDRESS: FIRMWAREEXE 0x002de708
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19SetBucketEncryptionERKNS0_26SetBucketEncryptionRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketEncryption(const AlibabaCloud::OSS::SetBucketEncryptionRequest &request) const {
    return client_->SetBucketEncryption(request);
}

// ADDRESS: FIRMWAREEXE 0x002de734
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetBucketTaggingERKNS0_23SetBucketTaggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketTagging(const AlibabaCloud::OSS::SetBucketTaggingRequest &request) const {
    return client_->SetBucketTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002de760
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetBucketQosInfoERKNS0_23SetBucketQosInfoRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketQosInfo(const AlibabaCloud::OSS::SetBucketQosInfoRequest &request) const {
    return client_->SetBucketQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002de78c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18DeleteBucketPolicyERKNS0_25DeleteBucketPolicyRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketPolicy(const AlibabaCloud::OSS::DeleteBucketPolicyRequest &request) const {
    return client_->DeleteBucketPolicy(request);
}

// ADDRESS: FIRMWAREEXE 0x002de7b8
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19SetBucketVersioningERKNS0_26SetBucketVersioningRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketVersioning(const AlibabaCloud::OSS::SetBucketVersioningRequest &request) const {
    return client_->SetBucketVersioning(request);
}

// ADDRESS: FIRMWAREEXE 0x002de7e4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient31SetBucketInventoryConfigurationERKNS0_38SetBucketInventoryConfigurationRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetBucketInventoryConfiguration(const AlibabaCloud::OSS::SetBucketInventoryConfigurationRequest &request) const {
    return client_->SetBucketInventoryConfiguration(request);
}

// ADDRESS: FIRMWAREEXE 0x002de810
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12DeleteBucketERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucket(std::string const& a0) const {
    return client_->DeleteBucket(DeleteBucketRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de854
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12DeleteBucketERKNS0_19DeleteBucketRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucket(const AlibabaCloud::OSS::DeleteBucketRequest &request) const {
    return client_->DeleteBucket(request);
}

// ADDRESS: FIRMWAREEXE 0x002de880
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19DeleteBucketLoggingERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketLogging(std::string const& a0) const {
    return client_->DeleteBucketLogging(DeleteBucketLoggingRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de8c4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19DeleteBucketLoggingERKNS0_26DeleteBucketLoggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketLogging(const AlibabaCloud::OSS::DeleteBucketLoggingRequest &request) const {
    return client_->DeleteBucketLogging(request);
}

// ADDRESS: FIRMWAREEXE 0x002de8f0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19DeleteBucketWebsiteERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketWebsite(std::string const& a0) const {
    return client_->DeleteBucketWebsite(DeleteBucketWebsiteRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de934
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19DeleteBucketWebsiteERKNS0_26DeleteBucketWebsiteRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketWebsite(const AlibabaCloud::OSS::DeleteBucketWebsiteRequest &request) const {
    return client_->DeleteBucketWebsite(request);
}

// ADDRESS: FIRMWAREEXE 0x002de960
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient21DeleteBucketLifecycleERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketLifecycle(std::string const& a0) const {
    return client_->DeleteBucketLifecycle(DeleteBucketLifecycleRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de9a4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient21DeleteBucketLifecycleERKNS0_28DeleteBucketLifecycleRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketLifecycle(const AlibabaCloud::OSS::DeleteBucketLifecycleRequest &request) const {
    return client_->DeleteBucketLifecycle(request);
}

// ADDRESS: FIRMWAREEXE 0x002de9d0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16DeleteBucketCorsERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketCors(std::string const& a0) const {
    return client_->DeleteBucketCors(DeleteBucketCorsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dea14
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16DeleteBucketCorsERKNS0_23DeleteBucketCorsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketCors(const AlibabaCloud::OSS::DeleteBucketCorsRequest &request) const {
    return client_->DeleteBucketCors(request);
}

// ADDRESS: FIRMWAREEXE 0x002dea40
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient22DeleteBucketEncryptionERKNS0_29DeleteBucketEncryptionRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketEncryption(const AlibabaCloud::OSS::DeleteBucketEncryptionRequest &request) const {
    return client_->DeleteBucketEncryption(request);
}

// ADDRESS: FIRMWAREEXE 0x002dea6c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19DeleteBucketTaggingERKNS0_26DeleteBucketTaggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketTagging(const AlibabaCloud::OSS::DeleteBucketTaggingRequest &request) const {
    return client_->DeleteBucketTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dea98
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19DeleteBucketQosInfoERKNS0_26DeleteBucketQosInfoRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketQosInfo(const AlibabaCloud::OSS::DeleteBucketQosInfoRequest &request) const {
    return client_->DeleteBucketQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002deac4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient34DeleteBucketInventoryConfigurationERKNS0_41DeleteBucketInventoryConfigurationRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteBucketInventoryConfiguration(const AlibabaCloud::OSS::DeleteBucketInventoryConfigurationRequest &request) const {
    return client_->DeleteBucketInventoryConfiguration(request);
}

// ADDRESS: FIRMWAREEXE 0x002deaf0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12GetBucketAclERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketAcl(std::string const& a0) const {
    return client_->GetBucketAcl(GetBucketAclRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002deb34
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12GetBucketAclERKNS0_19GetBucketAclRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketAcl(const AlibabaCloud::OSS::GetBucketAclRequest &request) const {
    return client_->GetBucketAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002deb60
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient17GetBucketLocationERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketLocation(std::string const& a0) const {
    return client_->GetBucketLocation(GetBucketLocationRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002deba4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient17GetBucketLocationERKNS0_24GetBucketLocationRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketLocation(const AlibabaCloud::OSS::GetBucketLocationRequest &request) const {
    return client_->GetBucketLocation(request);
}

// ADDRESS: FIRMWAREEXE 0x002debd0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetBucketInfoERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketInfo(std::string const& a0) const {
    return client_->GetBucketInfo(GetBucketInfoRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dec14
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetBucketInfoERKNS0_20GetBucketInfoRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketInfo(const AlibabaCloud::OSS::GetBucketInfoRequest &request) const {
    return client_->GetBucketInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002dec40
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketLoggingERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketLogging(std::string const& a0) const {
    return client_->GetBucketLogging(GetBucketLoggingRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dec84
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketLoggingERKNS0_23GetBucketLoggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketLogging(const AlibabaCloud::OSS::GetBucketLoggingRequest &request) const {
    return client_->GetBucketLogging(request);
}

// ADDRESS: FIRMWAREEXE 0x002decb0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketWebsiteERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketWebsite(std::string const& a0) const {
    return client_->GetBucketWebsite(GetBucketWebsiteRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002decf4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketWebsiteERKNS0_23GetBucketWebsiteRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketWebsite(const AlibabaCloud::OSS::GetBucketWebsiteRequest &request) const {
    return client_->GetBucketWebsite(request);
}

// ADDRESS: FIRMWAREEXE 0x002ded20
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketRefererERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketReferer(std::string const& a0) const {
    return client_->GetBucketReferer(GetBucketRefererRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002ded64
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketRefererERKNS0_23GetBucketRefererRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketReferer(const AlibabaCloud::OSS::GetBucketRefererRequest &request) const {
    return client_->GetBucketReferer(request);
}

// ADDRESS: FIRMWAREEXE 0x002ded90
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18GetBucketLifecycleERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketLifecycle(std::string const& a0) const {
    return client_->GetBucketLifecycle(GetBucketLifecycleRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dedd4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18GetBucketLifecycleERKNS0_25GetBucketLifecycleRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketLifecycle(const AlibabaCloud::OSS::GetBucketLifecycleRequest &request) const {
    return client_->GetBucketLifecycle(request);
}

// ADDRESS: FIRMWAREEXE 0x002dee00
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetBucketStatERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketStat(std::string const& a0) const {
    return client_->GetBucketStat(GetBucketStatRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dee44
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetBucketStatERKNS0_20GetBucketStatRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketStat(const AlibabaCloud::OSS::GetBucketStatRequest &request) const {
    return client_->GetBucketStat(request);
}

// ADDRESS: FIRMWAREEXE 0x002dee70
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetBucketCorsERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketCors(std::string const& a0) const {
    return client_->GetBucketCors(GetBucketCorsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002deeb4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetBucketCorsERKNS0_20GetBucketCorsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketCors(const AlibabaCloud::OSS::GetBucketCorsRequest &request) const {
    return client_->GetBucketCors(request);
}

// ADDRESS: FIRMWAREEXE 0x002deee0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient24GetBucketStorageCapacityERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketStorageCapacity(std::string const& a0) const {
    return client_->GetBucketStorageCapacity(GetBucketStorageCapacityRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002def24
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient24GetBucketStorageCapacityERKNS0_31GetBucketStorageCapacityRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketStorageCapacity(const AlibabaCloud::OSS::GetBucketStorageCapacityRequest &request) const {
    return client_->GetBucketStorageCapacity(request);
}

// ADDRESS: FIRMWAREEXE 0x002def50
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient15GetBucketPolicyERKNS0_22GetBucketPolicyRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketPolicy(const AlibabaCloud::OSS::GetBucketPolicyRequest &request) const {
    return client_->GetBucketPolicy(request);
}

// ADDRESS: FIRMWAREEXE 0x002def7c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient23GetBucketRequestPaymentERKNS0_30GetBucketRequestPaymentRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketRequestPayment(const AlibabaCloud::OSS::GetBucketRequestPaymentRequest &request) const {
    return client_->GetBucketRequestPayment(request);
}

// ADDRESS: FIRMWAREEXE 0x002defa8
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19GetBucketEncryptionERKNS0_26GetBucketEncryptionRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketEncryption(const AlibabaCloud::OSS::GetBucketEncryptionRequest &request) const {
    return client_->GetBucketEncryption(request);
}

// ADDRESS: FIRMWAREEXE 0x002defd4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketTaggingERKNS0_23GetBucketTaggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketTagging(const AlibabaCloud::OSS::GetBucketTaggingRequest &request) const {
    return client_->GetBucketTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002df000
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetBucketQosInfoERKNS0_23GetBucketQosInfoRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketQosInfo(const AlibabaCloud::OSS::GetBucketQosInfoRequest &request) const {
    return client_->GetBucketQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002df02c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14GetUserQosInfoERKNS0_21GetUserQosInfoRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetUserQosInfo(const AlibabaCloud::OSS::GetUserQosInfoRequest &request) const {
    return client_->GetUserQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002df058
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19GetBucketVersioningERKNS0_26GetBucketVersioningRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketVersioning(const AlibabaCloud::OSS::GetBucketVersioningRequest &request) const {
    return client_->GetBucketVersioning(request);
}

// ADDRESS: FIRMWAREEXE 0x002df084
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient31GetBucketInventoryConfigurationERKNS0_38GetBucketInventoryConfigurationRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketInventoryConfiguration(const AlibabaCloud::OSS::GetBucketInventoryConfigurationRequest &request) const {
    return client_->GetBucketInventoryConfiguration(request);
}

// ADDRESS: FIRMWAREEXE 0x002df0b0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18InitiateBucketWormERKNS0_25InitiateBucketWormRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::InitiateBucketWorm(const AlibabaCloud::OSS::InitiateBucketWormRequest &request) const {
    return client_->InitiateBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df0dc
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient15AbortBucketWormERKNS0_22AbortBucketWormRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::AbortBucketWorm(const AlibabaCloud::OSS::AbortBucketWormRequest &request) const {
    return client_->AbortBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df108
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18CompleteBucketWormERKNS0_25CompleteBucketWormRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CompleteBucketWorm(const AlibabaCloud::OSS::CompleteBucketWormRequest &request) const {
    return client_->CompleteBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df134
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20ExtendBucketWormWormERKNS0_23ExtendBucketWormRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ExtendBucketWormWorm(const AlibabaCloud::OSS::ExtendBucketWormRequest &request) const {
    return client_->ExtendBucketWormWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df160
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetBucketWormERKNS0_20GetBucketWormRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetBucketWorm(const AlibabaCloud::OSS::GetBucketWormRequest &request) const {
    return client_->GetBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df18c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient11ListObjectsERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListObjects(std::string const& a0) const {
    return client_->ListObjects(ListObjectsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002df224
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient11ListObjectsERKNS0_18ListObjectsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListObjects(const AlibabaCloud::OSS::ListObjectsRequest &request) const {
    return client_->ListObjects(request);
}

// ADDRESS: FIRMWAREEXE 0x002df250
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13ListObjectsV2ERKNS0_20ListObjectsV2RequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListObjectsV2(const AlibabaCloud::OSS::ListObjectsV2Request &request) const {
    return client_->ListObjectsV2(request);
}

// ADDRESS: FIRMWAREEXE 0x002df27c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18ListObjectVersionsERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListObjectVersions(std::string const& a0) const {
    return client_->ListObjectVersions(ListObjectVersionsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002df314
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18ListObjectVersionsERKNS0_25ListObjectVersionsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListObjectVersions(const AlibabaCloud::OSS::ListObjectVersionsRequest &request) const {
    return client_->ListObjectVersions(request);
}

// ADDRESS: FIRMWAREEXE 0x002df340
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient9GetObjectERKSsS3_
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObject(std::string const& a0, std::string const& a1) const {
    return client_->GetObject(GetObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df3e0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient9GetObjectERKSsS3_RKSt10shared_ptrISdE
__attribute__((section(".text.oss_lambda_parent"))) AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObject(std::string const& bucket, std::string const& key, std::shared_ptr<std::iostream > const& content) const {
    GetObjectRequest request(bucket, key);
    request.setResponseStreamFactory([=]() { return content; });
    return client_->GetObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df4e0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient9GetObjectERKSsS3_S3_
__attribute__((section(".text.oss_lambda_parent"))) AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObject(std::string const& bucket, std::string const& key, std::string const& fileToSave) const {
    GetObjectRequest request(bucket, key);
    request.setResponseStreamFactory([=]() { return std::make_shared<std::fstream>(fileToSave, std::ios_base::out | std::ios_base::trunc | std::ios::binary); });
    return client_->GetObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df56c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient9GetObjectERKNS0_16GetObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObject(const AlibabaCloud::OSS::GetObjectRequest &request) const {
    return client_->GetObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df598
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient9PutObjectERKSsS3_RKSt10shared_ptrISdE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PutObject(std::string const& a0, std::string const& a1, std::shared_ptr<std::iostream > const& a2) const {
    return client_->PutObject(PutObjectRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002df75c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient9PutObjectERKNS0_16PutObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PutObject(const AlibabaCloud::OSS::PutObjectRequest &request) const {
    return client_->PutObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df788
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12DeleteObjectERKSsS3_
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteObject(std::string const& a0, std::string const& a1) const {
    return client_->DeleteObject(DeleteObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df7d0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12DeleteObjectERKNS0_19DeleteObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteObject(const AlibabaCloud::OSS::DeleteObjectRequest &request) const {
    return client_->DeleteObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df850
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13DeleteObjectsERKNS0_20DeleteObjectsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteObjects(const AlibabaCloud::OSS::DeleteObjectsRequest &request) const {
    return client_->DeleteObjects(request);
}

// ADDRESS: FIRMWAREEXE 0x002df8d0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20DeleteObjectVersionsERKNS0_27DeleteObjectVersionsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteObjectVersions(const AlibabaCloud::OSS::DeleteObjectVersionsRequest &request) const {
    return client_->DeleteObjectVersions(request);
}

// ADDRESS: FIRMWAREEXE 0x002df8fc
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient10HeadObjectERKSsS3_
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::HeadObject(std::string const& a0, std::string const& a1) const {
    return client_->HeadObject(HeadObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df944
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient10HeadObjectERKNS0_17HeadObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::HeadObject(const AlibabaCloud::OSS::HeadObjectRequest &request) const {
    return client_->HeadObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df970
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetObjectMetaERKSsS3_
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObjectMeta(std::string const& a0, std::string const& a1) const {
    return client_->GetObjectMeta(GetObjectMetaRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df9b8
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13GetObjectMetaERKNS0_20GetObjectMetaRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObjectMeta(const AlibabaCloud::OSS::GetObjectMetaRequest &request) const {
    return client_->GetObjectMeta(request);
}

// ADDRESS: FIRMWAREEXE 0x002df9e4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12GetObjectAclERKNS0_19GetObjectAclRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObjectAcl(const AlibabaCloud::OSS::GetObjectAclRequest &request) const {
    return client_->GetObjectAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa10
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12AppendObjectERKNS0_19AppendObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::AppendObject(const AlibabaCloud::OSS::AppendObjectRequest &request) const {
    return client_->AppendObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa3c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient10CopyObjectERKNS0_17CopyObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CopyObject(const AlibabaCloud::OSS::CopyObjectRequest &request) const {
    return client_->CopyObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa68
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient10GetSymlinkERKNS0_17GetSymlinkRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetSymlink(const AlibabaCloud::OSS::GetSymlinkRequest &request) const {
    return client_->GetSymlink(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa94
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13ProcessObjectERKNS0_20ProcessObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ProcessObject(const AlibabaCloud::OSS::ProcessObjectRequest &request) const {
    return client_->ProcessObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfac0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13RestoreObjectERKSsS3_
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::RestoreObject(std::string const& a0, std::string const& a1) const {
    return client_->RestoreObject(RestoreObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002dfb08
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13RestoreObjectERKNS0_20RestoreObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::RestoreObject(const AlibabaCloud::OSS::RestoreObjectRequest &request) const {
    return client_->RestoreObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfb34
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient13CreateSymlinkERKNS0_20CreateSymlinkRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CreateSymlink(const AlibabaCloud::OSS::CreateSymlinkRequest &request) const {
    return client_->CreateSymlink(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfb60
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12SetObjectAclERKNS0_19SetObjectAclRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetObjectAcl(const AlibabaCloud::OSS::SetObjectAclRequest &request) const {
    return client_->SetObjectAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfb8c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient12SelectObjectERKNS0_19SelectObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SelectObject(const AlibabaCloud::OSS::SelectObjectRequest &request) const {
    return client_->SelectObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfbb8
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient22CreateSelectObjectMetaERKNS0_29CreateSelectObjectMetaRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CreateSelectObjectMeta(const AlibabaCloud::OSS::CreateSelectObjectMetaRequest &request) const {
    return client_->CreateSelectObjectMeta(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfbe4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16SetObjectTaggingERKNS0_23SetObjectTaggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::SetObjectTagging(const AlibabaCloud::OSS::SetObjectTaggingRequest &request) const {
    return client_->SetObjectTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfc10
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19DeleteObjectTaggingERKNS0_26DeleteObjectTaggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteObjectTagging(const AlibabaCloud::OSS::DeleteObjectTaggingRequest &request) const {
    return client_->DeleteObjectTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfc3c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient16GetObjectTaggingERKNS0_23GetObjectTaggingRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObjectTagging(const AlibabaCloud::OSS::GetObjectTaggingRequest &request) const {
    return client_->GetObjectTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfc68
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20GeneratePresignedUrlERKNS0_27GeneratePresignedUrlRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GeneratePresignedUrl(const AlibabaCloud::OSS::GeneratePresignedUrlRequest &request) const {
    return client_->GeneratePresignedUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfc94
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20GeneratePresignedUrlERKSsS3_
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GeneratePresignedUrl(std::string const& bucket, std::string const& key) const {
    return GeneratePresignedUrl(GeneratePresignedUrlRequest(bucket, key));
}

// ADDRESS: FIRMWAREEXE 0x002dfcd0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20GeneratePresignedUrlERKSsS3_x
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GeneratePresignedUrl(std::string const& bucket, std::string const& key, int64_t expires) const {
    GeneratePresignedUrlRequest request(bucket, key);
    request.setExpires(expires);
    return GeneratePresignedUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfd1c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20GeneratePresignedUrlERKSsS3_xNS0_4Http6MethodE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GeneratePresignedUrl(std::string const& bucket, std::string const& key, int64_t expires, Http::Method method) const {
    GeneratePresignedUrlRequest request(bucket, key, method);
    request.setExpires(expires);
    return GeneratePresignedUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfd68
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14GetObjectByUrlERKNS0_21GetObjectByUrlRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObjectByUrl(const AlibabaCloud::OSS::GetObjectByUrlRequest &request) const {
    return client_->GetObjectByUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfd94
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14GetObjectByUrlERKSs
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObjectByUrl(std::string const& a0) const {
    return client_->GetObjectByUrl(GetObjectByUrlRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dfe4c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14GetObjectByUrlERKSsS3_
__attribute__((section(".text.oss_lambda_parent"))) AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetObjectByUrl(std::string const& url, std::string const& file) const {
    GetObjectByUrlRequest request(url);
    request.setResponseStreamFactory([=]() { return std::make_shared<std::fstream>(file, std::ios_base::out | std::ios_base::in | std::ios_base::trunc); });
    return client_->GetObjectByUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfed4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14PutObjectByUrlERKNS0_21PutObjectByUrlRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PutObjectByUrl(const AlibabaCloud::OSS::PutObjectByUrlRequest &request) const {
    return client_->PutObjectByUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002e001c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14PutObjectByUrlERKSsRKSt10shared_ptrISdE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PutObjectByUrl(std::string const& a0, std::shared_ptr<std::iostream > const& a1) const {
    return client_->PutObjectByUrl(PutObjectByUrlRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002e0064
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14PutObjectByUrlERKSsRKSt10shared_ptrISdERKNS0_14ObjectMetaDataE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PutObjectByUrl(std::string const& a0, std::shared_ptr<std::iostream > const& a1, AlibabaCloud::OSS::ObjectMetaData const& a2) const {
    return client_->PutObjectByUrl(PutObjectByUrlRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002e00b0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient23InitiateMultipartUploadERKNS0_30InitiateMultipartUploadRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::InitiateMultipartUpload(const AlibabaCloud::OSS::InitiateMultipartUploadRequest &request) const {
    return client_->InitiateMultipartUpload(request);
}

// ADDRESS: FIRMWAREEXE 0x002e00dc
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient10UploadPartERKNS0_17UploadPartRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::UploadPart(const AlibabaCloud::OSS::UploadPartRequest &request) const {
    return client_->UploadPart(request);
}

// ADDRESS: FIRMWAREEXE 0x002e0108
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14UploadPartCopyERKNS0_21UploadPartCopyRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::UploadPartCopy(const AlibabaCloud::OSS::UploadPartCopyRequest &request) const {
    return client_->UploadPartCopy(request);
}

// ADDRESS: FIRMWAREEXE 0x002e0134
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient23CompleteMultipartUploadERKNS0_30CompleteMultipartUploadRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::CompleteMultipartUpload(const AlibabaCloud::OSS::CompleteMultipartUploadRequest &request) const {
    return client_->CompleteMultipartUpload(request);
}

// ADDRESS: FIRMWAREEXE 0x002e0160
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20AbortMultipartUploadERKNS0_27AbortMultipartUploadRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::AbortMultipartUpload(const AlibabaCloud::OSS::AbortMultipartUploadRequest &request) const {
    return client_->AbortMultipartUpload(request);
}

// ADDRESS: FIRMWAREEXE 0x002e018c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20ListMultipartUploadsERKNS0_27ListMultipartUploadsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListMultipartUploads(const AlibabaCloud::OSS::ListMultipartUploadsRequest &request) const {
    return client_->ListMultipartUploads(request);
}

// ADDRESS: FIRMWAREEXE 0x002e01b8
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient9ListPartsERKNS0_16ListPartsRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListParts(const AlibabaCloud::OSS::ListPartsRequest &request) const {
    return client_->ListParts(request);
}

// ---- Live-channel / RTMP / resumable tail (VA gap
// 0x002e01e4..0x002e13cc holds sourceless Async lambda bodies,
// no file binding; bodies resume in VA order below) ----

// ADDRESS: FIRMWAREEXE 0x002e13cc
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient20PutLiveChannelStatusERKNS0_27PutLiveChannelStatusRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PutLiveChannelStatus(const AlibabaCloud::OSS::PutLiveChannelStatusRequest &request) const {
    return client_->PutLiveChannelStatus(request);
}

// ADDRESS: FIRMWAREEXE 0x002e13f8
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14PutLiveChannelERKNS0_21PutLiveChannelRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PutLiveChannel(const AlibabaCloud::OSS::PutLiveChannelRequest &request) const {
    return client_->PutLiveChannel(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1424
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient15PostVodPlaylistERKNS0_22PostVodPlaylistRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::PostVodPlaylist(const AlibabaCloud::OSS::PostVodPlaylistRequest &request) const {
    return client_->PostVodPlaylist(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1450
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient14GetVodPlaylistERKNS0_21GetVodPlaylistRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetVodPlaylist(const AlibabaCloud::OSS::GetVodPlaylistRequest &request) const {
    return client_->GetVodPlaylist(request);
}

// ADDRESS: FIRMWAREEXE 0x002e147c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18GetLiveChannelStatERKNS0_25GetLiveChannelStatRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetLiveChannelStat(const AlibabaCloud::OSS::GetLiveChannelStatRequest &request) const {
    return client_->GetLiveChannelStat(request);
}

// ADDRESS: FIRMWAREEXE 0x002e14a8
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient18GetLiveChannelInfoERKNS0_25GetLiveChannelInfoRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetLiveChannelInfo(const AlibabaCloud::OSS::GetLiveChannelInfoRequest &request) const {
    return client_->GetLiveChannelInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002e14d4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient21GetLiveChannelHistoryERKNS0_28GetLiveChannelHistoryRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GetLiveChannelHistory(const AlibabaCloud::OSS::GetLiveChannelHistoryRequest &request) const {
    return client_->GetLiveChannelHistory(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1500
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient15ListLiveChannelERKNS0_22ListLiveChannelRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ListLiveChannel(const AlibabaCloud::OSS::ListLiveChannelRequest &request) const {
    return client_->ListLiveChannel(request);
}

// ADDRESS: FIRMWAREEXE 0x002e152c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient17DeleteLiveChannelERKNS0_24DeleteLiveChannelRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::DeleteLiveChannel(const AlibabaCloud::OSS::DeleteLiveChannelRequest &request) const {
    return client_->DeleteLiveChannel(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1558
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient21GenerateRTMPSignedUrlERKNS0_28GenerateRTMPSignedUrlRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::GenerateRTMPSignedUrl(const AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest &request) const {
    return client_->GenerateRTMPSignedUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1584
// SYMBOL: _ZN12AlibabaCloud3OSS9OssClient14DisableRequestEv
void AlibabaCloud::OSS::OssClient::DisableRequest() {
    client_->DisableRequest();
}

// ADDRESS: FIRMWAREEXE 0x002e15a4
// SYMBOL: _ZN12AlibabaCloud3OSS9OssClient13EnableRequestEv
void AlibabaCloud::OSS::OssClient::EnableRequest() {
    client_->EnableRequest();
}

// ADDRESS: FIRMWAREEXE 0x002e15c4
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient21ResumableUploadObjectERKNS0_19UploadObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ResumableUploadObject(const AlibabaCloud::OSS::UploadObjectRequest &request) const {
    return client_->ResumableUploadObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002e15f0
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient19ResumableCopyObjectERKNS0_22MultiCopyObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ResumableCopyObject(const AlibabaCloud::OSS::MultiCopyObjectRequest &request) const {
    return client_->ResumableCopyObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002e161c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssClient23ResumableDownloadObjectERKNS0_21DownloadObjectRequestE
AlibabaCloud::OSS::DummyOutcome AlibabaCloud::OSS::OssClient::ResumableDownloadObject(const AlibabaCloud::OSS::DownloadObjectRequest &request) const {
    return client_->ResumableDownloadObject(request);
}


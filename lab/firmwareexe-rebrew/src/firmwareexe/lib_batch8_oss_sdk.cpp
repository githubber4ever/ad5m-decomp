// AlibabaCloud::OSS SDK accessors (47 anchors defined here: 41 bound
// LIBRARY rows under -O0 -std=gnu++11 -fno-exceptions,
// note="aliyun-oss-cpp-sdk (master)", + 2 setRange LIBRARY rows at
// 0x00307f74/0x00307fac with no file= binding, note="aliyun-oss-cpp-sdk",
// stored cflags -std=c++11 -O0 -fPIC -fno-exceptions; both also EXACT
// under the bound-TU flags above, rebrew test checks all 47 anchors —
// including 4 verdict-only rows with no kind/note/file/name in toml:
// Client disable/enable/isEnableRequest 0x00350bc8..0x00350c08 (RELOC
// 100.0) and GeneratePresignedUrlRequest::setExpires 0x0030ade4 (RELOC
// 95.2 stored, 60/60B under the bound-TU -O0 flags) at the bound-TU -O0
// flags (VA-ordered between DeleteObjectVersionsRequest::setRequestPayer
// 0x00309060 and UploadPartRequest::setContentLength 0x0030b3f4 per
// firmwareExe .symtab; formerly appended after UploadPartRequest::Body
// 0x0030b494 out of VA order). Re-probed 2026-12-14, re-verified
// 2026-12-15: `match-lib --dry-run` on this TU matches all 47
// anchors (67 incl. weak helpers, skipped_existing=0), so these 4
// verdict-only rows still lack kind/note/file/name in toml only
// until the toml lane runs `match-lib --apply` (toml outside TU
// scope here); bind-source refuses C++/non-.c and source rebind
// refuses .cpp (source_ext=.c).
// The same --apply DID register 2 previously sourceless weak helpers
// emitted by this TU: _Z41__static_initialization_and_destruction_0ii
// @0x002c9f98 (72B RELOC) and _ZL18__gthread_active_pv @0x002cb0a4
// (34B RELOC), note="aliyun-oss-cpp-sdk (master)" (no file= binding).
// Bound-flag probe 2026-12-14 (rebrew 6.154.0): match-lib --dry-run
// matches 67 (42 EXACT + 25 RELOC, 2106B) = 47 anchors above + 20
// weak libstdc++/__gnu_cxx helpers (e.g. std::string construct,
// shared_ptr ctors, __atomic_add), all already registered LIBRARY
// sourceless (notes "libstdc++ (GCC 4.9.4)"/"aliyun-oss-cpp-sdk",
// no file=) — correctly not first-party FUNCTION; do not anchor
// them here. Archive cross-check: libstdc++.a dry-run matched 5
// (see ff_batch9_final_o2.cpp); libgcc.a matched 0.
// LIBRARY re-probe 2026-12-14 (rebrew 6.154.0; re-verified
// 2026-12-15): upstream libstdc++.a 5/170B all already LIBRARY
// (ctype rows mis-noted "Qt 4.8.6" in toml, out of scope); the 4
// verdict-only rows above still lack kind/note/file in toml —
// filled by toml-lane `rebrew match-lib --apply` on this TU
// (dry-run skipped_existing=0; toml outside TU scope here).
// Re-verified 2026-12-14 (AUTO_FIX, rebrew 6.154.0): bound-flag
// dry-run still 67 (42 EXACT + 25 RELOC, 2106B), 0 new; all 20
// weak helpers already LIBRARY sourceless. Archive probes:
// libgcc.a 0, libc_nonshared.a 5 CRT rows 0x003975d0..0x0039762c
// (1 EXACT + 4 RELOC, 96B) still unmatched in toml (re-probed
// 2026-12-15). Upstream adler32.c -O3 2 (1 EXACT adler32_z 754B +
// 1 RELOC adler32 4B) and minizip unzip.c -O0
// -I../../third_party/zlib/contrib/minizip -I../../third_party/zlib
// 34 (19 EXACT + 15 RELOC, 5114B; re-probed 2026-12-15, superseding
// the stale 21/1904B count) likewise already LIBRARY — no new
// match-lib --apply needed from this TU; toml writes out of scope.
// Cohesive single-namespace TU; definitions in firmwareExe .symtab VA order
// (0x002d7828..0x00371950), grouped under per-class section headers below;
// class declarations above stay grouped by owner.
// STT_FILE provenance (cpp_elf_import.py tus): 26 distinct upstream
// TUs -- OssRequest.cc x6, Client.cc x5, SelectObjectRequest.cc x4,
// GetLiveChannelStatResult.cc x4, GetObjectRequest.cc x2,
// UploadPartRequest.cc x2, Signer.cc x2, LifecycleRule.cc x2,
// GetLiveChannelInfoResult.cc x2, GetBucketInventoryConfigurationResult.cc
// x3, plus 16 singletons (PutObjectRequest, ServiceRequest,
// SetBucketAclRequest, GetObjectByUrlRequest, DeleteObjectsRequest,
// PutObjectByUrlRequest, RestoreObjectRequest,
// DeleteObjectVersionsRequest, GeneratePresignedUrlRequest,
// DownloadObjectRequest, GetBucketLifecycleResult, OutputFormat,
// CompleteMultipartUploadResult, ListPartsRequest,
// GenerateRTMPSignedUrlRequest). All share -O0 flags incompatible
// with first-party Qt -O2 TUs; check-in consolidation is already
// complete (one cohesive AlibabaCloud::OSS TU, per-class headers
// below). Upstream per-file split (Client.cc etc.) would need
// `rebrew match-lib --apply` + `source rehome` for LIBRARY rows
// (toml outside scope; rehome/rebind .cpp refusal re-probed
// 2026-12-14, rebrew 6.154.0 -- see ff_batch9_final_o2.cpp header).
// oss_sdk.cpp holds the remaining OSS classes at identical flags.
// Consolidation (2026-12-14, AUTO_FIX): per-class body headers now
// also name each upstream STT_FILE TU (e.g. OssRequest.cc x6
// 0x2dc308.., Client.cc x5 0x350460.., SelectObjectRequest.cc x4
// 0x3669b8..); no VA/body/flag moved (split needs match-lib/rehome
// owning LIBRARY rows; see above).
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <iostream>

namespace AlibabaCloud {
namespace OSS {

enum CannedAccessControlList { CannedAccessControlList_Default = 0 };
enum InventoryFormat { InventoryFormat_Default = 0 };
enum InventoryFrequency { InventoryFrequency_Default = 0 };
enum InventoryIncludedObjectVersions { InventoryIncludedObjectVersions_Default = 0 };
enum RequestPayer { RequestPayer_Default = 0 };
enum RuleStatus { RuleStatus_Default = 0 };
enum StorageClass { StorageClass_Default = 0 };
enum TierType { TierType_Default = 0 };

class InputFormat;
class HttpClient {
public:
    bool isEnable();
    void disable();
    void enable();
};

class ObjectMetaData {
public:
    void setExpirationTime(const std::string &v);
};

// Class declarations grouped by originating upstream TU in body/VA order
// (per-TU headers on bodies below); enums/HttpClient/ObjectMetaData hoisted above.
// OutputFormat defined once here (consolidation 2026-12-15: replaces the
// former fwd-decl + later empty definition): SelectObjectRequest
// (SelectObjectRequest.cc) precedes OutputFormat.cc in VA order but
// holds only OutputFormat* members; validate() body stays at its
// VA-ordered site below (0x0036a238).
class OutputFormat {
public:
    int validate() const;
private:
};

class PutObjectRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x40]; // OssObjectRequest base (bucket_/key_/requestPayer_/versionId_)
    std::shared_ptr<std::iostream> content_; // +0x40 upstream content_, returned by Body()
};

class OssRequest {
public:
    int validate() const;
private:
};

class OssObjectRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x38];
    RequestPayer m_requestPayer; // +0x38, set by setRequestPayer()
};

class OssResumableBaseRequest {
public:
    void setRequestPayer(RequestPayer v);
    uint64_t TrafficLimit() const;
    uint64_t PartSize() const;
    uint64_t ObjectSize() const;
private:
    uint8_t pad0_[0x38];
    uint64_t m_partSize;         // +0x38, returned by PartSize()
    uint64_t m_objectSize;       // +0x40, returned by ObjectSize()
    uint8_t pad1_[0x10];
    RequestPayer m_requestPayer; // +0x58, set by setRequestPayer()
    uint8_t pad2_[0x4];
    uint64_t m_trafficLimit;     // +0x60, returned by TrafficLimit()
};

class ServiceRequest {
public:
    std::string Path() const;
private:
    uint8_t pad0_[0x8];
    std::string m_path; // +0x08, returned by Path()
};

class SetBucketAclRequest {
public:
    void setAcl(CannedAccessControlList v);
private:
    uint8_t pad0_[0x38];
    CannedAccessControlList m_acl; // +0x38, set by setAcl()
};

// Body() @0x00307330 returns a null shared_ptr (movs r1,#0;
// bl shared_ptr(nullptr_t) @0x3073d8): no m_body member is read,
// so the empty class is exact, unlike PutObject*Request below.
class GetObjectByUrlRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
};

class DeleteObjectsRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x48];
    RequestPayer m_requestPayer; // +0x48, set by setRequestPayer()
};

class PutObjectByUrlRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x30];
    std::shared_ptr<std::iostream> m_body; // +0x30, returned by Body()
};

class GetObjectRequest {
public:
    void setRange(long long a, long long b);
    void setRange(long long a, long long b, bool standardMode);
private:
    uint8_t pad0_[0x40];
    // Upstream range_[2] @+0x40: setRange(i64,i64) stores to +0x40/+0x48,
    // sets +0x50=1 and clears +0x98; setRange(i64,i64,bool) stores the
    // bool to +0x98 instead. Corroborated by lib_batch9_oss_dtors_pic.cpp.
    int64_t range_[2]; // +0x40/+0x48 upstream range_[0]/[1], setRange() args
    bool rangeIsSet_;  // +0x50, set true by setRange()
    uint8_t pad1_[0x47];
    bool rangeIsStandardMode_; // +0x98 upstream rangeIsStandardMode_
};

class RestoreObjectRequest {
public:
    void setTierType(TierType v);
private:
    uint8_t pad0_[0x44];
    TierType m_tierType;     // +0x44, set by setTierType()
    bool m_hasTierType;      // +0x48, set true by setTierType()
};

class DeleteObjectVersionsRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x4c];
    RequestPayer m_requestPayer; // +0x4c, set by setRequestPayer()
};

// Stock setExpires @0x30ade4: std::to_string(arg) forwarded to
// ObjectMetaData::setExpirationTime on the subobject at +0x0c
// (lib_batch9_oss_methods.cpp GeneratePresignedUrlRequest layout:
// bucket +0x00, key +0x04, Http::Method +0x08, metaData +0x0c).
// Diverges from pinned upstream (expires_ = unixTime): binary wins.
class GeneratePresignedUrlRequest {
public:
    void setExpires(int64_t v);
private:
    // Upstream bucket_/key_/method_ (2 strings + int enum, 4B each
    // on ARM32) then metaData_; pads keep offsets, names evidenced
    // by upstream header + setExpires subobject site @0x30ade4.
    std::string bucket_; // +0x00
    std::string key_;    // +0x04
    int method_;         // +0x08 Http::Method
    ObjectMetaData metaData_; // +0x0c, setExpirationTime target
};

class UploadPartRequest {
public:
    void setContentLength(unsigned long long v);
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x48];
    std::shared_ptr<std::iostream> m_body; // +0x48, returned by Body()
    unsigned long long m_contentLength;    // +0x50, set by setContentLength()
    bool m_hasContentLength;               // +0x58, set true by setContentLength()
};

class DownloadObjectRequest {
public:
    void setRange(long long a, long long b);
private:
    uint8_t pad0_[0x6c];
    bool m_hasRange; // +0x6c, set true by setRange()
    uint8_t pad1_[0x3];
    int64_t m_rangeStart; // +0x70, first setRange() argument
    int64_t m_rangeEnd;   // +0x78, second setRange() argument
};

class Signer {
public:
    std::string name() const;
    std::string version() const;
private:
    uint8_t pad0_[0x8];
    std::string m_name;    // +0x08, returned by name()
    std::string m_version; // +0x0c, returned by version()
};

// Layout per OSS Client accessors in this TU: getRequestDateOffset()
// @0x350c4c loads [this+8], serviceName() @0x350460 returns the
// std::string at +0x10. disable/enable/isEnableRequest
// @0x350bc8..0x350c08 take the shared_ptr<HttpClient> at +0x78
// (this+120) ->operator-> then HttpClient::disable/enable/isEnable
// (upstream Client.cc, httpClient_ member after configuration_). Prefix
// span name follows the pad0_ convention of sibling classes below.
class Client {
public:
    void disableRequest();
    void enableRequest();
    bool isEnableRequest() const;
    std::string serviceName() const;
    uint64_t getRequestDateOffset() const;
private:
    uint8_t pad0_[0x8]; // +0x00..+0x07
    uint64_t m_requestDateOffset; // +0x08, returned by getRequestDateOffset()
    std::string m_serviceName;     // +0x10, returned by serviceName()
    uint8_t pad1_[0x64]; // +0x14..+0x77 (configuration_)
    std::shared_ptr<HttpClient> m_httpClient; // +0x78, ->disable/enable/isEnable
};

class InventoryOSSBucketDestination {
public:
    void setFormat(InventoryFormat v);
private:
    InventoryFormat m_format; // +0x00, set by setFormat()
};

class InventoryConfiguration {
public:
    void setSchedule(const InventoryFrequency &v);
    void setIncludedObjectVersions(const InventoryIncludedObjectVersions &v);
private:
    uint8_t pad0_[0x2c];
    InventoryFrequency m_schedule; // +0x2c, set by setSchedule()
    InventoryIncludedObjectVersions m_includedObjectVersions; // +0x30
};

class LifecycleRule {
public:
    void setStatus(RuleStatus v);
private:
    uint8_t pad0_[0x8];
    RuleStatus m_status; // +0x08, set by setStatus()
};

class LifeCycleExpiration {
public:
    void setCreatedBeforeDate(const std::string &v);
private:
    unsigned int m_createdBeforeDateFlags; // +0x00, cleared by setCreatedBeforeDate()
    std::string m_createdBeforeDate;       // +0x04, set by setCreatedBeforeDate()
};

class LifeCycleTransition {
public:
    void setStorageClass(StorageClass v);
private:
    uint8_t pad0_[0x8];
    StorageClass m_storageClass; // +0x08, set by setStorageClass()
};

class SelectObjectRequest {
public:
    uint64_t MaxSkippedRecordsAllowed() const;
    void setInputFormat(InputFormat &v);
    void setSkippedRecords(bool a, unsigned long long b);
    void setOutputFormat(OutputFormat &v);
private:
    uint8_t pad0_[0xa8];
    bool m_skippedRecords; // +0xa8, first setSkippedRecords() argument
    uint8_t pad1_[0x7];
    uint64_t m_maxSkippedRecordsAllowed; // +0xb0, returned by MaxSkippedRecordsAllowed()
    InputFormat* m_inputFormat;   // +0xb8, set by setInputFormat()
    OutputFormat* m_outputFormat; // +0xbc, set by setOutputFormat()
};

// OutputFormat full definition moved up with its sole fwd-decl
// site (see header note above); validate() body remains below.

class CompleteMultipartUploadResult {
public:
    uint64_t CRC64() const;
private:
    uint8_t pad0_[0x28];
    uint64_t m_crc64; // +0x28, returned by CRC64()
};

class ListPartsRequest {
public:
    void setPartNumberMarker(unsigned int v);
private:
    uint8_t pad0_[0x4c];
    unsigned int m_partNumberMarker; // +0x4c, set by setPartNumberMarker()
    bool m_hasPartNumberMarker;      // +0x50, set true by setPartNumberMarker()
};

class GetLiveChannelStatResult {
public:
    uint64_t AudioBandWidth() const;
    uint64_t FrameRate() const;
    uint64_t VideoBandWidth() const;
    uint64_t SampleRate() const;
private:
    uint8_t pad0_[0x20];
    uint64_t m_frameRate;     // +0x20, returned by FrameRate()
    uint64_t m_videoBandWidth; // +0x28, returned by VideoBandWidth()
    uint8_t pad1_[0x8];
    uint64_t m_sampleRate;    // +0x38, returned by SampleRate()
    uint64_t m_audioBandWidth; // +0x40, returned by AudioBandWidth()
};

class GetLiveChannelInfoResult {
public:
    uint64_t FragCount() const;
    uint64_t FragDuration() const;
private:
    uint8_t pad0_[0x20];
    uint64_t m_fragDuration; // +0x20, returned by FragDuration()
    uint64_t m_fragCount;    // +0x28, returned by FragCount()
};

class GenerateRTMPSignedUrlRequest {
public:
    uint64_t Expires() const;
private:
    uint8_t pad0_[0x40];
    uint64_t m_expires; // +0x40, returned by Expires()
};

// --- PutObjectRequest (0x002d7828) [PutObjectRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x002d7828
// SYMBOL: _ZNK12AlibabaCloud3OSS16PutObjectRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::PutObjectRequest::Body() const { return content_; }

// --- OssRequest (0x002dc308) [OssRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x002dc308
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest8validateEv
int AlibabaCloud::OSS::OssRequest::validate() const { return 0; }

// --- OssObjectRequest (0x002dc510) [OssRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x002dc510
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::OssObjectRequest::setRequestPayer(RequestPayer v) { m_requestPayer = v; }

// --- OssResumableBaseRequest (0x002dc85c..0x002dc9e8) [OssRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x002dc85c
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest8PartSizeEv
uint64_t AlibabaCloud::OSS::OssResumableBaseRequest::PartSize() const { return m_partSize; }

// ADDRESS: FIRMWAREEXE 0x002dc898
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest10ObjectSizeEv
uint64_t AlibabaCloud::OSS::OssResumableBaseRequest::ObjectSize() const { return m_objectSize; }

// ADDRESS: FIRMWAREEXE 0x002dc998
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::OssResumableBaseRequest::setRequestPayer(RequestPayer v) { m_requestPayer = v; }

// ADDRESS: FIRMWAREEXE 0x002dc9e8
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest12TrafficLimitEv
uint64_t AlibabaCloud::OSS::OssResumableBaseRequest::TrafficLimit() const { return m_trafficLimit; }

// --- ServiceRequest (0x002dd678) [ServiceRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x002dd678
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest4PathEv
std::string AlibabaCloud::OSS::ServiceRequest::Path() const { return m_path; }

// --- SetBucketAclRequest (0x00303968) [SetBucketAclRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00303968
// SYMBOL: _ZN12AlibabaCloud3OSS19SetBucketAclRequest6setAclENS0_23CannedAccessControlListE
void AlibabaCloud::OSS::SetBucketAclRequest::setAcl(CannedAccessControlList v) { m_acl = v; }

// --- GetObjectByUrlRequest (0x00307330) [GetObjectByUrlRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00307330
// SYMBOL: _ZNK12AlibabaCloud3OSS21GetObjectByUrlRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::GetObjectByUrlRequest::Body() const { return nullptr; }

// --- DeleteObjectsRequest (0x00307538) [DeleteObjectsRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00307538
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::DeleteObjectsRequest::setRequestPayer(RequestPayer v) { m_requestPayer = v; }

// --- PutObjectByUrlRequest (0x00307d0c) [PutObjectByUrlRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00307d0c
// SYMBOL: _ZNK12AlibabaCloud3OSS21PutObjectByUrlRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::PutObjectByUrlRequest::Body() const { return m_body; }

// --- GetObjectRequest (0x00307f74..0x00307fac) [GetObjectRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00307f74
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest8setRangeExx
void AlibabaCloud::OSS::GetObjectRequest::setRange(long long a, long long b) { range_[0] = a; range_[1] = b; rangeIsSet_ = true; rangeIsStandardMode_ = false; }

// ADDRESS: FIRMWAREEXE 0x00307fac
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest8setRangeExxb
void AlibabaCloud::OSS::GetObjectRequest::setRange(long long a, long long b, bool standardMode) { range_[0] = a; range_[1] = b; rangeIsSet_ = true; rangeIsStandardMode_ = standardMode; }

// --- RestoreObjectRequest (0x00308c80) [RestoreObjectRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00308c80
// SYMBOL: _ZN12AlibabaCloud3OSS20RestoreObjectRequest11setTierTypeENS0_8TierTypeE
void AlibabaCloud::OSS::RestoreObjectRequest::setTierType(TierType v) { m_tierType = v; m_hasTierType = true; }

// --- DeleteObjectVersionsRequest (0x00309060) [DeleteObjectVersionsRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00309060
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest15setRequestPayerENS0_12RequestPayerE
void AlibabaCloud::OSS::DeleteObjectVersionsRequest::setRequestPayer(RequestPayer v) { m_requestPayer = v; }

// --- GeneratePresignedUrlRequest (0x0030ade4) [GeneratePresignedUrlRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x0030ade4
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest10setExpiresEx
void AlibabaCloud::OSS::GeneratePresignedUrlRequest::setExpires(int64_t v) { metaData_.setExpirationTime(std::to_string(v)); }

// --- UploadPartRequest (0x0030b3f4..0x0030b494) [UploadPartRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x0030b3f4
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest16setContentLengthEy
void AlibabaCloud::OSS::UploadPartRequest::setContentLength(unsigned long long v) { m_contentLength = v; m_hasContentLength = true; }

// ADDRESS: FIRMWAREEXE 0x0030b494
// SYMBOL: _ZNK12AlibabaCloud3OSS17UploadPartRequest4BodyEv
std::shared_ptr<std::iostream> AlibabaCloud::OSS::UploadPartRequest::Body() const { return m_body; }

// --- DownloadObjectRequest (0x00328e24) [DownloadObjectRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00328e24
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequest8setRangeExx
void AlibabaCloud::OSS::DownloadObjectRequest::setRange(long long a, long long b) { m_rangeStart = a; m_rangeEnd = b; m_hasRange = true; }

// --- Signer (0x0035018c..0x003501c4) [Signer.cc] ---
// ADDRESS: FIRMWAREEXE 0x0035018c
// SYMBOL: _ZNK12AlibabaCloud3OSS6Signer4nameEv
std::string AlibabaCloud::OSS::Signer::name() const { return m_name; }

// ADDRESS: FIRMWAREEXE 0x003501c4
// SYMBOL: _ZNK12AlibabaCloud3OSS6Signer7versionEv
std::string AlibabaCloud::OSS::Signer::version() const { return m_version; }

// --- Client (0x00350460..0x00350c4c) [Client.cc] ---
// ADDRESS: FIRMWAREEXE 0x00350460
// SYMBOL: _ZNK12AlibabaCloud3OSS6Client11serviceNameEv
std::string AlibabaCloud::OSS::Client::serviceName() const { return m_serviceName; }

// ADDRESS: FIRMWAREEXE 0x00350bc8
// SYMBOL: _ZN12AlibabaCloud3OSS6Client14disableRequestEv
void AlibabaCloud::OSS::Client::disableRequest() { m_httpClient->disable(); }

// ADDRESS: FIRMWAREEXE 0x00350be8
// SYMBOL: _ZN12AlibabaCloud3OSS6Client13enableRequestEv
void AlibabaCloud::OSS::Client::enableRequest() { m_httpClient->enable(); }

// ADDRESS: FIRMWAREEXE 0x00350c08
// SYMBOL: _ZNK12AlibabaCloud3OSS6Client15isEnableRequestEv
bool AlibabaCloud::OSS::Client::isEnableRequest() const { return m_httpClient->isEnable(); }

// ADDRESS: FIRMWAREEXE 0x00350c4c
// SYMBOL: _ZNK12AlibabaCloud3OSS6Client20getRequestDateOffsetEv
uint64_t AlibabaCloud::OSS::Client::getRequestDateOffset() const { return m_requestDateOffset; }

// --- InventoryOSSBucketDestination (0x00358408) [GetBucketInventoryConfigurationResult.cc] ---
// ADDRESS: FIRMWAREEXE 0x00358408
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination9setFormatENS0_15InventoryFormatE
void AlibabaCloud::OSS::InventoryOSSBucketDestination::setFormat(InventoryFormat v) { m_format = v; }

// --- InventoryConfiguration (0x003586ec..0x00358708) [GetBucketInventoryConfigurationResult.cc] ---
// ADDRESS: FIRMWAREEXE 0x003586ec
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration11setScheduleERKNS0_18InventoryFrequencyE
void AlibabaCloud::OSS::InventoryConfiguration::setSchedule(const InventoryFrequency &v) { m_schedule = v; }

// ADDRESS: FIRMWAREEXE 0x00358708
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration25setIncludedObjectVersionsERKNS0_31InventoryIncludedObjectVersionsE
void AlibabaCloud::OSS::InventoryConfiguration::setIncludedObjectVersions(const InventoryIncludedObjectVersions &v) { m_includedObjectVersions = v; }

// --- LifecycleRule (0x0035b708) [GetBucketLifecycleResult.cc] ---
// ADDRESS: FIRMWAREEXE 0x0035b708
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule9setStatusENS0_10RuleStatusE
void AlibabaCloud::OSS::LifecycleRule::setStatus(RuleStatus v) { m_status = v; }

// --- LifeCycleExpiration (0x0036045c) [LifecycleRule.cc] ---
// ADDRESS: FIRMWAREEXE 0x0036045c
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleExpiration20setCreatedBeforeDateERKSs
void AlibabaCloud::OSS::LifeCycleExpiration::setCreatedBeforeDate(const std::string &v) { m_createdBeforeDate = v; m_createdBeforeDateFlags = 0; }

// --- LifeCycleTransition (0x003604c4) [LifecycleRule.cc] ---
// ADDRESS: FIRMWAREEXE 0x003604c4
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransition15setStorageClassENS0_12StorageClassE
void AlibabaCloud::OSS::LifeCycleTransition::setStorageClass(StorageClass v) { m_storageClass = v; }

// --- SelectObjectRequest (0x003669b8..0x00366a44) [SelectObjectRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x003669b8
// SYMBOL: _ZNK12AlibabaCloud3OSS19SelectObjectRequest24MaxSkippedRecordsAllowedEv
uint64_t AlibabaCloud::OSS::SelectObjectRequest::MaxSkippedRecordsAllowed() const { return m_maxSkippedRecordsAllowed; }

// ADDRESS: FIRMWAREEXE 0x003669d4
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequest17setSkippedRecordsEby
void AlibabaCloud::OSS::SelectObjectRequest::setSkippedRecords(bool a, unsigned long long b) { m_skippedRecords = a; m_maxSkippedRecordsAllowed = b; }

// ADDRESS: FIRMWAREEXE 0x00366a28
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequest14setInputFormatERNS0_11InputFormatE
void AlibabaCloud::OSS::SelectObjectRequest::setInputFormat(InputFormat &v) { m_inputFormat = &v; }

// ADDRESS: FIRMWAREEXE 0x00366a44
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequest15setOutputFormatERNS0_12OutputFormatE
void AlibabaCloud::OSS::SelectObjectRequest::setOutputFormat(OutputFormat &v) { m_outputFormat = &v; }

// --- OutputFormat (0x0036a238) [OutputFormat.cc] ---
// ADDRESS: FIRMWAREEXE 0x0036a238
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat8validateEv
int AlibabaCloud::OSS::OutputFormat::validate() const { return 0; }

// --- CompleteMultipartUploadResult (0x0036c710) [CompleteMultipartUploadResult.cc] ---
// ADDRESS: FIRMWAREEXE 0x0036c710
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult5CRC64Ev
uint64_t AlibabaCloud::OSS::CompleteMultipartUploadResult::CRC64() const { return m_crc64; }

// --- ListPartsRequest (0x0036ed58) [ListPartsRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x0036ed58
// SYMBOL: _ZN12AlibabaCloud3OSS16ListPartsRequest19setPartNumberMarkerEj
void AlibabaCloud::OSS::ListPartsRequest::setPartNumberMarker(unsigned int v) { m_partNumberMarker = v; m_hasPartNumberMarker = true; }

// --- GetLiveChannelStatResult (0x003706b4..0x00370720) [GetLiveChannelStatResult.cc] ---
// ADDRESS: FIRMWAREEXE 0x003706b4
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult9FrameRateEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::FrameRate() const { return m_frameRate; }

// ADDRESS: FIRMWAREEXE 0x003706d0
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult14VideoBandWidthEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::VideoBandWidth() const { return m_videoBandWidth; }

// ADDRESS: FIRMWAREEXE 0x00370704
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10SampleRateEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::SampleRate() const { return m_sampleRate; }

// ADDRESS: FIRMWAREEXE 0x00370720
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult14AudioBandWidthEv
uint64_t AlibabaCloud::OSS::GetLiveChannelStatResult::AudioBandWidth() const { return m_audioBandWidth; }

// --- GetLiveChannelInfoResult (0x00370be8..0x00370c04) [GetLiveChannelInfoResult.cc] ---
// ADDRESS: FIRMWAREEXE 0x00370be8
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult12FragDurationEv
uint64_t AlibabaCloud::OSS::GetLiveChannelInfoResult::FragDuration() const { return m_fragDuration; }

// ADDRESS: FIRMWAREEXE 0x00370c04
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult9FragCountEv
uint64_t AlibabaCloud::OSS::GetLiveChannelInfoResult::FragCount() const { return m_fragCount; }

// --- GenerateRTMPSignedUrlRequest (0x00371950) [GenerateRTMPSignedUrlRequest.cc] ---
// ADDRESS: FIRMWAREEXE 0x00371950
// SYMBOL: _ZNK12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest7ExpiresEv
uint64_t AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest::Expires() const { return m_expires; }

} // namespace OSS
} // namespace AlibabaCloud

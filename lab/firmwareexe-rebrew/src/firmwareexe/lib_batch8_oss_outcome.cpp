#include <stdint.h>
#include <stddef.h>
#include <utility>
#include <string>
#include <memory>
#include <map>
#include <istream>
#include <vector>
#include <list>

// lib_batch8_oss_outcome.cpp -- AlibabaCloud::OSS::Outcome<...>
// instantiations (208 VAs, see rebrew-functions.toml file=this;
// original STT_FILE provenance: OssClientImpl.cc 168, OssClient.cc
// 12, ResumableUploader.cc 16, ResumableCopier.cc 5,
// ResumableDownloader.cc 4, Client.cc 3) --
// third-party Aliyun OSS C++ SDK template code, not first-party code.
// Explicit-instantiation tail below emits them; anchor comments live
// in rebrew metadata. Library attribution, not first-party TU
// consolidation: keep separate from lib_batch8_oss_sdk.cpp /
// lib_batch9_oss_*.cpp bodies. Flags are per-function in toml
// (all 208 rows here: -O0 -std=gnu++11 -fno-exceptions; verified
// rebrew test --no-promote 208/208: 180 RELOC + 28 EXACT). Merging
// with first-party -O2 TUs would violate the -O0/-O2 boundary.
// Layout evidence: upstream Outcome.h is { bool success_; E e_; R r_; }
// Stock ctor(R&&) @0x319774 stores success_ at +0x00, e_ at +0x04,
// r_ at +0x18 (OssError 16B = 4x std::string per upstream OssError.h);
// result stubs keep only size/alignment stock ctors touch (208 VAs:
// 180 RELOC + 28 EXACT per rebrew-functions.toml).
// Do not resize any member without full re-verification.
// Result members below are named only where upstream headers
// (third_party/aliyun-oss-cpp-sdk) + sibling def_pic/lib7
// _M-word layouts agree on offset/size -- spelled with real
// std::string/vector/list/uint64_t types at identical size/
// alignment, so Outcome<E,R> copy/move codegen must stay
// byte-identical (verified by rebrew test). Remaining pad_
// slots stay unnamed: no sibling accessor pins them yet.
// Extra weak emissions (not separately bound here): this TU also
// emits 125 further byte-matching library rows already attributed
// sourceless in rebrew-functions.toml (file=None; 112x note
// "aliyun-oss-cpp-sdk" + 12x "libstdc++ (GCC 4.9.4)" + 1x
// "aliyun-oss-cpp-sdk (master)"), verified by
// `rebrew match-lib --archive <this TU compiled -O0 -std=gnu++11
// -fno-exceptions> --dry-run` = 333 hits (141 EXACT + 192 RELOC;
// 208 bound here + 125 sourceless: std::move/std::forward helpers,
// libstdc++ __shared_count/_Sp_counted_base/__gthread helpers,
// shared_ptr<HttpResponse>).
// They stay sourceless (library-attributed): do not claim them for
// this file without a toml rehome (library-attribution lane), and do not suppress
// them -- suppressing would change Outcome codegen. Zero of the 333
// hits are FUNCTION-tagged in toml, so no first-party misattribution
// hides in this TU's weak emissions. The other weak definitions
// this TU emits have no firmwareExe counterpart
// (explicit-instantiation tail instantiates the full Outcome
// member set; stock kept only instantiated/cloned rows).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): 208 LIBRARY rows bound here (kind="LIBRARY", note="aliyun-oss-cpp-sdk (master)", toml file=list above; re-verified this TU's own archive dry-run 333 hits = 141 EXACT + 192 RELOC, 208 bound + 125 sourceless LIBRARY, zero FUNCTION-tagged);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's bound VAs except via the weak emissions above. Do not hand-edit toml.

namespace AlibabaCloud {
namespace OSS {

class OssError {
public:
    OssError();
    OssError(const OssError &);
    OssError(OssError &&);
    ~OssError();
private:
    // Canonical per oss_sdk.cpp (code_/message_/requestId_/host_,
    // 4x std::string = 16B; Outcome ctor stores r_ at +0x18).
    // Spelled as std::string here (was uint32_t[4]); Outcome copy/move
    // codegen must stay byte-identical -- verified by rebrew test.
    std::string code_;
    std::string message_;
    std::string requestId_;
    std::string host_;
};

struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};
typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;

class Error {
public:
    Error();
    Error(const Error &);
    Error(Error &&);
    ~Error();
private:
    // Canonical per oss_sdk.cpp Error (upstream Types.h/Error.h):
    // long status_ +0x00, code_/message_ strings +0x04/+0x08,
    // HeaderCollection (std::map, 24B) +0x0c; sizeof = 0x24, same
    // as former uint32_t[9]. Outcome ctors touch only size/
    // alignment here; verified by rebrew test.
    long status_;               // +0x00
    std::string code_;          // +0x04
    std::string message_;       // +0x08
    HeaderCollection headers_;  // +0x0c (24B -> sizeof 0x24)
};

// Canonical per upstream OssResult.h/OssObjectResult (third_party/
// aliyun-oss-cpp-sdk sdk/include/alibabacloud/oss/OssResult.h:
// protected bool parseDone_; std::string requestId_; OssObjectResult
// adds std::string versionId_; stock VoidResult C1 @0x316a94 calls
// OssResultC1Ev then stores vptr; ListObjectsResult C1 @0x3690c8
// calls OssResultC1Ev at +0x00). Layout identical to oss_sdk.cpp /
// lib_batch9_oss_result_ctors.cpp siblings (vptr+0x00, parseDone_
// +0x04, requestId_+0x08, sizeof 0x0c; OssObjectResult versionId_
// +0x0c, sizeof 0x10) -- former single-word pad_ understated both
// bases by 8B and contradicted the upstream comment above. Every
// Result stub below derives accordingly (ObjectMetaData/
// ServiceResult do not per upstream headers); Outcome codegen
// (r_ offset) is unchanged because derived pads below are never
// accessed by name here -- verified by rebrew test.
class OssResult {
public:
    OssResult();
    OssResult(const OssResult &);
    OssResult(OssResult &&);
    virtual ~OssResult();
private:
    bool parseDone_;            // +0x04 (after vptr; upstream parseDone_)
    uint8_t pad_0x05[3];        // +0x05..0x07 alignment to requestId_
    std::string requestId_;     // +0x08 (upstream requestId_)
};

class OssObjectResult : public OssResult {
public:
    OssObjectResult();
    OssObjectResult(const OssObjectResult &);
    OssObjectResult(OssObjectResult &&);
    virtual ~OssObjectResult();
private:
    std::string versionId_;     // +0x0c (upstream versionId_)
};

class AppendObjectResult : public OssObjectResult {
public:
    AppendObjectResult();
    AppendObjectResult(const AppendObjectResult &);
    AppendObjectResult(AppendObjectResult &&);
    ~AppendObjectResult();
private:
    // Upstream AppendObjectResult.h length_/crc64_ (2x uint64_t,
    // +0x10/+0x18; former single pad_ understated sizeof by 8B).
    // dtors_pic AppendObjectResult adds no members (D1 only);
    // Outcome copies/moves touch only size/alignment here.
    uint64_t length_; // +0x10
    uint64_t crc64_;  // +0x18
};

// Upstream model/Bucket.h + Owner.h (lib_batch9_oss_ctors_def.cpp
// Bucket @0x316a48: string C1s at +0x00/+0x04/+0x08/+0x0c/+0x10,
// storageClass enum word +0x14, Owner C1 at +0x18; sizeof 0x20).
// Outcome<OssError,Bucket> copy ctor @0x317504 calls BucketC1Ev at
// this+0x14 (success_+0x00, e_+0x04 16B, r_+0x14), proving the
// former uint32_t pad_ (4B) understated r_ by 28B. Declared (not
// defined) ctors keep Outcome copy/move codegen calling the stock
// symbols; verified by rebrew test.
class Owner {
public:
    Owner();
    Owner(const Owner &);
    Owner(Owner &&);
    ~Owner();
private:
    std::string id_;          // +0x00
    std::string displayName_; // +0x04 (8B total)
};

class Bucket {
public:
    Bucket();
    Bucket(const Bucket &);
    Bucket(Bucket &&);
    ~Bucket();
private:
    std::string location_;        // +0x00
    std::string name_;            // +0x04
    std::string creationDate_;    // +0x08
    std::string intranetEndpoint_; // +0x0c
    std::string extranetEndpoint_; // +0x10
    uint32_t storageClass_;       // +0x14 (upstream StorageClass enum word)
    Owner owner_;                 // +0x18 (8B -> sizeof 0x20)
};

class CompleteMultipartUploadResult : public OssObjectResult {
public:
    CompleteMultipartUploadResult();
    CompleteMultipartUploadResult(const CompleteMultipartUploadResult &);
    CompleteMultipartUploadResult(CompleteMultipartUploadResult &&);
    ~CompleteMultipartUploadResult();
private:
    // Upstream CompleteMultipartUploadResult.h + lib7 accessors
    // Location @0x36c698 (+0x10), Key @0x36c6b0 (+0x18), Content
    // @0x36c72c (+0x30); crc64_ @0x36c710 ldrd [#40]. Former 8B
    // pad_ understated sizeof (0x34 vs 8B); Outcome codegen
    // touches only size/alignment -- verified by rebrew test.
    std::string location_;     // +0x10 (upstream location_)
    std::string bucket_;       // +0x14 (upstream bucket_)
    std::string key_;          // +0x18 (upstream key_)
    std::string etag_;         // +0x1c (upstream etag_)
    std::string encodingType_; // +0x20 (upstream encodingType_)
    uint8_t pad_align_[4];     // +0x24..+0x27 alignment to crc64_
    uint64_t crc64_;           // +0x28 (upstream crc64_)
    std::string content_;      // +0x30 (upstream content_, sizeof 0x34)
};

class CopyObjectResult : public OssObjectResult {
public:
    CopyObjectResult();
    CopyObjectResult(const CopyObjectResult &);
    CopyObjectResult(CopyObjectResult &&);
    ~CopyObjectResult();
private:
    // Upstream CopyObjectResult.h + ctors_def_pic @0x368458
    // (ETag @+0x10, lastModified @+0x14, f2_ @+0x18 = sourceVersionId_
    // per upstream; former 4B pad_ understated sizeof by 8B).
    std::string etag_;            // +0x10 (upstream etag_)
    std::string lastModified_;    // +0x14
    std::string sourceVersionId_; // +0x18
};

class CreateSelectObjectMetaResult : public OssResult {
public:
    CreateSelectObjectMetaResult();
    CreateSelectObjectMetaResult(const CreateSelectObjectMetaResult &);
    CreateSelectObjectMetaResult(CreateSelectObjectMetaResult &&);
    ~CreateSelectObjectMetaResult();
private:
    // Upstream CreateSelectObjectMetaResult.h member order
    // bucket_/key_/offset_/totalScanned_/status_/splitsCount_/
    // rowsCount_/colsCount_/errorMessage_; dtors_pic @0x31f5c4
    // _M m0_/m1_ + p1_[40] + _M m2_ corroborates 0x40B tail
    // (strings 4B each pre-dual-ABI). Former 8B pad_ understated.
    std::string bucket_;       // +0x0c (upstream bucket_)
    std::string key_;          // +0x10 (upstream key_)
    uint64_t offset_;          // +0x18 (8-aligned after key_)
    uint64_t totalScanned_;    // upstream totalScanned_
    uint32_t status_;          // upstream status_
    uint32_t splitsCount_;     // upstream splitsCount_
    uint64_t rowsCount_;       // upstream rowsCount_
    uint32_t colsCount_;       // upstream colsCount_
    std::string errorMessage_; // upstream errorMessage_
};

class CreateSymlinkResult : public OssObjectResult {
public:
    CreateSymlinkResult();
    CreateSymlinkResult(const CreateSymlinkResult &);
    CreateSymlinkResult(CreateSymlinkResult &&);
    ~CreateSymlinkResult();
private:
    // Upstream CreateSymlinkResult.h etag_ (+0x10; result_ctors
    // string C1 adds r3,#16 @0x369cae on stock ctor).
    std::string etag_; // +0x10
};

class DeleteObjectResult : public OssObjectResult {
public:
    DeleteObjectResult();
    DeleteObjectResult(const DeleteObjectResult &);
    DeleteObjectResult(DeleteObjectResult &&);
    ~DeleteObjectResult();
private:
    // Upstream DeleteObjectResult.h bool deleteMarker_ (+0x10;
    // ctors_def_pic DeleteObjectResult() : m_deleteMarker(0)
    // @0x362cac, lib_batch7 DeleteMarker() accessor).
    bool deleteMarker_; // +0x10
};

class DeleteObjectTaggingResult : public OssObjectResult {
public:
    DeleteObjectTaggingResult();
    DeleteObjectTaggingResult(const DeleteObjectTaggingResult &);
    DeleteObjectTaggingResult(DeleteObjectTaggingResult &&);
    ~DeleteObjectTaggingResult();
private:
    // Upstream DeleteObjectTaggingResult.h / ctors_def_pic: no
    // added members; former 4B pad_ overstated sizeof.
};

class DeleteObjectVersionsResult : public OssResult {
public:
    DeleteObjectVersionsResult();
    DeleteObjectVersionsResult(const DeleteObjectVersionsResult &);
    DeleteObjectVersionsResult(DeleteObjectVersionsResult &&);
    ~DeleteObjectVersionsResult();
private:
    // Upstream DeleteObjectVersionsResult.h quiet_/deletedObjects_
    // (vector 12B); def_pic DeleteObjectVersionsResult() :
    // m_quiet(0) @0x364b24, _M m_deletedObjects @+0x10.
    bool quiet_;                              // +0x0c (upstream quiet_)
    uint8_t pad_align_[3];                    // +0x0d..+0x0f
    std::vector<std::string> deletedObjects_; // +0x10 (upstream DeletedObjectList vector stand-in)
};

class DeleteObjectsResult : public OssResult {
public:
    DeleteObjectsResult();
    DeleteObjectsResult(const DeleteObjectsResult &);
    DeleteObjectsResult(DeleteObjectsResult &&);
    ~DeleteObjectsResult();
private:
    // Upstream DeleteObjectsResult.h quiet_/keyList_ (list 12B);
    // def_pic DeleteObjectsResult() : m_quiet(0) @0x365c68,
    // _M m_keyList @+0x10. lib7 Quiet() bool @+0x0c.
    bool quiet_;                          // +0x0c (upstream quiet_)
    uint8_t pad_align_[3];                // +0x0d..+0x0f
    std::list<std::string> keyList_;      // +0x10 (upstream keyList_)
};

class GetBucketAclResult : public OssResult {
public:
    GetBucketAclResult();
    GetBucketAclResult(const GetBucketAclResult &);
    GetBucketAclResult(GetBucketAclResult &&);
    ~GetBucketAclResult();
private:
    // Upstream GetBucketAclResult.h owner_/acl_; owners_ is
    // 2x std::string (Owner above), acl_ is CannedAccessControlList
    // enum word. def_pic @0x359e54 single _M @+0x0c corroborates
    // first word only. Former 4B pad_ understated sizeof.
    Owner owner_;                 // +0x0c (upstream owner_, 8B)
    uint32_t acl_;                // +0x14 (upstream CannedAccessControlList word)
};

class GetBucketCorsResult : public OssResult {
public:
    GetBucketCorsResult();
    GetBucketCorsResult(const GetBucketCorsResult &);
    GetBucketCorsResult(GetBucketCorsResult &&);
    ~GetBucketCorsResult();
private:
    // Upstream GetBucketCorsResult.h ruleList_ (CORSRuleList =
    // std::list<CORSRule>, 12B); def_pic @0x35cee4 _M @+0x0c.
    struct CORSRule;
    std::list<CORSRule> ruleList_; // +0x0c (upstream ruleList_)
};

class GetBucketEncryptionResult : public OssResult {
public:
    GetBucketEncryptionResult();
    GetBucketEncryptionResult(const GetBucketEncryptionResult &);
    GetBucketEncryptionResult(GetBucketEncryptionResult &&);
    ~GetBucketEncryptionResult();
private:
    // Upstream GetBucketEncryptionResult.h SSEAlgorithm_/
    // KMSMasterKeyID_; def_pic @0x35a1dc uint8_t p0_[4] + _M f0_
    // @+0x10 matches enum word then string. Former 4B pad_ understated.
    uint32_t sseAlgorithm_;        // +0x0c (upstream SSEAlgorithm_ enum word)
    std::string kmsMasterKeyID_;   // +0x10 (upstream KMSMasterKeyID_)
};

class GetBucketInfoResult : public OssResult {
public:
    GetBucketInfoResult();
    GetBucketInfoResult(const GetBucketInfoResult &);
    GetBucketInfoResult(GetBucketInfoResult &&);
    ~GetBucketInfoResult();
private:
    // Upstream GetBucketInfoResult.h order; def_pic @0x3594c8
    // _M f0_..f4_ (5 strings), p1_[8] (storageClass+acl words),
    // _M f5_ (owner head), p2_[4], f6_ word, _M f7_, f8_ word,
    // _M f9_, f10_ word -- ctor inits f6_/f8_/f10_ (@+0x24/+0x2c/
    // +0x34 enum words). Spelled at identical offsets here.
    std::string location_;         // +0x0c (upstream location_)
    std::string name_;             // +0x10 (upstream name_)
    std::string creationDate_;     // +0x14 (upstream creationDate_)
    std::string intranetEndpoint_; // +0x18 (upstream intranetEndpoint_)
    std::string extranetEndpoint_; // +0x1c (upstream extranetEndpoint_)
    uint32_t storageClass_;        // +0x20 (upstream StorageClass enum word)
    uint32_t acl_;                 // +0x24 (upstream CannedAccessControlList word)
    Owner owner_;                  // +0x28 (upstream owner_, 8B)
    uint32_t dataRedundancyType_;  // +0x30 (upstream DataRedundancyType word)
    std::string comment_;          // +0x34 (upstream comment_)
    uint32_t sseAlgorithm_;        // +0x38 (upstream SSEAlgorithm word)
    std::string kmsMasterKeyID_;   // +0x3c (upstream kmsMasterKeyID_)
    uint32_t versioningStatus_;    // +0x40 (upstream VersioningStatus word)
};

// Canonical nested Inventory* layouts per upstream
// InventoryConfiguration.h (member order id_/isEnabled_/filter_/
// destination_/schedule_/includedObjectVersions_/optionalFields_;
// InventoryOSSBucketDestination format_/accountId_/roleArn_/bucket_/
// prefix_/encryption_; InventoryEncryption SSEOSS+flag/SSEKMS+flag).
// Stock InventoryConfiguration C1 @0x361010 proves offsets: string
// C1 @+0x00, strb 0 @+0x04, InventoryFilter C1 @+0x08, Inventory-
// Destination C1 @+0x0c, str 0 @+0x2c/+0x30 (schedule_/included-
// ObjectVersions_ enum words), vector<InventoryOptionalField> C1
// @+0x34 -> sizeof 0x40 (64B). Nested ctors: Filter string @+0x00
// (@0x360ea8); Destination forwards @+0x00 to
// InventoryOSSBucketDestination C1 @0x360fc4 (enum str @+0x00,
// strings @+0x04/+0x08/+0x0c/+0x10, Encryption C1 @+0x14);
// Encryption C1 @0x360f34 (SSEOSS C1 @+0x00, flag strb @+0x01,
// SSEKMS string C1 @+0x04, flag strb @+0x08) -> 12B. Former
// words_[8] stub understated sizeof by 32B (32B vs 64B); Outcome
// copy/move touches only size/alignment here -- verified by
// rebrew test.
class InventoryFilter {
public:
    InventoryFilter();
    InventoryFilter(const InventoryFilter &);
    InventoryFilter(InventoryFilter &&);
    ~InventoryFilter();
private:
    std::string prefix_; // +0x00 (upstream prefix_)
};
class InventorySSEOSS {
public:
    InventorySSEOSS();
    InventorySSEOSS(const InventorySSEOSS &);
    InventorySSEOSS(InventorySSEOSS &&);
    ~InventorySSEOSS();
};
class InventorySSEKMS {
public:
    InventorySSEKMS();
    InventorySSEKMS(const InventorySSEKMS &);
    InventorySSEKMS(InventorySSEKMS &&);
    ~InventorySSEKMS();
private:
    std::string keyId_; // +0x00 (upstream keyId_)
};
class InventoryEncryption {
public:
    InventoryEncryption();
    InventoryEncryption(const InventoryEncryption &);
    InventoryEncryption(InventoryEncryption &&);
    ~InventoryEncryption();
private:
    InventorySSEOSS inventorySSEOSS_;   // +0x00 (upstream inventorySSEOSS_, 1B empty)
    bool inventorySSEOSIsSet_;          // +0x01 (upstream inventorySSEOSIsSet_)
    uint8_t pad_align_[2];              // +0x02..+0x03 alignment to string
    InventorySSEKMS inventorySSEKMS_;   // +0x04 (upstream inventorySSEKMS_)
    bool inventorySSEKMSIsSet_;         // +0x08 (upstream inventorySSEKMSIsSet_, sizeof 12B)
    uint8_t reserved_tail_[3];          // +0x09..+0x0b (tail pad to 12B; Encryption C1 @0x360f34 touches only +0x00/+0x01/+0x04/+0x08)
};
class InventoryOSSBucketDestination {
public:
    InventoryOSSBucketDestination();
    InventoryOSSBucketDestination(const InventoryOSSBucketDestination &);
    InventoryOSSBucketDestination(InventoryOSSBucketDestination &&);
    ~InventoryOSSBucketDestination();
private:
    uint32_t format_;              // +0x00 (upstream InventoryFormat enum word)
    std::string accountId_;        // +0x04 (upstream accountId_)
    std::string roleArn_;          // +0x08 (upstream roleArn_)
    std::string bucket_;           // +0x0c (upstream bucket_)
    std::string prefix_;           // +0x10 (upstream prefix_)
    InventoryEncryption encryption_; // +0x14 (upstream encryption_, 12B -> sizeof 32B)
};
class InventoryDestination {
public:
    InventoryDestination();
    InventoryDestination(const InventoryDestination &);
    InventoryDestination(InventoryDestination &&);
    ~InventoryDestination();
private:
    InventoryOSSBucketDestination OSSBucketDestination_; // +0x00 (upstream InventoryOSSBucketDestination_)
};
class InventoryConfiguration {
public:
    InventoryConfiguration();
    InventoryConfiguration(const InventoryConfiguration &);
    InventoryConfiguration(InventoryConfiguration &&);
    ~InventoryConfiguration();
private:
    std::string id_;                                // +0x00 (upstream id_)
    bool isEnabled_;                                // +0x04 (upstream isEnabled_)
    uint8_t pad_align_[3];                          // +0x05..+0x07 alignment to filter_
    InventoryFilter filter_;                        // +0x08 (upstream filter_)
    InventoryDestination destination_;              // +0x0c (upstream destination_, 32B)
    uint32_t schedule_;                             // +0x2c (upstream InventoryFrequency enum word)
    uint32_t includedObjectVersions_;               // +0x30 (upstream InventoryIncludedObjectVersions enum word)
    std::vector<uint32_t> optionalFields_;          // +0x34 (upstream vector<InventoryOptionalField>, 12B -> sizeof 64B)
};

class GetBucketInventoryConfigurationResult : public OssResult {
public:
    GetBucketInventoryConfigurationResult();
    GetBucketInventoryConfigurationResult(const GetBucketInventoryConfigurationResult &);
    GetBucketInventoryConfigurationResult(GetBucketInventoryConfigurationResult &&);
    ~GetBucketInventoryConfigurationResult();
private:
    // Upstream GetBucketInventoryConfigurationResult.h
    // inventoryConfiguration_; stock C1 @0x357a00 calls
    // InventoryConfiguration C1 @+0x0c (sizeof now 64B, see above).
    InventoryConfiguration inventoryConfiguration_; // +0x0c (64B)
};

class GetBucketLifecycleResult : public OssResult {
public:
    GetBucketLifecycleResult();
    GetBucketLifecycleResult(const GetBucketLifecycleResult &);
    GetBucketLifecycleResult(GetBucketLifecycleResult &&);
    ~GetBucketLifecycleResult();
private:
    // Upstream GetBucketLifecycleResult.h lifecycleRuleList_
    // (LifecycleRuleList = std::vector<LifecycleRule>, 12B);
    // def_pic @0x35a9fc _M @+0x0c.
    struct LifecycleRule;
    std::vector<LifecycleRule> lifecycleRuleList_; // +0x0c (upstream lifecycleRuleList_, 12B)
};

class GetBucketLocationResult : public OssResult {
public:
    GetBucketLocationResult();
    GetBucketLocationResult(const GetBucketLocationResult &);
    GetBucketLocationResult(GetBucketLocationResult &&);
    ~GetBucketLocationResult();
private:
    // Upstream GetBucketLocationResult.h location_; def_pic
    // @0x35d708 _M f0_ @+0x0c.
    std::string location_; // +0x0c (upstream location_)
};

class GetBucketLoggingResult : public OssResult {
public:
    GetBucketLoggingResult();
    GetBucketLoggingResult(const GetBucketLoggingResult &);
    GetBucketLoggingResult(GetBucketLoggingResult &&);
    ~GetBucketLoggingResult();
private:
    // Upstream GetBucketLoggingResult.h targetBucket_/targetPrefix_;
    // def_pic @0x35f16c _M f0_/f1_.
    std::string targetBucket_; // +0x0c (upstream targetBucket_)
    std::string targetPrefix_; // +0x10 (upstream targetPrefix_)
};

class GetBucketPaymentResult : public OssResult {
public:
    GetBucketPaymentResult();
    GetBucketPaymentResult(const GetBucketPaymentResult &);
    GetBucketPaymentResult(GetBucketPaymentResult &&);
    ~GetBucketPaymentResult();
private:
    // Upstream GetBucketPaymentResult.h payer_ (RequestPayer
    // enum class word); def_pic @0x35a7b8 empty private (word
    // uninitialised in stock ctor, size via Outcome only).
    uint32_t payer_; // +0x0c (upstream RequestPayer enum word)
};

class GetBucketPolicyResult : public OssResult {
public:
    GetBucketPolicyResult();
    GetBucketPolicyResult(const GetBucketPolicyResult &);
    GetBucketPolicyResult(GetBucketPolicyResult &&);
    ~GetBucketPolicyResult();
private:
    // Upstream GetBucketPolicyResult.h policy_; def_pic @0x35efb0
    // _M f0_ @+0x0c.
    std::string policy_; // +0x0c (upstream policy_)
};

// Upstream QosConfiguration.h: 9x int64_t (72B). Spelled inline
// in Qos results below (no separate class needed for Outcome
// size/alignment); names per upstream header.
class GetBucketQosInfoResult : public OssResult {
public:
    GetBucketQosInfoResult();
    GetBucketQosInfoResult(const GetBucketQosInfoResult &);
    GetBucketQosInfoResult(GetBucketQosInfoResult &&);
    ~GetBucketQosInfoResult();
private:
    // Upstream GetBucketQosInfoResult.h qosInfo_ (QosConfiguration,
    // 9x int64_t); def_pic @0x35f724 p0_[4] + _M f0_ corroborates
    // 8-aligned tail head. Former 8B pad_ understated sizeof.
    uint8_t pad_align_[4];          // +0x0c..+0x0f alignment to int64_t
    int64_t totalUploadBandwidth_;  // +0x10 (upstream QosConfiguration)
    int64_t intranetUploadBandwidth_;
    int64_t extranetUploadBandwidth_;
    int64_t totalDownloadBandwidth_;
    int64_t intranetDownloadBandwidth_;
    int64_t extranetDownloadBandwidth_;
    int64_t totalQps_;
    int64_t intranetQps_;
    int64_t extranetQps_;           // +0x50 (qosInfo_ 72B, sizeof 0x58)
};

class GetBucketRefererResult : public OssResult {
public:
    GetBucketRefererResult();
    GetBucketRefererResult(const GetBucketRefererResult &);
    GetBucketRefererResult(GetBucketRefererResult &&);
    ~GetBucketRefererResult();
private:
    // Upstream GetBucketRefererResult.h refererList_/
    // allowEmptyReferer_; def_pic @0x35a49c _M @+0x0c (vector head).
    std::vector<std::string> refererList_; // +0x0c (upstream RefererList vector, 12B)
    bool allowEmptyReferer_;               // +0x18 (upstream allowEmptyReferer_)
};

class GetBucketStatResult : public OssResult {
public:
    GetBucketStatResult();
    GetBucketStatResult(const GetBucketStatResult &);
    GetBucketStatResult(GetBucketStatResult &&);
    ~GetBucketStatResult();
private:
    // Upstream GetBucketStatResult.h: 13x uint64_t storage_ ...
    // coldArchiveObjectCount_; dtors_pic @0x320098 empty private
    // (no _M words; scalar tail only). Former 8B pad_ understated.
    uint8_t pad_align_[4];       // +0x0c..+0x0f alignment to uint64_t
    uint64_t storage_;           // +0x10 (upstream storage_)
    uint64_t objectCount_;       // upstream objectCount_
    uint64_t multipartUploadCount_;
    uint64_t liveChannelCount_;
    uint64_t lastModifiedTime_;
    uint64_t standardStorage_;
    uint64_t standardObjectCount_;
    uint64_t infrequentAccessStorage_;
    uint64_t infrequentAccessObjectCount_;
    uint64_t archiveStorage_;
    uint64_t archiveObjectCount_;
    uint64_t coldArchiveStorage_;
    uint64_t coldArchiveObjectCount_; // sizeof 0x78
};

class GetBucketStorageCapacityResult : public OssResult {
public:
    GetBucketStorageCapacityResult();
    GetBucketStorageCapacityResult(const GetBucketStorageCapacityResult &);
    GetBucketStorageCapacityResult(GetBucketStorageCapacityResult &&);
    ~GetBucketStorageCapacityResult();
private:
    // Upstream GetBucketStorageCapacityResult.h storageCapacity_
    // (int64_t); dtors_pic @0x31ffd4 empty private. Former 8B
    // pad_ at +0x0c misaligned the int64_t (needs 8-align).
    uint8_t pad_align_[4];     // +0x0c..+0x0f alignment to int64_t
    int64_t storageCapacity_;  // +0x10 (upstream storageCapacity_)
};

class GetBucketTaggingResult : public OssResult {
public:
    GetBucketTaggingResult();
    GetBucketTaggingResult(const GetBucketTaggingResult &);
    GetBucketTaggingResult(GetBucketTaggingResult &&);
    ~GetBucketTaggingResult();
private:
    // Upstream GetBucketTaggingResult.h tagging_ (Tagging =
    // vector<Tag> tagSet_, 12B stand-in); def_pic @0x35d938
    // _M @+0x0c (vector head).
    struct Tag;
    std::vector<Tag> tagging_; // +0x0c (upstream tagging_, vector 12B)
};

class GetBucketVersioningResult : public OssResult {
public:
    GetBucketVersioningResult();
    GetBucketVersioningResult(const GetBucketVersioningResult &);
    GetBucketVersioningResult(GetBucketVersioningResult &&);
    ~GetBucketVersioningResult();
private:
    // Upstream GetBucketVersioningResult.h status_
    // (VersioningStatus enum word); def_pic @0x35d4bc
    // uint32_t f0_ init 0 @+0x0c.
    uint32_t status_; // +0x0c (upstream status_ VersioningStatus word)
};

class GetBucketWebsiteResult : public OssResult {
public:
    GetBucketWebsiteResult();
    GetBucketWebsiteResult(const GetBucketWebsiteResult &);
    GetBucketWebsiteResult(GetBucketWebsiteResult &&);
    ~GetBucketWebsiteResult();
private:
    // Upstream GetBucketWebsiteResult.h indexDocument_/
    // errorDocument_; def_pic @0x35f438 _M f0_/f1_.
    std::string indexDocument_; // +0x0c (upstream indexDocument_)
    std::string errorDocument_; // +0x10 (upstream errorDocument_)
};

class GetBucketWormResult : public OssResult {
public:
    GetBucketWormResult();
    GetBucketWormResult(const GetBucketWormResult &);
    GetBucketWormResult(GetBucketWormResult &&);
    ~GetBucketWormResult();
private:
    // Upstream GetBucketWormResult.h wormId_/creationDate_/
    // state_/day_; def_pic @0x35769c _M f0_/f1_/f2_ + uint32_t
    // f3_ init 0 @+0x18.
    std::string wormId_;      // +0x0c (upstream wormId_)
    std::string creationDate_; // +0x10 (upstream creationDate_)
    std::string state_;       // +0x14 (upstream state_)
    uint32_t day_;            // +0x18 (upstream day_)
};

class GetLiveChannelHistoryResult : public OssResult {
public:
    GetLiveChannelHistoryResult();
    GetLiveChannelHistoryResult(const GetLiveChannelHistoryResult &);
    GetLiveChannelHistoryResult(GetLiveChannelHistoryResult &&);
    ~GetLiveChannelHistoryResult();
private:
    // Upstream GetLiveChannelHistoryResult.h recordList_
    // (LiveRecordVec = vector<LiveRecord>, 12B); lib7
    // LiveRecordList() @0x370f8c, def_pic _M m_liveRecordList
    // @+0x0c, dtors_pic _M m0_.
    struct LiveRecord;
    std::vector<LiveRecord> recordList_; // +0x0c (upstream recordList_, vector 12B)
};

class GetLiveChannelInfoResult : public OssResult {
public:
    GetLiveChannelInfoResult();
    GetLiveChannelInfoResult(const GetLiveChannelInfoResult &);
    GetLiveChannelInfoResult(GetLiveChannelInfoResult &&);
    ~GetLiveChannelInfoResult();
private:
    // Upstream GetLiveChannelInfoResult.h channelType_/status_/
    // description_/playListName_/fragDuration_/fragCount_; lib7
    // accessors Type @0x370bd0>Status @0x370bb8>Description
    // @0x370ba0>PlaylistName @0x370c20 pin string/enum order.
    std::string channelType_;     // +0x0c (upstream channelType_)
    uint32_t status_;             // +0x10 (upstream LiveChannelStatus word)
    std::string description_;     // +0x14 (upstream description_)
    std::string playListName_;    // +0x18 (upstream playListName_)
    uint8_t pad_align_[4];        // +0x1c..+0x1f alignment to uint64_t
    uint64_t fragDuration_;       // +0x20 (upstream fragDuration_)
    uint64_t fragCount_;          // +0x28 (upstream fragCount_, sizeof 0x30)
};

class GetLiveChannelStatResult : public OssResult {
public:
    GetLiveChannelStatResult();
    GetLiveChannelStatResult(const GetLiveChannelStatResult &);
    GetLiveChannelStatResult(GetLiveChannelStatResult &&);
    ~GetLiveChannelStatResult();
private:
    // Upstream GetLiveChannelStatResult.h order; lib7 accessors
    // pin m_connectedTime/m_status/m_remoteAddr/m_width/m_height
    // and tail frag words @+0x20..+0x48 (standalone pad0_[0xc]
    // there == OssResult base here).
    std::string connectedTime_;  // +0x0c (upstream connectedTime_)
    uint32_t status_;            // +0x10 (upstream LiveChannelStatus word)
    std::string remoteAddr_;     // +0x14 (upstream remoteAddr_)
    uint32_t width_;             // +0x18 (upstream width_)
    uint32_t height_;            // +0x1c (upstream height_)
    uint64_t frameRate_;         // +0x20 (upstream frameRate_, 8-aligned)
    uint64_t videoBandWidth_;    // +0x28 (upstream videoBandWidth_)
    std::string videoCodec_;     // +0x30 (upstream videoCodec_)
    uint8_t pad_align_[4];       // +0x34..+0x37 alignment to uint64_t
    uint64_t sampleRate_;        // +0x38 (upstream sampleRate_)
    uint64_t audioBandWidth_;    // +0x40 (upstream audioBandWidth_)
    std::string audioCodec_;     // +0x48 (upstream audioCodec_, sizeof 0x4c)
};

class GetObjectAclResult : public OssObjectResult {
public:
    GetObjectAclResult();
    GetObjectAclResult(const GetObjectAclResult &);
    GetObjectAclResult(GetObjectAclResult &&);
    ~GetObjectAclResult();
private:
    // Upstream GetObjectAclResult.h owner_/acl_; def_pic
    // @0x363114 _M f0_ @+0x10 (owner head). Former 4B pad_
    // understated sizeof (Owner 8B + acl word).
    Owner owner_;  // +0x10 (upstream owner_, 8B)
    uint32_t acl_; // +0x18 (upstream CannedAccessControlList word, sizeof 0x1c)
};

class ObjectMetaData {
public:
    ObjectMetaData();
    ObjectMetaData(const ObjectMetaData &);
    ObjectMetaData(ObjectMetaData &&);
    ~ObjectMetaData();
private:
    // Upstream ObjectMetaData.h: MetaData userMetaData_, metaData_;
    // (MetaData is HeaderCollection, std::map 24B). C1 @0x2d7dac:
    // map C1 at this+0, map C1 at this+24 (0x18) -> sizeof 48B.
    // No vtable/_ZTI for ObjectMetaData in .symtab (D1 only
    // @0x2d7dd0, 36B), so the non-virtual dtor here is correct;
    // former 4B pad_ understated sizeof by 44B. Outcome r_ offset
    // (+20) is from OssError end, so Outcome codegen is unchanged.
    HeaderCollection userMetaData_; // +0x00 (24B)
    HeaderCollection metaData_;     // +0x18 (24B -> sizeof 48B)
};

class GetObjectResult : public OssObjectResult {
public:
    GetObjectResult();
    GetObjectResult(const GetObjectResult &);
    GetObjectResult(GetObjectResult &&);
    ~GetObjectResult();
private:
    // Upstream GetObjectResult.h bucket_/key_/metadata_/content_
    // (metadata_ is ObjectMetaData: upstream ObjectMetaData.h
    // userMetaData_/metaData_ HeaderCollection pair, 48B, C1
    // @0x2d7dac -- see ObjectMetaData below). Def_pic _M f0_/f1_
    // @+0x10/+0x14 = bucket_/key_; p1_[44]+_M f3_ tail = metadata_
    // remainder + content_ head (44B = 48B ObjectMetaData minus
    // its first 4B word under _M accounting, from +0x1c).
    // Former HeaderCollection metaData_ + opaque pad_tail_[20]
    // understated ObjectMetaData by 20B (48B vs 24B+20B span with
    // a phantom gap); named metadata_ restores upstream layout
    // with no Outcome codegen change (size/offsets verified).
    std::string bucket_;            // +0x10 (upstream bucket_)
    std::string key_;               // +0x14 (upstream key_)
    ObjectMetaData metadata_;       // +0x18 (upstream metadata_, 48B)
    std::shared_ptr<std::istream> content_; // +0x48 (upstream content_, 8B -> sizeof 0x50)
};

class GetObjectTaggingResult : public OssObjectResult {
public:
    GetObjectTaggingResult();
    GetObjectTaggingResult(const GetObjectTaggingResult &);
    GetObjectTaggingResult(GetObjectTaggingResult &&);
    ~GetObjectTaggingResult();
private:
    // Upstream GetObjectTaggingResult.h tagging_ (Tagging =
    // vector<Tag> 12B); def_pic @0x363544 _M f0_ @+0x10.
    struct Tag;
    std::vector<Tag> tagging_; // +0x10 (upstream tagging_, vector 12B)
};

class GetSymlinkResult : public OssObjectResult {
public:
    GetSymlinkResult();
    GetSymlinkResult(const GetSymlinkResult &);
    GetSymlinkResult(GetSymlinkResult &&);
    ~GetSymlinkResult();
private:
    // Upstream GetSymlinkResult.h symlink_/etag_ (+0x10/+0x14;
    // result_ctors @0x369eb6/0x369ec2 #16/#20 on string C1).
    std::string symlink_; // +0x10 (upstream symlink_)
    std::string etag_;    // +0x14
};

class GetUserQosInfoResult : public OssResult {
public:
    GetUserQosInfoResult();
    GetUserQosInfoResult(const GetUserQosInfoResult &);
    GetUserQosInfoResult(GetUserQosInfoResult &&);
    ~GetUserQosInfoResult();
private:
    // Upstream GetUserQosInfoResult.h region_/qosInfo_
    // (QosConfiguration 9x int64_t); stock C1 @0x35fe28 calls
    // QosConfigurationC1 at this+16 and move ctor @0x31860c
    // copies 72B at +16 (movs r2,#72 @0x31864c), so no pad:
    // region_ string ends at +0x10, already 8-aligned.
    std::string region_;              // +0x0c (upstream region_)
    int64_t totalUploadBandwidth_;    // +0x10 (upstream QosConfiguration)
    int64_t intranetUploadBandwidth_;
    int64_t extranetUploadBandwidth_;
    int64_t totalDownloadBandwidth_;
    int64_t intranetDownloadBandwidth_;
    int64_t extranetDownloadBandwidth_;
    int64_t totalQps_;
    int64_t intranetQps_;
    int64_t extranetQps_;             // +0x50 (sizeof 0x58)
};

class GetVodPlaylistResult : public OssResult {
public:
    GetVodPlaylistResult();
    GetVodPlaylistResult(const GetVodPlaylistResult &);
    GetVodPlaylistResult(GetVodPlaylistResult &&);
    ~GetVodPlaylistResult();
private:
    // Upstream GetVodPlaylistResult.h playListContent_; lib7
    // PlaylistContent() @0x3717ac, def_pic _M m_playlistContent
    // @+0x0c, dtors_pic _M m0_.
    std::string playListContent_; // +0x0c (upstream playListContent_)
};

class HttpResponse;
class InitiateBucketWormResult : public OssResult {
public:
    InitiateBucketWormResult();
    InitiateBucketWormResult(const InitiateBucketWormResult &);
    InitiateBucketWormResult(InitiateBucketWormResult &&);
    ~InitiateBucketWormResult();
private:
    // Upstream InitiateBucketWormResult.h wormId_; def_pic
    // @0x359cb4 _M f0_ @+0x0c.
    std::string wormId_; // +0x0c (upstream wormId_)
};

class InitiateMultipartUploadResult : public OssResult {
public:
    InitiateMultipartUploadResult();
    InitiateMultipartUploadResult(const InitiateMultipartUploadResult &);
    InitiateMultipartUploadResult(InitiateMultipartUploadResult &&);
    ~InitiateMultipartUploadResult();
private:
    // Upstream InitiateMultipartUploadResult.h bucket_/key_/
    // uploadId_/encodingType_; def_pic @0x36cd60 _M f0_/f1_/
    // m_uploadId @+0x14 + f3_ (@+0x18 = encodingType_ per upstream).
    std::string bucket_;       // +0x0c (upstream bucket_)
    std::string key_;          // +0x10 (upstream key_)
    std::string uploadId_;     // +0x14 (upstream uploadId_)
    std::string encodingType_; // +0x18 (upstream encodingType_)
};

class ListBucketInventoryConfigurationsResult : public OssResult {
public:
    ListBucketInventoryConfigurationsResult();
    ListBucketInventoryConfigurationsResult(const ListBucketInventoryConfigurationsResult &);
    ListBucketInventoryConfigurationsResult(ListBucketInventoryConfigurationsResult &&);
    ~ListBucketInventoryConfigurationsResult();
private:
    // Upstream ListBucketInventoryConfigurationsResult.h
    // inventoryConfigurationList_/isTruncated_/nextContinuationToken_;
    // stock C1 @0x35dd88: vector<InventoryConfiguration> C1 @+0x0c
    // (now canonical 64B element, see InventoryConfiguration above;
    // stock symbol _ZNSt6vectorIN12AlibabaCloud3OSS22Inventory-
    // ConfigurationESaIS2_EE @0x35e808), string C1 @+0x1c.
    std::vector<InventoryConfiguration> inventoryConfigurationList_; // +0x0c (vector 12B, 64B elements)
    bool isTruncated_;                                     // +0x18 (upstream isTruncated_)
    uint8_t pad_align_[3];                                 // +0x19..+0x1b
    std::string nextContinuationToken_;                    // +0x1c (upstream nextContinuationToken_)
};

class ListBucketsResult : public OssResult {
public:
    ListBucketsResult();
    ListBucketsResult(const ListBucketsResult &);
    ListBucketsResult(ListBucketsResult &&);
    ~ListBucketsResult();
private:
    // Upstream ListBucketsResult.h prefix_/marker_/nextMarker_/
    // isTruncated_/maxKeys_/buckets_; def_pic @0x3567c4 _M f0_/f1_/
    // f2_ + uint8_t f3_ init0 + uint32_t f4_ init0 + _M f5_.
    std::string prefix_;     // +0x0c (upstream prefix_)
    std::string marker_;     // +0x10 (upstream marker_)
    std::string nextMarker_; // +0x14 (upstream nextMarker_)
    bool isTruncated_;       // +0x18 (upstream isTruncated_)
    uint8_t pad_align_[3];   // +0x19..+0x1b
    uint32_t maxKeys_;       // +0x1c (upstream maxKeys_)
    std::vector<Bucket> buckets_; // +0x20 (upstream buckets_, vector 12B)
};

class ListLiveChannelResult : public OssResult {
public:
    ListLiveChannelResult();
    ListLiveChannelResult(const ListLiveChannelResult &);
    ListLiveChannelResult(ListLiveChannelResult &&);
    ~ListLiveChannelResult();
private:
    // Upstream ListLiveChannelResult.h prefix_/marker_/nextMarker_/
    // liveChannelList_/maxKeys_/isTruncated_; def_pic ctor
    // @0x36f284 vector C1 @+0x18, str 0 @+0x24, IsTruncated
    // ldrb @+0x28. Spelled at identical offsets (vector head
    // stand-in split as 12B vector + pad8 in def_pic).
    std::string prefix_;     // +0x0c (upstream prefix_)
    std::string marker_;     // +0x10 (upstream marker_)
    std::string nextMarker_; // +0x14 (upstream nextMarker_)
    struct LiveChannelInfo;
    std::vector<LiveChannelInfo> liveChannelList_; // +0x18 (upstream liveChannelList_, vector 12B)
    uint32_t maxKeys_;       // +0x24 (upstream maxKeys_; def_pic str [#36] @0x36f2ce)
    bool isTruncated_;       // +0x28 (upstream isTruncated_; ldrb [#40])
};

class ListMultipartUploadsResult : public OssResult {
public:
    ListMultipartUploadsResult();
    ListMultipartUploadsResult(const ListMultipartUploadsResult &);
    ListMultipartUploadsResult(ListMultipartUploadsResult &&);
    ~ListMultipartUploadsResult();
private:
    // Upstream ListMultipartUploadsResult.h bucket_/keyMarker_/
    // uploadIdMarker_/encodingType_/nextKeyMarker_/nextUploadIdMarker_/
    // maxUploads_/isTruncated_/commonPrefixes_/multipartUploadList_;
    // def_pic @0x36accc _M f0_..f5_ + uint32_t f6_ + uint8_t f7_ +
    // _M f8_ + p2_[8] + _M f9_ (ctor inits f6_/f7_).
    // NOTE p2_[8] is def_pic _M-word compensation (4B _M stand-in
    // for 12B vector needs +8B), not a real gap: former pad_tail_[8]
    // pushed multipartUploadList_ to +0x40 vs upstream +0x38.
    std::string bucket_;          // +0x0c (upstream bucket_)
    std::string keyMarker_;       // +0x10 (upstream keyMarker_)
    std::string uploadIdMarker_;  // +0x14 (upstream uploadIdMarker_)
    std::string encodingType_;    // +0x18 (upstream encodingType_)
    std::string nextKeyMarker_;   // +0x1c (upstream nextKeyMarker_)
    std::string nextUploadIdMarker_; // +0x20 (upstream nextUploadIdMarker_)
    uint32_t maxUploads_;         // +0x24 (upstream maxUploads_)
    bool isTruncated_;            // +0x28 (upstream isTruncated_)
    uint8_t pad_align_[3];        // +0x29..+0x2b
    std::vector<std::string> commonPrefixes_; // +0x2c (upstream CommonPrefixeList vector 12B)
    struct MultipartUpload;
    std::vector<MultipartUpload> multipartUploadList_; // +0x38 (upstream MultipartUploadList vector 12B)
};

class ListObjectVersionsResult : public OssResult {
public:
    ListObjectVersionsResult();
    ListObjectVersionsResult(const ListObjectVersionsResult &);
    ListObjectVersionsResult(ListObjectVersionsResult &&);
    ~ListObjectVersionsResult();
private:
    // Upstream ListObjectVersionsResult.h name_/prefix_/keyMarker_/
    // nextKeyMarker_/versionIdMarker_/nextVersionIdMarker_/delimiter_/
    // encodingType_/isTruncated_/maxKeys_/commonPrefixes_/
    // objectVersionSummarys_/deleteMarkerSummarys_; def_pic
    // @0x3610e0 _M f0_..f7_ + uint8_t f8_ + uint32_t f9_ + _M f10_ +
    // p2_[8]+_M f11_ + p3_[8]+_M f12_ (ctor inits f8_/f9_).
    // NOTE p2_/p3_[8] are def_pic _M-word compensation for 12B
    // vectors, not gaps (see ListMultipartUploadsResult); former
    // pads pushed both tail vectors +16B past upstream offsets.
    std::string name_;                // +0x0c (upstream name_)
    std::string prefix_;              // +0x10 (upstream prefix_)
    std::string keyMarker_;           // +0x14 (upstream keyMarker_)
    std::string nextKeyMarker_;       // +0x18 (upstream nextKeyMarker_)
    std::string versionIdMarker_;     // +0x1c (upstream versionIdMarker_)
    std::string nextVersionIdMarker_; // +0x20 (upstream nextVersionIdMarker_)
    std::string delimiter_;           // +0x24 (upstream delimiter_)
    std::string encodingType_;        // +0x28 (upstream encodingType_)
    bool isTruncated_;                // +0x2c (upstream isTruncated_)
    uint8_t pad_align_[3];            // +0x2d..+0x2f
    uint32_t maxKeys_;                // +0x30 (upstream maxKeys_)
    std::vector<std::string> commonPrefixes_; // +0x34 (upstream CommonPrefixeList vector 12B)
    struct ObjectVersionSummary;
    std::vector<ObjectVersionSummary> objectVersionSummarys_; // +0x40 (upstream vector 12B)
    struct DeleteMarkerSummary;
    std::vector<DeleteMarkerSummary> deleteMarkerSummarys_; // +0x4c (upstream vector 12B)
};

class ListObjectsResult : public OssResult {
public:
    ListObjectsResult();
    ListObjectsResult(const ListObjectsResult &);
    ListObjectsResult(ListObjectsResult &&);
    ~ListObjectsResult();
private:
    // Upstream ListObjectsResult.h name_/prefix_/marker_/delimiter_/
    // nextMarker_/encodingType_/isTruncated_/maxKeys_/commonPrefixes_/
    // objectSummarys_; def_pic @0x3690c8 _M f0_..f5_ + uint8_t f6_
    // init0 + uint32_t f7_ init0 + _M f8_ + p2_[8] + _M f9_.
    // NOTE p2_[8] is def_pic _M-word compensation, not a gap.
    std::string name_;          // +0x0c (upstream name_)
    std::string prefix_;        // +0x10 (upstream prefix_)
    std::string marker_;        // +0x14 (upstream marker_)
    std::string delimiter_;     // +0x18 (upstream delimiter_)
    std::string nextMarker_;    // +0x1c (upstream nextMarker_)
    std::string encodingType_;  // +0x20 (upstream encodingType_)
    bool isTruncated_;          // +0x24 (upstream isTruncated_)
    uint8_t pad_align_[3];      // +0x25..+0x27
    uint32_t maxKeys_;          // +0x28 (upstream maxKeys_)
    std::vector<std::string> commonPrefixes_; // +0x2c (upstream CommonPrefixeList vector 12B)
    struct ObjectSummary;
    std::vector<ObjectSummary> objectSummarys_; // +0x38 (upstream ObjectSummaryList vector 12B)
};

class ListObjectsV2Result : public OssResult {
public:
    ListObjectsV2Result();
    ListObjectsV2Result(const ListObjectsV2Result &);
    ListObjectsV2Result(ListObjectsV2Result &&);
    ~ListObjectsV2Result();
private:
    // Upstream ListObjectsV2Result.h name_/prefix_/startAfter_/
    // continuationToken_/nextContinuationToken_/delimiter_/
    // encodingType_/maxKeys_/keyCount_/isTruncated_/commonPrefixes_/
    // objectSummarys_; def_pic @0x363974 _M f0_..f6_ + uint32_t
    // f7_/f8_ init0 + uint8_t f9_ init0 + _M f10_ + p2_[8] + _M f11_.
    // NOTE p2_[8] is def_pic _M-word compensation, not a gap.
    std::string name_;                // +0x0c (upstream name_)
    std::string prefix_;              // +0x10 (upstream prefix_)
    std::string startAfter_;          // +0x14 (upstream startAfter_)
    std::string continuationToken_;   // +0x18 (upstream continuationToken_)
    std::string nextContinuationToken_; // +0x1c (upstream nextContinuationToken_)
    std::string delimiter_;           // +0x20 (upstream delimiter_)
    std::string encodingType_;        // +0x24 (upstream encodingType_)
    uint32_t maxKeys_;                // +0x28 (upstream maxKeys_)
    uint32_t keyCount_;               // +0x2c (upstream keyCount_)
    bool isTruncated_;                // +0x30 (upstream isTruncated_)
    uint8_t pad_align_[3];            // +0x31..+0x33
    std::vector<std::string> commonPrefixes_; // +0x34 (upstream CommonPrefixeList vector 12B)
    struct ObjectSummary;
    std::vector<ObjectSummary> objectSummarys_; // +0x40 (upstream ObjectSummaryList vector 12B)
};

class ListPartsResult : public OssResult {
public:
    ListPartsResult();
    ListPartsResult(const ListPartsResult &);
    ListPartsResult(ListPartsResult &&);
    ~ListPartsResult();
private:
    // Upstream ListPartsResult.h uploadId_/maxParts_/partNumberMarker_/
    // nextPartNumberMarker_/encodingType_/key_/bucket_/isTruncated_/
    // partList_; def_pic @0x36e388 ctor inits maxParts/partNumberMarker/
    // nextPartNumberMarker/isTruncated at pinned offsets.
    std::string uploadId_;            // +0x0c (upstream uploadId_)
    uint32_t maxParts_;               // +0x10 (upstream maxParts_)
    uint32_t partNumberMarker_;       // +0x14 (upstream partNumberMarker_)
    uint32_t nextPartNumberMarker_;   // +0x18 (upstream nextPartNumberMarker_)
    std::string encodingType_;        // +0x1c (upstream encodingType_)
    std::string key_;                 // +0x20 (upstream key_)
    std::string bucket_;              // +0x24 (upstream bucket_)
    bool isTruncated_;                // +0x28 (upstream isTruncated_)
    uint8_t pad_align_[3];            // +0x29..+0x2b
    struct Part;
    std::vector<Part> partList_;      // +0x2c (upstream PartList vector)
};

class PutLiveChannelResult : public OssResult {
public:
    PutLiveChannelResult();
    PutLiveChannelResult(const PutLiveChannelResult &);
    PutLiveChannelResult(PutLiveChannelResult &&);
    ~PutLiveChannelResult();
private:
    // Upstream PutLiveChannelResult.h publishUrl_/playUrl_; lib7
    // PublishUrl()/PlayUrl() @+0x0c/+0x10, def_pic _M m_publishUrl/
    // m_playUrl, dtors_pic _M m0_/m1_.
    std::string publishUrl_; // +0x0c (upstream publishUrl_)
    std::string playUrl_;    // +0x10 (upstream playUrl_)
};

class PutObjectResult : public OssObjectResult {
public:
    PutObjectResult();
    PutObjectResult(const PutObjectResult &);
    PutObjectResult(PutObjectResult &&);
    ~PutObjectResult();
private:
    // Upstream PutObjectResult.h eTag_/crc64_/content_
    // (+0x10 string, +0x18 uint64_t, +0x20 shared_ptr; ABI pads
    // +0x14..+0x17 before crc64_). Stock accessors: ETag @0x3665fd
    // adds #16, CRC64 @0x366615 ldrd [this,#24], Content @0x366631
    // adds #32; sizeof 0x28 (cf. lib_batch7_oss_sdk.cpp sibling).
    std::string eTag_;                          // +0x10 (upstream eTag_)
    uint64_t crc64_;                            // +0x18
    std::shared_ptr<std::istream> content_;     // +0x20 (8B, sizeof 0x28)
};

class RestoreObjectResult : public OssObjectResult {
public:
    RestoreObjectResult();
    RestoreObjectResult(const RestoreObjectResult &);
    RestoreObjectResult(RestoreObjectResult &&);
    ~RestoreObjectResult();
private:
    // Upstream RestoreObjectResult.h adds no members (HeaderCollection
    // ctor only); dtors_pic empty private matches. Former 4B pad_
    // overstated sizeof: Outcome copy/move size unchanged in stock.
};

class ServiceResult {
public:
    ServiceResult();
    ServiceResult(const ServiceResult &);
    ServiceResult(ServiceResult &&);
    // Upstream ServiceResult.h: virtual ~ServiceResult();
    // _ZTVN12AlibabaCloud3OSS13ServiceResultE @0x69d9d0 OBJECT 16
    // .data.rel.ro (sec22) = [0, _ZTI @0x69dc44, D1 @0x315d09,
    // D0 @0x315d5d]; _ZTI OBJECT 8 (base __class_type_info).
    // C1 @0x315cc0 stores vptr, then string C1 @+0x04, shared_ptr
    // C1 @+0x08, map C1 @+0x10 (0x10=16); D1 destroys map@+0x10,
    // shared_ptr@+0x08, string@+0x04. Former non-virtual 4B pad_
    // omitted the vtable and understated sizeof (44B).
    virtual ~ServiceResult();
private:
    std::string requestId_;                                  // +0x04
    std::shared_ptr<std::istream> payload_;                  // +0x08 (8B)
    HeaderCollection headerCollection_;                      // +0x10 (24B)
    int responseCode_;                                       // +0x28 (sizeof 44B)
};

class SetObjectAclResult : public OssObjectResult {
public:
    SetObjectAclResult();
    SetObjectAclResult(const SetObjectAclResult &);
    SetObjectAclResult(SetObjectAclResult &&);
    ~SetObjectAclResult();
private:
    // Upstream SetObjectAclResult.h adds no members (HeaderCollection
    // ctor only); ctors_def_pic empty private matches.
};

class SetObjectTaggingResult : public OssObjectResult {
public:
    SetObjectTaggingResult();
    SetObjectTaggingResult(const SetObjectTaggingResult &);
    SetObjectTaggingResult(SetObjectTaggingResult &&);
    ~SetObjectTaggingResult();
private:
    // Upstream SetObjectTaggingResult.h / ctors_def_pic: no added
    // members; former 4B pad_ overstated sizeof.
};

class UploadPartCopyResult : public OssObjectResult {
public:
    UploadPartCopyResult();
    UploadPartCopyResult(const UploadPartCopyResult &);
    UploadPartCopyResult(UploadPartCopyResult &&);
    ~UploadPartCopyResult();
private:
    // Upstream UploadPartCopyResult.h + dtors_pic @0x2f122c
    // (lastModified_/eTag_/sourceVersionId_ +0x10/+0x14/+0x18;
    // former 4B pad_ understated sizeof by 8B).
    std::string lastModified_;    // +0x10
    std::string eTag_;            // +0x14 (upstream eTag_)
    std::string sourceVersionId_; // +0x18
};

class VoidResult : public OssResult {
public:
    VoidResult();
    VoidResult(const VoidResult &);
    VoidResult(VoidResult &&);
    ~VoidResult();
private:
    // Upstream VoidResult.h: default ctor/dtor, no members;
    // ctors_def_pic empty private matches. Former 4B pad_ overstated.
};

template <typename E, typename R>
class Outcome {
public:
    Outcome() : success_(false), e_(), r_() {}
    Outcome(const E &e) : success_(false), e_(e), r_() {}
    Outcome(const R &r) : success_(true), e_(), r_(r) {}
    Outcome(E &&e) : success_(false), e_(std::forward<E>(e)), r_() {}
    Outcome(R &&r) : success_(true), e_(), r_(std::forward<R>(r)) {}
    Outcome(const Outcome &other) : success_(other.success_), e_(other.e_), r_(other.r_) {}
    Outcome(Outcome &&other) : success_(other.success_), e_(std::move(other.e_)), r_(std::move(other.r_)) {}
    ~Outcome() {}
    bool isSuccess() const { return success_; }
    const E &error() const { return e_; }
    const R &result() const { return r_; }
    E &error() { return e_; }
    R &result() { return r_; }
private:
    bool success_;
    E e_;
    R r_;
};

// 0x003169e8
// 0x0031720c
// 0x00317224
// 0x0031728c
// 0x003511a8
// 0x0035127c
// 0x00351328
template class Outcome<Error, std::shared_ptr<HttpResponse>>;
// 0x00319774
// 0x003197b0
// 0x003197e8
template class Outcome<OssError, AppendObjectResult>;
// 0x003174c8
// 0x00317504
template class Outcome<OssError, Bucket>;
// 0x0031a328
// 0x0031a364
// 0x0031a39c
// 0x0032562c
// 0x00325c00
// 0x00325c18
// 0x00325c70
template class Outcome<OssError, CompleteMultipartUploadResult>;
// 0x00319898
// 0x003198d4
// 0x0031a6ec
// 0x00333638
template class Outcome<OssError, CopyObjectResult>;
// 0x00319cf8
// 0x00319d28
// 0x00319d60
template class Outcome<OssError, CreateSelectObjectMetaResult>;
// 0x00319af4
// 0x00319b30
template class Outcome<OssError, CreateSymlinkResult>;
// 0x0031930c
// 0x00319348
template class Outcome<OssError, DeleteObjectResult>;
// 0x00319e94
// 0x00319ed0
template class Outcome<OssError, DeleteObjectTaggingResult>;
// 0x003194e4
// 0x00319520
// 0x00319558
template class Outcome<OssError, DeleteObjectVersionsResult>;
// 0x003193dc
// 0x00319418
// 0x00319450
template class Outcome<OssError, DeleteObjectsResult>;
// 0x002ea1f8
// 0x002ec318
// 0x00317630
// 0x0031766c
// 0x003176a4
template class Outcome<OssError, GetBucketAclResult>;
// 0x00317f1c
// 0x00317f58
// 0x00317f90
template class Outcome<OssError, GetBucketCorsResult>;
// 0x00318318
// 0x00318354
// 0x0031838c
template class Outcome<OssError, GetBucketEncryptionResult>;
// 0x003178d8
// 0x00317914
// 0x0031794c
template class Outcome<OssError, GetBucketInfoResult>;
// 0x003189d8
// 0x00318a14
// 0x00318a4c
template class Outcome<OssError, GetBucketInventoryConfigurationResult>;
// 0x00317d08
// 0x00317d44
// 0x00317d7c
template class Outcome<OssError, GetBucketLifecycleResult>;
// 0x00317730
// 0x0031776c
// 0x003177a4
template class Outcome<OssError, GetBucketLocationResult>;
// 0x003179ec
// 0x00317a28
// 0x00317a60
template class Outcome<OssError, GetBucketLoggingResult>;
// 0x00318210
// 0x0031824c
// 0x00318284
template class Outcome<OssError, GetBucketPaymentResult>;
// 0x00318118
// 0x00318154
// 0x0031818c
template class Outcome<OssError, GetBucketPolicyResult>;
// 0x00318554
// 0x00318590
// 0x003185c8
template class Outcome<OssError, GetBucketQosInfoResult>;
// 0x00317c08
// 0x00317c44
// 0x00317c7c
template class Outcome<OssError, GetBucketRefererResult>;
// 0x00317e1c
// 0x00317e58
// 0x00317e90
template class Outcome<OssError, GetBucketStatResult>;
// 0x00318018
// 0x00318054
// 0x0031808c
template class Outcome<OssError, GetBucketStorageCapacityResult>;
// 0x00318454
// 0x00318490
// 0x003184c8
template class Outcome<OssError, GetBucketTaggingResult>;
// 0x00318760
// 0x0031879c
// 0x003187d4
template class Outcome<OssError, GetBucketVersioningResult>;
// 0x00317b00
// 0x00317b3c
// 0x00317b74
template class Outcome<OssError, GetBucketWebsiteResult>;
// 0x00318ce8
// 0x00318d24
// 0x00318d5c
template class Outcome<OssError, GetBucketWormResult>;
// 0x0031acb8
// 0x0031acf4
// 0x0031ad2c
template class Outcome<OssError, GetLiveChannelHistoryResult>;
// 0x0031abb8
// 0x0031abf4
// 0x0031ac2c
template class Outcome<OssError, GetLiveChannelInfoResult>;
// 0x0031aa74
// 0x0031aab0
// 0x0031aae8
template class Outcome<OssError, GetLiveChannelStatResult>;
// 0x0031966c
// 0x003196a8
// 0x003196e0
template class Outcome<OssError, GetObjectAclResult>;
// 0x002ea248
// 0x002eb5c8
// 0x003191cc
// 0x00319208
// 0x00319c18
// 0x0031a754
// 0x0032de90
// 0x0032e060
// 0x0032e198
// 0x0032f148
template class Outcome<OssError, GetObjectResult>;
// 0x00319f5c
// 0x00319f98
// 0x00319fd0
template class Outcome<OssError, GetObjectTaggingResult>;
// 0x00319974
// 0x003199b0
template class Outcome<OssError, GetSymlinkResult>;
// 0x00318668
// 0x003186a4
// 0x003186dc
template class Outcome<OssError, GetUserQosInfoResult>;
// 0x0031a92c
// 0x0031a968
template class Outcome<OssError, GetVodPlaylistResult>;
// 0x00318bf4
// 0x00318c30
template class Outcome<OssError, InitiateBucketWormResult>;
// 0x0031a140
// 0x0031a17c
// 0x0031a1b4
// 0x00325654
// 0x00325c88
// 0x00325ca0
// 0x00325cb8
template class Outcome<OssError, InitiateMultipartUploadResult>;
// 0x00318af4
// 0x00318b30
// 0x00318b68
template class Outcome<OssError, ListBucketInventoryConfigurationsResult>;
// 0x00317378
// 0x003173b4
// 0x00317404
template class Outcome<OssError, ListBucketsResult>;
// 0x0031ae04
// 0x0031ae40
// 0x0031ae78
template class Outcome<OssError, ListLiveChannelResult>;
// 0x0031a4bc
// 0x0031a4f8
// 0x0031a530
template class Outcome<OssError, ListMultipartUploadsResult>;
// 0x00319114
// 0x00319150
// 0x00319188
template class Outcome<OssError, ListObjectVersionsResult>;
// 0x002ea220
// 0x002eb468
// 0x00318da0
// 0x00318ddc
// 0x00318e14
template class Outcome<OssError, ListObjectsResult>;
// 0x00318f4c
// 0x00318f88
// 0x00318fc0
template class Outcome<OssError, ListObjectsV2Result>;
// 0x0031a628
// 0x0031a664
// 0x0031a69c
// 0x00325698
// 0x00325e34
// 0x00325e4c
// 0x00325e64
template class Outcome<OssError, ListPartsResult>;
// 0x002ea2d0
// 0x002ec330
// 0x0031959c
// 0x003195d8
// 0x0031a724
// 0x0031a73c
template class Outcome<OssError, ObjectMetaData>;
// 0x0031a7dc
// 0x0031a818
// 0x0031a850
template class Outcome<OssError, PutLiveChannelResult>;
// 0x002ea2a8
// 0x002eb700
// 0x0031924c
// 0x00319288
// 0x0031a074
// 0x00325958
// 0x00325970
// 0x00325bc4
// 0x0032795c
template class Outcome<OssError, PutObjectResult>;
// 0x00319a2c
// 0x00319a68
template class Outcome<OssError, RestoreObjectResult>;
// 0x00316958
// 0x003171d4
// 0x00317250
// 0x003172a4
// 0x003172bc
// 0x003173ec
template class Outcome<OssError, ServiceResult>;
// 0x00319bac
// 0x00319be8
template class Outcome<OssError, SetObjectAclResult>;
// 0x00319ddc
// 0x00319e18
template class Outcome<OssError, SetObjectTaggingResult>;
// 0x002ea330
// 0x002eb834
// 0x0031a1f8
// 0x0031a234
// 0x00333498
// 0x003334b0
// 0x003335b4
// 0x00333af4
template class Outcome<OssError, UploadPartCopyResult>;
// 0x0031756c
// 0x0031759c
// 0x0031a894
template class Outcome<OssError, VoidResult>;
// 0x0031a000
// 0x0031a038
template class Outcome<OssError, std::string>;

} // namespace OSS
} // namespace AlibabaCloud

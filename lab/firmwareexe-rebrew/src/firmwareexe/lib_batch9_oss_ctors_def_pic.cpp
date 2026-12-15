#include <stdint.h>
#include <stddef.h>
#include <string>

// aliyun-oss-cpp-sdk default-ctor TU (-O0 -fno-exceptions -fPIC), VA order.
// Class declarations grouped by base (OssResult/OssObjectResult bases
// first, complete for derived Result classes); ctor definitions
// below are in strict VA order. Same flags for all 55 bound rows
// (55 ADDRESS anchors; OssRequest(string,string) @0x002dc108 is
// defined below but has no metadata row, so unanchored until bound;
// explicit test 2026-12-15 is SIZE_MISMATCH 42/76B under these flags
// -- the _M stand-in drops ServiceRequest's vptr store, so do not
// claim RELOC until the base is spelled with a real vptr);
// copy/move ctor TUs stay separate (different shape).
// Copy/move ctors are separate TUs (*_cm*, *_cm_pic) with different shapes
// and stay separate; do not merge across those flag/shape boundaries.

namespace AlibabaCloud {
namespace OSS {

// Base classes are the stock ones (typeinfo bases in firmwareExe
// .symtab/.data.rel.ro: OssResult 8B root, OssObjectResult : OssResult,
// ServiceRequest 8B root, OssRequest : ServiceRequest with the 7
// const virtuals in _ZTV...OssRequestE slot order); the first pad in
// each derived class absorbs only the remainder past its true base.
// _M is the 4-byte word stand-in for each OSS member's type (std::string,
// int64_t, bool+pad, ...) so default-ctor codegen (only the explicit
// scalar stores in each ctor are emitted) matches; it is not a real type.
struct _M { uint32_t d_; _M(); _M(const std::string &s); };

class Error;
class RetryStrategy {
public:
    RetryStrategy();
    // Binary _ZTV...13RetryStrategyE 0x69c5a0 is 24B: NULL,NULL,pure,pure
    // (pure dtor + shouldRetry/calcDelayTimeMs, per _ZTV20DefaultRetryStrategy
    // slots 2-3). Non-pure dtor-only here would emit a 16B vtable.
    virtual ~RetryStrategy() = 0;
    virtual bool shouldRetry(const Error &, long) const = 0;
    virtual long calcDelayTimeMs(const Error &, long) const = 0;
private:
};
// ADDRESS: FIRMWAREEXE 0x002d68b8
// SYMBOL: _ZN12AlibabaCloud3OSS13RetryStrategyC1Ev
AlibabaCloud::OSS::RetryStrategy::RetryStrategy() {}

class ServiceRequest {
public:
    ServiceRequest();
    // Binary _ZTV...14ServiceRequestE 0x3c0478 (.rodata) is 28B:
    // NULL,NULL,pure,pure,pure (pure dtor + Headers/Parameters/Body,
    // overridden by OssRequest slots 2-4). Declaring only a non-pure
    // dtor here emits a 16B base vtable and breaks OssRequest's
    // inherited-slot layout (its 7 decls below still follow in order).
    virtual ~ServiceRequest() = 0;
    virtual const _M &Headers() const = 0;
    virtual const _M &Parameters() const = 0;
    virtual const _M &Body() const = 0;
private:
    uint8_t p0_[44];
};
class OssRequest : public ServiceRequest {
public:
    OssRequest();
    OssRequest(const std::string &bucket, const std::string &key);
    virtual const _M &Headers() const;
    virtual const _M &Parameters() const;
    virtual const _M &Body() const;
    virtual const _M &validate() const;
    virtual const _M &payload() const;
    virtual const _M &specialHeaders() const;
    virtual const _M &specialParameters() const;
private:
    // lib_batch7_oss_sdk.cpp OssRequest::bucket() @0x2dc3a4 returns
    // this+0x30 (pad0_[0x30] standalone == ServiceRequest 0x30B
    // here), key() @0x2dc3bc this+0x34; _M is the 4B std::string
    // stand-in, so offsets are unchanged.
    _M m_bucket; // +0x30
    _M m_key;    // +0x34
};
// ADDRESS: FIRMWAREEXE 0x002dc0c4
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestC1Ev
AlibabaCloud::OSS::OssRequest::OssRequest() {}

// OssRequest(string,string) @0x002dc108: no rebrew-functions.toml row,
// so no ADDRESS anchor (anchoring yields invalid size 0 / SKIP;
// re-verified 2026-12-15 scoped lane: temporary anchor gives
// "LINT ERROR: Invalid SIZE: 0" + SKIP no-SIZE, reverted; direct
// Linaro 4.9.4 compile at recorded -O0 -fPIC cflags emits the
// C1/C2 pair at stock 0x4cB, so the body is ready for the
// toml-owning lane to register+bind).
AlibabaCloud::OSS::OssRequest::OssRequest(const std::string &bucket, const std::string &key)
    : m_bucket(bucket), m_key(key) {}

class CredentialsProvider {
public:
    CredentialsProvider();
    // Binary _ZTV...19CredentialsProviderE 0x69cd88 is 20B: NULL,NULL,pure
    // (pure dtor + getCredentials, per _ZTV...25SimpleCredentialsProviderE).
    virtual ~CredentialsProvider() = 0;
    virtual _M getCredentials() = 0;
private:
};
// ADDRESS: FIRMWAREEXE 0x002f4700
// SYMBOL: _ZN12AlibabaCloud3OSS19CredentialsProviderC1Ev
AlibabaCloud::OSS::CredentialsProvider::CredentialsProvider() {}

class ListBucketsRequest : public OssRequest {
public:
    ListBucketsRequest();
private:
    // Canonical per lib_batch9_oss_dtors_pic.cpp ListBucketsRequest
    // (upstream ListBucketsRequest.h): prefix_ string @+0x38 (ctor
    // string-ctor @0x303024 add #0x38; dtor @0x2f1564 add #0x38),
    // marker_ string @+0x40 (ctor @0x303036 add #0x40; dtor
    // @0x2f155a add #0x40), tag_ Tag{key_,value_} @+0x50 8B (ctor
    // pair-ctor @0x30304e add #0x50 to 0x30338c; dtor Tag dtor
    // @0x2f1550 add #0x50 to 0x2ed9ec). Zero-inits pin
    // prefixIsSet_ @+0x3c (strb @0x303030), markerIsSet_ @+0x44
    // (strb @0x303042), maxKeysIsSet_ @+0x4c (strb @0x30304a),
    // tagIsSet_ @+0x58 (strb @0x30305c); +0x48 word never stored by
    // the default ctor (maxKeys_ default value, read gated on
    // maxKeysIsSet_ in specialParameters: "max-keys" @0x3030f5 spans
    // prefix/marker/max-keys/tag-key per lib_batch9_oss_client.cpp).
    _M prefix_;     // +0x38 std::string
    bool prefixIsSet_; // +0x3c
    uint8_t pad1_[3]; // +0x3d..+0x3f
    _M marker_;     // +0x40 std::string
    bool markerIsSet_; // +0x44
    uint8_t pad2_[3]; // +0x45..+0x47
    int maxKeys_;    // +0x48
    bool maxKeysIsSet_; // +0x4c
    uint8_t pad3_[3]; // +0x4d..+0x4f
    _M tag_;        // +0x50 Tag{key_,value_} head word
    uint8_t pad4_[4]; // +0x54..+0x57 Tag tail (value_ word)
    bool tagIsSet_; // +0x58
};
// ADDRESS: FIRMWAREEXE 0x00303004
// SYMBOL: _ZN12AlibabaCloud3OSS18ListBucketsRequestC1Ev
AlibabaCloud::OSS::ListBucketsRequest::ListBucketsRequest() : prefixIsSet_(0), markerIsSet_(0), maxKeysIsSet_(0), tagIsSet_(0) {}

class OssResult {
public:
    OssResult();
    virtual ~OssResult();
private:
    // +0x04 m_parseDone (bool init 0 by ctor 0x320ae0), +0x08
    // m_requestId (std::string, 4B _M stand-in) per canonical
    // lib_batch7_oss_sdk.cpp: ParseDone()/RequestId() accessors.
    bool m_parseDone;
    uint8_t p0_[3];
    _M m_requestId;
};
class OssObjectResult : public OssResult {
public:
    OssObjectResult();
private:
    _M m_versionId; // +0x0c (std::string stand-in; VersionId() accessor)
};
// OssResult/OssObjectResult class definitions sit here because their
// derived Result classes below need complete bases; their ctor
// definitions are VA-ordered with the rest below.
class ServiceResult {
public:
    ServiceResult();
    virtual ~ServiceResult();
private:
    // Canonical names per lib_batch7_oss_sdk.cpp ServiceResult
    // (RequestId()/payload()/headerCollection() @0x315d7c/0x315d94/
    // 0x315dac; standalone offsets +0x04/+0x08/+0x10, pic vptr
    // absorbs lib7 pad0_[0x4]). Tail modelled per lib7 +
    // setResponseCode @0x315e18 (`str r2,[r3,#40]` = +0x28):
    // header map tail pad +0x14..+0x27, m_responseCode @+0x28.
    // Pic ctor @0x315cc0 stores nothing in the tail (map ctor at
    // this+0x10 only), so this stays zero-codegen here.
    _M m_requestId;        // +0x04
    _M m_payload;          // +0x08
    uint8_t p0_[4];
    _M m_headerCollection; // +0x10
    uint8_t p1_[0x14];     // +0x14..+0x27 (header map tail)
    int m_responseCode;    // +0x28 (setResponseCode @0x315e18)
};
class SetObjectTaggingResult : public OssObjectResult {
public:
    SetObjectTaggingResult();
private:
};
class DeleteObjectTaggingResult : public OssObjectResult {
public:
    DeleteObjectTaggingResult();
private:
};
class VoidResult : public OssResult {
public:
    VoidResult();
private:
};

// ADDRESS: FIRMWAREEXE 0x00315cc0
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResultC1Ev
AlibabaCloud::OSS::ServiceResult::ServiceResult() {}

// ADDRESS: FIRMWAREEXE 0x00315fd4
// SYMBOL: _ZN12AlibabaCloud3OSS22SetObjectTaggingResultC1Ev
AlibabaCloud::OSS::SetObjectTaggingResult::SetObjectTaggingResult() {}

// ADDRESS: FIRMWAREEXE 0x00316038
// SYMBOL: _ZN12AlibabaCloud3OSS25DeleteObjectTaggingResultC1Ev
AlibabaCloud::OSS::DeleteObjectTaggingResult::DeleteObjectTaggingResult() {}

// ADDRESS: FIRMWAREEXE 0x00316a94
// SYMBOL: _ZN12AlibabaCloud3OSS10VoidResultC1Ev
AlibabaCloud::OSS::VoidResult::VoidResult() {}

// ADDRESS: FIRMWAREEXE 0x00320ae0
// SYMBOL: _ZN12AlibabaCloud3OSS9OssResultC1Ev
AlibabaCloud::OSS::OssResult::OssResult() : m_parseDone(0) {}

// ADDRESS: FIRMWAREEXE 0x00320be8
// SYMBOL: _ZN12AlibabaCloud3OSS15OssObjectResultC1Ev
AlibabaCloud::OSS::OssObjectResult::OssObjectResult() {}

class HttpMessage {
public:
    HttpMessage();
    virtual ~HttpMessage();
private:
    // Canonical per lib_batch7_oss_sdk.cpp HttpMessage:
    // HeaderCollection m_headers @+0x04 (24B map; _M + p0_[20] is
    // its 4B-word stand-in here -- spelling the real map would emit
    // a map ctor call this TU's stock ctor does not make),
    // shared_ptr body m_body @+0x1c (@0x2f63c8 Body() this+0x1c).
    _M m_headers;
    uint8_t p0_[20];
    _M m_body;
};
// ADDRESS: FIRMWAREEXE 0x00352818
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessageC1Ev
AlibabaCloud::OSS::HttpMessage::HttpMessage() {}

class Runnable;
class Executor {
public:
    Executor();
    // Binary _ZTV...8ExecutorE 0x69e280 is 20B: NULL,NULL,pure
    // (pure dtor + execute(Runnable*), per _ZTV...14ThreadExecutorE).
    virtual ~Executor() = 0;
    virtual void execute(Runnable *) = 0;
private:
};
// ADDRESS: FIRMWAREEXE 0x003555e8
// SYMBOL: _ZN12AlibabaCloud3OSS8ExecutorC1Ev
AlibabaCloud::OSS::Executor::Executor() {}

class ListBucketsResult : public OssResult {
public:
    ListBucketsResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp ListBucketsResult
    // (upstream prefix_/marker_/nextMarker_/isTruncated_/maxKeys_/
    // buckets_; def_pic word stands in for each 4B/12B member, offsets unchanged).
    _M prefix_;      // +0x0c std::string
    _M marker_;      // +0x10 std::string
    _M nextMarker_;  // +0x14 std::string
    uint8_t isTruncated_; // +0x18 bool (ctor zero @0x3567c4)
    uint8_t p1_[3];
    uint32_t maxKeys_; // +0x1c (ctor zero)
    _M buckets_;     // +0x20 vector head word
};
// ADDRESS: FIRMWAREEXE 0x003567c4
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultC1Ev
AlibabaCloud::OSS::ListBucketsResult::ListBucketsResult() : isTruncated_(0), maxKeys_(0) {}

class GetBucketWormResult : public OssResult {
public:
    GetBucketWormResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetBucketWormResult
    // (upstream wormId_/creationDate_/state_/day_).
    _M wormId_;       // +0x0c std::string
    _M creationDate_; // +0x10 std::string
    _M state_;        // +0x14 std::string
    uint32_t day_;    // +0x18 (ctor zero @0x35769c)
};
// ADDRESS: FIRMWAREEXE 0x0035769c
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultC1Ev
AlibabaCloud::OSS::GetBucketWormResult::GetBucketWormResult() : day_(0) {}

class GetBucketInventoryConfigurationResult : public OssResult {
public:
    GetBucketInventoryConfigurationResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream inventoryConfiguration_ head word).
    _M inventoryConfiguration_; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x00357a00
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultC1Ev
AlibabaCloud::OSS::GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult() {}

class GetBucketInfoResult : public OssResult {
public:
    GetBucketInfoResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetBucketInfoResult
    // (upstream location_/name_/creationDate_/intranetEndpoint_/
    // extranetEndpoint_/storageClass_/acl_/owner_/dataRedundancyType_/
    // comment_/sseAlgorithm_/kmsMasterKeyID_/versioningStatus_ @
    // +0x0c/+0x10/+0x14/+0x18/+0x1c/+0x20/+0x24/+0x28(8B)/
    // +0x30/+0x34/+0x38/+0x3c/+0x40; _M words keep 4B offsets,
    // enum words spelled uint32_t as in outcome TU).
    _M location_;        // +0x0c std::string
    _M name_;            // +0x10 std::string
    _M creationDate_;    // +0x14 std::string
    _M intranetEndpoint_; // +0x18 std::string
    _M extranetEndpoint_; // +0x1c std::string
    uint32_t storageClass_; // +0x20 StorageClass word
    uint32_t acl_;          // +0x24 CannedAccessControlList word
    _M owner_;           // +0x28 Owner head word (8B Owner, tail below)
    uint8_t p2_[4];      // +0x2c..+0x2f Owner tail
    uint32_t dataRedundancyType_; // +0x30 (ctor zero @0x3594c8)
    _M comment_;         // +0x34 std::string
    uint32_t sseAlgorithm_; // +0x38 (ctor zero)
    _M kmsMasterKeyID_;  // +0x3c std::string
    uint32_t versioningStatus_; // +0x40 (ctor zero)
};
// ADDRESS: FIRMWAREEXE 0x003594c8
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketInfoResultC1Ev
AlibabaCloud::OSS::GetBucketInfoResult::GetBucketInfoResult() : dataRedundancyType_(0), sseAlgorithm_(0), versioningStatus_(0) {}

class InitiateBucketWormResult : public OssResult {
public:
    InitiateBucketWormResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream wormId_).
    _M wormId_; // +0x0c std::string
};
// ADDRESS: FIRMWAREEXE 0x00359cb4
// SYMBOL: _ZN12AlibabaCloud3OSS24InitiateBucketWormResultC1Ev
AlibabaCloud::OSS::InitiateBucketWormResult::InitiateBucketWormResult() {}

class GetBucketAclResult : public OssResult {
public:
    GetBucketAclResult();
private:
    // Canonical per lib_batch9_oss_dtors_pic.cpp GetBucketAclResult
    // (upstream AccessControlListResult): one ACL slot @+0x0c;
    // name/type only (was f0_), size/offset unchanged.
    _M accessControlList_; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x00359e54
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultC1Ev
AlibabaCloud::OSS::GetBucketAclResult::GetBucketAclResult() {}

class GetBucketEncryptionResult : public OssResult {
public:
    GetBucketEncryptionResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetBucketEncryptionResult
    // (upstream SSEAlgorithm_ word + KMSMasterKeyID_ string).
    uint32_t sseAlgorithm_; // +0x0c enum word (was p0_[4])
    _M kmsMasterKeyID_;     // +0x10 std::string (was f0_)
};
// ADDRESS: FIRMWAREEXE 0x0035a1dc
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultC1Ev
AlibabaCloud::OSS::GetBucketEncryptionResult::GetBucketEncryptionResult() {}

class GetBucketRefererResult : public OssResult {
public:
    GetBucketRefererResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream refererList_ vector head).
    _M refererList_; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x0035a49c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultC1Ev
AlibabaCloud::OSS::GetBucketRefererResult::GetBucketRefererResult() {}

class GetBucketPaymentResult : public OssResult {
public:
    GetBucketPaymentResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0035a7b8
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultC1Ev
AlibabaCloud::OSS::GetBucketPaymentResult::GetBucketPaymentResult() {}

class GetBucketLifecycleResult : public OssResult {
public:
    GetBucketLifecycleResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream lifecycleRuleList_ vector head).
    _M lifecycleRuleList_; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x0035a9fc
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultC1Ev
AlibabaCloud::OSS::GetBucketLifecycleResult::GetBucketLifecycleResult() {}

class GetBucketCorsResult : public OssResult {
public:
    GetBucketCorsResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream ruleList_ list head).
    _M ruleList_; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x0035cee4
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultC1Ev
AlibabaCloud::OSS::GetBucketCorsResult::GetBucketCorsResult() {}

class GetBucketVersioningResult : public OssResult {
public:
    GetBucketVersioningResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream status_).
    uint32_t status_; // +0x0c VersioningStatus word (ctor zero @0x35d4bc)
};
// ADDRESS: FIRMWAREEXE 0x0035d4bc
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultC1Ev
AlibabaCloud::OSS::GetBucketVersioningResult::GetBucketVersioningResult() : status_(0) {}

class GetBucketLocationResult : public OssResult {
public:
    GetBucketLocationResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream location_).
    _M location_; // +0x0c std::string
};
// ADDRESS: FIRMWAREEXE 0x0035d708
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultC1Ev
AlibabaCloud::OSS::GetBucketLocationResult::GetBucketLocationResult() {}

class GetBucketTaggingResult : public OssResult {
public:
    GetBucketTaggingResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream tagging_ vector head).
    _M tagging_; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x0035d938
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultC1Ev
AlibabaCloud::OSS::GetBucketTaggingResult::GetBucketTaggingResult() {}

class ListBucketInventoryConfigurationsResult : public OssResult {
public:
    ListBucketInventoryConfigurationsResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp
    // ListBucketInventoryConfigurationsResult (upstream
    // inventoryConfigurationList_/isTruncated_/nextContinuationToken_;
    // p1_[12] spans vector tail + isTruncated_ byte + align pad).
    _M inventoryConfigurationList_; // +0x0c vector head word
    uint8_t p1_[12];                // +0x10..+0x1b vector tail/isTruncated_/pad
    _M nextContinuationToken_;      // +0x1c std::string
};
// ADDRESS: FIRMWAREEXE 0x0035dd88
// SYMBOL: _ZN12AlibabaCloud3OSS39ListBucketInventoryConfigurationsResultC1Ev
AlibabaCloud::OSS::ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult() {}

class GetBucketPolicyResult : public OssResult {
public:
    GetBucketPolicyResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream policy_).
    _M policy_; // +0x0c std::string
};
// ADDRESS: FIRMWAREEXE 0x0035efb0
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultC1Ev
AlibabaCloud::OSS::GetBucketPolicyResult::GetBucketPolicyResult() {}

class GetBucketLoggingResult : public OssResult {
public:
    GetBucketLoggingResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetBucketLoggingResult
    // (upstream targetBucket_/targetPrefix_).
    _M targetBucket_; // +0x0c std::string
    _M targetPrefix_; // +0x10 std::string
};
// ADDRESS: FIRMWAREEXE 0x0035f16c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultC1Ev
AlibabaCloud::OSS::GetBucketLoggingResult::GetBucketLoggingResult() {}

class GetBucketWebsiteResult : public OssResult {
public:
    GetBucketWebsiteResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetBucketWebsiteResult
    // (upstream indexDocument_/errorDocument_).
    _M indexDocument_; // +0x0c std::string
    _M errorDocument_; // +0x10 std::string
};
// ADDRESS: FIRMWAREEXE 0x0035f438
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultC1Ev
AlibabaCloud::OSS::GetBucketWebsiteResult::GetBucketWebsiteResult() {}

class GetBucketQosInfoResult : public OssResult {
public:
    GetBucketQosInfoResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetBucketQosInfoResult
    // (upstream qosInfo_ QosConfiguration; p0_ is align pad to int64_t head).
    uint8_t p0_[4]; // +0x0c..+0x0f alignment pad
    _M qosInfo_;    // +0x10 QosConfiguration head word (was f0_)
};
// ADDRESS: FIRMWAREEXE 0x0035f724
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketQosInfoResultC1Ev
AlibabaCloud::OSS::GetBucketQosInfoResult::GetBucketQosInfoResult() {}

class GetUserQosInfoResult : public OssResult {
public:
    GetUserQosInfoResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetUserQosInfoResult
    // (upstream region_/qosInfo_).
    _M region_;  // +0x0c std::string
    _M qosInfo_; // +0x10 QosConfiguration head word
};
// ADDRESS: FIRMWAREEXE 0x0035fe28
// SYMBOL: _ZN12AlibabaCloud3OSS20GetUserQosInfoResultC1Ev
AlibabaCloud::OSS::GetUserQosInfoResult::GetUserQosInfoResult() {}

class ListObjectVersionsResult : public OssResult {
public:
    ListObjectVersionsResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp ListObjectVersionsResult
    // (upstream name_/prefix_/keyMarker_/nextKeyMarker_/versionIdMarker_/
    // nextVersionIdMarker_/delimiter_/encodingType_/isTruncated_/maxKeys_/
    // commonPrefixes_/objectVersionSummarys_/deleteMarkerSummarys_;
    // p2_/p3_ are 12B-vector tail compensation, not gaps).
    _M name_;                // +0x0c std::string
    _M prefix_;              // +0x10 std::string
    _M keyMarker_;           // +0x14 std::string
    _M nextKeyMarker_;       // +0x18 std::string
    _M versionIdMarker_;     // +0x1c std::string
    _M nextVersionIdMarker_; // +0x20 std::string
    _M delimiter_;           // +0x24 std::string
    _M encodingType_;        // +0x28 std::string
    uint8_t isTruncated_;    // +0x2c bool (ctor zero @0x3610e0)
    uint8_t p1_[3];
    uint32_t maxKeys_;       // +0x30 (ctor zero)
    _M commonPrefixes_;      // +0x34 vector head word
    uint8_t p2_[8];          // +0x38..+0x3f vector tail compensation
    _M objectVersionSummarys_; // +0x40 vector head word
    uint8_t p3_[8];          // +0x44..+0x4b vector tail compensation
    _M deleteMarkerSummarys_;  // +0x4c vector head word
};
// ADDRESS: FIRMWAREEXE 0x003610e0
// SYMBOL: _ZN12AlibabaCloud3OSS24ListObjectVersionsResultC1Ev
AlibabaCloud::OSS::ListObjectVersionsResult::ListObjectVersionsResult() : isTruncated_(0), maxKeys_(0) {}

class DeleteObjectResult : public OssObjectResult {
public:
    DeleteObjectResult();
private:
    // lib_batch7_oss_sdk.cpp DeleteObjectResult::DeleteMarker()
    // bool @+0x10 (standalone pad0_[0x10] there).
    uint8_t m_deleteMarker; // +0x10
};
// ADDRESS: FIRMWAREEXE 0x00362cac
// SYMBOL: _ZN12AlibabaCloud3OSS18DeleteObjectResultC1Ev
AlibabaCloud::OSS::DeleteObjectResult::DeleteObjectResult() : m_deleteMarker(0) {}

class RestoreObjectResult : public OssObjectResult {
public:
    RestoreObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x003630b0
// SYMBOL: _ZN12AlibabaCloud3OSS19RestoreObjectResultC1Ev
AlibabaCloud::OSS::RestoreObjectResult::RestoreObjectResult() {}

class GetObjectAclResult : public OssObjectResult {
public:
    GetObjectAclResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream owner_ head word).
    _M owner_; // +0x10
};
// ADDRESS: FIRMWAREEXE 0x00363114
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultC1Ev
AlibabaCloud::OSS::GetObjectAclResult::GetObjectAclResult() {}

class GetObjectTaggingResult : public OssObjectResult {
public:
    GetObjectTaggingResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream tagging_ vector head).
    _M tagging_; // +0x10
};
// ADDRESS: FIRMWAREEXE 0x00363544
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultC1Ev
AlibabaCloud::OSS::GetObjectTaggingResult::GetObjectTaggingResult() {}

class ListObjectsV2Result : public OssResult {
public:
    ListObjectsV2Result();
private:
    // Canonical per lib_batch8_oss_outcome.cpp ListObjectsV2Result
    // (upstream name_/prefix_/startAfter_/continuationToken_/
    // nextContinuationToken_/delimiter_/encodingType_/maxKeys_/keyCount_/
    // isTruncated_/commonPrefixes_/objectSummarys_).
    _M name_;                // +0x0c std::string
    _M prefix_;              // +0x10 std::string
    _M startAfter_;          // +0x14 std::string
    _M continuationToken_;   // +0x18 std::string
    _M nextContinuationToken_; // +0x1c std::string
    _M delimiter_;           // +0x20 std::string
    _M encodingType_;        // +0x24 std::string
    uint32_t maxKeys_;       // +0x28 (ctor zero @0x363974)
    uint32_t keyCount_;      // +0x2c (ctor zero)
    uint8_t isTruncated_;    // +0x30 bool (ctor zero)
    uint8_t p1_[3];
    _M commonPrefixes_;      // +0x34 vector head word
    uint8_t p2_[8];          // +0x38..+0x3f vector tail compensation
    _M objectSummarys_;      // +0x40 vector head word
};
// ADDRESS: FIRMWAREEXE 0x00363974
// SYMBOL: _ZN12AlibabaCloud3OSS19ListObjectsV2ResultC1Ev
AlibabaCloud::OSS::ListObjectsV2Result::ListObjectsV2Result() : maxKeys_(0), keyCount_(0), isTruncated_(0) {}

class DeleteObjectVersionsResult : public OssResult {
public:
    DeleteObjectVersionsResult();
private:
    // lib_batch7_oss_sdk.cpp: Quiet() bool @+0x0c,
    // DeletedObjects() string @+0x10.
    uint8_t m_quiet;        // +0x0c
    uint8_t p1_[3];
    _M m_deletedObjects;    // +0x10
};
// ADDRESS: FIRMWAREEXE 0x00364b24
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultC1Ev
AlibabaCloud::OSS::DeleteObjectVersionsResult::DeleteObjectVersionsResult() : m_quiet(0) {}

class GetObjectResult : public OssObjectResult {
public:
    GetObjectResult();
private:
    // Upstream per sdk/dtors_pic/outcome: bucket_ @+0x10, key_
    // @+0x14, metadata_ @+0x18 (ObjectMetaData 48B; p1_+tail word
    // is its remainder), content_ tail word @+0x48.
    _M m_bucket; // +0x10
    _M m_key;    // +0x14
    // lib_batch7_oss_sdk.cpp GetObjectResult::Metadata() string @+0x18.
    _M m_metadata; // +0x18
    uint8_t p1_[44];
    _M m_content; // +0x48 shared_ptr<istream> head word
};
// ADDRESS: FIRMWAREEXE 0x00365928
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultC1Ev
AlibabaCloud::OSS::GetObjectResult::GetObjectResult() {}

class DeleteObjectsResult : public OssResult {
public:
    DeleteObjectsResult();
private:
    // lib_batch7_oss_sdk.cpp: Quiet() bool @+0x0c, keyList()
    // string @+0x10.
    uint8_t m_quiet;     // +0x0c
    uint8_t p1_[3];
    _M m_keyList;        // +0x10
};
// ADDRESS: FIRMWAREEXE 0x00365c68
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultC1Ev
AlibabaCloud::OSS::DeleteObjectsResult::DeleteObjectsResult() : m_quiet(0) {}

class SetObjectAclResult : public OssObjectResult {
public:
    SetObjectAclResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x003661a8
// SYMBOL: _ZN12AlibabaCloud3OSS18SetObjectAclResultC1Ev
AlibabaCloud::OSS::SetObjectAclResult::SetObjectAclResult() {}

class CopyObjectResult : public OssObjectResult {
public:
    CopyObjectResult();
private:
    // lib_batch7_oss_sdk.cpp CopyObjectResult setEtag/
    // setLastModified @0x3332d0/0x3332ec (standalone ETag @+0x10,
    // lastModified @+0x14; requestId/versionId live in the
    // OssResult/OssObjectResult bases). +0x18 word is
    // sourceVersionId_ per sdk/dtors_pic/outcome canonical decls.
    _M m_ETag;         // +0x10
    _M m_lastModified; // +0x14
    _M m_sourceVersionId; // +0x18
};
// ADDRESS: FIRMWAREEXE 0x00368458
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultC1Ev
AlibabaCloud::OSS::CopyObjectResult::CopyObjectResult() {}

class ListObjectsResult : public OssResult {
public:
    ListObjectsResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp ListObjectsResult
    // (upstream name_/prefix_/marker_/delimiter_/nextMarker_/
    // encodingType_/isTruncated_/maxKeys_/commonPrefixes_/objectSummarys_).
    _M name_;          // +0x0c std::string
    _M prefix_;        // +0x10 std::string
    _M marker_;        // +0x14 std::string
    _M delimiter_;     // +0x18 std::string
    _M nextMarker_;    // +0x1c std::string
    _M encodingType_;  // +0x20 std::string
    uint8_t isTruncated_; // +0x24 bool (ctor zero @0x3690c8)
    uint8_t p1_[3];
    uint32_t maxKeys_; // +0x28 (ctor zero)
    _M commonPrefixes_; // +0x2c vector head word
    uint8_t p2_[8];     // +0x30..+0x37 vector tail compensation
    _M objectSummarys_; // +0x38 vector head word
};
// ADDRESS: FIRMWAREEXE 0x003690c8
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultC1Ev
AlibabaCloud::OSS::ListObjectsResult::ListObjectsResult() : isTruncated_(0), maxKeys_(0) {}

class CreateSymlinkResult : public OssObjectResult {
public:
    CreateSymlinkResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp (upstream etag_).
    _M etag_; // +0x10 std::string
};
// ADDRESS: FIRMWAREEXE 0x00369c48
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultC1Ev
AlibabaCloud::OSS::CreateSymlinkResult::CreateSymlinkResult() {}

class GetSymlinkResult : public OssObjectResult {
public:
    GetSymlinkResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp GetSymlinkResult
    // (upstream symlink_/etag_).
    _M symlink_; // +0x10 std::string
    _M etag_;    // +0x14 std::string
};
// ADDRESS: FIRMWAREEXE 0x00369e50
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultC1Ev
AlibabaCloud::OSS::GetSymlinkResult::GetSymlinkResult() {}

class OutputFormat {
public:
    OutputFormat();
    // Binary _ZTV...12OutputFormatE 0x69e490 is 28B: NULL,NULL,validate,
    // pure,pure (pure dtor; validate concrete; toXML/Type pure per
    // _ZTV...15CSVOutputFormatE/_ZTV...16JSONOutputFormatE slots 3-4).
    virtual ~OutputFormat() = 0;
    virtual const _M &validate() const;
    virtual const _M &toXML() const = 0;
    virtual const _M &Type() const = 0;
private:
    // Canonical per lib_batch7_oss_sdk.cpp OutputFormat
    // (setKeepAllColumns/setOutputRawData/setEnablePayloadCrc/
    // setOutputHeader @0x36a168..0x36a1bc; ctor stores 0/0/1/0).
    uint8_t m_keepAllColumns;  // +0x04
    uint8_t m_outputRawData;   // +0x05
    uint8_t m_enablePayloadCrc; // +0x06 (ctor stores 1)
    uint8_t m_outputHeader;    // +0x07
};
// ADDRESS: FIRMWAREEXE 0x0036a124
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormatC1Ev
AlibabaCloud::OSS::OutputFormat::OutputFormat() : m_keepAllColumns(0), m_outputRawData(0), m_enablePayloadCrc(1), m_outputHeader(0) {}

class ListMultipartUploadsResult : public OssResult {
public:
    ListMultipartUploadsResult();
private:
    // Canonical per lib_batch8_oss_outcome.cpp ListMultipartUploadsResult
    // (upstream bucket_/keyMarker_/uploadIdMarker_/encodingType_/
    // nextKeyMarker_/nextUploadIdMarker_/maxUploads_/isTruncated_/
    // commonPrefixes_/multipartUploadList_).
    _M bucket_;            // +0x0c std::string
    _M keyMarker_;         // +0x10 std::string
    _M uploadIdMarker_;    // +0x14 std::string
    _M encodingType_;      // +0x18 std::string
    _M nextKeyMarker_;     // +0x1c std::string
    _M nextUploadIdMarker_; // +0x20 std::string
    uint32_t maxUploads_;  // +0x24 (ctor zero @0x36accc)
    uint8_t isTruncated_;  // +0x28 bool (ctor zero)
    uint8_t p1_[3];
    _M commonPrefixes_;    // +0x2c vector head word
    uint8_t p2_[8];        // +0x30..+0x37 vector tail compensation
    _M multipartUploadList_; // +0x38 vector head word
};
// ADDRESS: FIRMWAREEXE 0x0036accc
// SYMBOL: _ZN12AlibabaCloud3OSS26ListMultipartUploadsResultC1Ev
AlibabaCloud::OSS::ListMultipartUploadsResult::ListMultipartUploadsResult() : maxUploads_(0), isTruncated_(0) {}

class InitiateMultipartUploadResult : public OssResult {
public:
    InitiateMultipartUploadResult();
private:
    // Upstream per lib_batch8_oss_outcome.cpp: bucket_ @+0x0c,
    // key_ @+0x10, uploadId_ @+0x14, encodingType_ @+0x18.
    _M m_bucket; // +0x0c
    _M m_key;    // +0x10
    // lib_batch7_oss_sdk.cpp UploadId() @0x32543c string @+0x14
    // (standalone pad0_[0x14] there).
    _M m_uploadId; // +0x14
    _M m_encodingType; // +0x18
};
// ADDRESS: FIRMWAREEXE 0x0036cd60
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultC1Ev
AlibabaCloud::OSS::InitiateMultipartUploadResult::InitiateMultipartUploadResult() {}

class UploadPartCopyResult : public OssObjectResult {
public:
    UploadPartCopyResult();
private:
    // lib_batch7_oss_sdk.cpp LastModified()/ETag()
    // @0x36e2c0/0x36e2d8 (standalone pad0_[0x10] there). +0x18
    // word is m_sourceVersionId per sdk/dtors_pic canonical decls.
    _M m_lastModified; // +0x10
    _M m_ETag;         // +0x14
    _M m_sourceVersionId; // +0x18
};
// ADDRESS: FIRMWAREEXE 0x0036df68
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultC1Ev
AlibabaCloud::OSS::UploadPartCopyResult::UploadPartCopyResult() {}

class ListPartsResult : public OssResult {
public:
    ListPartsResult();
private:
    // Canonical per lib_batch7_oss_sdk.cpp ListPartsResult
    // (UploadId()/MaxParts()/PartNumberMarker()/
    // NextPartNumberMarker()/EncodingType()/Key()/Bucket()/
    // IsTruncated()/PartList() accessors; standalone pad0_[0xc]
    // there == pic OssResult base size).
    _M m_uploadId;             // +0x0c
    uint32_t m_maxParts;       // +0x10
    uint32_t m_partNumberMarker;     // +0x14
    uint32_t m_nextPartNumberMarker; // +0x18
    _M m_encodingType;         // +0x1c
    _M m_key;                  // +0x20
    _M m_bucket;               // +0x24
    uint8_t m_isTruncated;     // +0x28
    uint8_t p1_[3];
    _M m_partList;             // +0x2c
};
// ADDRESS: FIRMWAREEXE 0x0036e388
// SYMBOL: _ZN12AlibabaCloud3OSS15ListPartsResultC1Ev
AlibabaCloud::OSS::ListPartsResult::ListPartsResult() : m_maxParts(0), m_partNumberMarker(0), m_nextPartNumberMarker(0), m_isTruncated(0) {}

class PutLiveChannelResult : public OssResult {
public:
    PutLiveChannelResult();
private:
    // lib_batch7_oss_sdk.cpp PublishUrl()/PlayUrl() strings
    // @+0x0c/+0x10 (standalone pad0_[0xc] there).
    _M m_publishUrl; // +0x0c
    _M m_playUrl;    // +0x10
};
// ADDRESS: FIRMWAREEXE 0x0036ef84
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultC1Ev
AlibabaCloud::OSS::PutLiveChannelResult::PutLiveChannelResult() {}

class ListLiveChannelResult : public OssResult {
public:
    ListLiveChannelResult();
private:
    // lib_batch7_oss_sdk.cpp Prefix()/Marker()/NextMarker()
    // @0x36f87c/0x36f1ec/0x36f894 strings @+0x0c/+0x10/+0x14.
    // Tail resolved from ctor @0x36f284 disassembly: vector
    // <LiveChannelInfo> ctor `bl this+0x18` @0x36f2c6, then
    // `str r2(0),[r3,#36]` (+0x24) @0x36f2ce; accessors confirm
    // MaxKeys ldr [#36] @0x36f864, LiveChannelList adds #24
    // @0x36f8c4, IsTruncated ldrb [#40] @0x36f8ac. Former
    // opaque f3_/p1_[8]+f4_ already landed the zero store at
    // +0x24 (f3_ word @+0x18, pad @+0x1c..+0x23); rename pins
    // the 12B vector stand-in @+0x18, m_maxKeys @+0x24 and
    // explicit bool m_isTruncated @+0x28 (declared-only here;
    // this TU's _M stand-in ctor is trivial, so only the
    // pic ctor's own zero store is emitted).
    _M m_prefix;     // +0x0c
    _M m_marker;     // +0x10
    _M m_nextMarker; // +0x14
    _M m_liveChannelList; // +0x18 (12B vector stand-in)
    uint8_t p1_[8];
    uint32_t m_maxKeys;   // +0x24 (`str [r3,#36]` @0x36f2ce)
    uint8_t m_isTruncated; // +0x28 (ldrb [#40] @0x36f8ac)
};
// ADDRESS: FIRMWAREEXE 0x0036f284
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultC1Ev
AlibabaCloud::OSS::ListLiveChannelResult::ListLiveChannelResult() : m_maxKeys(0) {}

class GetLiveChannelHistoryResult : public OssResult {
public:
    GetLiveChannelHistoryResult();
private:
    // lib_batch7_oss_sdk.cpp LiveRecordList() @0x370f8c string
    // @+0x0c (standalone pad0_[0xc] there).
    _M m_liveRecordList; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x00370ca0
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultC1Ev
AlibabaCloud::OSS::GetLiveChannelHistoryResult::GetLiveChannelHistoryResult() {}

class GetVodPlaylistResult : public OssResult {
public:
    GetVodPlaylistResult();
private:
    // lib_batch7_oss_sdk.cpp PlaylistContent() @0x3717ac string
    // @+0x0c (standalone pad0_[0xc] there).
    _M m_playlistContent; // +0x0c
};
// ADDRESS: FIRMWAREEXE 0x003716a4
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultC1Ev
AlibabaCloud::OSS::GetVodPlaylistResult::GetVodPlaylistResult() {}

} // namespace OSS
} // namespace AlibabaCloud

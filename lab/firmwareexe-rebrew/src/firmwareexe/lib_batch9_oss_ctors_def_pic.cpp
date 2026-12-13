#include <stdint.h>
#include <stddef.h>

// aliyun-oss-cpp-sdk default-ctor TU (-O0 -fno-exceptions -fPIC), VA order.
// Class declarations grouped by base (OssResult/OssObjectResult bases
// first, complete for derived Result classes); ctor definitions
// below are in strict VA order. Same flags for all 55 rows;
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
struct _M { uint32_t d_; _M(); };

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
    virtual const _M &Headers() const;
    virtual const _M &Parameters() const;
    virtual const _M &Body() const;
    virtual const _M &validate() const;
    virtual const _M &payload() const;
    virtual const _M &specialHeaders() const;
    virtual const _M &specialParameters() const;
private:
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x002dc0c4
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestC1Ev
AlibabaCloud::OSS::OssRequest::OssRequest() {}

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
    _M f0_;
    uint8_t f1_;
    uint8_t p1_[3];
    _M f2_;
    uint8_t f3_;
    uint8_t p2_[7];
    uint8_t f4_;
    uint8_t p3_[3];
    _M f5_;
    uint8_t p4_[4];
    uint8_t f6_;
};
// ADDRESS: FIRMWAREEXE 0x00303004
// SYMBOL: _ZN12AlibabaCloud3OSS18ListBucketsRequestC1Ev
AlibabaCloud::OSS::ListBucketsRequest::ListBucketsRequest() : f1_(0), f3_(0), f4_(0), f6_(0) {}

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
    _M f0_;
    _M f1_;
    uint8_t p0_[4];
    _M f2_;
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
    _M f0_;
    uint8_t p0_[20];
    _M f1_;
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
    _M f0_;
    _M f1_;
    _M f2_;
    uint8_t f3_;
    uint8_t p1_[3];
    uint32_t f4_;
    _M f5_;
};
// ADDRESS: FIRMWAREEXE 0x003567c4
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultC1Ev
AlibabaCloud::OSS::ListBucketsResult::ListBucketsResult() : f3_(0), f4_(0) {}

class GetBucketWormResult : public OssResult {
public:
    GetBucketWormResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    uint32_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x0035769c
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultC1Ev
AlibabaCloud::OSS::GetBucketWormResult::GetBucketWormResult() : f3_(0) {}

class GetBucketInventoryConfigurationResult : public OssResult {
public:
    GetBucketInventoryConfigurationResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00357a00
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultC1Ev
AlibabaCloud::OSS::GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult() {}

class GetBucketInfoResult : public OssResult {
public:
    GetBucketInfoResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    uint8_t p1_[8];
    _M f5_;
    uint8_t p2_[4];
    uint32_t f6_;
    _M f7_;
    uint32_t f8_;
    _M f9_;
    uint32_t f10_;
};
// ADDRESS: FIRMWAREEXE 0x003594c8
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketInfoResultC1Ev
AlibabaCloud::OSS::GetBucketInfoResult::GetBucketInfoResult() : f6_(0), f8_(0), f10_(0) {}

class InitiateBucketWormResult : public OssResult {
public:
    InitiateBucketWormResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00359cb4
// SYMBOL: _ZN12AlibabaCloud3OSS24InitiateBucketWormResultC1Ev
AlibabaCloud::OSS::InitiateBucketWormResult::InitiateBucketWormResult() {}

class GetBucketAclResult : public OssResult {
public:
    GetBucketAclResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00359e54
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultC1Ev
AlibabaCloud::OSS::GetBucketAclResult::GetBucketAclResult() {}

class GetBucketEncryptionResult : public OssResult {
public:
    GetBucketEncryptionResult();
private:
    uint8_t p0_[4];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a1dc
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultC1Ev
AlibabaCloud::OSS::GetBucketEncryptionResult::GetBucketEncryptionResult() {}

class GetBucketRefererResult : public OssResult {
public:
    GetBucketRefererResult();
private:
    _M f0_;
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
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a9fc
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultC1Ev
AlibabaCloud::OSS::GetBucketLifecycleResult::GetBucketLifecycleResult() {}

class GetBucketCorsResult : public OssResult {
public:
    GetBucketCorsResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035cee4
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultC1Ev
AlibabaCloud::OSS::GetBucketCorsResult::GetBucketCorsResult() {}

class GetBucketVersioningResult : public OssResult {
public:
    GetBucketVersioningResult();
private:
    uint32_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d4bc
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultC1Ev
AlibabaCloud::OSS::GetBucketVersioningResult::GetBucketVersioningResult() : f0_(0) {}

class GetBucketLocationResult : public OssResult {
public:
    GetBucketLocationResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d708
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultC1Ev
AlibabaCloud::OSS::GetBucketLocationResult::GetBucketLocationResult() {}

class GetBucketTaggingResult : public OssResult {
public:
    GetBucketTaggingResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d938
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultC1Ev
AlibabaCloud::OSS::GetBucketTaggingResult::GetBucketTaggingResult() {}

class ListBucketInventoryConfigurationsResult : public OssResult {
public:
    ListBucketInventoryConfigurationsResult();
private:
    _M f0_;
    uint8_t p1_[12];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035dd88
// SYMBOL: _ZN12AlibabaCloud3OSS39ListBucketInventoryConfigurationsResultC1Ev
AlibabaCloud::OSS::ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult() {}

class GetBucketPolicyResult : public OssResult {
public:
    GetBucketPolicyResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035efb0
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultC1Ev
AlibabaCloud::OSS::GetBucketPolicyResult::GetBucketPolicyResult() {}

class GetBucketLoggingResult : public OssResult {
public:
    GetBucketLoggingResult();
private:
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035f16c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultC1Ev
AlibabaCloud::OSS::GetBucketLoggingResult::GetBucketLoggingResult() {}

class GetBucketWebsiteResult : public OssResult {
public:
    GetBucketWebsiteResult();
private:
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035f438
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultC1Ev
AlibabaCloud::OSS::GetBucketWebsiteResult::GetBucketWebsiteResult() {}

class GetBucketQosInfoResult : public OssResult {
public:
    GetBucketQosInfoResult();
private:
    uint8_t p0_[4];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035f724
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketQosInfoResultC1Ev
AlibabaCloud::OSS::GetBucketQosInfoResult::GetBucketQosInfoResult() {}

class GetUserQosInfoResult : public OssResult {
public:
    GetUserQosInfoResult();
private:
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035fe28
// SYMBOL: _ZN12AlibabaCloud3OSS20GetUserQosInfoResultC1Ev
AlibabaCloud::OSS::GetUserQosInfoResult::GetUserQosInfoResult() {}

class ListObjectVersionsResult : public OssResult {
public:
    ListObjectVersionsResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
    _M f6_;
    _M f7_;
    uint8_t f8_;
    uint8_t p1_[3];
    uint32_t f9_;
    _M f10_;
    uint8_t p2_[8];
    _M f11_;
    uint8_t p3_[8];
    _M f12_;
};
// ADDRESS: FIRMWAREEXE 0x003610e0
// SYMBOL: _ZN12AlibabaCloud3OSS24ListObjectVersionsResultC1Ev
AlibabaCloud::OSS::ListObjectVersionsResult::ListObjectVersionsResult() : f8_(0), f9_(0) {}

class DeleteObjectResult : public OssObjectResult {
public:
    DeleteObjectResult();
private:
    uint8_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x00362cac
// SYMBOL: _ZN12AlibabaCloud3OSS18DeleteObjectResultC1Ev
AlibabaCloud::OSS::DeleteObjectResult::DeleteObjectResult() : f0_(0) {}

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
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00363114
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultC1Ev
AlibabaCloud::OSS::GetObjectAclResult::GetObjectAclResult() {}

class GetObjectTaggingResult : public OssObjectResult {
public:
    GetObjectTaggingResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00363544
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultC1Ev
AlibabaCloud::OSS::GetObjectTaggingResult::GetObjectTaggingResult() {}

class ListObjectsV2Result : public OssResult {
public:
    ListObjectsV2Result();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
    _M f6_;
    uint32_t f7_;
    uint32_t f8_;
    uint8_t f9_;
    uint8_t p1_[3];
    _M f10_;
    uint8_t p2_[8];
    _M f11_;
};
// ADDRESS: FIRMWAREEXE 0x00363974
// SYMBOL: _ZN12AlibabaCloud3OSS19ListObjectsV2ResultC1Ev
AlibabaCloud::OSS::ListObjectsV2Result::ListObjectsV2Result() : f7_(0), f8_(0), f9_(0) {}

class DeleteObjectVersionsResult : public OssResult {
public:
    DeleteObjectVersionsResult();
private:
    uint8_t f0_;
    uint8_t p1_[3];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x00364b24
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultC1Ev
AlibabaCloud::OSS::DeleteObjectVersionsResult::DeleteObjectVersionsResult() : f0_(0) {}

class GetObjectResult : public OssObjectResult {
public:
    GetObjectResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    uint8_t p1_[44];
    _M f3_;
};
// ADDRESS: FIRMWAREEXE 0x00365928
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultC1Ev
AlibabaCloud::OSS::GetObjectResult::GetObjectResult() {}

class DeleteObjectsResult : public OssResult {
public:
    DeleteObjectsResult();
private:
    uint8_t f0_;
    uint8_t p1_[3];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x00365c68
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultC1Ev
AlibabaCloud::OSS::DeleteObjectsResult::DeleteObjectsResult() : f0_(0) {}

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
    _M f0_;
    _M f1_;
    _M f2_;
};
// ADDRESS: FIRMWAREEXE 0x00368458
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultC1Ev
AlibabaCloud::OSS::CopyObjectResult::CopyObjectResult() {}

class ListObjectsResult : public OssResult {
public:
    ListObjectsResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
    uint8_t f6_;
    uint8_t p1_[3];
    uint32_t f7_;
    _M f8_;
    uint8_t p2_[8];
    _M f9_;
};
// ADDRESS: FIRMWAREEXE 0x003690c8
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultC1Ev
AlibabaCloud::OSS::ListObjectsResult::ListObjectsResult() : f6_(0), f7_(0) {}

class CreateSymlinkResult : public OssObjectResult {
public:
    CreateSymlinkResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00369c48
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultC1Ev
AlibabaCloud::OSS::CreateSymlinkResult::CreateSymlinkResult() {}

class GetSymlinkResult : public OssObjectResult {
public:
    GetSymlinkResult();
private:
    _M f0_;
    _M f1_;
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
    uint8_t f0_;
    uint8_t f1_;
    uint8_t f2_;
    uint8_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x0036a124
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormatC1Ev
AlibabaCloud::OSS::OutputFormat::OutputFormat() : f0_(0), f1_(0), f2_(1), f3_(0) {}

class ListMultipartUploadsResult : public OssResult {
public:
    ListMultipartUploadsResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    _M f4_;
    _M f5_;
    uint32_t f6_;
    uint8_t f7_;
    uint8_t p1_[3];
    _M f8_;
    uint8_t p2_[8];
    _M f9_;
};
// ADDRESS: FIRMWAREEXE 0x0036accc
// SYMBOL: _ZN12AlibabaCloud3OSS26ListMultipartUploadsResultC1Ev
AlibabaCloud::OSS::ListMultipartUploadsResult::ListMultipartUploadsResult() : f6_(0), f7_(0) {}

class InitiateMultipartUploadResult : public OssResult {
public:
    InitiateMultipartUploadResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
};
// ADDRESS: FIRMWAREEXE 0x0036cd60
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultC1Ev
AlibabaCloud::OSS::InitiateMultipartUploadResult::InitiateMultipartUploadResult() {}

class UploadPartCopyResult : public OssObjectResult {
public:
    UploadPartCopyResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
};
// ADDRESS: FIRMWAREEXE 0x0036df68
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultC1Ev
AlibabaCloud::OSS::UploadPartCopyResult::UploadPartCopyResult() {}

class ListPartsResult : public OssResult {
public:
    ListPartsResult();
private:
    _M f0_;
    uint32_t f1_;
    uint32_t f2_;
    uint32_t f3_;
    _M f4_;
    _M f5_;
    _M f6_;
    uint8_t f7_;
    uint8_t p1_[3];
    _M f8_;
};
// ADDRESS: FIRMWAREEXE 0x0036e388
// SYMBOL: _ZN12AlibabaCloud3OSS15ListPartsResultC1Ev
AlibabaCloud::OSS::ListPartsResult::ListPartsResult() : f1_(0), f2_(0), f3_(0), f7_(0) {}

class PutLiveChannelResult : public OssResult {
public:
    PutLiveChannelResult();
private:
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0036ef84
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultC1Ev
AlibabaCloud::OSS::PutLiveChannelResult::PutLiveChannelResult() {}

class ListLiveChannelResult : public OssResult {
public:
    ListLiveChannelResult();
private:
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    uint8_t p1_[8];
    uint32_t f4_;
};
// ADDRESS: FIRMWAREEXE 0x0036f284
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultC1Ev
AlibabaCloud::OSS::ListLiveChannelResult::ListLiveChannelResult() : f4_(0) {}

class GetLiveChannelHistoryResult : public OssResult {
public:
    GetLiveChannelHistoryResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00370ca0
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultC1Ev
AlibabaCloud::OSS::GetLiveChannelHistoryResult::GetLiveChannelHistoryResult() {}

class GetVodPlaylistResult : public OssResult {
public:
    GetVodPlaylistResult();
private:
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x003716a4
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultC1Ev
AlibabaCloud::OSS::GetVodPlaylistResult::GetVodPlaylistResult() {}

} // namespace OSS
} // namespace AlibabaCloud

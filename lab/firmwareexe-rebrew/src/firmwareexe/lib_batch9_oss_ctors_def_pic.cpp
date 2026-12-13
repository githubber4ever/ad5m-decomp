#include <stdint.h>
#include <stddef.h>

// aliyun-oss-cpp-sdk default-ctor TU (-O0 -fno-exceptions -fPIC), VA order.
// Copy/move ctors are separate TUs (*_cm*, *_cm_pic) with different shapes
// and stay separate; do not merge across those flag/shape boundaries.

namespace AlibabaCloud {
namespace OSS {

// _M is the 4-byte word stand-in for each OSS member's type (std::string,
// int64_t, bool+pad, ...) so default-ctor codegen (only the explicit
// scalar stores in each ctor are emitted) matches; it is not a real type.
struct _M { uint32_t d_; _M(); };
class _VBase { public: _VBase(); virtual ~_VBase(); };

class RetryStrategy {
public:
    RetryStrategy();
    virtual ~RetryStrategy();
private:
};
// ADDRESS: FIRMWAREEXE 0x002d68b8
// SYMBOL: _ZN12AlibabaCloud3OSS13RetryStrategyC1Ev
RetryStrategy::RetryStrategy() {}

class OssRequest : public _VBase {
public:
    OssRequest();
private:
    uint8_t p0_[44];
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x002dc0c4
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestC1Ev
OssRequest::OssRequest() {}

class CredentialsProvider {
public:
    CredentialsProvider();
    virtual ~CredentialsProvider();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f4700
// SYMBOL: _ZN12AlibabaCloud3OSS19CredentialsProviderC1Ev
CredentialsProvider::CredentialsProvider() {}

class ListBucketsRequest : public _VBase {
public:
    ListBucketsRequest();
private:
    uint8_t p0_[52];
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
ListBucketsRequest::ListBucketsRequest() : f1_(0), f3_(0), f4_(0), f6_(0) {}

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
// ADDRESS: FIRMWAREEXE 0x00315cc0
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResultC1Ev
ServiceResult::ServiceResult() {}

class SetObjectTaggingResult : public _VBase {
public:
    SetObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00315fd4
// SYMBOL: _ZN12AlibabaCloud3OSS22SetObjectTaggingResultC1Ev
SetObjectTaggingResult::SetObjectTaggingResult() {}

class DeleteObjectTaggingResult : public _VBase {
public:
    DeleteObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00316038
// SYMBOL: _ZN12AlibabaCloud3OSS25DeleteObjectTaggingResultC1Ev
DeleteObjectTaggingResult::DeleteObjectTaggingResult() {}

class VoidResult : public _VBase {
public:
    VoidResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00316a94
// SYMBOL: _ZN12AlibabaCloud3OSS10VoidResultC1Ev
VoidResult::VoidResult() {}

class OssResult {
public:
    OssResult();
    virtual ~OssResult();
private:
    uint8_t f0_;
    uint8_t p0_[3];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x00320ae0
// SYMBOL: _ZN12AlibabaCloud3OSS9OssResultC1Ev
OssResult::OssResult() : f0_(0) {}

class OssObjectResult : public _VBase {
public:
    OssObjectResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00320be8
// SYMBOL: _ZN12AlibabaCloud3OSS15OssObjectResultC1Ev
OssObjectResult::OssObjectResult() {}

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
HttpMessage::HttpMessage() {}

class Executor {
public:
    Executor();
    virtual ~Executor();
private:
};
// ADDRESS: FIRMWAREEXE 0x003555e8
// SYMBOL: _ZN12AlibabaCloud3OSS8ExecutorC1Ev
Executor::Executor() {}

class ListBucketsResult : public _VBase {
public:
    ListBucketsResult();
private:
    uint8_t p0_[8];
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
ListBucketsResult::ListBucketsResult() : f3_(0), f4_(0) {}

class GetBucketWormResult : public _VBase {
public:
    GetBucketWormResult();
private:
    uint8_t p0_[8];
    _M f0_;
    _M f1_;
    _M f2_;
    uint32_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x0035769c
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultC1Ev
GetBucketWormResult::GetBucketWormResult() : f3_(0) {}

class GetBucketInventoryConfigurationResult : public _VBase {
public:
    GetBucketInventoryConfigurationResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00357a00
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultC1Ev
GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult() {}

class GetBucketInfoResult : public _VBase {
public:
    GetBucketInfoResult();
private:
    uint8_t p0_[8];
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
GetBucketInfoResult::GetBucketInfoResult() : f6_(0), f8_(0), f10_(0) {}

class InitiateBucketWormResult : public _VBase {
public:
    InitiateBucketWormResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00359cb4
// SYMBOL: _ZN12AlibabaCloud3OSS24InitiateBucketWormResultC1Ev
InitiateBucketWormResult::InitiateBucketWormResult() {}

class GetBucketAclResult : public _VBase {
public:
    GetBucketAclResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00359e54
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultC1Ev
GetBucketAclResult::GetBucketAclResult() {}

class GetBucketEncryptionResult : public _VBase {
public:
    GetBucketEncryptionResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a1dc
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultC1Ev
GetBucketEncryptionResult::GetBucketEncryptionResult() {}

class GetBucketRefererResult : public _VBase {
public:
    GetBucketRefererResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a49c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultC1Ev
GetBucketRefererResult::GetBucketRefererResult() {}

class GetBucketPaymentResult : public _VBase {
public:
    GetBucketPaymentResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0035a7b8
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultC1Ev
GetBucketPaymentResult::GetBucketPaymentResult() {}

class GetBucketLifecycleResult : public _VBase {
public:
    GetBucketLifecycleResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a9fc
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultC1Ev
GetBucketLifecycleResult::GetBucketLifecycleResult() {}

class GetBucketCorsResult : public _VBase {
public:
    GetBucketCorsResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035cee4
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultC1Ev
GetBucketCorsResult::GetBucketCorsResult() {}

class GetBucketVersioningResult : public _VBase {
public:
    GetBucketVersioningResult();
private:
    uint8_t p0_[8];
    uint32_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d4bc
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultC1Ev
GetBucketVersioningResult::GetBucketVersioningResult() : f0_(0) {}

class GetBucketLocationResult : public _VBase {
public:
    GetBucketLocationResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d708
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultC1Ev
GetBucketLocationResult::GetBucketLocationResult() {}

class GetBucketTaggingResult : public _VBase {
public:
    GetBucketTaggingResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d938
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultC1Ev
GetBucketTaggingResult::GetBucketTaggingResult() {}

class ListBucketInventoryConfigurationsResult : public _VBase {
public:
    ListBucketInventoryConfigurationsResult();
private:
    uint8_t p0_[8];
    _M f0_;
    uint8_t p1_[12];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035dd88
// SYMBOL: _ZN12AlibabaCloud3OSS39ListBucketInventoryConfigurationsResultC1Ev
ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult() {}

class GetBucketPolicyResult : public _VBase {
public:
    GetBucketPolicyResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035efb0
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultC1Ev
GetBucketPolicyResult::GetBucketPolicyResult() {}

class GetBucketLoggingResult : public _VBase {
public:
    GetBucketLoggingResult();
private:
    uint8_t p0_[8];
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035f16c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultC1Ev
GetBucketLoggingResult::GetBucketLoggingResult() {}

class GetBucketWebsiteResult : public _VBase {
public:
    GetBucketWebsiteResult();
private:
    uint8_t p0_[8];
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035f438
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultC1Ev
GetBucketWebsiteResult::GetBucketWebsiteResult() {}

class GetBucketQosInfoResult : public _VBase {
public:
    GetBucketQosInfoResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035f724
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketQosInfoResultC1Ev
GetBucketQosInfoResult::GetBucketQosInfoResult() {}

class GetUserQosInfoResult : public _VBase {
public:
    GetUserQosInfoResult();
private:
    uint8_t p0_[8];
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0035fe28
// SYMBOL: _ZN12AlibabaCloud3OSS20GetUserQosInfoResultC1Ev
GetUserQosInfoResult::GetUserQosInfoResult() {}

class ListObjectVersionsResult : public _VBase {
public:
    ListObjectVersionsResult();
private:
    uint8_t p0_[8];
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
ListObjectVersionsResult::ListObjectVersionsResult() : f8_(0), f9_(0) {}

class DeleteObjectResult : public _VBase {
public:
    DeleteObjectResult();
private:
    uint8_t p0_[12];
    uint8_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x00362cac
// SYMBOL: _ZN12AlibabaCloud3OSS18DeleteObjectResultC1Ev
DeleteObjectResult::DeleteObjectResult() : f0_(0) {}

class RestoreObjectResult : public _VBase {
public:
    RestoreObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x003630b0
// SYMBOL: _ZN12AlibabaCloud3OSS19RestoreObjectResultC1Ev
RestoreObjectResult::RestoreObjectResult() {}

class GetObjectAclResult : public _VBase {
public:
    GetObjectAclResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00363114
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultC1Ev
GetObjectAclResult::GetObjectAclResult() {}

class GetObjectTaggingResult : public _VBase {
public:
    GetObjectTaggingResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00363544
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultC1Ev
GetObjectTaggingResult::GetObjectTaggingResult() {}

class ListObjectsV2Result : public _VBase {
public:
    ListObjectsV2Result();
private:
    uint8_t p0_[8];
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
ListObjectsV2Result::ListObjectsV2Result() : f7_(0), f8_(0), f9_(0) {}

class DeleteObjectVersionsResult : public _VBase {
public:
    DeleteObjectVersionsResult();
private:
    uint8_t p0_[8];
    uint8_t f0_;
    uint8_t p1_[3];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x00364b24
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultC1Ev
DeleteObjectVersionsResult::DeleteObjectVersionsResult() : f0_(0) {}

class GetObjectResult : public _VBase {
public:
    GetObjectResult();
private:
    uint8_t p0_[12];
    _M f0_;
    _M f1_;
    _M f2_;
    uint8_t p1_[44];
    _M f3_;
};
// ADDRESS: FIRMWAREEXE 0x00365928
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultC1Ev
GetObjectResult::GetObjectResult() {}

class DeleteObjectsResult : public _VBase {
public:
    DeleteObjectsResult();
private:
    uint8_t p0_[8];
    uint8_t f0_;
    uint8_t p1_[3];
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x00365c68
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultC1Ev
DeleteObjectsResult::DeleteObjectsResult() : f0_(0) {}

class SetObjectAclResult : public _VBase {
public:
    SetObjectAclResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x003661a8
// SYMBOL: _ZN12AlibabaCloud3OSS18SetObjectAclResultC1Ev
SetObjectAclResult::SetObjectAclResult() {}

class CopyObjectResult : public _VBase {
public:
    CopyObjectResult();
private:
    uint8_t p0_[12];
    _M f0_;
    _M f1_;
    _M f2_;
};
// ADDRESS: FIRMWAREEXE 0x00368458
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultC1Ev
CopyObjectResult::CopyObjectResult() {}

class ListObjectsResult : public _VBase {
public:
    ListObjectsResult();
private:
    uint8_t p0_[8];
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
ListObjectsResult::ListObjectsResult() : f6_(0), f7_(0) {}

class CreateSymlinkResult : public _VBase {
public:
    CreateSymlinkResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00369c48
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultC1Ev
CreateSymlinkResult::CreateSymlinkResult() {}

class GetSymlinkResult : public _VBase {
public:
    GetSymlinkResult();
private:
    uint8_t p0_[12];
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x00369e50
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultC1Ev
GetSymlinkResult::GetSymlinkResult() {}

class OutputFormat {
public:
    OutputFormat();
    virtual ~OutputFormat();
private:
    uint8_t f0_;
    uint8_t f1_;
    uint8_t f2_;
    uint8_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x0036a124
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormatC1Ev
OutputFormat::OutputFormat() : f0_(0), f1_(0), f2_(1), f3_(0) {}

class ListMultipartUploadsResult : public _VBase {
public:
    ListMultipartUploadsResult();
private:
    uint8_t p0_[8];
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
ListMultipartUploadsResult::ListMultipartUploadsResult() : f6_(0), f7_(0) {}

class InitiateMultipartUploadResult : public _VBase {
public:
    InitiateMultipartUploadResult();
private:
    uint8_t p0_[8];
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
};
// ADDRESS: FIRMWAREEXE 0x0036cd60
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultC1Ev
InitiateMultipartUploadResult::InitiateMultipartUploadResult() {}

class UploadPartCopyResult : public _VBase {
public:
    UploadPartCopyResult();
private:
    uint8_t p0_[12];
    _M f0_;
    _M f1_;
    _M f2_;
};
// ADDRESS: FIRMWAREEXE 0x0036df68
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultC1Ev
UploadPartCopyResult::UploadPartCopyResult() {}

class ListPartsResult : public _VBase {
public:
    ListPartsResult();
private:
    uint8_t p0_[8];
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
ListPartsResult::ListPartsResult() : f1_(0), f2_(0), f3_(0), f7_(0) {}

class PutLiveChannelResult : public _VBase {
public:
    PutLiveChannelResult();
private:
    uint8_t p0_[8];
    _M f0_;
    _M f1_;
};
// ADDRESS: FIRMWAREEXE 0x0036ef84
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultC1Ev
PutLiveChannelResult::PutLiveChannelResult() {}

class ListLiveChannelResult : public _VBase {
public:
    ListLiveChannelResult();
private:
    uint8_t p0_[8];
    _M f0_;
    _M f1_;
    _M f2_;
    _M f3_;
    uint8_t p1_[8];
    uint32_t f4_;
};
// ADDRESS: FIRMWAREEXE 0x0036f284
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultC1Ev
ListLiveChannelResult::ListLiveChannelResult() : f4_(0) {}

class GetLiveChannelHistoryResult : public _VBase {
public:
    GetLiveChannelHistoryResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00370ca0
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultC1Ev
GetLiveChannelHistoryResult::GetLiveChannelHistoryResult() {}

class GetVodPlaylistResult : public _VBase {
public:
    GetVodPlaylistResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x003716a4
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultC1Ev
GetVodPlaylistResult::GetVodPlaylistResult() {}

} // namespace OSS
} // namespace AlibabaCloud

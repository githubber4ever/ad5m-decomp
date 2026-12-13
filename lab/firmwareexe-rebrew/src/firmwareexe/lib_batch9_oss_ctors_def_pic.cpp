#include <stdint.h>
#include <stddef.h>

namespace AlibabaCloud {
namespace OSS {

struct _M { uint32_t d_; _M(); };
class _VBase { public: _VBase(); virtual ~_VBase(); };

class RetryStrategy {
public:
    RetryStrategy();
    virtual ~RetryStrategy();
private:
};
// ADDRESS: FIRMWAREEXE 0x002d68b8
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
OssRequest::OssRequest() {}

class CredentialsProvider {
public:
    CredentialsProvider();
    virtual ~CredentialsProvider();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f4700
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
ServiceResult::ServiceResult() {}

class SetObjectTaggingResult : public _VBase {
public:
    SetObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00315fd4
SetObjectTaggingResult::SetObjectTaggingResult() {}

class DeleteObjectTaggingResult : public _VBase {
public:
    DeleteObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00316038
DeleteObjectTaggingResult::DeleteObjectTaggingResult() {}

class VoidResult : public _VBase {
public:
    VoidResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00316a94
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
OssResult::OssResult() : f0_(0) {}

class OssObjectResult : public _VBase {
public:
    OssObjectResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00320be8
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
HttpMessage::HttpMessage() {}

class Executor {
public:
    Executor();
    virtual ~Executor();
private:
};
// ADDRESS: FIRMWAREEXE 0x003555e8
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
GetBucketWormResult::GetBucketWormResult() : f3_(0) {}

class GetBucketInventoryConfigurationResult : public _VBase {
public:
    GetBucketInventoryConfigurationResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00357a00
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
GetBucketInfoResult::GetBucketInfoResult() : f6_(0), f8_(0), f10_(0) {}

class InitiateBucketWormResult : public _VBase {
public:
    InitiateBucketWormResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00359cb4
InitiateBucketWormResult::InitiateBucketWormResult() {}

class GetBucketAclResult : public _VBase {
public:
    GetBucketAclResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00359e54
GetBucketAclResult::GetBucketAclResult() {}

class GetBucketEncryptionResult : public _VBase {
public:
    GetBucketEncryptionResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a1dc
GetBucketEncryptionResult::GetBucketEncryptionResult() {}

class GetBucketRefererResult : public _VBase {
public:
    GetBucketRefererResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a49c
GetBucketRefererResult::GetBucketRefererResult() {}

class GetBucketPaymentResult : public _VBase {
public:
    GetBucketPaymentResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0035a7b8
GetBucketPaymentResult::GetBucketPaymentResult() {}

class GetBucketLifecycleResult : public _VBase {
public:
    GetBucketLifecycleResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035a9fc
GetBucketLifecycleResult::GetBucketLifecycleResult() {}

class GetBucketCorsResult : public _VBase {
public:
    GetBucketCorsResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035cee4
GetBucketCorsResult::GetBucketCorsResult() {}

class GetBucketVersioningResult : public _VBase {
public:
    GetBucketVersioningResult();
private:
    uint8_t p0_[8];
    uint32_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d4bc
GetBucketVersioningResult::GetBucketVersioningResult() : f0_(0) {}

class GetBucketLocationResult : public _VBase {
public:
    GetBucketLocationResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d708
GetBucketLocationResult::GetBucketLocationResult() {}

class GetBucketTaggingResult : public _VBase {
public:
    GetBucketTaggingResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035d938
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
ListBucketInventoryConfigurationsResult::ListBucketInventoryConfigurationsResult() {}

class GetBucketPolicyResult : public _VBase {
public:
    GetBucketPolicyResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035efb0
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
GetBucketWebsiteResult::GetBucketWebsiteResult() {}

class GetBucketQosInfoResult : public _VBase {
public:
    GetBucketQosInfoResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x0035f724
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
ListObjectVersionsResult::ListObjectVersionsResult() : f8_(0), f9_(0) {}

class DeleteObjectResult : public _VBase {
public:
    DeleteObjectResult();
private:
    uint8_t p0_[12];
    uint8_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x00362cac
DeleteObjectResult::DeleteObjectResult() : f0_(0) {}

class RestoreObjectResult : public _VBase {
public:
    RestoreObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x003630b0
RestoreObjectResult::RestoreObjectResult() {}

class GetObjectAclResult : public _VBase {
public:
    GetObjectAclResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00363114
GetObjectAclResult::GetObjectAclResult() {}

class GetObjectTaggingResult : public _VBase {
public:
    GetObjectTaggingResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00363544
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
DeleteObjectsResult::DeleteObjectsResult() : f0_(0) {}

class SetObjectAclResult : public _VBase {
public:
    SetObjectAclResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x003661a8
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
ListObjectsResult::ListObjectsResult() : f6_(0), f7_(0) {}

class CreateSymlinkResult : public _VBase {
public:
    CreateSymlinkResult();
private:
    uint8_t p0_[12];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00369c48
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
ListLiveChannelResult::ListLiveChannelResult() : f4_(0) {}

class GetLiveChannelHistoryResult : public _VBase {
public:
    GetLiveChannelHistoryResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x00370ca0
GetLiveChannelHistoryResult::GetLiveChannelHistoryResult() {}

class GetVodPlaylistResult : public _VBase {
public:
    GetVodPlaylistResult();
private:
    uint8_t p0_[8];
    _M f0_;
};
// ADDRESS: FIRMWAREEXE 0x003716a4
GetVodPlaylistResult::GetVodPlaylistResult() {}

} // namespace OSS
} // namespace AlibabaCloud

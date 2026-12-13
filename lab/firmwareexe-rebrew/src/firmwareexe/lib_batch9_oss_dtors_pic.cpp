#include <stdint.h>
#include <stddef.h>

namespace AlibabaCloud {
namespace OSS {

struct _M {
    uint32_t d_;
    ~_M();
};

class _VBase {
public:
    virtual ~_VBase();
};

class RetryStrategy {
public:
    virtual ~RetryStrategy();
private:
};
// ADDRESS: FIRMWAREEXE 0x002d6864
RetryStrategy::~RetryStrategy() {}

class ServiceRequest {
public:
    virtual ~ServiceRequest();
private:
    uint8_t p0_[4];
    _M m0_;
    _M m1_;
    uint8_t p1_[12];
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x002d7be0
ServiceRequest::~ServiceRequest() {}

class OssRequest : public _VBase {
public:
    virtual ~OssRequest();
private:
    uint8_t p0_[44];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002d7c54
OssRequest::~OssRequest() {}

class OssBucketRequest : public _VBase {
public:
    virtual ~OssBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002db68c
OssBucketRequest::~OssBucketRequest() {}

class LiveChannelRequest : public _VBase {
public:
    virtual ~LiveChannelRequest();
private:
    uint8_t p0_[52];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002dd278
LiveChannelRequest::~LiveChannelRequest() {}

class OssResumableBaseRequest : public _VBase {
public:
    virtual ~OssResumableBaseRequest();
private:
    uint8_t p0_[72];
    _M m0_;
    _M m1_;
    _M m2_;
    uint8_t p1_[16];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x002dd2e0
OssResumableBaseRequest::~OssResumableBaseRequest() {}

class OssClient {
public:
    virtual ~OssClient();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002de19c
OssClient::~OssClient() {}

class UploadPartCopyResult : public _VBase {
public:
    virtual ~UploadPartCopyResult();
private:
    uint8_t p0_[12];
    _M m0_;
    _M m1_;
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x002f122c
UploadPartCopyResult::~UploadPartCopyResult() {}

class HeadObjectRequest : public _VBase {
public:
    virtual ~HeadObjectRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f12a8
HeadObjectRequest::~HeadObjectRequest() {}

class GetObjectResult : public _VBase {
public:
    virtual ~GetObjectResult();
private:
    uint8_t p0_[12];
    _M m0_;
    _M m1_;
    _M m2_;
    uint8_t p1_[44];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x002f1304
GetObjectResult::~GetObjectResult() {}

class ListObjectVersionsRequest : public _VBase {
public:
    virtual ~ListObjectVersionsRequest();
private:
    uint8_t p0_[52];
    _M m0_;
    uint8_t p1_[4];
    _M m1_;
    uint8_t p2_[12];
    _M m2_;
    uint8_t p3_[4];
    _M m3_;
    uint8_t p4_[4];
    _M m4_;
};
// ADDRESS: FIRMWAREEXE 0x002f1388
ListObjectVersionsRequest::~ListObjectVersionsRequest() {}

class GetBucketAclResult : public _VBase {
public:
    virtual ~GetBucketAclResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f1418
GetBucketAclResult::~GetBucketAclResult() {}

class DeleteBucketRequest : public _VBase {
public:
    virtual ~DeleteBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1480
DeleteBucketRequest::~DeleteBucketRequest() {}

class GetObjectMetaRequest : public _VBase {
public:
    virtual ~GetObjectMetaRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f14dc
GetObjectMetaRequest::~GetObjectMetaRequest() {}

class ListBucketsRequest : public _VBase {
public:
    virtual ~ListBucketsRequest();
private:
    uint8_t p0_[52];
    _M m0_;
    uint8_t p1_[4];
    _M m1_;
    uint8_t p2_[12];
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x002f1538
ListBucketsRequest::~ListBucketsRequest() {}

class CreateBucketRequest : public _VBase {
public:
    virtual ~CreateBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f15b4
CreateBucketRequest::~CreateBucketRequest() {}

class SetBucketAclRequest : public _VBase {
public:
    virtual ~SetBucketAclRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1610
SetBucketAclRequest::~SetBucketAclRequest() {}

class SetBucketLoggingRequest : public _VBase {
public:
    virtual ~SetBucketLoggingRequest();
private:
    uint8_t p0_[52];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f166c
SetBucketLoggingRequest::~SetBucketLoggingRequest() {}

class SetBucketWebsiteRequest : public _VBase {
public:
    virtual ~SetBucketWebsiteRequest();
private:
    uint8_t p0_[52];
    _M m0_;
    uint8_t p1_[4];
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f16dc
SetBucketWebsiteRequest::~SetBucketWebsiteRequest() {}

class SetBucketRefererRequest : public _VBase {
public:
    virtual ~SetBucketRefererRequest();
private:
    uint8_t p0_[56];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f174c
SetBucketRefererRequest::~SetBucketRefererRequest() {}

class SetBucketCorsRequest : public _VBase {
public:
    virtual ~SetBucketCorsRequest();
private:
    uint8_t p0_[52];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f17b4
SetBucketCorsRequest::~SetBucketCorsRequest() {}

class SetBucketStorageCapacityRequest : public _VBase {
public:
    virtual ~SetBucketStorageCapacityRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f181c
SetBucketStorageCapacityRequest::~SetBucketStorageCapacityRequest() {}

class DeleteBucketLoggingRequest : public _VBase {
public:
    virtual ~DeleteBucketLoggingRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1878
DeleteBucketLoggingRequest::~DeleteBucketLoggingRequest() {}

class DeleteBucketWebsiteRequest : public _VBase {
public:
    virtual ~DeleteBucketWebsiteRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f18d4
DeleteBucketWebsiteRequest::~DeleteBucketWebsiteRequest() {}

class DeleteBucketLifecycleRequest : public _VBase {
public:
    virtual ~DeleteBucketLifecycleRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1930
DeleteBucketLifecycleRequest::~DeleteBucketLifecycleRequest() {}

class DeleteBucketCorsRequest : public _VBase {
public:
    virtual ~DeleteBucketCorsRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f198c
DeleteBucketCorsRequest::~DeleteBucketCorsRequest() {}

class GetBucketAclRequest : public _VBase {
public:
    virtual ~GetBucketAclRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f19e8
GetBucketAclRequest::~GetBucketAclRequest() {}

class GetBucketLocationRequest : public _VBase {
public:
    virtual ~GetBucketLocationRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1a44
GetBucketLocationRequest::~GetBucketLocationRequest() {}

class GetBucketLoggingRequest : public _VBase {
public:
    virtual ~GetBucketLoggingRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1afc
GetBucketLoggingRequest::~GetBucketLoggingRequest() {}

class GetBucketWebsiteRequest : public _VBase {
public:
    virtual ~GetBucketWebsiteRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1b58
GetBucketWebsiteRequest::~GetBucketWebsiteRequest() {}

class GetBucketRefererRequest : public _VBase {
public:
    virtual ~GetBucketRefererRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1bb4
GetBucketRefererRequest::~GetBucketRefererRequest() {}

class GetBucketLifecycleRequest : public _VBase {
public:
    virtual ~GetBucketLifecycleRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1c10
GetBucketLifecycleRequest::~GetBucketLifecycleRequest() {}

class GetBucketStatRequest : public _VBase {
public:
    virtual ~GetBucketStatRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1c6c
GetBucketStatRequest::~GetBucketStatRequest() {}

class GetBucketCorsRequest : public _VBase {
public:
    virtual ~GetBucketCorsRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1cc8
GetBucketCorsRequest::~GetBucketCorsRequest() {}

class GetBucketStorageCapacityRequest : public _VBase {
public:
    virtual ~GetBucketStorageCapacityRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1d24
GetBucketStorageCapacityRequest::~GetBucketStorageCapacityRequest() {}

class GetObjectRequest : public _VBase {
public:
    virtual ~GetObjectRequest();
private:
    uint8_t p0_[80];
    _M m0_;
    _M m1_;
    _M m2_;
    uint8_t p1_[8];
    _M m3_;
    uint8_t p2_[8];
    _M m4_;
    _M m5_;
    uint8_t p3_[32];
    _M m6_;
};
// ADDRESS: FIRMWAREEXE 0x002f1d80
GetObjectRequest::~GetObjectRequest() {}

class DeleteObjectsRequest : public _VBase {
public:
    virtual ~DeleteObjectsRequest();
private:
    uint8_t p0_[56];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f1e24
DeleteObjectsRequest::~DeleteObjectsRequest() {}

class DeleteObjectVersionsRequest : public _VBase {
public:
    virtual ~DeleteObjectVersionsRequest();
private:
    uint8_t p0_[56];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f1e94
DeleteObjectVersionsRequest::~DeleteObjectVersionsRequest() {}

class RestoreObjectRequest : public _VBase {
public:
    virtual ~RestoreObjectRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1f04
RestoreObjectRequest::~RestoreObjectRequest() {}

class GetObjectByUrlRequest : public _VBase {
public:
    virtual ~GetObjectByUrlRequest();
private:
    uint8_t p0_[44];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f1f60
GetObjectByUrlRequest::~GetObjectByUrlRequest() {}

class PutObjectByUrlRequest : public _VBase {
public:
    virtual ~PutObjectByUrlRequest();
private:
    uint8_t p0_[44];
    _M m0_;
    uint8_t p1_[4];
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f1fc8
PutObjectByUrlRequest::~PutObjectByUrlRequest() {}

class UploadPartRequest : public _VBase {
public:
    virtual ~UploadPartRequest();
private:
    uint8_t p0_[64];
    _M m0_;
    _M m1_;
    uint8_t p1_[28];
    _M m2_;
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x002f2038
UploadPartRequest::~UploadPartRequest() {}

class UploadPartCopyRequest : public _VBase {
public:
    virtual ~UploadPartCopyRequest();
private:
    uint8_t p0_[60];
    _M m0_;
    _M m1_;
    _M m2_;
    uint8_t p1_[24];
    _M m3_;
    uint8_t p2_[4];
    _M m4_;
    uint8_t p3_[4];
    _M m5_;
    uint8_t p4_[4];
    _M m6_;
};
// ADDRESS: FIRMWAREEXE 0x002f20bc
UploadPartCopyRequest::~UploadPartCopyRequest() {}

class CopyObjectRequest : public _VBase {
public:
    virtual ~CopyObjectRequest();
private:
    uint8_t p0_[60];
    _M m0_;
    _M m1_;
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x002f2160
CopyObjectRequest::~CopyObjectRequest() {}

class SimpleCredentialsProvider : public _VBase {
public:
    virtual ~SimpleCredentialsProvider();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f4678
SimpleCredentialsProvider::~SimpleCredentialsProvider() {}

class CredentialsProvider {
public:
    virtual ~CredentialsProvider();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f4770
CredentialsProvider::~CredentialsProvider() {}

class HttpRequest : public _VBase {
public:
    virtual ~HttpRequest();
private:
    uint8_t p0_[36];
    _M m0_;
    uint8_t p1_[28];
    _M m1_;
    uint8_t p2_[12];
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x002f85b4
HttpRequest::~HttpRequest() {}

class HttpResponse : public _VBase {
public:
    virtual ~HttpResponse();
private:
    uint8_t p0_[32];
    _M m0_;
    uint8_t p1_[8];
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f89e8
HttpResponse::~HttpResponse() {}

class ServiceResult {
public:
    virtual ~ServiceResult();
private:
    _M m0_;
    _M m1_;
    uint8_t p0_[4];
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x00315d08
ServiceResult::~ServiceResult() {}

class ListLiveChannelResult : public _VBase {
public:
    virtual ~ListLiveChannelResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x0031ef88
ListLiveChannelResult::~ListLiveChannelResult() {}

class GetLiveChannelHistoryResult : public _VBase {
public:
    virtual ~GetLiveChannelHistoryResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f00c
GetLiveChannelHistoryResult::~GetLiveChannelHistoryResult() {}

class GetLiveChannelStatResult : public _VBase {
public:
    virtual ~GetLiveChannelStatResult();
private:
    uint8_t p0_[8];
    _M m0_;
    uint8_t p1_[4];
    _M m1_;
    uint8_t p2_[24];
    _M m2_;
    uint8_t p3_[20];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x0031f0f0
GetLiveChannelStatResult::~GetLiveChannelStatResult() {}

class GetVodPlaylistResult : public _VBase {
public:
    virtual ~GetVodPlaylistResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f174
GetVodPlaylistResult::~GetVodPlaylistResult() {}

class PutLiveChannelResult : public _VBase {
public:
    virtual ~PutLiveChannelResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x0031f1dc
PutLiveChannelResult::~PutLiveChannelResult() {}

class ListPartsResult : public _VBase {
public:
    virtual ~ListPartsResult();
private:
    uint8_t p0_[8];
    _M m0_;
    uint8_t p1_[12];
    _M m1_;
    _M m2_;
    _M m3_;
    uint8_t p2_[4];
    _M m4_;
};
// ADDRESS: FIRMWAREEXE 0x0031f24c
ListPartsResult::~ListPartsResult() {}

class ListMultipartUploadsResult : public _VBase {
public:
    virtual ~ListMultipartUploadsResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    _M m5_;
    uint8_t p1_[8];
    _M m6_;
    uint8_t p2_[8];
    _M m7_;
};
// ADDRESS: FIRMWAREEXE 0x0031f2dc
ListMultipartUploadsResult::~ListMultipartUploadsResult() {}

class CompleteMultipartUploadResult : public _VBase {
public:
    virtual ~CompleteMultipartUploadResult();
private:
    uint8_t p0_[12];
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    uint8_t p1_[12];
    _M m5_;
};
// ADDRESS: FIRMWAREEXE 0x0031f388
CompleteMultipartUploadResult::~CompleteMultipartUploadResult() {}

class DeleteObjectTaggingResult : public _VBase {
public:
    virtual ~DeleteObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f4a4
DeleteObjectTaggingResult::~DeleteObjectTaggingResult() {}

class GetObjectTaggingResult : public _VBase {
public:
    virtual ~GetObjectTaggingResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f500
GetObjectTaggingResult::~GetObjectTaggingResult() {}

class SetObjectTaggingResult : public _VBase {
public:
    virtual ~SetObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f568
SetObjectTaggingResult::~SetObjectTaggingResult() {}

class CreateSelectObjectMetaResult : public _VBase {
public:
    virtual ~CreateSelectObjectMetaResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
    uint8_t p1_[40];
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031f5c4
CreateSelectObjectMetaResult::~CreateSelectObjectMetaResult() {}

class SetObjectAclResult : public _VBase {
public:
    virtual ~SetObjectAclResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f640
SetObjectAclResult::~SetObjectAclResult() {}

class CreateSymlinkResult : public _VBase {
public:
    virtual ~CreateSymlinkResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f69c
CreateSymlinkResult::~CreateSymlinkResult() {}

class RestoreObjectResult : public _VBase {
public:
    virtual ~RestoreObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f704
RestoreObjectResult::~RestoreObjectResult() {}

class GetSymlinkResult : public _VBase {
public:
    virtual ~GetSymlinkResult();
private:
    uint8_t p0_[12];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x0031f760
GetSymlinkResult::~GetSymlinkResult() {}

class CopyObjectResult : public _VBase {
public:
    virtual ~CopyObjectResult();
private:
    uint8_t p0_[12];
    _M m0_;
    _M m1_;
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031f7d0
CopyObjectResult::~CopyObjectResult() {}

class AppendObjectResult : public _VBase {
public:
    virtual ~AppendObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f84c
AppendObjectResult::~AppendObjectResult() {}

class GetObjectAclResult : public _VBase {
public:
    virtual ~GetObjectAclResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f8a8
GetObjectAclResult::~GetObjectAclResult() {}

class DeleteObjectVersionsResult : public _VBase {
public:
    virtual ~DeleteObjectVersionsResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f910
DeleteObjectVersionsResult::~DeleteObjectVersionsResult() {}

class DeleteObjectsResult : public _VBase {
public:
    virtual ~DeleteObjectsResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f978
DeleteObjectsResult::~DeleteObjectsResult() {}

class ListObjectVersionsResult : public _VBase {
public:
    virtual ~ListObjectVersionsResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    _M m5_;
    _M m6_;
    _M m7_;
    uint8_t p1_[8];
    _M m8_;
    uint8_t p2_[8];
    _M m9_;
    uint8_t p3_[8];
    _M m10_;
};
// ADDRESS: FIRMWAREEXE 0x0031f9e0
ListObjectVersionsResult::~ListObjectVersionsResult() {}

class ListObjectsV2Result : public _VBase {
public:
    virtual ~ListObjectsV2Result();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    _M m5_;
    _M m6_;
    uint8_t p1_[12];
    _M m7_;
    uint8_t p2_[8];
    _M m8_;
};
// ADDRESS: FIRMWAREEXE 0x0031faac
ListObjectsV2Result::~ListObjectsV2Result() {}

class GetBucketWormResult : public _VBase {
public:
    virtual ~GetBucketWormResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x0031fb64
GetBucketWormResult::~GetBucketWormResult() {}

class GetBucketVersioningResult : public _VBase {
public:
    virtual ~GetBucketVersioningResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031fd20
GetBucketVersioningResult::~GetBucketVersioningResult() {}

class GetBucketTaggingResult : public _VBase {
public:
    virtual ~GetBucketTaggingResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031fe40
GetBucketTaggingResult::~GetBucketTaggingResult() {}

class GetBucketEncryptionResult : public _VBase {
public:
    virtual ~GetBucketEncryptionResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031fea8
GetBucketEncryptionResult::~GetBucketEncryptionResult() {}

class GetBucketPaymentResult : public _VBase {
public:
    virtual ~GetBucketPaymentResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031ff10
GetBucketPaymentResult::~GetBucketPaymentResult() {}

class GetBucketPolicyResult : public _VBase {
public:
    virtual ~GetBucketPolicyResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031ff6c
GetBucketPolicyResult::~GetBucketPolicyResult() {}

class GetBucketStorageCapacityResult : public _VBase {
public:
    virtual ~GetBucketStorageCapacityResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031ffd4
GetBucketStorageCapacityResult::~GetBucketStorageCapacityResult() {}

class GetBucketCorsResult : public _VBase {
public:
    virtual ~GetBucketCorsResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00320030
GetBucketCorsResult::~GetBucketCorsResult() {}

class GetBucketStatResult : public _VBase {
public:
    virtual ~GetBucketStatResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00320098
GetBucketStatResult::~GetBucketStatResult() {}

class GetBucketLifecycleResult : public _VBase {
public:
    virtual ~GetBucketLifecycleResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x003200f4
GetBucketLifecycleResult::~GetBucketLifecycleResult() {}

class GetBucketRefererResult : public _VBase {
public:
    virtual ~GetBucketRefererResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0032015c
GetBucketRefererResult::~GetBucketRefererResult() {}

class GetBucketWebsiteResult : public _VBase {
public:
    virtual ~GetBucketWebsiteResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x003201c4
GetBucketWebsiteResult::~GetBucketWebsiteResult() {}

class GetBucketLoggingResult : public _VBase {
public:
    virtual ~GetBucketLoggingResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x00320234
GetBucketLoggingResult::~GetBucketLoggingResult() {}

class GetBucketLocationResult : public _VBase {
public:
    virtual ~GetBucketLocationResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00320350
GetBucketLocationResult::~GetBucketLocationResult() {}

class ListBucketsResult : public _VBase {
public:
    virtual ~ListBucketsResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
    _M m2_;
    uint8_t p1_[8];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x003203b8
ListBucketsResult::~ListBucketsResult() {}

class VoidResult : public _VBase {
public:
    virtual ~VoidResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0032043c
VoidResult::~VoidResult() {}

class DownloadObjectRequest : public _VBase {
public:
    virtual ~DownloadObjectRequest();
private:
    uint8_t p0_[124];
    _M m0_;
    _M m1_;
    _M m2_;
    uint8_t p1_[8];
    _M m3_;
    uint8_t p2_[8];
    _M m4_;
    _M m5_;
    _M m6_;
    uint8_t p3_[4];
    _M m7_;
    uint8_t p4_[20];
    _M m8_;
    _M m9_;
};
// ADDRESS: FIRMWAREEXE 0x00320498
DownloadObjectRequest::~DownloadObjectRequest() {}

class MultiCopyObjectRequest : public _VBase {
public:
    virtual ~MultiCopyObjectRequest();
private:
    uint8_t p0_[104];
    _M m0_;
    _M m1_;
    _M m2_;
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x00320558
MultiCopyObjectRequest::~MultiCopyObjectRequest() {}

class CompleteMultipartUploadRequest : public _VBase {
public:
    virtual ~CompleteMultipartUploadRequest();
private:
    uint8_t p0_[60];
    _M m0_;
    uint8_t p1_[8];
    _M m1_;
    _M m2_;
    uint8_t p2_[4];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x003288e4
CompleteMultipartUploadRequest::~CompleteMultipartUploadRequest() {}

class ListPartsRequest : public _VBase {
public:
    virtual ~ListPartsRequest();
private:
    uint8_t p0_[60];
    _M m0_;
    uint8_t p1_[16];
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x003289d8
ListPartsRequest::~ListPartsRequest() {}

class HmacSha1Signer : public _VBase {
public:
    virtual ~HmacSha1Signer();
private:
};
// ADDRESS: FIRMWAREEXE 0x0034ffb4
HmacSha1Signer::~HmacSha1Signer() {}

class Signer {
public:
    virtual ~Signer();
private:
    uint8_t p0_[4];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x00350124
Signer::~Signer() {}

class Client {
public:
    virtual ~Client();
private:
    uint8_t p0_[12];
    _M m0_;
    _M m1_;
    uint8_t p1_[96];
    _M m2_;
};
// ADDRESS: FIRMWAREEXE 0x003503d4
Client::~Client() {}

class HttpClient {
public:
    virtual ~HttpClient();
private:
    uint8_t p0_[28];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00351fdc
HttpClient::~HttpClient() {}

class HttpMessage {
public:
    virtual ~HttpMessage();
private:
    _M m0_;
    uint8_t p0_[20];
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x00352aa4
HttpMessage::~HttpMessage() {}

class Executor {
public:
    virtual ~Executor();
private:
};
// ADDRESS: FIRMWAREEXE 0x00355614
Executor::~Executor() {}

class SelectObjectRequest : public _VBase {
public:
    virtual ~SelectObjectRequest();
private:
    uint8_t p0_[160];
    _M m0_;
    uint8_t p1_[24];
    _M m1_;
    uint8_t p2_[4];
    _M m2_;
    uint8_t p3_[4];
    _M m3_;
};
// ADDRESS: FIRMWAREEXE 0x00368088
SelectObjectRequest::~SelectObjectRequest() {}

class OutputFormat {
public:
    virtual ~OutputFormat();
private:
};
// ADDRESS: FIRMWAREEXE 0x0036aba0
OutputFormat::~OutputFormat() {}

class JSONOutputFormat : public _VBase {
public:
    virtual ~JSONOutputFormat();
private:
    uint8_t p0_[4];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0036abf4
JSONOutputFormat::~JSONOutputFormat() {}

class CSVOutputFormat : public _VBase {
public:
    virtual ~CSVOutputFormat();
private:
    uint8_t p0_[4];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x0036ac5c
CSVOutputFormat::~CSVOutputFormat() {}

class GenerateRTMPSignedUrlRequest : public _VBase {
public:
    virtual ~GenerateRTMPSignedUrlRequest();
private:
    uint8_t p0_[56];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00371a18
GenerateRTMPSignedUrlRequest::~GenerateRTMPSignedUrlRequest() {}

} // namespace OSS
} // namespace AlibabaCloud

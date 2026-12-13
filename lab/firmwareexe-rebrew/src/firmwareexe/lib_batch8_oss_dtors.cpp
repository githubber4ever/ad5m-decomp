#include <stdint.h>
#include <stddef.h>

// TU layout: AlibabaCloud::OSS deleting destructors (D0) in VA order;
// alphabetical class clusters regrouped by .symtab VA (0x002dxxxx..0x0037xxxx).
// Flags: -O0 -std=gnu++11 -fno-exceptions (library TU; do not merge with -O2 Qt TUs).

namespace AlibabaCloud {
namespace OSS {

class RetryStrategy {
public:
    virtual ~RetryStrategy();
};

// ADDRESS: FIRMWAREEXE 0x002d6898
// SYMBOL: _ZN12AlibabaCloud3OSS13RetryStrategyD0Ev
RetryStrategy::~RetryStrategy() {}

class ServiceRequest {
public:
    virtual ~ServiceRequest();
};

// ADDRESS: FIRMWAREEXE 0x002d7c34
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequestD0Ev
ServiceRequest::~ServiceRequest() {}

class OssRequest {
public:
    virtual ~OssRequest();
};

// ADDRESS: FIRMWAREEXE 0x002d7ca4
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestD0Ev
OssRequest::~OssRequest() {}

class OssBucketRequest {
public:
    virtual ~OssBucketRequest();
};

// ADDRESS: FIRMWAREEXE 0x002db6c8
// SYMBOL: _ZN12AlibabaCloud3OSS16OssBucketRequestD0Ev
OssBucketRequest::~OssBucketRequest() {}

class LiveChannelRequest {
public:
    virtual ~LiveChannelRequest();
};

// ADDRESS: FIRMWAREEXE 0x002dd2c0
// SYMBOL: _ZN12AlibabaCloud3OSS18LiveChannelRequestD0Ev
LiveChannelRequest::~LiveChannelRequest() {}

class OssResumableBaseRequest {
public:
    virtual ~OssResumableBaseRequest();
};

// ADDRESS: FIRMWAREEXE 0x002dd344
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequestD0Ev
OssResumableBaseRequest::~OssResumableBaseRequest() {}

class OssClient {
public:
    virtual ~OssClient();
};

// ADDRESS: FIRMWAREEXE 0x002de1dc
// SYMBOL: _ZN12AlibabaCloud3OSS9OssClientD0Ev
OssClient::~OssClient() {}

class UploadPartCopyResult {
public:
    virtual ~UploadPartCopyResult();
};

// ADDRESS: FIRMWAREEXE 0x002f1288
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultD0Ev
UploadPartCopyResult::~UploadPartCopyResult() {}

class HeadObjectRequest {
public:
    virtual ~HeadObjectRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f12e4
// SYMBOL: _ZN12AlibabaCloud3OSS17HeadObjectRequestD0Ev
HeadObjectRequest::~HeadObjectRequest() {}

class GetObjectResult {
public:
    virtual ~GetObjectResult();
};

// ADDRESS: FIRMWAREEXE 0x002f1368
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultD0Ev
GetObjectResult::~GetObjectResult() {}

class ListObjectVersionsRequest {
public:
    virtual ~ListObjectVersionsRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f13f8
// SYMBOL: _ZN12AlibabaCloud3OSS25ListObjectVersionsRequestD0Ev
ListObjectVersionsRequest::~ListObjectVersionsRequest() {}

class GetBucketAclResult {
public:
    virtual ~GetBucketAclResult();
};

// ADDRESS: FIRMWAREEXE 0x002f1460
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultD0Ev
GetBucketAclResult::~GetBucketAclResult() {}

class DeleteBucketRequest {
public:
    virtual ~DeleteBucketRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f14bc
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteBucketRequestD0Ev
DeleteBucketRequest::~DeleteBucketRequest() {}

class GetObjectMetaRequest {
public:
    virtual ~GetObjectMetaRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1518
// SYMBOL: _ZN12AlibabaCloud3OSS20GetObjectMetaRequestD0Ev
GetObjectMetaRequest::~GetObjectMetaRequest() {}

class ListBucketsRequest {
public:
    virtual ~ListBucketsRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1594
// SYMBOL: _ZN12AlibabaCloud3OSS18ListBucketsRequestD0Ev
ListBucketsRequest::~ListBucketsRequest() {}

class CreateBucketRequest {
public:
    virtual ~CreateBucketRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f15f0
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateBucketRequestD0Ev
CreateBucketRequest::~CreateBucketRequest() {}

class SetBucketAclRequest {
public:
    virtual ~SetBucketAclRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f164c
// SYMBOL: _ZN12AlibabaCloud3OSS19SetBucketAclRequestD0Ev
SetBucketAclRequest::~SetBucketAclRequest() {}

class SetBucketLoggingRequest {
public:
    virtual ~SetBucketLoggingRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f16bc
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketLoggingRequestD0Ev
SetBucketLoggingRequest::~SetBucketLoggingRequest() {}

class SetBucketWebsiteRequest {
public:
    virtual ~SetBucketWebsiteRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f172c
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketWebsiteRequestD0Ev
SetBucketWebsiteRequest::~SetBucketWebsiteRequest() {}

class SetBucketRefererRequest {
public:
    virtual ~SetBucketRefererRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1794
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketRefererRequestD0Ev
SetBucketRefererRequest::~SetBucketRefererRequest() {}

class SetBucketCorsRequest {
public:
    virtual ~SetBucketCorsRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f17fc
// SYMBOL: _ZN12AlibabaCloud3OSS20SetBucketCorsRequestD0Ev
SetBucketCorsRequest::~SetBucketCorsRequest() {}

class SetBucketStorageCapacityRequest {
public:
    virtual ~SetBucketStorageCapacityRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1858
// SYMBOL: _ZN12AlibabaCloud3OSS31SetBucketStorageCapacityRequestD0Ev
SetBucketStorageCapacityRequest::~SetBucketStorageCapacityRequest() {}

class DeleteBucketLoggingRequest {
public:
    virtual ~DeleteBucketLoggingRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f18b4
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteBucketLoggingRequestD0Ev
DeleteBucketLoggingRequest::~DeleteBucketLoggingRequest() {}

class DeleteBucketWebsiteRequest {
public:
    virtual ~DeleteBucketWebsiteRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1910
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteBucketWebsiteRequestD0Ev
DeleteBucketWebsiteRequest::~DeleteBucketWebsiteRequest() {}

class DeleteBucketLifecycleRequest {
public:
    virtual ~DeleteBucketLifecycleRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f196c
// SYMBOL: _ZN12AlibabaCloud3OSS28DeleteBucketLifecycleRequestD0Ev
DeleteBucketLifecycleRequest::~DeleteBucketLifecycleRequest() {}

class DeleteBucketCorsRequest {
public:
    virtual ~DeleteBucketCorsRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f19c8
// SYMBOL: _ZN12AlibabaCloud3OSS23DeleteBucketCorsRequestD0Ev
DeleteBucketCorsRequest::~DeleteBucketCorsRequest() {}

class GetBucketAclRequest {
public:
    virtual ~GetBucketAclRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1a24
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketAclRequestD0Ev
GetBucketAclRequest::~GetBucketAclRequest() {}

class GetBucketLocationRequest {
public:
    virtual ~GetBucketLocationRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1a80
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLocationRequestD0Ev
GetBucketLocationRequest::~GetBucketLocationRequest() {}

class GetBucketInfoRequest {
public:
    virtual ~GetBucketInfoRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1adc
// SYMBOL: _ZN12AlibabaCloud3OSS20GetBucketInfoRequestD0Ev
GetBucketInfoRequest::~GetBucketInfoRequest() {}

class GetBucketLoggingRequest {
public:
    virtual ~GetBucketLoggingRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1b38
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLoggingRequestD0Ev
GetBucketLoggingRequest::~GetBucketLoggingRequest() {}

class GetBucketWebsiteRequest {
public:
    virtual ~GetBucketWebsiteRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1b94
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketWebsiteRequestD0Ev
GetBucketWebsiteRequest::~GetBucketWebsiteRequest() {}

class GetBucketRefererRequest {
public:
    virtual ~GetBucketRefererRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1bf0
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketRefererRequestD0Ev
GetBucketRefererRequest::~GetBucketRefererRequest() {}

class GetBucketLifecycleRequest {
public:
    virtual ~GetBucketLifecycleRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1c4c
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketLifecycleRequestD0Ev
GetBucketLifecycleRequest::~GetBucketLifecycleRequest() {}

class GetBucketStatRequest {
public:
    virtual ~GetBucketStatRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1ca8
// SYMBOL: _ZN12AlibabaCloud3OSS20GetBucketStatRequestD0Ev
GetBucketStatRequest::~GetBucketStatRequest() {}

class GetBucketCorsRequest {
public:
    virtual ~GetBucketCorsRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1d04
// SYMBOL: _ZN12AlibabaCloud3OSS20GetBucketCorsRequestD0Ev
GetBucketCorsRequest::~GetBucketCorsRequest() {}

class GetBucketStorageCapacityRequest {
public:
    virtual ~GetBucketStorageCapacityRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1d60
// SYMBOL: _ZN12AlibabaCloud3OSS31GetBucketStorageCapacityRequestD0Ev
GetBucketStorageCapacityRequest::~GetBucketStorageCapacityRequest() {}

class GetObjectRequest {
public:
    virtual ~GetObjectRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1e04
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequestD0Ev
GetObjectRequest::~GetObjectRequest() {}

class DeleteObjectsRequest {
public:
    virtual ~DeleteObjectsRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1e74
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequestD0Ev
DeleteObjectsRequest::~DeleteObjectsRequest() {}

class DeleteObjectVersionsRequest {
public:
    virtual ~DeleteObjectVersionsRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1ee4
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequestD0Ev
DeleteObjectVersionsRequest::~DeleteObjectVersionsRequest() {}

class RestoreObjectRequest {
public:
    virtual ~RestoreObjectRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1f40
// SYMBOL: _ZN12AlibabaCloud3OSS20RestoreObjectRequestD0Ev
RestoreObjectRequest::~RestoreObjectRequest() {}

class GetObjectByUrlRequest {
public:
    virtual ~GetObjectByUrlRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f1fa8
// SYMBOL: _ZN12AlibabaCloud3OSS21GetObjectByUrlRequestD0Ev
GetObjectByUrlRequest::~GetObjectByUrlRequest() {}

class PutObjectByUrlRequest {
public:
    virtual ~PutObjectByUrlRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f2018
// SYMBOL: _ZN12AlibabaCloud3OSS21PutObjectByUrlRequestD0Ev
PutObjectByUrlRequest::~PutObjectByUrlRequest() {}

class UploadPartRequest {
public:
    virtual ~UploadPartRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f209c
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequestD0Ev
UploadPartRequest::~UploadPartRequest() {}

class UploadPartCopyRequest {
public:
    virtual ~UploadPartCopyRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f2140
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequestD0Ev
UploadPartCopyRequest::~UploadPartCopyRequest() {}

class CopyObjectRequest {
public:
    virtual ~CopyObjectRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f21bc
// SYMBOL: _ZN12AlibabaCloud3OSS17CopyObjectRequestD0Ev
CopyObjectRequest::~CopyObjectRequest() {}

class SimpleCredentialsProvider {
public:
    virtual ~SimpleCredentialsProvider();
};

// ADDRESS: FIRMWAREEXE 0x002f46c0
// SYMBOL: _ZN12AlibabaCloud3OSS25SimpleCredentialsProviderD0Ev
SimpleCredentialsProvider::~SimpleCredentialsProvider() {}

class CredentialsProvider {
public:
    virtual ~CredentialsProvider();
};

// ADDRESS: FIRMWAREEXE 0x002f47a4
// SYMBOL: _ZN12AlibabaCloud3OSS19CredentialsProviderD0Ev
CredentialsProvider::~CredentialsProvider() {}

class CurlHttpClient {
public:
    virtual ~CurlHttpClient();
};

// ADDRESS: FIRMWAREEXE 0x002f5388
// SYMBOL: _ZN12AlibabaCloud3OSS14CurlHttpClientD0Ev
CurlHttpClient::~CurlHttpClient() {}

class HttpRequest {
public:
    virtual ~HttpRequest();
};

// ADDRESS: FIRMWAREEXE 0x002f8610
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequestD0Ev
HttpRequest::~HttpRequest() {}

class HttpResponse {
public:
    virtual ~HttpResponse();
};

// ADDRESS: FIRMWAREEXE 0x002f8a38
// SYMBOL: _ZN12AlibabaCloud3OSS12HttpResponseD0Ev
HttpResponse::~HttpResponse() {}

class OssClientImpl {
public:
    virtual ~OssClientImpl();
};

// ADDRESS: FIRMWAREEXE 0x0030c5dc
// SYMBOL: _ZN12AlibabaCloud3OSS13OssClientImplD0Ev
OssClientImpl::~OssClientImpl() {}

class ServiceResult {
public:
    virtual ~ServiceResult();
};

// ADDRESS: FIRMWAREEXE 0x00315d5c
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResultD0Ev
ServiceResult::~ServiceResult() {}

class ListLiveChannelResult {
public:
    virtual ~ListLiveChannelResult();
};

// ADDRESS: FIRMWAREEXE 0x0031efec
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultD0Ev
ListLiveChannelResult::~ListLiveChannelResult() {}

class GetLiveChannelHistoryResult {
public:
    virtual ~GetLiveChannelHistoryResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f054
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultD0Ev
GetLiveChannelHistoryResult::~GetLiveChannelHistoryResult() {}

class GetLiveChannelInfoResult {
public:
    virtual ~GetLiveChannelInfoResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f0d0
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelInfoResultD0Ev
GetLiveChannelInfoResult::~GetLiveChannelInfoResult() {}

class GetLiveChannelStatResult {
public:
    virtual ~GetLiveChannelStatResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f154
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelStatResultD0Ev
GetLiveChannelStatResult::~GetLiveChannelStatResult() {}

class GetVodPlaylistResult {
public:
    virtual ~GetVodPlaylistResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f1bc
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultD0Ev
GetVodPlaylistResult::~GetVodPlaylistResult() {}

class PutLiveChannelResult {
public:
    virtual ~PutLiveChannelResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f22c
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultD0Ev
PutLiveChannelResult::~PutLiveChannelResult() {}

class ListPartsResult {
public:
    virtual ~ListPartsResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f2bc
// SYMBOL: _ZN12AlibabaCloud3OSS15ListPartsResultD0Ev
ListPartsResult::~ListPartsResult() {}

class ListMultipartUploadsResult {
public:
    virtual ~ListMultipartUploadsResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f368
// SYMBOL: _ZN12AlibabaCloud3OSS26ListMultipartUploadsResultD0Ev
ListMultipartUploadsResult::~ListMultipartUploadsResult() {}

class CompleteMultipartUploadResult {
public:
    virtual ~CompleteMultipartUploadResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f400
// SYMBOL: _ZN12AlibabaCloud3OSS29CompleteMultipartUploadResultD0Ev
CompleteMultipartUploadResult::~CompleteMultipartUploadResult() {}

class InitiateMultipartUploadResult {
public:
    virtual ~InitiateMultipartUploadResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f484
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultD0Ev
InitiateMultipartUploadResult::~InitiateMultipartUploadResult() {}

class DeleteObjectTaggingResult {
public:
    virtual ~DeleteObjectTaggingResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f4e0
// SYMBOL: _ZN12AlibabaCloud3OSS25DeleteObjectTaggingResultD0Ev
DeleteObjectTaggingResult::~DeleteObjectTaggingResult() {}

class GetObjectTaggingResult {
public:
    virtual ~GetObjectTaggingResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f548
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultD0Ev
GetObjectTaggingResult::~GetObjectTaggingResult() {}

class SetObjectTaggingResult {
public:
    virtual ~SetObjectTaggingResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f5a4
// SYMBOL: _ZN12AlibabaCloud3OSS22SetObjectTaggingResultD0Ev
SetObjectTaggingResult::~SetObjectTaggingResult() {}

class CreateSelectObjectMetaResult {
public:
    virtual ~CreateSelectObjectMetaResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f620
// SYMBOL: _ZN12AlibabaCloud3OSS28CreateSelectObjectMetaResultD0Ev
CreateSelectObjectMetaResult::~CreateSelectObjectMetaResult() {}

class SetObjectAclResult {
public:
    virtual ~SetObjectAclResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f67c
// SYMBOL: _ZN12AlibabaCloud3OSS18SetObjectAclResultD0Ev
SetObjectAclResult::~SetObjectAclResult() {}

class CreateSymlinkResult {
public:
    virtual ~CreateSymlinkResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f6e4
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultD0Ev
CreateSymlinkResult::~CreateSymlinkResult() {}

class RestoreObjectResult {
public:
    virtual ~RestoreObjectResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f740
// SYMBOL: _ZN12AlibabaCloud3OSS19RestoreObjectResultD0Ev
RestoreObjectResult::~RestoreObjectResult() {}

class GetSymlinkResult {
public:
    virtual ~GetSymlinkResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f7b0
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultD0Ev
GetSymlinkResult::~GetSymlinkResult() {}

class CopyObjectResult {
public:
    virtual ~CopyObjectResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f82c
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultD0Ev
CopyObjectResult::~CopyObjectResult() {}

class AppendObjectResult {
public:
    virtual ~AppendObjectResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f888
// SYMBOL: _ZN12AlibabaCloud3OSS18AppendObjectResultD0Ev
AppendObjectResult::~AppendObjectResult() {}

class GetObjectAclResult {
public:
    virtual ~GetObjectAclResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f8f0
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultD0Ev
GetObjectAclResult::~GetObjectAclResult() {}

class DeleteObjectVersionsResult {
public:
    virtual ~DeleteObjectVersionsResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f958
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultD0Ev
DeleteObjectVersionsResult::~DeleteObjectVersionsResult() {}

class DeleteObjectsResult {
public:
    virtual ~DeleteObjectsResult();
};

// ADDRESS: FIRMWAREEXE 0x0031f9c0
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultD0Ev
DeleteObjectsResult::~DeleteObjectsResult() {}

class ListObjectVersionsResult {
public:
    virtual ~ListObjectVersionsResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fa8c
// SYMBOL: _ZN12AlibabaCloud3OSS24ListObjectVersionsResultD0Ev
ListObjectVersionsResult::~ListObjectVersionsResult() {}

class ListObjectsV2Result {
public:
    virtual ~ListObjectsV2Result();
};

// ADDRESS: FIRMWAREEXE 0x0031fb44
// SYMBOL: _ZN12AlibabaCloud3OSS19ListObjectsV2ResultD0Ev
ListObjectsV2Result::~ListObjectsV2Result() {}

class GetBucketWormResult {
public:
    virtual ~GetBucketWormResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fbc0
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultD0Ev
GetBucketWormResult::~GetBucketWormResult() {}

class InitiateBucketWormResult {
public:
    virtual ~InitiateBucketWormResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fc28
// SYMBOL: _ZN12AlibabaCloud3OSS24InitiateBucketWormResultD0Ev
InitiateBucketWormResult::~InitiateBucketWormResult() {}

class ListBucketInventoryConfigurationsResult {
public:
    virtual ~ListBucketInventoryConfigurationsResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fc98
// SYMBOL: _ZN12AlibabaCloud3OSS39ListBucketInventoryConfigurationsResultD0Ev
ListBucketInventoryConfigurationsResult::~ListBucketInventoryConfigurationsResult() {}

class GetBucketInventoryConfigurationResult {
public:
    virtual ~GetBucketInventoryConfigurationResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fd00
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultD0Ev
GetBucketInventoryConfigurationResult::~GetBucketInventoryConfigurationResult() {}

class GetBucketVersioningResult {
public:
    virtual ~GetBucketVersioningResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fd5c
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultD0Ev
GetBucketVersioningResult::~GetBucketVersioningResult() {}

class GetUserQosInfoResult {
public:
    virtual ~GetUserQosInfoResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fdc4
// SYMBOL: _ZN12AlibabaCloud3OSS20GetUserQosInfoResultD0Ev
GetUserQosInfoResult::~GetUserQosInfoResult() {}

class GetBucketQosInfoResult {
public:
    virtual ~GetBucketQosInfoResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fe20
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketQosInfoResultD0Ev
GetBucketQosInfoResult::~GetBucketQosInfoResult() {}

class GetBucketTaggingResult {
public:
    virtual ~GetBucketTaggingResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fe88
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultD0Ev
GetBucketTaggingResult::~GetBucketTaggingResult() {}

class GetBucketEncryptionResult {
public:
    virtual ~GetBucketEncryptionResult();
};

// ADDRESS: FIRMWAREEXE 0x0031fef0
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultD0Ev
GetBucketEncryptionResult::~GetBucketEncryptionResult() {}

class GetBucketPaymentResult {
public:
    virtual ~GetBucketPaymentResult();
};

// ADDRESS: FIRMWAREEXE 0x0031ff4c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultD0Ev
GetBucketPaymentResult::~GetBucketPaymentResult() {}

class GetBucketPolicyResult {
public:
    virtual ~GetBucketPolicyResult();
};

// ADDRESS: FIRMWAREEXE 0x0031ffb4
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultD0Ev
GetBucketPolicyResult::~GetBucketPolicyResult() {}

class GetBucketStorageCapacityResult {
public:
    virtual ~GetBucketStorageCapacityResult();
};

// ADDRESS: FIRMWAREEXE 0x00320010
// SYMBOL: _ZN12AlibabaCloud3OSS30GetBucketStorageCapacityResultD0Ev
GetBucketStorageCapacityResult::~GetBucketStorageCapacityResult() {}

class GetBucketCorsResult {
public:
    virtual ~GetBucketCorsResult();
};

// ADDRESS: FIRMWAREEXE 0x00320078
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultD0Ev
GetBucketCorsResult::~GetBucketCorsResult() {}

class GetBucketStatResult {
public:
    virtual ~GetBucketStatResult();
};

// ADDRESS: FIRMWAREEXE 0x003200d4
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketStatResultD0Ev
GetBucketStatResult::~GetBucketStatResult() {}

class GetBucketLifecycleResult {
public:
    virtual ~GetBucketLifecycleResult();
};

// ADDRESS: FIRMWAREEXE 0x0032013c
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultD0Ev
GetBucketLifecycleResult::~GetBucketLifecycleResult() {}

class GetBucketRefererResult {
public:
    virtual ~GetBucketRefererResult();
};

// ADDRESS: FIRMWAREEXE 0x003201a4
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultD0Ev
GetBucketRefererResult::~GetBucketRefererResult() {}

class GetBucketWebsiteResult {
public:
    virtual ~GetBucketWebsiteResult();
};

// ADDRESS: FIRMWAREEXE 0x00320214
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultD0Ev
GetBucketWebsiteResult::~GetBucketWebsiteResult() {}

class GetBucketLoggingResult {
public:
    virtual ~GetBucketLoggingResult();
};

// ADDRESS: FIRMWAREEXE 0x00320284
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultD0Ev
GetBucketLoggingResult::~GetBucketLoggingResult() {}

class GetBucketInfoResult {
public:
    virtual ~GetBucketInfoResult();
};

// ADDRESS: FIRMWAREEXE 0x00320330
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketInfoResultD0Ev
GetBucketInfoResult::~GetBucketInfoResult() {}

class GetBucketLocationResult {
public:
    virtual ~GetBucketLocationResult();
};

// ADDRESS: FIRMWAREEXE 0x00320398
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultD0Ev
GetBucketLocationResult::~GetBucketLocationResult() {}

class ListBucketsResult {
public:
    virtual ~ListBucketsResult();
};

// ADDRESS: FIRMWAREEXE 0x0032041c
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultD0Ev
ListBucketsResult::~ListBucketsResult() {}

class VoidResult {
public:
    virtual ~VoidResult();
};

// ADDRESS: FIRMWAREEXE 0x00320478
// SYMBOL: _ZN12AlibabaCloud3OSS10VoidResultD0Ev
VoidResult::~VoidResult() {}

class DownloadObjectRequest {
public:
    virtual ~DownloadObjectRequest();
};

// ADDRESS: FIRMWAREEXE 0x00320538
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequestD0Ev
DownloadObjectRequest::~DownloadObjectRequest() {}

class MultiCopyObjectRequest {
public:
    virtual ~MultiCopyObjectRequest();
};

// ADDRESS: FIRMWAREEXE 0x003205bc
// SYMBOL: _ZN12AlibabaCloud3OSS22MultiCopyObjectRequestD0Ev
MultiCopyObjectRequest::~MultiCopyObjectRequest() {}

class CompleteMultipartUploadRequest {
public:
    virtual ~CompleteMultipartUploadRequest();
};

// ADDRESS: FIRMWAREEXE 0x00328948
// SYMBOL: _ZN12AlibabaCloud3OSS30CompleteMultipartUploadRequestD0Ev
CompleteMultipartUploadRequest::~CompleteMultipartUploadRequest() {}

class InitiateMultipartUploadRequest {
public:
    virtual ~InitiateMultipartUploadRequest();
};

// ADDRESS: FIRMWAREEXE 0x003289b8
// SYMBOL: _ZN12AlibabaCloud3OSS30InitiateMultipartUploadRequestD0Ev
InitiateMultipartUploadRequest::~InitiateMultipartUploadRequest() {}

class ListPartsRequest {
public:
    virtual ~ListPartsRequest();
};

// ADDRESS: FIRMWAREEXE 0x00328a28
// SYMBOL: _ZN12AlibabaCloud3OSS16ListPartsRequestD0Ev
ListPartsRequest::~ListPartsRequest() {}

class HmacSha1Signer {
public:
    virtual ~HmacSha1Signer();
};

// ADDRESS: FIRMWAREEXE 0x0034fff0
// SYMBOL: _ZN12AlibabaCloud3OSS14HmacSha1SignerD0Ev
HmacSha1Signer::~HmacSha1Signer() {}

class Signer {
public:
    virtual ~Signer();
};

// ADDRESS: FIRMWAREEXE 0x0035016c
// SYMBOL: _ZN12AlibabaCloud3OSS6SignerD0Ev
Signer::~Signer() {}

class Client {
public:
    virtual ~Client();
};

// ADDRESS: FIRMWAREEXE 0x00350428
// SYMBOL: _ZN12AlibabaCloud3OSS6ClientD0Ev
Client::~Client() {}

class HttpClient {
public:
    virtual ~HttpClient();
};

// ADDRESS: FIRMWAREEXE 0x0035201c
// SYMBOL: _ZN12AlibabaCloud3OSS10HttpClientD0Ev
HttpClient::~HttpClient() {}

class HttpMessage {
public:
    virtual ~HttpMessage();
};

// ADDRESS: FIRMWAREEXE 0x00352aec
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessageD0Ev
HttpMessage::~HttpMessage() {}

class ThreadExecutor {
public:
    virtual ~ThreadExecutor();
};

// ADDRESS: FIRMWAREEXE 0x00352f64
// SYMBOL: _ZN12AlibabaCloud3OSS14ThreadExecutorD0Ev
ThreadExecutor::~ThreadExecutor() {}

class Executor {
public:
    virtual ~Executor();
};

// ADDRESS: FIRMWAREEXE 0x00355648
// SYMBOL: _ZN12AlibabaCloud3OSS8ExecutorD0Ev
Executor::~Executor() {}

class SelectObjectRequest {
public:
    virtual ~SelectObjectRequest();
};

// ADDRESS: FIRMWAREEXE 0x003680ec
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequestD0Ev
SelectObjectRequest::~SelectObjectRequest() {}

class OutputFormat {
public:
    virtual ~OutputFormat();
};

// ADDRESS: FIRMWAREEXE 0x0036abd4
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormatD0Ev
OutputFormat::~OutputFormat() {}

class JSONOutputFormat {
public:
    virtual ~JSONOutputFormat();
};

// ADDRESS: FIRMWAREEXE 0x0036ac3c
// SYMBOL: _ZN12AlibabaCloud3OSS16JSONOutputFormatD0Ev
JSONOutputFormat::~JSONOutputFormat() {}

class CSVOutputFormat {
public:
    virtual ~CSVOutputFormat();
};

// ADDRESS: FIRMWAREEXE 0x0036acac
// SYMBOL: _ZN12AlibabaCloud3OSS15CSVOutputFormatD0Ev
CSVOutputFormat::~CSVOutputFormat() {}

class GenerateRTMPSignedUrlRequest {
public:
    virtual ~GenerateRTMPSignedUrlRequest();
};

// ADDRESS: FIRMWAREEXE 0x00371a60
// SYMBOL: _ZN12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequestD0Ev
GenerateRTMPSignedUrlRequest::~GenerateRTMPSignedUrlRequest() {}

} // namespace OSS
} // namespace AlibabaCloud

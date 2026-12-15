#include <stdint.h>
#include <stddef.h>

// LIBRARY aliyun-oss-cpp-sdk (master, pinned third_party/aliyun-oss-cpp-sdk):
// every row bound to this file in rebrew-functions.toml is
// kind="LIBRARY" (note "aliyun-oss-cpp-sdk (master)"), 116 RELOC D0
// bodies. Third-party LIBRARY code, not first-party FUNCTION; keep
// separate from first-party -O2 app TUs (cf. lib_batch7_jsoncpp.cpp).
// TU layout: AlibabaCloud::OSS deleting destructors (D0) in strict
// .symtab VA order (0x002d6898..0x00371a60; VA is the primary key --
// file order is not alphabetical, e.g. the ServiceRequest cluster
// follows RetryStrategy by VA, not by name).
// Flags: -O0 -std=gnu++11 -fno-exceptions (library TU; do not merge with -O2 Qt TUs).
// No ADDRESS anchors here: anchor-derived names are unqualified (RetryStrategy::~RetryStrategy)
// while toml names are AlibabaCloud::OSS::...::~..., so every record was binding-skipped.
// VAs/symbols live in rebrew-functions.toml (cf. lib_batch8_oss_outcome.cpp).
// Vtable evidence (firmwareExe .symtab, .data.rel.ro sec22 unless noted):
// every class here has ONLY the virtual destructor declared in this TU,
// so the emitted vtable is truncated vs stock (16B here vs 16..44B stock:
// e.g. UploadPartCopyResult/GetObjectResult 16B, OssRequest/OssBucketRequest
// 44B/9 slots). Verified D0 slot: slot0=D1/D2, slot1=D0 in every CONCRETE
// stock _ZTV* (checked OssRequest @0x69c738 44B: slot1 == ...OssRequestD0Ev).
// Exception: 8 abstract classes have a PURE-VIRTUAL destructor in stock
// (null D1/D0 slots, 8B __class_type_info vs 12B si_class, D0 bodies still
// emitted out-of-line): RetryStrategy (_ZTV @0x69c5a0 24B, _ZTI @0x69c5c4),
// ServiceRequest (_ZTI @0x3c02bc .rodata - its _ZTV is in .rodata sec15
// @0x3c0478 28B with null slots, D1 @0x2d7be1 84B/D0 @0x2d7c35 30B),
// CredentialsProvider (_ZTV @0x69cd88 20B), Signer (_ZTV @0x69e188 20B),
// Client (_ZTV @0x69e1c8 24B), HttpClient (_ZTV @0x69e200 20B),
// Executor (_ZTV @0x69e280 20B) and OutputFormat (_ZTV @0x69e490 28B,
// D1 @0x36aba1 52B/D0 @0x36abd5 30B). Declaring those `= 0` below keeps
// this TU's truncated _ZTV null-slotted like stock (stock primary slots
// are null/`__cxa_pure_virtual` @0x314dc except OutputFormat slot0=D1);
// the out-of-line
// `X::~X() {}` definitions below still emit their D1/D0 bodies for rebrew.
// rebrew compares only the 30B D0 bodies (RELOC), not the vtables, and
// full virtual sets live in the oss_* TUs. Do not add virtuals here.
// TU boundary (consolidation review): single-flag -O0 LIBRARY TU,
// 116 rows, VA-ordered; keep separate from -O2 first-party TUs.
// Do not merge into lib_batch8_oss_sdk.cpp/lib_batch8_oss_outcome.cpp
// without a toml rebind: `source rehome` truncates qualified C++
// names to the short form (see ff_batch7_app.cpp header).

namespace AlibabaCloud {
namespace OSS {

class RetryStrategy {
public:
    virtual ~RetryStrategy() = 0;
};

RetryStrategy::~RetryStrategy() {}

class ServiceRequest {
public:
    virtual ~ServiceRequest() = 0;
};

ServiceRequest::~ServiceRequest() {}

class OssRequest {
public:
    virtual ~OssRequest();
};

OssRequest::~OssRequest() {}

class OssBucketRequest {
public:
    virtual ~OssBucketRequest();
};

OssBucketRequest::~OssBucketRequest() {}

class LiveChannelRequest {
public:
    virtual ~LiveChannelRequest();
};

LiveChannelRequest::~LiveChannelRequest() {}

class OssResumableBaseRequest {
public:
    virtual ~OssResumableBaseRequest();
};

OssResumableBaseRequest::~OssResumableBaseRequest() {}

class OssClient {
public:
    virtual ~OssClient();
};

OssClient::~OssClient() {}

class UploadPartCopyResult {
public:
    virtual ~UploadPartCopyResult();
};

UploadPartCopyResult::~UploadPartCopyResult() {}

class HeadObjectRequest {
public:
    virtual ~HeadObjectRequest();
};

HeadObjectRequest::~HeadObjectRequest() {}

class GetObjectResult {
public:
    virtual ~GetObjectResult();
};

GetObjectResult::~GetObjectResult() {}

class ListObjectVersionsRequest {
public:
    virtual ~ListObjectVersionsRequest();
};

ListObjectVersionsRequest::~ListObjectVersionsRequest() {}

class GetBucketAclResult {
public:
    virtual ~GetBucketAclResult();
};

GetBucketAclResult::~GetBucketAclResult() {}

class DeleteBucketRequest {
public:
    virtual ~DeleteBucketRequest();
};

DeleteBucketRequest::~DeleteBucketRequest() {}

class GetObjectMetaRequest {
public:
    virtual ~GetObjectMetaRequest();
};

GetObjectMetaRequest::~GetObjectMetaRequest() {}

class ListBucketsRequest {
public:
    virtual ~ListBucketsRequest();
};

ListBucketsRequest::~ListBucketsRequest() {}

class CreateBucketRequest {
public:
    virtual ~CreateBucketRequest();
};

CreateBucketRequest::~CreateBucketRequest() {}

class SetBucketAclRequest {
public:
    virtual ~SetBucketAclRequest();
};

SetBucketAclRequest::~SetBucketAclRequest() {}

class SetBucketLoggingRequest {
public:
    virtual ~SetBucketLoggingRequest();
};

SetBucketLoggingRequest::~SetBucketLoggingRequest() {}

class SetBucketWebsiteRequest {
public:
    virtual ~SetBucketWebsiteRequest();
};

SetBucketWebsiteRequest::~SetBucketWebsiteRequest() {}

class SetBucketRefererRequest {
public:
    virtual ~SetBucketRefererRequest();
};

SetBucketRefererRequest::~SetBucketRefererRequest() {}

class SetBucketCorsRequest {
public:
    virtual ~SetBucketCorsRequest();
};

SetBucketCorsRequest::~SetBucketCorsRequest() {}

class SetBucketStorageCapacityRequest {
public:
    virtual ~SetBucketStorageCapacityRequest();
};

SetBucketStorageCapacityRequest::~SetBucketStorageCapacityRequest() {}

class DeleteBucketLoggingRequest {
public:
    virtual ~DeleteBucketLoggingRequest();
};

DeleteBucketLoggingRequest::~DeleteBucketLoggingRequest() {}

class DeleteBucketWebsiteRequest {
public:
    virtual ~DeleteBucketWebsiteRequest();
};

DeleteBucketWebsiteRequest::~DeleteBucketWebsiteRequest() {}

class DeleteBucketLifecycleRequest {
public:
    virtual ~DeleteBucketLifecycleRequest();
};

DeleteBucketLifecycleRequest::~DeleteBucketLifecycleRequest() {}

class DeleteBucketCorsRequest {
public:
    virtual ~DeleteBucketCorsRequest();
};

DeleteBucketCorsRequest::~DeleteBucketCorsRequest() {}

class GetBucketAclRequest {
public:
    virtual ~GetBucketAclRequest();
};

GetBucketAclRequest::~GetBucketAclRequest() {}

class GetBucketLocationRequest {
public:
    virtual ~GetBucketLocationRequest();
};

GetBucketLocationRequest::~GetBucketLocationRequest() {}

class GetBucketInfoRequest {
public:
    virtual ~GetBucketInfoRequest();
};

GetBucketInfoRequest::~GetBucketInfoRequest() {}

class GetBucketLoggingRequest {
public:
    virtual ~GetBucketLoggingRequest();
};

GetBucketLoggingRequest::~GetBucketLoggingRequest() {}

class GetBucketWebsiteRequest {
public:
    virtual ~GetBucketWebsiteRequest();
};

GetBucketWebsiteRequest::~GetBucketWebsiteRequest() {}

class GetBucketRefererRequest {
public:
    virtual ~GetBucketRefererRequest();
};

GetBucketRefererRequest::~GetBucketRefererRequest() {}

class GetBucketLifecycleRequest {
public:
    virtual ~GetBucketLifecycleRequest();
};

GetBucketLifecycleRequest::~GetBucketLifecycleRequest() {}

class GetBucketStatRequest {
public:
    virtual ~GetBucketStatRequest();
};

GetBucketStatRequest::~GetBucketStatRequest() {}

class GetBucketCorsRequest {
public:
    virtual ~GetBucketCorsRequest();
};

GetBucketCorsRequest::~GetBucketCorsRequest() {}

class GetBucketStorageCapacityRequest {
public:
    virtual ~GetBucketStorageCapacityRequest();
};

GetBucketStorageCapacityRequest::~GetBucketStorageCapacityRequest() {}

class GetObjectRequest {
public:
    virtual ~GetObjectRequest();
};

GetObjectRequest::~GetObjectRequest() {}

class DeleteObjectsRequest {
public:
    virtual ~DeleteObjectsRequest();
};

DeleteObjectsRequest::~DeleteObjectsRequest() {}

class DeleteObjectVersionsRequest {
public:
    virtual ~DeleteObjectVersionsRequest();
};

DeleteObjectVersionsRequest::~DeleteObjectVersionsRequest() {}

class RestoreObjectRequest {
public:
    virtual ~RestoreObjectRequest();
};

RestoreObjectRequest::~RestoreObjectRequest() {}

class GetObjectByUrlRequest {
public:
    virtual ~GetObjectByUrlRequest();
};

GetObjectByUrlRequest::~GetObjectByUrlRequest() {}

class PutObjectByUrlRequest {
public:
    virtual ~PutObjectByUrlRequest();
};

PutObjectByUrlRequest::~PutObjectByUrlRequest() {}

class UploadPartRequest {
public:
    virtual ~UploadPartRequest();
};

UploadPartRequest::~UploadPartRequest() {}

class UploadPartCopyRequest {
public:
    virtual ~UploadPartCopyRequest();
};

UploadPartCopyRequest::~UploadPartCopyRequest() {}

class CopyObjectRequest {
public:
    virtual ~CopyObjectRequest();
};

CopyObjectRequest::~CopyObjectRequest() {}

class SimpleCredentialsProvider {
public:
    virtual ~SimpleCredentialsProvider();
};

SimpleCredentialsProvider::~SimpleCredentialsProvider() {}

class CredentialsProvider {
public:
    virtual ~CredentialsProvider() = 0;
};

CredentialsProvider::~CredentialsProvider() {}

class CurlHttpClient {
public:
    virtual ~CurlHttpClient();
};

CurlHttpClient::~CurlHttpClient() {}

class HttpRequest {
public:
    virtual ~HttpRequest();
};

HttpRequest::~HttpRequest() {}

class HttpResponse {
public:
    virtual ~HttpResponse();
};

HttpResponse::~HttpResponse() {}

class OssClientImpl {
public:
    virtual ~OssClientImpl();
};

OssClientImpl::~OssClientImpl() {}

class ServiceResult {
public:
    virtual ~ServiceResult();
};

ServiceResult::~ServiceResult() {}

class ListLiveChannelResult {
public:
    virtual ~ListLiveChannelResult();
};

ListLiveChannelResult::~ListLiveChannelResult() {}

class GetLiveChannelHistoryResult {
public:
    virtual ~GetLiveChannelHistoryResult();
};

GetLiveChannelHistoryResult::~GetLiveChannelHistoryResult() {}

class GetLiveChannelInfoResult {
public:
    virtual ~GetLiveChannelInfoResult();
};

GetLiveChannelInfoResult::~GetLiveChannelInfoResult() {}

class GetLiveChannelStatResult {
public:
    virtual ~GetLiveChannelStatResult();
};

GetLiveChannelStatResult::~GetLiveChannelStatResult() {}

class GetVodPlaylistResult {
public:
    virtual ~GetVodPlaylistResult();
};

GetVodPlaylistResult::~GetVodPlaylistResult() {}

class PutLiveChannelResult {
public:
    virtual ~PutLiveChannelResult();
};

PutLiveChannelResult::~PutLiveChannelResult() {}

class ListPartsResult {
public:
    virtual ~ListPartsResult();
};

ListPartsResult::~ListPartsResult() {}

class ListMultipartUploadsResult {
public:
    virtual ~ListMultipartUploadsResult();
};

ListMultipartUploadsResult::~ListMultipartUploadsResult() {}

class CompleteMultipartUploadResult {
public:
    virtual ~CompleteMultipartUploadResult();
};

CompleteMultipartUploadResult::~CompleteMultipartUploadResult() {}

class InitiateMultipartUploadResult {
public:
    virtual ~InitiateMultipartUploadResult();
};

InitiateMultipartUploadResult::~InitiateMultipartUploadResult() {}

class DeleteObjectTaggingResult {
public:
    virtual ~DeleteObjectTaggingResult();
};

DeleteObjectTaggingResult::~DeleteObjectTaggingResult() {}

class GetObjectTaggingResult {
public:
    virtual ~GetObjectTaggingResult();
};

GetObjectTaggingResult::~GetObjectTaggingResult() {}

class SetObjectTaggingResult {
public:
    virtual ~SetObjectTaggingResult();
};

SetObjectTaggingResult::~SetObjectTaggingResult() {}

class CreateSelectObjectMetaResult {
public:
    virtual ~CreateSelectObjectMetaResult();
};

CreateSelectObjectMetaResult::~CreateSelectObjectMetaResult() {}

class SetObjectAclResult {
public:
    virtual ~SetObjectAclResult();
};

SetObjectAclResult::~SetObjectAclResult() {}

class CreateSymlinkResult {
public:
    virtual ~CreateSymlinkResult();
};

CreateSymlinkResult::~CreateSymlinkResult() {}

class RestoreObjectResult {
public:
    virtual ~RestoreObjectResult();
};

RestoreObjectResult::~RestoreObjectResult() {}

class GetSymlinkResult {
public:
    virtual ~GetSymlinkResult();
};

GetSymlinkResult::~GetSymlinkResult() {}

class CopyObjectResult {
public:
    virtual ~CopyObjectResult();
};

CopyObjectResult::~CopyObjectResult() {}

class AppendObjectResult {
public:
    virtual ~AppendObjectResult();
};

AppendObjectResult::~AppendObjectResult() {}

class GetObjectAclResult {
public:
    virtual ~GetObjectAclResult();
};

GetObjectAclResult::~GetObjectAclResult() {}

class DeleteObjectVersionsResult {
public:
    virtual ~DeleteObjectVersionsResult();
};

DeleteObjectVersionsResult::~DeleteObjectVersionsResult() {}

class DeleteObjectsResult {
public:
    virtual ~DeleteObjectsResult();
};

DeleteObjectsResult::~DeleteObjectsResult() {}

class ListObjectVersionsResult {
public:
    virtual ~ListObjectVersionsResult();
};

ListObjectVersionsResult::~ListObjectVersionsResult() {}

class ListObjectsV2Result {
public:
    virtual ~ListObjectsV2Result();
};

ListObjectsV2Result::~ListObjectsV2Result() {}

class GetBucketWormResult {
public:
    virtual ~GetBucketWormResult();
};

GetBucketWormResult::~GetBucketWormResult() {}

class InitiateBucketWormResult {
public:
    virtual ~InitiateBucketWormResult();
};

InitiateBucketWormResult::~InitiateBucketWormResult() {}

class ListBucketInventoryConfigurationsResult {
public:
    virtual ~ListBucketInventoryConfigurationsResult();
};

ListBucketInventoryConfigurationsResult::~ListBucketInventoryConfigurationsResult() {}

class GetBucketInventoryConfigurationResult {
public:
    virtual ~GetBucketInventoryConfigurationResult();
};

GetBucketInventoryConfigurationResult::~GetBucketInventoryConfigurationResult() {}

class GetBucketVersioningResult {
public:
    virtual ~GetBucketVersioningResult();
};

GetBucketVersioningResult::~GetBucketVersioningResult() {}

class GetUserQosInfoResult {
public:
    virtual ~GetUserQosInfoResult();
};

GetUserQosInfoResult::~GetUserQosInfoResult() {}

class GetBucketQosInfoResult {
public:
    virtual ~GetBucketQosInfoResult();
};

GetBucketQosInfoResult::~GetBucketQosInfoResult() {}

class GetBucketTaggingResult {
public:
    virtual ~GetBucketTaggingResult();
};

GetBucketTaggingResult::~GetBucketTaggingResult() {}

class GetBucketEncryptionResult {
public:
    virtual ~GetBucketEncryptionResult();
};

GetBucketEncryptionResult::~GetBucketEncryptionResult() {}

class GetBucketPaymentResult {
public:
    virtual ~GetBucketPaymentResult();
};

GetBucketPaymentResult::~GetBucketPaymentResult() {}

class GetBucketPolicyResult {
public:
    virtual ~GetBucketPolicyResult();
};

GetBucketPolicyResult::~GetBucketPolicyResult() {}

class GetBucketStorageCapacityResult {
public:
    virtual ~GetBucketStorageCapacityResult();
};

GetBucketStorageCapacityResult::~GetBucketStorageCapacityResult() {}

class GetBucketCorsResult {
public:
    virtual ~GetBucketCorsResult();
};

GetBucketCorsResult::~GetBucketCorsResult() {}

class GetBucketStatResult {
public:
    virtual ~GetBucketStatResult();
};

GetBucketStatResult::~GetBucketStatResult() {}

class GetBucketLifecycleResult {
public:
    virtual ~GetBucketLifecycleResult();
};

GetBucketLifecycleResult::~GetBucketLifecycleResult() {}

class GetBucketRefererResult {
public:
    virtual ~GetBucketRefererResult();
};

GetBucketRefererResult::~GetBucketRefererResult() {}

class GetBucketWebsiteResult {
public:
    virtual ~GetBucketWebsiteResult();
};

GetBucketWebsiteResult::~GetBucketWebsiteResult() {}

class GetBucketLoggingResult {
public:
    virtual ~GetBucketLoggingResult();
};

GetBucketLoggingResult::~GetBucketLoggingResult() {}

class GetBucketInfoResult {
public:
    virtual ~GetBucketInfoResult();
};

GetBucketInfoResult::~GetBucketInfoResult() {}

class GetBucketLocationResult {
public:
    virtual ~GetBucketLocationResult();
};

GetBucketLocationResult::~GetBucketLocationResult() {}

class ListBucketsResult {
public:
    virtual ~ListBucketsResult();
};

ListBucketsResult::~ListBucketsResult() {}

class VoidResult {
public:
    virtual ~VoidResult();
};

VoidResult::~VoidResult() {}

class DownloadObjectRequest {
public:
    virtual ~DownloadObjectRequest();
};

DownloadObjectRequest::~DownloadObjectRequest() {}

class MultiCopyObjectRequest {
public:
    virtual ~MultiCopyObjectRequest();
};

MultiCopyObjectRequest::~MultiCopyObjectRequest() {}

class CompleteMultipartUploadRequest {
public:
    virtual ~CompleteMultipartUploadRequest();
};

CompleteMultipartUploadRequest::~CompleteMultipartUploadRequest() {}

class InitiateMultipartUploadRequest {
public:
    virtual ~InitiateMultipartUploadRequest();
};

InitiateMultipartUploadRequest::~InitiateMultipartUploadRequest() {}

class ListPartsRequest {
public:
    virtual ~ListPartsRequest();
};

ListPartsRequest::~ListPartsRequest() {}

class HmacSha1Signer {
public:
    virtual ~HmacSha1Signer();
};

HmacSha1Signer::~HmacSha1Signer() {}

class Signer {
public:
    virtual ~Signer() = 0;
};

Signer::~Signer() {}

class Client {
public:
    virtual ~Client() = 0;
};

Client::~Client() {}

class HttpClient {
public:
    virtual ~HttpClient() = 0;
};

HttpClient::~HttpClient() {}

class HttpMessage {
public:
    virtual ~HttpMessage();
};

HttpMessage::~HttpMessage() {}

class ThreadExecutor {
public:
    virtual ~ThreadExecutor();
};

ThreadExecutor::~ThreadExecutor() {}

class Executor {
public:
    virtual ~Executor() = 0;
};

Executor::~Executor() {}

class SelectObjectRequest {
public:
    virtual ~SelectObjectRequest();
};

SelectObjectRequest::~SelectObjectRequest() {}

class OutputFormat {
public:
    virtual ~OutputFormat() = 0;
};

OutputFormat::~OutputFormat() {}

class JSONOutputFormat {
public:
    virtual ~JSONOutputFormat();
};

JSONOutputFormat::~JSONOutputFormat() {}

class CSVOutputFormat {
public:
    virtual ~CSVOutputFormat();
};

CSVOutputFormat::~CSVOutputFormat() {}

class GenerateRTMPSignedUrlRequest {
public:
    virtual ~GenerateRTMPSignedUrlRequest();
};

GenerateRTMPSignedUrlRequest::~GenerateRTMPSignedUrlRequest() {}

} // namespace OSS
} // namespace AlibabaCloud

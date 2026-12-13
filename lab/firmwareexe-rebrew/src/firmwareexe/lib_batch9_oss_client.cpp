#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <memory>
#include <iostream>

namespace AlibabaCloud {
namespace OSS {

enum StorageClass { StorageClass_Default = 0 };
enum CannedAccessControlList { CannedAccessControlList_Default = 0 };
namespace Http { enum Method { Method_Default = 0 }; }
class ObjectMetaData;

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
class CreateBucketRequest {
public:
    CreateBucketRequest(std::string const&, StorageClass);
    CreateBucketRequest(std::string const&, StorageClass, CannedAccessControlList);
    ~CreateBucketRequest();
private:
    uint32_t pad_[17];
};
class CreateSelectObjectMetaRequest;
class CreateSymlinkRequest;
class DeleteBucketCorsRequest {
public:
    DeleteBucketCorsRequest(std::string const&);
    ~DeleteBucketCorsRequest();
private:
    uint32_t pad_[14];
};
class DeleteBucketEncryptionRequest;
class DeleteBucketInventoryConfigurationRequest;
class DeleteBucketLifecycleRequest {
public:
    DeleteBucketLifecycleRequest(std::string const&);
    ~DeleteBucketLifecycleRequest();
private:
    uint32_t pad_[14];
};
class DeleteBucketLoggingRequest {
public:
    DeleteBucketLoggingRequest(std::string const&);
    ~DeleteBucketLoggingRequest();
private:
    uint32_t pad_[14];
};
class DeleteBucketPolicyRequest;
class DeleteBucketQosInfoRequest;
class DeleteBucketRequest {
public:
    DeleteBucketRequest(std::string const&);
    ~DeleteBucketRequest();
private:
    uint32_t pad_[14];
};
class DeleteBucketTaggingRequest;
class DeleteBucketWebsiteRequest {
public:
    DeleteBucketWebsiteRequest(std::string const&);
    ~DeleteBucketWebsiteRequest();
private:
    uint32_t pad_[14];
};
class DeleteLiveChannelRequest;
class DeleteObjectRequest {
public:
    DeleteObjectRequest(std::string const&, std::string const&);
    ~DeleteObjectRequest();
private:
    uint32_t pad_[16];
};
class DeleteObjectTaggingRequest;
class DeleteObjectVersionsRequest;
class DeleteObjectsRequest;
class DownloadObjectRequest;
class ExtendBucketWormRequest;
class GeneratePresignedUrlRequest;
class GenerateRTMPSignedUrlRequest;
class GetBucketAclRequest {
public:
    GetBucketAclRequest(std::string const&);
    ~GetBucketAclRequest();
private:
    uint32_t pad_[14];
};
class GetBucketCorsRequest {
public:
    GetBucketCorsRequest(std::string const&);
    ~GetBucketCorsRequest();
private:
    uint32_t pad_[14];
};
class GetBucketEncryptionRequest;
class GetBucketInfoRequest {
public:
    GetBucketInfoRequest(std::string const&);
    ~GetBucketInfoRequest();
private:
    uint32_t pad_[14];
};
class GetBucketInventoryConfigurationRequest;
class GetBucketLifecycleRequest {
public:
    GetBucketLifecycleRequest(std::string const&);
    ~GetBucketLifecycleRequest();
private:
    uint32_t pad_[14];
};
class GetBucketLocationRequest {
public:
    GetBucketLocationRequest(std::string const&);
    ~GetBucketLocationRequest();
private:
    uint32_t pad_[14];
};
class GetBucketLoggingRequest {
public:
    GetBucketLoggingRequest(std::string const&);
    ~GetBucketLoggingRequest();
private:
    uint32_t pad_[14];
};
class GetBucketPolicyRequest;
class GetBucketQosInfoRequest;
class GetBucketRefererRequest {
public:
    GetBucketRefererRequest(std::string const&);
    ~GetBucketRefererRequest();
private:
    uint32_t pad_[14];
};
class GetBucketRequestPaymentRequest;
class GetBucketStatRequest {
public:
    GetBucketStatRequest(std::string const&);
    ~GetBucketStatRequest();
private:
    uint32_t pad_[14];
};
class GetBucketStorageCapacityRequest {
public:
    GetBucketStorageCapacityRequest(std::string const&);
    ~GetBucketStorageCapacityRequest();
private:
    uint32_t pad_[14];
};
class GetBucketTaggingRequest;
class GetBucketVersioningRequest;
class GetBucketWebsiteRequest {
public:
    GetBucketWebsiteRequest(std::string const&);
    ~GetBucketWebsiteRequest();
private:
    uint32_t pad_[14];
};
class GetBucketWormRequest;
class GetLiveChannelHistoryRequest;
class GetLiveChannelInfoRequest;
class GetLiveChannelStatRequest;
class GetObjectAclRequest;
class GetObjectByUrlRequest {
public:
    GetObjectByUrlRequest(std::string const&);
    ~GetObjectByUrlRequest();
private:
    uint32_t pad_[24];
};
class GetObjectMetaRequest {
public:
    GetObjectMetaRequest(std::string const&, std::string const&);
    ~GetObjectMetaRequest();
private:
    uint32_t pad_[16];
};
class GetObjectRequest {
public:
    GetObjectRequest(std::string const&, std::string const&);
    ~GetObjectRequest();
private:
    uint32_t pad_[40];
};
class GetObjectTaggingRequest;
class GetSymlinkRequest;
class GetUserQosInfoRequest;
class GetVodPlaylistRequest;
class HeadObjectRequest {
public:
    HeadObjectRequest(std::string const&, std::string const&);
    ~HeadObjectRequest();
private:
    uint32_t pad_[16];
};
class InitiateBucketWormRequest;
class InitiateMultipartUploadRequest;
class ListBucketInventoryConfigurationsRequest;
class ListBucketsRequest {
public:
    ListBucketsRequest();
    ~ListBucketsRequest();
private:
    uint32_t pad_[23];
};
class ListLiveChannelRequest;
class ListMultipartUploadsRequest;
class ListObjectVersionsRequest {
public:
    ListObjectVersionsRequest(std::string const&);
    ~ListObjectVersionsRequest();
private:
    uint32_t pad_[26];
};
class ListObjectsRequest {
public:
    ListObjectsRequest(std::string const&);
    ~ListObjectsRequest();
private:
    uint32_t pad_[25];
};
class ListObjectsV2Request;
class ListPartsRequest;
class MultiCopyObjectRequest;
class PostVodPlaylistRequest;
class ProcessObjectRequest;
class PutLiveChannelRequest;
class PutLiveChannelStatusRequest;
class PutObjectByUrlRequest {
public:
    PutObjectByUrlRequest(std::string const&, std::shared_ptr<std::iostream > const&);
    PutObjectByUrlRequest(std::string const&, std::shared_ptr<std::iostream > const&, ObjectMetaData const&);
    ~PutObjectByUrlRequest();
private:
    uint32_t pad_[26];
};
class PutObjectRequest {
public:
    PutObjectRequest(std::string const&, std::string const&, std::shared_ptr<std::iostream > const&);
    ~PutObjectRequest();
private:
    uint32_t pad_[30];
};
class RestoreObjectRequest {
public:
    RestoreObjectRequest(std::string const&, std::string const&);
    ~RestoreObjectRequest();
private:
    uint32_t pad_[19];
};
class SelectObjectRequest;
class SetBucketAclRequest {
public:
    SetBucketAclRequest(std::string const&, CannedAccessControlList);
    ~SetBucketAclRequest();
private:
    uint32_t pad_[15];
};
class SetBucketCorsRequest;
class SetBucketEncryptionRequest;
class SetBucketInventoryConfigurationRequest;
class SetBucketLifecycleRequest;
class SetBucketLoggingRequest {
public:
    SetBucketLoggingRequest(std::string const&, std::string const&, std::string const&);
    ~SetBucketLoggingRequest();
private:
    uint32_t pad_[16];
};
class SetBucketPolicyRequest;
class SetBucketQosInfoRequest;
class SetBucketRefererRequest {
public:
    SetBucketRefererRequest(std::string const&, std::vector<std::string, std::allocator<std::string > > const&, bool);
    ~SetBucketRefererRequest();
private:
    uint32_t pad_[18];
};
class SetBucketRequestPaymentRequest;
class SetBucketStorageCapacityRequest {
public:
    SetBucketStorageCapacityRequest(std::string const&, long long);
    ~SetBucketStorageCapacityRequest();
private:
    uint32_t pad_[16];
};
class SetBucketTaggingRequest;
class SetBucketVersioningRequest;
class SetBucketWebsiteRequest;
class SetObjectAclRequest;
class SetObjectTaggingRequest;
class UploadObjectRequest;
class UploadPartCopyRequest;
class UploadPartRequest;

class OssClientImpl {
public:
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
    DummyOutcome GetObjectByUrl(const GetObjectByUrlRequest &request) const;
    DummyOutcome GetObjectByUrl(std::string const& a0) const;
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

// ADDRESS: FIRMWAREEXE 0x002de1fc
DummyOutcome OssClient::ListBuckets() const {
    return client_->ListBuckets(ListBucketsRequest());
}

// ADDRESS: FIRMWAREEXE 0x002de23c
DummyOutcome OssClient::ListBuckets(const ListBucketsRequest &request) const {
    return client_->ListBuckets(request);
}

// ADDRESS: FIRMWAREEXE 0x002de268
DummyOutcome OssClient::ListBucketInventoryConfigurations(const ListBucketInventoryConfigurationsRequest &request) const {
    return client_->ListBucketInventoryConfigurations(request);
}

// ADDRESS: FIRMWAREEXE 0x002de294
DummyOutcome OssClient::CreateBucket(std::string const& a0, StorageClass a1) const {
    return client_->CreateBucket(CreateBucketRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002de2dc
DummyOutcome OssClient::CreateBucket(std::string const& a0, StorageClass a1, CannedAccessControlList a2) const {
    return client_->CreateBucket(CreateBucketRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002de324
DummyOutcome OssClient::CreateBucket(const CreateBucketRequest &request) const {
    return client_->CreateBucket(request);
}

// ADDRESS: FIRMWAREEXE 0x002de350
DummyOutcome OssClient::SetBucketAcl(std::string const& a0, CannedAccessControlList a1) const {
    return client_->SetBucketAcl(SetBucketAclRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002de398
DummyOutcome OssClient::SetBucketAcl(const SetBucketAclRequest &request) const {
    return client_->SetBucketAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002de3c4
DummyOutcome OssClient::SetBucketLogging(std::string const& a0, std::string const& a1, std::string const& a2) const {
    return client_->SetBucketLogging(SetBucketLoggingRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002de40c
DummyOutcome OssClient::SetBucketLogging(const SetBucketLoggingRequest &request) const {
    return client_->SetBucketLogging(request);
}

// ADDRESS: FIRMWAREEXE 0x002de4ec
DummyOutcome OssClient::SetBucketWebsite(const SetBucketWebsiteRequest &request) const {
    return client_->SetBucketWebsite(request);
}

// ADDRESS: FIRMWAREEXE 0x002de518
DummyOutcome OssClient::SetBucketReferer(std::string const& a0, std::vector<std::string, std::allocator<std::string > > const& a1, bool a2) const {
    return client_->SetBucketReferer(SetBucketRefererRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002de564
DummyOutcome OssClient::SetBucketReferer(const SetBucketRefererRequest &request) const {
    return client_->SetBucketReferer(request);
}

// ADDRESS: FIRMWAREEXE 0x002de590
DummyOutcome OssClient::SetBucketLifecycle(const SetBucketLifecycleRequest &request) const {
    return client_->SetBucketLifecycle(request);
}

// ADDRESS: FIRMWAREEXE 0x002de610
DummyOutcome OssClient::SetBucketCors(const SetBucketCorsRequest &request) const {
    return client_->SetBucketCors(request);
}

// ADDRESS: FIRMWAREEXE 0x002de63c
DummyOutcome OssClient::SetBucketStorageCapacity(std::string const& a0, long long a1) const {
    return client_->SetBucketStorageCapacity(SetBucketStorageCapacityRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002de684
DummyOutcome OssClient::SetBucketStorageCapacity(const SetBucketStorageCapacityRequest &request) const {
    return client_->SetBucketStorageCapacity(request);
}

// ADDRESS: FIRMWAREEXE 0x002de6b0
DummyOutcome OssClient::SetBucketPolicy(const SetBucketPolicyRequest &request) const {
    return client_->SetBucketPolicy(request);
}

// ADDRESS: FIRMWAREEXE 0x002de6dc
DummyOutcome OssClient::SetBucketRequestPayment(const SetBucketRequestPaymentRequest &request) const {
    return client_->SetBucketRequestPayment(request);
}

// ADDRESS: FIRMWAREEXE 0x002de708
DummyOutcome OssClient::SetBucketEncryption(const SetBucketEncryptionRequest &request) const {
    return client_->SetBucketEncryption(request);
}

// ADDRESS: FIRMWAREEXE 0x002de734
DummyOutcome OssClient::SetBucketTagging(const SetBucketTaggingRequest &request) const {
    return client_->SetBucketTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002de760
DummyOutcome OssClient::SetBucketQosInfo(const SetBucketQosInfoRequest &request) const {
    return client_->SetBucketQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002de78c
DummyOutcome OssClient::DeleteBucketPolicy(const DeleteBucketPolicyRequest &request) const {
    return client_->DeleteBucketPolicy(request);
}

// ADDRESS: FIRMWAREEXE 0x002de7b8
DummyOutcome OssClient::SetBucketVersioning(const SetBucketVersioningRequest &request) const {
    return client_->SetBucketVersioning(request);
}

// ADDRESS: FIRMWAREEXE 0x002de7e4
DummyOutcome OssClient::SetBucketInventoryConfiguration(const SetBucketInventoryConfigurationRequest &request) const {
    return client_->SetBucketInventoryConfiguration(request);
}

// ADDRESS: FIRMWAREEXE 0x002de810
DummyOutcome OssClient::DeleteBucket(std::string const& a0) const {
    return client_->DeleteBucket(DeleteBucketRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de854
DummyOutcome OssClient::DeleteBucket(const DeleteBucketRequest &request) const {
    return client_->DeleteBucket(request);
}

// ADDRESS: FIRMWAREEXE 0x002de880
DummyOutcome OssClient::DeleteBucketLogging(std::string const& a0) const {
    return client_->DeleteBucketLogging(DeleteBucketLoggingRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de8c4
DummyOutcome OssClient::DeleteBucketLogging(const DeleteBucketLoggingRequest &request) const {
    return client_->DeleteBucketLogging(request);
}

// ADDRESS: FIRMWAREEXE 0x002de8f0
DummyOutcome OssClient::DeleteBucketWebsite(std::string const& a0) const {
    return client_->DeleteBucketWebsite(DeleteBucketWebsiteRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de934
DummyOutcome OssClient::DeleteBucketWebsite(const DeleteBucketWebsiteRequest &request) const {
    return client_->DeleteBucketWebsite(request);
}

// ADDRESS: FIRMWAREEXE 0x002de960
DummyOutcome OssClient::DeleteBucketLifecycle(std::string const& a0) const {
    return client_->DeleteBucketLifecycle(DeleteBucketLifecycleRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002de9a4
DummyOutcome OssClient::DeleteBucketLifecycle(const DeleteBucketLifecycleRequest &request) const {
    return client_->DeleteBucketLifecycle(request);
}

// ADDRESS: FIRMWAREEXE 0x002de9d0
DummyOutcome OssClient::DeleteBucketCors(std::string const& a0) const {
    return client_->DeleteBucketCors(DeleteBucketCorsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dea14
DummyOutcome OssClient::DeleteBucketCors(const DeleteBucketCorsRequest &request) const {
    return client_->DeleteBucketCors(request);
}

// ADDRESS: FIRMWAREEXE 0x002dea40
DummyOutcome OssClient::DeleteBucketEncryption(const DeleteBucketEncryptionRequest &request) const {
    return client_->DeleteBucketEncryption(request);
}

// ADDRESS: FIRMWAREEXE 0x002dea6c
DummyOutcome OssClient::DeleteBucketTagging(const DeleteBucketTaggingRequest &request) const {
    return client_->DeleteBucketTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dea98
DummyOutcome OssClient::DeleteBucketQosInfo(const DeleteBucketQosInfoRequest &request) const {
    return client_->DeleteBucketQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002deac4
DummyOutcome OssClient::DeleteBucketInventoryConfiguration(const DeleteBucketInventoryConfigurationRequest &request) const {
    return client_->DeleteBucketInventoryConfiguration(request);
}

// ADDRESS: FIRMWAREEXE 0x002deaf0
DummyOutcome OssClient::GetBucketAcl(std::string const& a0) const {
    return client_->GetBucketAcl(GetBucketAclRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002deb34
DummyOutcome OssClient::GetBucketAcl(const GetBucketAclRequest &request) const {
    return client_->GetBucketAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002deb60
DummyOutcome OssClient::GetBucketLocation(std::string const& a0) const {
    return client_->GetBucketLocation(GetBucketLocationRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002deba4
DummyOutcome OssClient::GetBucketLocation(const GetBucketLocationRequest &request) const {
    return client_->GetBucketLocation(request);
}

// ADDRESS: FIRMWAREEXE 0x002debd0
DummyOutcome OssClient::GetBucketInfo(std::string const& a0) const {
    return client_->GetBucketInfo(GetBucketInfoRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dec14
DummyOutcome OssClient::GetBucketInfo(const GetBucketInfoRequest &request) const {
    return client_->GetBucketInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002dec40
DummyOutcome OssClient::GetBucketLogging(std::string const& a0) const {
    return client_->GetBucketLogging(GetBucketLoggingRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dec84
DummyOutcome OssClient::GetBucketLogging(const GetBucketLoggingRequest &request) const {
    return client_->GetBucketLogging(request);
}

// ADDRESS: FIRMWAREEXE 0x002decb0
DummyOutcome OssClient::GetBucketWebsite(std::string const& a0) const {
    return client_->GetBucketWebsite(GetBucketWebsiteRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002decf4
DummyOutcome OssClient::GetBucketWebsite(const GetBucketWebsiteRequest &request) const {
    return client_->GetBucketWebsite(request);
}

// ADDRESS: FIRMWAREEXE 0x002ded20
DummyOutcome OssClient::GetBucketReferer(std::string const& a0) const {
    return client_->GetBucketReferer(GetBucketRefererRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002ded64
DummyOutcome OssClient::GetBucketReferer(const GetBucketRefererRequest &request) const {
    return client_->GetBucketReferer(request);
}

// ADDRESS: FIRMWAREEXE 0x002ded90
DummyOutcome OssClient::GetBucketLifecycle(std::string const& a0) const {
    return client_->GetBucketLifecycle(GetBucketLifecycleRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dedd4
DummyOutcome OssClient::GetBucketLifecycle(const GetBucketLifecycleRequest &request) const {
    return client_->GetBucketLifecycle(request);
}

// ADDRESS: FIRMWAREEXE 0x002dee00
DummyOutcome OssClient::GetBucketStat(std::string const& a0) const {
    return client_->GetBucketStat(GetBucketStatRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dee44
DummyOutcome OssClient::GetBucketStat(const GetBucketStatRequest &request) const {
    return client_->GetBucketStat(request);
}

// ADDRESS: FIRMWAREEXE 0x002dee70
DummyOutcome OssClient::GetBucketCors(std::string const& a0) const {
    return client_->GetBucketCors(GetBucketCorsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002deeb4
DummyOutcome OssClient::GetBucketCors(const GetBucketCorsRequest &request) const {
    return client_->GetBucketCors(request);
}

// ADDRESS: FIRMWAREEXE 0x002deee0
DummyOutcome OssClient::GetBucketStorageCapacity(std::string const& a0) const {
    return client_->GetBucketStorageCapacity(GetBucketStorageCapacityRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002def24
DummyOutcome OssClient::GetBucketStorageCapacity(const GetBucketStorageCapacityRequest &request) const {
    return client_->GetBucketStorageCapacity(request);
}

// ADDRESS: FIRMWAREEXE 0x002def50
DummyOutcome OssClient::GetBucketPolicy(const GetBucketPolicyRequest &request) const {
    return client_->GetBucketPolicy(request);
}

// ADDRESS: FIRMWAREEXE 0x002def7c
DummyOutcome OssClient::GetBucketRequestPayment(const GetBucketRequestPaymentRequest &request) const {
    return client_->GetBucketRequestPayment(request);
}

// ADDRESS: FIRMWAREEXE 0x002defa8
DummyOutcome OssClient::GetBucketEncryption(const GetBucketEncryptionRequest &request) const {
    return client_->GetBucketEncryption(request);
}

// ADDRESS: FIRMWAREEXE 0x002defd4
DummyOutcome OssClient::GetBucketTagging(const GetBucketTaggingRequest &request) const {
    return client_->GetBucketTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002df000
DummyOutcome OssClient::GetBucketQosInfo(const GetBucketQosInfoRequest &request) const {
    return client_->GetBucketQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002df02c
DummyOutcome OssClient::GetUserQosInfo(const GetUserQosInfoRequest &request) const {
    return client_->GetUserQosInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002df058
DummyOutcome OssClient::GetBucketVersioning(const GetBucketVersioningRequest &request) const {
    return client_->GetBucketVersioning(request);
}

// ADDRESS: FIRMWAREEXE 0x002df084
DummyOutcome OssClient::GetBucketInventoryConfiguration(const GetBucketInventoryConfigurationRequest &request) const {
    return client_->GetBucketInventoryConfiguration(request);
}

// ADDRESS: FIRMWAREEXE 0x002df0b0
DummyOutcome OssClient::InitiateBucketWorm(const InitiateBucketWormRequest &request) const {
    return client_->InitiateBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df0dc
DummyOutcome OssClient::AbortBucketWorm(const AbortBucketWormRequest &request) const {
    return client_->AbortBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df108
DummyOutcome OssClient::CompleteBucketWorm(const CompleteBucketWormRequest &request) const {
    return client_->CompleteBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df134
DummyOutcome OssClient::ExtendBucketWormWorm(const ExtendBucketWormRequest &request) const {
    return client_->ExtendBucketWormWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df160
DummyOutcome OssClient::GetBucketWorm(const GetBucketWormRequest &request) const {
    return client_->GetBucketWorm(request);
}

// ADDRESS: FIRMWAREEXE 0x002df18c
DummyOutcome OssClient::ListObjects(std::string const& a0) const {
    return client_->ListObjects(ListObjectsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002df224
DummyOutcome OssClient::ListObjects(const ListObjectsRequest &request) const {
    return client_->ListObjects(request);
}

// ADDRESS: FIRMWAREEXE 0x002df250
DummyOutcome OssClient::ListObjectsV2(const ListObjectsV2Request &request) const {
    return client_->ListObjectsV2(request);
}

// ADDRESS: FIRMWAREEXE 0x002df27c
DummyOutcome OssClient::ListObjectVersions(std::string const& a0) const {
    return client_->ListObjectVersions(ListObjectVersionsRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002df314
DummyOutcome OssClient::ListObjectVersions(const ListObjectVersionsRequest &request) const {
    return client_->ListObjectVersions(request);
}

// ADDRESS: FIRMWAREEXE 0x002df340
DummyOutcome OssClient::GetObject(std::string const& a0, std::string const& a1) const {
    return client_->GetObject(GetObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df56c
DummyOutcome OssClient::GetObject(const GetObjectRequest &request) const {
    return client_->GetObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df598
DummyOutcome OssClient::PutObject(std::string const& a0, std::string const& a1, std::shared_ptr<std::iostream > const& a2) const {
    return client_->PutObject(PutObjectRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002df75c
DummyOutcome OssClient::PutObject(const PutObjectRequest &request) const {
    return client_->PutObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df788
DummyOutcome OssClient::DeleteObject(std::string const& a0, std::string const& a1) const {
    return client_->DeleteObject(DeleteObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df7d0
DummyOutcome OssClient::DeleteObject(const DeleteObjectRequest &request) const {
    return client_->DeleteObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df850
DummyOutcome OssClient::DeleteObjects(const DeleteObjectsRequest &request) const {
    return client_->DeleteObjects(request);
}

// ADDRESS: FIRMWAREEXE 0x002df8d0
DummyOutcome OssClient::DeleteObjectVersions(const DeleteObjectVersionsRequest &request) const {
    return client_->DeleteObjectVersions(request);
}

// ADDRESS: FIRMWAREEXE 0x002df8fc
DummyOutcome OssClient::HeadObject(std::string const& a0, std::string const& a1) const {
    return client_->HeadObject(HeadObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df944
DummyOutcome OssClient::HeadObject(const HeadObjectRequest &request) const {
    return client_->HeadObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002df970
DummyOutcome OssClient::GetObjectMeta(std::string const& a0, std::string const& a1) const {
    return client_->GetObjectMeta(GetObjectMetaRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002df9b8
DummyOutcome OssClient::GetObjectMeta(const GetObjectMetaRequest &request) const {
    return client_->GetObjectMeta(request);
}

// ADDRESS: FIRMWAREEXE 0x002df9e4
DummyOutcome OssClient::GetObjectAcl(const GetObjectAclRequest &request) const {
    return client_->GetObjectAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa10
DummyOutcome OssClient::AppendObject(const AppendObjectRequest &request) const {
    return client_->AppendObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa3c
DummyOutcome OssClient::CopyObject(const CopyObjectRequest &request) const {
    return client_->CopyObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa68
DummyOutcome OssClient::GetSymlink(const GetSymlinkRequest &request) const {
    return client_->GetSymlink(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfa94
DummyOutcome OssClient::ProcessObject(const ProcessObjectRequest &request) const {
    return client_->ProcessObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfac0
DummyOutcome OssClient::RestoreObject(std::string const& a0, std::string const& a1) const {
    return client_->RestoreObject(RestoreObjectRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002dfb08
DummyOutcome OssClient::RestoreObject(const RestoreObjectRequest &request) const {
    return client_->RestoreObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfb34
DummyOutcome OssClient::CreateSymlink(const CreateSymlinkRequest &request) const {
    return client_->CreateSymlink(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfb60
DummyOutcome OssClient::SetObjectAcl(const SetObjectAclRequest &request) const {
    return client_->SetObjectAcl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfb8c
DummyOutcome OssClient::SelectObject(const SelectObjectRequest &request) const {
    return client_->SelectObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfbb8
DummyOutcome OssClient::CreateSelectObjectMeta(const CreateSelectObjectMetaRequest &request) const {
    return client_->CreateSelectObjectMeta(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfbe4
DummyOutcome OssClient::SetObjectTagging(const SetObjectTaggingRequest &request) const {
    return client_->SetObjectTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfc10
DummyOutcome OssClient::DeleteObjectTagging(const DeleteObjectTaggingRequest &request) const {
    return client_->DeleteObjectTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfc3c
DummyOutcome OssClient::GetObjectTagging(const GetObjectTaggingRequest &request) const {
    return client_->GetObjectTagging(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfc68
DummyOutcome OssClient::GeneratePresignedUrl(const GeneratePresignedUrlRequest &request) const {
    return client_->GeneratePresignedUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfd68
DummyOutcome OssClient::GetObjectByUrl(const GetObjectByUrlRequest &request) const {
    return client_->GetObjectByUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002dfd94
DummyOutcome OssClient::GetObjectByUrl(std::string const& a0) const {
    return client_->GetObjectByUrl(GetObjectByUrlRequest(a0));
}

// ADDRESS: FIRMWAREEXE 0x002dfed4
DummyOutcome OssClient::PutObjectByUrl(const PutObjectByUrlRequest &request) const {
    return client_->PutObjectByUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002e001c
DummyOutcome OssClient::PutObjectByUrl(std::string const& a0, std::shared_ptr<std::iostream > const& a1) const {
    return client_->PutObjectByUrl(PutObjectByUrlRequest(a0, a1));
}

// ADDRESS: FIRMWAREEXE 0x002e0064
DummyOutcome OssClient::PutObjectByUrl(std::string const& a0, std::shared_ptr<std::iostream > const& a1, ObjectMetaData const& a2) const {
    return client_->PutObjectByUrl(PutObjectByUrlRequest(a0, a1, a2));
}

// ADDRESS: FIRMWAREEXE 0x002e00b0
DummyOutcome OssClient::InitiateMultipartUpload(const InitiateMultipartUploadRequest &request) const {
    return client_->InitiateMultipartUpload(request);
}

// ADDRESS: FIRMWAREEXE 0x002e00dc
DummyOutcome OssClient::UploadPart(const UploadPartRequest &request) const {
    return client_->UploadPart(request);
}

// ADDRESS: FIRMWAREEXE 0x002e0108
DummyOutcome OssClient::UploadPartCopy(const UploadPartCopyRequest &request) const {
    return client_->UploadPartCopy(request);
}

// ADDRESS: FIRMWAREEXE 0x002e0134
DummyOutcome OssClient::CompleteMultipartUpload(const CompleteMultipartUploadRequest &request) const {
    return client_->CompleteMultipartUpload(request);
}

// ADDRESS: FIRMWAREEXE 0x002e0160
DummyOutcome OssClient::AbortMultipartUpload(const AbortMultipartUploadRequest &request) const {
    return client_->AbortMultipartUpload(request);
}

// ADDRESS: FIRMWAREEXE 0x002e018c
DummyOutcome OssClient::ListMultipartUploads(const ListMultipartUploadsRequest &request) const {
    return client_->ListMultipartUploads(request);
}

// ADDRESS: FIRMWAREEXE 0x002e01b8
DummyOutcome OssClient::ListParts(const ListPartsRequest &request) const {
    return client_->ListParts(request);
}

// ADDRESS: FIRMWAREEXE 0x002e13cc
DummyOutcome OssClient::PutLiveChannelStatus(const PutLiveChannelStatusRequest &request) const {
    return client_->PutLiveChannelStatus(request);
}

// ADDRESS: FIRMWAREEXE 0x002e13f8
DummyOutcome OssClient::PutLiveChannel(const PutLiveChannelRequest &request) const {
    return client_->PutLiveChannel(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1424
DummyOutcome OssClient::PostVodPlaylist(const PostVodPlaylistRequest &request) const {
    return client_->PostVodPlaylist(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1450
DummyOutcome OssClient::GetVodPlaylist(const GetVodPlaylistRequest &request) const {
    return client_->GetVodPlaylist(request);
}

// ADDRESS: FIRMWAREEXE 0x002e147c
DummyOutcome OssClient::GetLiveChannelStat(const GetLiveChannelStatRequest &request) const {
    return client_->GetLiveChannelStat(request);
}

// ADDRESS: FIRMWAREEXE 0x002e14a8
DummyOutcome OssClient::GetLiveChannelInfo(const GetLiveChannelInfoRequest &request) const {
    return client_->GetLiveChannelInfo(request);
}

// ADDRESS: FIRMWAREEXE 0x002e14d4
DummyOutcome OssClient::GetLiveChannelHistory(const GetLiveChannelHistoryRequest &request) const {
    return client_->GetLiveChannelHistory(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1500
DummyOutcome OssClient::ListLiveChannel(const ListLiveChannelRequest &request) const {
    return client_->ListLiveChannel(request);
}

// ADDRESS: FIRMWAREEXE 0x002e152c
DummyOutcome OssClient::DeleteLiveChannel(const DeleteLiveChannelRequest &request) const {
    return client_->DeleteLiveChannel(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1558
DummyOutcome OssClient::GenerateRTMPSignedUrl(const GenerateRTMPSignedUrlRequest &request) const {
    return client_->GenerateRTMPSignedUrl(request);
}

// ADDRESS: FIRMWAREEXE 0x002e1584
void OssClient::DisableRequest() {
    client_->DisableRequest();
}

// ADDRESS: FIRMWAREEXE 0x002e15a4
void OssClient::EnableRequest() {
    client_->EnableRequest();
}

// ADDRESS: FIRMWAREEXE 0x002e15c4
DummyOutcome OssClient::ResumableUploadObject(const UploadObjectRequest &request) const {
    return client_->ResumableUploadObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002e15f0
DummyOutcome OssClient::ResumableCopyObject(const MultiCopyObjectRequest &request) const {
    return client_->ResumableCopyObject(request);
}

// ADDRESS: FIRMWAREEXE 0x002e161c
DummyOutcome OssClient::ResumableDownloadObject(const DownloadObjectRequest &request) const {
    return client_->ResumableDownloadObject(request);
}

} // namespace OSS
} // namespace AlibabaCloud

#include <stdint.h>
#include <stddef.h>
#include <utility>
#include <string>
#include <memory>

namespace AlibabaCloud {
namespace OSS {

class OssError {
public:
    OssError();
    OssError(const OssError &);
    OssError(OssError &&);
    ~OssError();
private:
    uint32_t data_[4];
};

class Error {
public:
    Error();
    Error(const Error &);
    Error(Error &&);
    ~Error();
private:
    uint32_t data_[9];
};

class AppendObjectResult {
public:
    AppendObjectResult();
    AppendObjectResult(const AppendObjectResult &);
    AppendObjectResult(AppendObjectResult &&);
    ~AppendObjectResult();
private:
    uint64_t pad_;
};

class Bucket {
public:
    Bucket();
    Bucket(const Bucket &);
    Bucket(Bucket &&);
    ~Bucket();
private:
    uint32_t pad_;
};

class CompleteMultipartUploadResult {
public:
    CompleteMultipartUploadResult();
    CompleteMultipartUploadResult(const CompleteMultipartUploadResult &);
    CompleteMultipartUploadResult(CompleteMultipartUploadResult &&);
    ~CompleteMultipartUploadResult();
private:
    uint64_t pad_;
};

class CopyObjectResult {
public:
    CopyObjectResult();
    CopyObjectResult(const CopyObjectResult &);
    CopyObjectResult(CopyObjectResult &&);
    ~CopyObjectResult();
private:
    uint32_t pad_;
};

class CreateSelectObjectMetaResult {
public:
    CreateSelectObjectMetaResult();
    CreateSelectObjectMetaResult(const CreateSelectObjectMetaResult &);
    CreateSelectObjectMetaResult(CreateSelectObjectMetaResult &&);
    ~CreateSelectObjectMetaResult();
private:
    uint64_t pad_;
};

class CreateSymlinkResult {
public:
    CreateSymlinkResult();
    CreateSymlinkResult(const CreateSymlinkResult &);
    CreateSymlinkResult(CreateSymlinkResult &&);
    ~CreateSymlinkResult();
private:
    uint32_t pad_;
};

class DeleteObjectResult {
public:
    DeleteObjectResult();
    DeleteObjectResult(const DeleteObjectResult &);
    DeleteObjectResult(DeleteObjectResult &&);
    ~DeleteObjectResult();
private:
    uint32_t pad_;
};

class DeleteObjectTaggingResult {
public:
    DeleteObjectTaggingResult();
    DeleteObjectTaggingResult(const DeleteObjectTaggingResult &);
    DeleteObjectTaggingResult(DeleteObjectTaggingResult &&);
    ~DeleteObjectTaggingResult();
private:
    uint32_t pad_;
};

class DeleteObjectVersionsResult {
public:
    DeleteObjectVersionsResult();
    DeleteObjectVersionsResult(const DeleteObjectVersionsResult &);
    DeleteObjectVersionsResult(DeleteObjectVersionsResult &&);
    ~DeleteObjectVersionsResult();
private:
    uint32_t pad_;
};

class DeleteObjectsResult {
public:
    DeleteObjectsResult();
    DeleteObjectsResult(const DeleteObjectsResult &);
    DeleteObjectsResult(DeleteObjectsResult &&);
    ~DeleteObjectsResult();
private:
    uint32_t pad_;
};

class GetBucketAclResult {
public:
    GetBucketAclResult();
    GetBucketAclResult(const GetBucketAclResult &);
    GetBucketAclResult(GetBucketAclResult &&);
    ~GetBucketAclResult();
private:
    uint32_t pad_;
};

class GetBucketCorsResult {
public:
    GetBucketCorsResult();
    GetBucketCorsResult(const GetBucketCorsResult &);
    GetBucketCorsResult(GetBucketCorsResult &&);
    ~GetBucketCorsResult();
private:
    uint32_t pad_;
};

class GetBucketEncryptionResult {
public:
    GetBucketEncryptionResult();
    GetBucketEncryptionResult(const GetBucketEncryptionResult &);
    GetBucketEncryptionResult(GetBucketEncryptionResult &&);
    ~GetBucketEncryptionResult();
private:
    uint32_t pad_;
};

class GetBucketInfoResult {
public:
    GetBucketInfoResult();
    GetBucketInfoResult(const GetBucketInfoResult &);
    GetBucketInfoResult(GetBucketInfoResult &&);
    ~GetBucketInfoResult();
private:
    uint32_t pad_;
};

class GetBucketInventoryConfigurationResult {
public:
    GetBucketInventoryConfigurationResult();
    GetBucketInventoryConfigurationResult(const GetBucketInventoryConfigurationResult &);
    GetBucketInventoryConfigurationResult(GetBucketInventoryConfigurationResult &&);
    ~GetBucketInventoryConfigurationResult();
private:
    uint32_t pad_;
};

class GetBucketLifecycleResult {
public:
    GetBucketLifecycleResult();
    GetBucketLifecycleResult(const GetBucketLifecycleResult &);
    GetBucketLifecycleResult(GetBucketLifecycleResult &&);
    ~GetBucketLifecycleResult();
private:
    uint32_t pad_;
};

class GetBucketLocationResult {
public:
    GetBucketLocationResult();
    GetBucketLocationResult(const GetBucketLocationResult &);
    GetBucketLocationResult(GetBucketLocationResult &&);
    ~GetBucketLocationResult();
private:
    uint32_t pad_;
};

class GetBucketLoggingResult {
public:
    GetBucketLoggingResult();
    GetBucketLoggingResult(const GetBucketLoggingResult &);
    GetBucketLoggingResult(GetBucketLoggingResult &&);
    ~GetBucketLoggingResult();
private:
    uint32_t pad_;
};

class GetBucketPaymentResult {
public:
    GetBucketPaymentResult();
    GetBucketPaymentResult(const GetBucketPaymentResult &);
    GetBucketPaymentResult(GetBucketPaymentResult &&);
    ~GetBucketPaymentResult();
private:
    uint32_t pad_;
};

class GetBucketPolicyResult {
public:
    GetBucketPolicyResult();
    GetBucketPolicyResult(const GetBucketPolicyResult &);
    GetBucketPolicyResult(GetBucketPolicyResult &&);
    ~GetBucketPolicyResult();
private:
    uint32_t pad_;
};

class GetBucketQosInfoResult {
public:
    GetBucketQosInfoResult();
    GetBucketQosInfoResult(const GetBucketQosInfoResult &);
    GetBucketQosInfoResult(GetBucketQosInfoResult &&);
    ~GetBucketQosInfoResult();
private:
    uint64_t pad_;
};

class GetBucketRefererResult {
public:
    GetBucketRefererResult();
    GetBucketRefererResult(const GetBucketRefererResult &);
    GetBucketRefererResult(GetBucketRefererResult &&);
    ~GetBucketRefererResult();
private:
    uint32_t pad_;
};

class GetBucketStatResult {
public:
    GetBucketStatResult();
    GetBucketStatResult(const GetBucketStatResult &);
    GetBucketStatResult(GetBucketStatResult &&);
    ~GetBucketStatResult();
private:
    uint64_t pad_;
};

class GetBucketStorageCapacityResult {
public:
    GetBucketStorageCapacityResult();
    GetBucketStorageCapacityResult(const GetBucketStorageCapacityResult &);
    GetBucketStorageCapacityResult(GetBucketStorageCapacityResult &&);
    ~GetBucketStorageCapacityResult();
private:
    uint64_t pad_;
};

class GetBucketTaggingResult {
public:
    GetBucketTaggingResult();
    GetBucketTaggingResult(const GetBucketTaggingResult &);
    GetBucketTaggingResult(GetBucketTaggingResult &&);
    ~GetBucketTaggingResult();
private:
    uint32_t pad_;
};

class GetBucketVersioningResult {
public:
    GetBucketVersioningResult();
    GetBucketVersioningResult(const GetBucketVersioningResult &);
    GetBucketVersioningResult(GetBucketVersioningResult &&);
    ~GetBucketVersioningResult();
private:
    uint32_t pad_;
};

class GetBucketWebsiteResult {
public:
    GetBucketWebsiteResult();
    GetBucketWebsiteResult(const GetBucketWebsiteResult &);
    GetBucketWebsiteResult(GetBucketWebsiteResult &&);
    ~GetBucketWebsiteResult();
private:
    uint32_t pad_;
};

class GetBucketWormResult {
public:
    GetBucketWormResult();
    GetBucketWormResult(const GetBucketWormResult &);
    GetBucketWormResult(GetBucketWormResult &&);
    ~GetBucketWormResult();
private:
    uint32_t pad_;
};

class GetLiveChannelHistoryResult {
public:
    GetLiveChannelHistoryResult();
    GetLiveChannelHistoryResult(const GetLiveChannelHistoryResult &);
    GetLiveChannelHistoryResult(GetLiveChannelHistoryResult &&);
    ~GetLiveChannelHistoryResult();
private:
    uint32_t pad_;
};

class GetLiveChannelInfoResult {
public:
    GetLiveChannelInfoResult();
    GetLiveChannelInfoResult(const GetLiveChannelInfoResult &);
    GetLiveChannelInfoResult(GetLiveChannelInfoResult &&);
    ~GetLiveChannelInfoResult();
private:
    uint64_t pad_;
};

class GetLiveChannelStatResult {
public:
    GetLiveChannelStatResult();
    GetLiveChannelStatResult(const GetLiveChannelStatResult &);
    GetLiveChannelStatResult(GetLiveChannelStatResult &&);
    ~GetLiveChannelStatResult();
private:
    uint64_t pad_;
};

class GetObjectAclResult {
public:
    GetObjectAclResult();
    GetObjectAclResult(const GetObjectAclResult &);
    GetObjectAclResult(GetObjectAclResult &&);
    ~GetObjectAclResult();
private:
    uint32_t pad_;
};

class GetObjectResult {
public:
    GetObjectResult();
    GetObjectResult(const GetObjectResult &);
    GetObjectResult(GetObjectResult &&);
    ~GetObjectResult();
private:
    uint32_t pad_;
};

class GetObjectTaggingResult {
public:
    GetObjectTaggingResult();
    GetObjectTaggingResult(const GetObjectTaggingResult &);
    GetObjectTaggingResult(GetObjectTaggingResult &&);
    ~GetObjectTaggingResult();
private:
    uint32_t pad_;
};

class GetSymlinkResult {
public:
    GetSymlinkResult();
    GetSymlinkResult(const GetSymlinkResult &);
    GetSymlinkResult(GetSymlinkResult &&);
    ~GetSymlinkResult();
private:
    uint32_t pad_;
};

class GetUserQosInfoResult {
public:
    GetUserQosInfoResult();
    GetUserQosInfoResult(const GetUserQosInfoResult &);
    GetUserQosInfoResult(GetUserQosInfoResult &&);
    ~GetUserQosInfoResult();
private:
    uint64_t pad_;
};

class GetVodPlaylistResult {
public:
    GetVodPlaylistResult();
    GetVodPlaylistResult(const GetVodPlaylistResult &);
    GetVodPlaylistResult(GetVodPlaylistResult &&);
    ~GetVodPlaylistResult();
private:
    uint32_t pad_;
};

class HttpResponse;
class InitiateBucketWormResult {
public:
    InitiateBucketWormResult();
    InitiateBucketWormResult(const InitiateBucketWormResult &);
    InitiateBucketWormResult(InitiateBucketWormResult &&);
    ~InitiateBucketWormResult();
private:
    uint32_t pad_;
};

class InitiateMultipartUploadResult {
public:
    InitiateMultipartUploadResult();
    InitiateMultipartUploadResult(const InitiateMultipartUploadResult &);
    InitiateMultipartUploadResult(InitiateMultipartUploadResult &&);
    ~InitiateMultipartUploadResult();
private:
    uint32_t pad_;
};

class ListBucketInventoryConfigurationsResult {
public:
    ListBucketInventoryConfigurationsResult();
    ListBucketInventoryConfigurationsResult(const ListBucketInventoryConfigurationsResult &);
    ListBucketInventoryConfigurationsResult(ListBucketInventoryConfigurationsResult &&);
    ~ListBucketInventoryConfigurationsResult();
private:
    uint32_t pad_;
};

class ListBucketsResult {
public:
    ListBucketsResult();
    ListBucketsResult(const ListBucketsResult &);
    ListBucketsResult(ListBucketsResult &&);
    ~ListBucketsResult();
private:
    uint32_t pad_;
};

class ListLiveChannelResult {
public:
    ListLiveChannelResult();
    ListLiveChannelResult(const ListLiveChannelResult &);
    ListLiveChannelResult(ListLiveChannelResult &&);
    ~ListLiveChannelResult();
private:
    uint32_t pad_;
};

class ListMultipartUploadsResult {
public:
    ListMultipartUploadsResult();
    ListMultipartUploadsResult(const ListMultipartUploadsResult &);
    ListMultipartUploadsResult(ListMultipartUploadsResult &&);
    ~ListMultipartUploadsResult();
private:
    uint32_t pad_;
};

class ListObjectVersionsResult {
public:
    ListObjectVersionsResult();
    ListObjectVersionsResult(const ListObjectVersionsResult &);
    ListObjectVersionsResult(ListObjectVersionsResult &&);
    ~ListObjectVersionsResult();
private:
    uint32_t pad_;
};

class ListObjectsResult {
public:
    ListObjectsResult();
    ListObjectsResult(const ListObjectsResult &);
    ListObjectsResult(ListObjectsResult &&);
    ~ListObjectsResult();
private:
    uint32_t pad_;
};

class ListObjectsV2Result {
public:
    ListObjectsV2Result();
    ListObjectsV2Result(const ListObjectsV2Result &);
    ListObjectsV2Result(ListObjectsV2Result &&);
    ~ListObjectsV2Result();
private:
    uint32_t pad_;
};

class ListPartsResult {
public:
    ListPartsResult();
    ListPartsResult(const ListPartsResult &);
    ListPartsResult(ListPartsResult &&);
    ~ListPartsResult();
private:
    uint32_t pad_;
};

class ObjectMetaData {
public:
    ObjectMetaData();
    ObjectMetaData(const ObjectMetaData &);
    ObjectMetaData(ObjectMetaData &&);
    ~ObjectMetaData();
private:
    uint32_t pad_;
};

class PutLiveChannelResult {
public:
    PutLiveChannelResult();
    PutLiveChannelResult(const PutLiveChannelResult &);
    PutLiveChannelResult(PutLiveChannelResult &&);
    ~PutLiveChannelResult();
private:
    uint32_t pad_;
};

class PutObjectResult {
public:
    PutObjectResult();
    PutObjectResult(const PutObjectResult &);
    PutObjectResult(PutObjectResult &&);
    ~PutObjectResult();
private:
    uint64_t pad_;
};

class RestoreObjectResult {
public:
    RestoreObjectResult();
    RestoreObjectResult(const RestoreObjectResult &);
    RestoreObjectResult(RestoreObjectResult &&);
    ~RestoreObjectResult();
private:
    uint32_t pad_;
};

class ServiceResult {
public:
    ServiceResult();
    ServiceResult(const ServiceResult &);
    ServiceResult(ServiceResult &&);
    ~ServiceResult();
private:
    uint32_t pad_;
};

class SetObjectAclResult {
public:
    SetObjectAclResult();
    SetObjectAclResult(const SetObjectAclResult &);
    SetObjectAclResult(SetObjectAclResult &&);
    ~SetObjectAclResult();
private:
    uint32_t pad_;
};

class SetObjectTaggingResult {
public:
    SetObjectTaggingResult();
    SetObjectTaggingResult(const SetObjectTaggingResult &);
    SetObjectTaggingResult(SetObjectTaggingResult &&);
    ~SetObjectTaggingResult();
private:
    uint32_t pad_;
};

class UploadPartCopyResult {
public:
    UploadPartCopyResult();
    UploadPartCopyResult(const UploadPartCopyResult &);
    UploadPartCopyResult(UploadPartCopyResult &&);
    ~UploadPartCopyResult();
private:
    uint32_t pad_;
};

class VoidResult {
public:
    VoidResult();
    VoidResult(const VoidResult &);
    VoidResult(VoidResult &&);
    ~VoidResult();
private:
    uint32_t pad_;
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

// ADDRESS: FIRMWAREEXE 0x003169e8
// ADDRESS: FIRMWAREEXE 0x0031720c
// ADDRESS: FIRMWAREEXE 0x00317224
// ADDRESS: FIRMWAREEXE 0x0031728c
// ADDRESS: FIRMWAREEXE 0x003511a8
// ADDRESS: FIRMWAREEXE 0x0035127c
// ADDRESS: FIRMWAREEXE 0x00351328
template class Outcome<Error, std::shared_ptr<HttpResponse>>;
// ADDRESS: FIRMWAREEXE 0x00319774
// ADDRESS: FIRMWAREEXE 0x003197b0
// ADDRESS: FIRMWAREEXE 0x003197e8
template class Outcome<OssError, AppendObjectResult>;
// ADDRESS: FIRMWAREEXE 0x003174c8
// ADDRESS: FIRMWAREEXE 0x00317504
template class Outcome<OssError, Bucket>;
// ADDRESS: FIRMWAREEXE 0x0031a328
// ADDRESS: FIRMWAREEXE 0x0031a364
// ADDRESS: FIRMWAREEXE 0x0031a39c
// ADDRESS: FIRMWAREEXE 0x0032562c
// ADDRESS: FIRMWAREEXE 0x00325c00
// ADDRESS: FIRMWAREEXE 0x00325c18
// ADDRESS: FIRMWAREEXE 0x00325c70
template class Outcome<OssError, CompleteMultipartUploadResult>;
// ADDRESS: FIRMWAREEXE 0x00319898
// ADDRESS: FIRMWAREEXE 0x003198d4
// ADDRESS: FIRMWAREEXE 0x0031a6ec
// ADDRESS: FIRMWAREEXE 0x00333638
template class Outcome<OssError, CopyObjectResult>;
// ADDRESS: FIRMWAREEXE 0x00319cf8
// ADDRESS: FIRMWAREEXE 0x00319d28
// ADDRESS: FIRMWAREEXE 0x00319d60
template class Outcome<OssError, CreateSelectObjectMetaResult>;
// ADDRESS: FIRMWAREEXE 0x00319af4
// ADDRESS: FIRMWAREEXE 0x00319b30
template class Outcome<OssError, CreateSymlinkResult>;
// ADDRESS: FIRMWAREEXE 0x0031930c
// ADDRESS: FIRMWAREEXE 0x00319348
template class Outcome<OssError, DeleteObjectResult>;
// ADDRESS: FIRMWAREEXE 0x00319e94
// ADDRESS: FIRMWAREEXE 0x00319ed0
template class Outcome<OssError, DeleteObjectTaggingResult>;
// ADDRESS: FIRMWAREEXE 0x003194e4
// ADDRESS: FIRMWAREEXE 0x00319520
// ADDRESS: FIRMWAREEXE 0x00319558
template class Outcome<OssError, DeleteObjectVersionsResult>;
// ADDRESS: FIRMWAREEXE 0x003193dc
// ADDRESS: FIRMWAREEXE 0x00319418
// ADDRESS: FIRMWAREEXE 0x00319450
template class Outcome<OssError, DeleteObjectsResult>;
// ADDRESS: FIRMWAREEXE 0x002ea1f8
// ADDRESS: FIRMWAREEXE 0x002ec318
// ADDRESS: FIRMWAREEXE 0x00317630
// ADDRESS: FIRMWAREEXE 0x0031766c
// ADDRESS: FIRMWAREEXE 0x003176a4
template class Outcome<OssError, GetBucketAclResult>;
// ADDRESS: FIRMWAREEXE 0x00317f1c
// ADDRESS: FIRMWAREEXE 0x00317f58
// ADDRESS: FIRMWAREEXE 0x00317f90
template class Outcome<OssError, GetBucketCorsResult>;
// ADDRESS: FIRMWAREEXE 0x00318318
// ADDRESS: FIRMWAREEXE 0x00318354
// ADDRESS: FIRMWAREEXE 0x0031838c
template class Outcome<OssError, GetBucketEncryptionResult>;
// ADDRESS: FIRMWAREEXE 0x003178d8
// ADDRESS: FIRMWAREEXE 0x00317914
// ADDRESS: FIRMWAREEXE 0x0031794c
template class Outcome<OssError, GetBucketInfoResult>;
// ADDRESS: FIRMWAREEXE 0x003189d8
// ADDRESS: FIRMWAREEXE 0x00318a14
// ADDRESS: FIRMWAREEXE 0x00318a4c
template class Outcome<OssError, GetBucketInventoryConfigurationResult>;
// ADDRESS: FIRMWAREEXE 0x00317d08
// ADDRESS: FIRMWAREEXE 0x00317d44
// ADDRESS: FIRMWAREEXE 0x00317d7c
template class Outcome<OssError, GetBucketLifecycleResult>;
// ADDRESS: FIRMWAREEXE 0x00317730
// ADDRESS: FIRMWAREEXE 0x0031776c
// ADDRESS: FIRMWAREEXE 0x003177a4
template class Outcome<OssError, GetBucketLocationResult>;
// ADDRESS: FIRMWAREEXE 0x003179ec
// ADDRESS: FIRMWAREEXE 0x00317a28
// ADDRESS: FIRMWAREEXE 0x00317a60
template class Outcome<OssError, GetBucketLoggingResult>;
// ADDRESS: FIRMWAREEXE 0x00318210
// ADDRESS: FIRMWAREEXE 0x0031824c
// ADDRESS: FIRMWAREEXE 0x00318284
template class Outcome<OssError, GetBucketPaymentResult>;
// ADDRESS: FIRMWAREEXE 0x00318118
// ADDRESS: FIRMWAREEXE 0x00318154
// ADDRESS: FIRMWAREEXE 0x0031818c
template class Outcome<OssError, GetBucketPolicyResult>;
// ADDRESS: FIRMWAREEXE 0x00318554
// ADDRESS: FIRMWAREEXE 0x00318590
// ADDRESS: FIRMWAREEXE 0x003185c8
template class Outcome<OssError, GetBucketQosInfoResult>;
// ADDRESS: FIRMWAREEXE 0x00317c08
// ADDRESS: FIRMWAREEXE 0x00317c44
// ADDRESS: FIRMWAREEXE 0x00317c7c
template class Outcome<OssError, GetBucketRefererResult>;
// ADDRESS: FIRMWAREEXE 0x00317e1c
// ADDRESS: FIRMWAREEXE 0x00317e58
// ADDRESS: FIRMWAREEXE 0x00317e90
template class Outcome<OssError, GetBucketStatResult>;
// ADDRESS: FIRMWAREEXE 0x00318018
// ADDRESS: FIRMWAREEXE 0x00318054
// ADDRESS: FIRMWAREEXE 0x0031808c
template class Outcome<OssError, GetBucketStorageCapacityResult>;
// ADDRESS: FIRMWAREEXE 0x00318454
// ADDRESS: FIRMWAREEXE 0x00318490
// ADDRESS: FIRMWAREEXE 0x003184c8
template class Outcome<OssError, GetBucketTaggingResult>;
// ADDRESS: FIRMWAREEXE 0x00318760
// ADDRESS: FIRMWAREEXE 0x0031879c
// ADDRESS: FIRMWAREEXE 0x003187d4
template class Outcome<OssError, GetBucketVersioningResult>;
// ADDRESS: FIRMWAREEXE 0x00317b00
// ADDRESS: FIRMWAREEXE 0x00317b3c
// ADDRESS: FIRMWAREEXE 0x00317b74
template class Outcome<OssError, GetBucketWebsiteResult>;
// ADDRESS: FIRMWAREEXE 0x00318ce8
// ADDRESS: FIRMWAREEXE 0x00318d24
// ADDRESS: FIRMWAREEXE 0x00318d5c
template class Outcome<OssError, GetBucketWormResult>;
// ADDRESS: FIRMWAREEXE 0x0031acb8
// ADDRESS: FIRMWAREEXE 0x0031acf4
// ADDRESS: FIRMWAREEXE 0x0031ad2c
template class Outcome<OssError, GetLiveChannelHistoryResult>;
// ADDRESS: FIRMWAREEXE 0x0031abb8
// ADDRESS: FIRMWAREEXE 0x0031abf4
// ADDRESS: FIRMWAREEXE 0x0031ac2c
template class Outcome<OssError, GetLiveChannelInfoResult>;
// ADDRESS: FIRMWAREEXE 0x0031aa74
// ADDRESS: FIRMWAREEXE 0x0031aab0
// ADDRESS: FIRMWAREEXE 0x0031aae8
template class Outcome<OssError, GetLiveChannelStatResult>;
// ADDRESS: FIRMWAREEXE 0x0031966c
// ADDRESS: FIRMWAREEXE 0x003196a8
// ADDRESS: FIRMWAREEXE 0x003196e0
template class Outcome<OssError, GetObjectAclResult>;
// ADDRESS: FIRMWAREEXE 0x002ea248
// ADDRESS: FIRMWAREEXE 0x002eb5c8
// ADDRESS: FIRMWAREEXE 0x003191cc
// ADDRESS: FIRMWAREEXE 0x00319208
// ADDRESS: FIRMWAREEXE 0x00319c18
// ADDRESS: FIRMWAREEXE 0x0031a754
// ADDRESS: FIRMWAREEXE 0x0032de90
// ADDRESS: FIRMWAREEXE 0x0032e060
// ADDRESS: FIRMWAREEXE 0x0032e198
// ADDRESS: FIRMWAREEXE 0x0032f148
template class Outcome<OssError, GetObjectResult>;
// ADDRESS: FIRMWAREEXE 0x00319f5c
// ADDRESS: FIRMWAREEXE 0x00319f98
// ADDRESS: FIRMWAREEXE 0x00319fd0
template class Outcome<OssError, GetObjectTaggingResult>;
// ADDRESS: FIRMWAREEXE 0x00319974
// ADDRESS: FIRMWAREEXE 0x003199b0
template class Outcome<OssError, GetSymlinkResult>;
// ADDRESS: FIRMWAREEXE 0x00318668
// ADDRESS: FIRMWAREEXE 0x003186a4
// ADDRESS: FIRMWAREEXE 0x003186dc
template class Outcome<OssError, GetUserQosInfoResult>;
// ADDRESS: FIRMWAREEXE 0x0031a92c
// ADDRESS: FIRMWAREEXE 0x0031a968
template class Outcome<OssError, GetVodPlaylistResult>;
// ADDRESS: FIRMWAREEXE 0x00318bf4
// ADDRESS: FIRMWAREEXE 0x00318c30
template class Outcome<OssError, InitiateBucketWormResult>;
// ADDRESS: FIRMWAREEXE 0x0031a140
// ADDRESS: FIRMWAREEXE 0x0031a17c
// ADDRESS: FIRMWAREEXE 0x0031a1b4
// ADDRESS: FIRMWAREEXE 0x00325654
// ADDRESS: FIRMWAREEXE 0x00325c88
// ADDRESS: FIRMWAREEXE 0x00325ca0
// ADDRESS: FIRMWAREEXE 0x00325cb8
template class Outcome<OssError, InitiateMultipartUploadResult>;
// ADDRESS: FIRMWAREEXE 0x00318af4
// ADDRESS: FIRMWAREEXE 0x00318b30
// ADDRESS: FIRMWAREEXE 0x00318b68
template class Outcome<OssError, ListBucketInventoryConfigurationsResult>;
// ADDRESS: FIRMWAREEXE 0x00317378
// ADDRESS: FIRMWAREEXE 0x003173b4
// ADDRESS: FIRMWAREEXE 0x00317404
template class Outcome<OssError, ListBucketsResult>;
// ADDRESS: FIRMWAREEXE 0x0031ae04
// ADDRESS: FIRMWAREEXE 0x0031ae40
// ADDRESS: FIRMWAREEXE 0x0031ae78
template class Outcome<OssError, ListLiveChannelResult>;
// ADDRESS: FIRMWAREEXE 0x0031a4bc
// ADDRESS: FIRMWAREEXE 0x0031a4f8
// ADDRESS: FIRMWAREEXE 0x0031a530
template class Outcome<OssError, ListMultipartUploadsResult>;
// ADDRESS: FIRMWAREEXE 0x00319114
// ADDRESS: FIRMWAREEXE 0x00319150
// ADDRESS: FIRMWAREEXE 0x00319188
template class Outcome<OssError, ListObjectVersionsResult>;
// ADDRESS: FIRMWAREEXE 0x002ea220
// ADDRESS: FIRMWAREEXE 0x002eb468
// ADDRESS: FIRMWAREEXE 0x00318da0
// ADDRESS: FIRMWAREEXE 0x00318ddc
// ADDRESS: FIRMWAREEXE 0x00318e14
template class Outcome<OssError, ListObjectsResult>;
// ADDRESS: FIRMWAREEXE 0x00318f4c
// ADDRESS: FIRMWAREEXE 0x00318f88
// ADDRESS: FIRMWAREEXE 0x00318fc0
template class Outcome<OssError, ListObjectsV2Result>;
// ADDRESS: FIRMWAREEXE 0x0031a628
// ADDRESS: FIRMWAREEXE 0x0031a664
// ADDRESS: FIRMWAREEXE 0x0031a69c
// ADDRESS: FIRMWAREEXE 0x00325698
// ADDRESS: FIRMWAREEXE 0x00325e34
// ADDRESS: FIRMWAREEXE 0x00325e4c
// ADDRESS: FIRMWAREEXE 0x00325e64
template class Outcome<OssError, ListPartsResult>;
// ADDRESS: FIRMWAREEXE 0x002ea2d0
// ADDRESS: FIRMWAREEXE 0x002ec330
// ADDRESS: FIRMWAREEXE 0x0031959c
// ADDRESS: FIRMWAREEXE 0x003195d8
// ADDRESS: FIRMWAREEXE 0x0031a724
// ADDRESS: FIRMWAREEXE 0x0031a73c
template class Outcome<OssError, ObjectMetaData>;
// ADDRESS: FIRMWAREEXE 0x0031a7dc
// ADDRESS: FIRMWAREEXE 0x0031a818
// ADDRESS: FIRMWAREEXE 0x0031a850
template class Outcome<OssError, PutLiveChannelResult>;
// ADDRESS: FIRMWAREEXE 0x002ea2a8
// ADDRESS: FIRMWAREEXE 0x002eb700
// ADDRESS: FIRMWAREEXE 0x0031924c
// ADDRESS: FIRMWAREEXE 0x00319288
// ADDRESS: FIRMWAREEXE 0x0031a074
// ADDRESS: FIRMWAREEXE 0x00325958
// ADDRESS: FIRMWAREEXE 0x00325970
// ADDRESS: FIRMWAREEXE 0x00325bc4
// ADDRESS: FIRMWAREEXE 0x0032795c
template class Outcome<OssError, PutObjectResult>;
// ADDRESS: FIRMWAREEXE 0x00319a2c
// ADDRESS: FIRMWAREEXE 0x00319a68
template class Outcome<OssError, RestoreObjectResult>;
// ADDRESS: FIRMWAREEXE 0x00316958
// ADDRESS: FIRMWAREEXE 0x003171d4
// ADDRESS: FIRMWAREEXE 0x00317250
// ADDRESS: FIRMWAREEXE 0x003172a4
// ADDRESS: FIRMWAREEXE 0x003172bc
// ADDRESS: FIRMWAREEXE 0x003173ec
template class Outcome<OssError, ServiceResult>;
// ADDRESS: FIRMWAREEXE 0x00319bac
// ADDRESS: FIRMWAREEXE 0x00319be8
template class Outcome<OssError, SetObjectAclResult>;
// ADDRESS: FIRMWAREEXE 0x00319ddc
// ADDRESS: FIRMWAREEXE 0x00319e18
template class Outcome<OssError, SetObjectTaggingResult>;
// ADDRESS: FIRMWAREEXE 0x002ea330
// ADDRESS: FIRMWAREEXE 0x002eb834
// ADDRESS: FIRMWAREEXE 0x0031a1f8
// ADDRESS: FIRMWAREEXE 0x0031a234
// ADDRESS: FIRMWAREEXE 0x00333498
// ADDRESS: FIRMWAREEXE 0x003334b0
// ADDRESS: FIRMWAREEXE 0x003335b4
// ADDRESS: FIRMWAREEXE 0x00333af4
template class Outcome<OssError, UploadPartCopyResult>;
// ADDRESS: FIRMWAREEXE 0x0031756c
// ADDRESS: FIRMWAREEXE 0x0031759c
// ADDRESS: FIRMWAREEXE 0x0031a894
template class Outcome<OssError, VoidResult>;
// ADDRESS: FIRMWAREEXE 0x0031a000
// ADDRESS: FIRMWAREEXE 0x0031a038
template class Outcome<OssError, std::string>;

} // namespace OSS
} // namespace AlibabaCloud

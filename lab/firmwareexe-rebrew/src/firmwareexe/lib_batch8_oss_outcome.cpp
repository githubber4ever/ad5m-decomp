#include <stdint.h>
#include <stddef.h>
#include <utility>
#include <string>
#include <memory>
#include <map>
#include <istream>

// lib_batch8_oss_outcome.cpp — AlibabaCloud::OSS::Outcome<...>
// instantiations (208 VAs, see rebrew-functions.toml file=this) —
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
// Do not resize pad_ without full re-verification.
// pad_ fields are never accessed by name in this TU (only
// sizeof/alignment via Outcome<E,R> + ctor/dtor codegen);
// renaming to guessed upstream members without per-result
// binary evidence would violate the no-guess rule.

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
    uint64_t pad_;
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
    uint64_t pad_;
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
    uint32_t pad_;
};

class DeleteObjectVersionsResult : public OssResult {
public:
    DeleteObjectVersionsResult();
    DeleteObjectVersionsResult(const DeleteObjectVersionsResult &);
    DeleteObjectVersionsResult(DeleteObjectVersionsResult &&);
    ~DeleteObjectVersionsResult();
private:
    uint32_t pad_;
};

class DeleteObjectsResult : public OssResult {
public:
    DeleteObjectsResult();
    DeleteObjectsResult(const DeleteObjectsResult &);
    DeleteObjectsResult(DeleteObjectsResult &&);
    ~DeleteObjectsResult();
private:
    uint32_t pad_;
};

class GetBucketAclResult : public OssResult {
public:
    GetBucketAclResult();
    GetBucketAclResult(const GetBucketAclResult &);
    GetBucketAclResult(GetBucketAclResult &&);
    ~GetBucketAclResult();
private:
    uint32_t pad_;
};

class GetBucketCorsResult : public OssResult {
public:
    GetBucketCorsResult();
    GetBucketCorsResult(const GetBucketCorsResult &);
    GetBucketCorsResult(GetBucketCorsResult &&);
    ~GetBucketCorsResult();
private:
    uint32_t pad_;
};

class GetBucketEncryptionResult : public OssResult {
public:
    GetBucketEncryptionResult();
    GetBucketEncryptionResult(const GetBucketEncryptionResult &);
    GetBucketEncryptionResult(GetBucketEncryptionResult &&);
    ~GetBucketEncryptionResult();
private:
    uint32_t pad_;
};

class GetBucketInfoResult : public OssResult {
public:
    GetBucketInfoResult();
    GetBucketInfoResult(const GetBucketInfoResult &);
    GetBucketInfoResult(GetBucketInfoResult &&);
    ~GetBucketInfoResult();
private:
    uint32_t pad_;
};

class GetBucketInventoryConfigurationResult : public OssResult {
public:
    GetBucketInventoryConfigurationResult();
    GetBucketInventoryConfigurationResult(const GetBucketInventoryConfigurationResult &);
    GetBucketInventoryConfigurationResult(GetBucketInventoryConfigurationResult &&);
    ~GetBucketInventoryConfigurationResult();
private:
    uint32_t pad_;
};

class GetBucketLifecycleResult : public OssResult {
public:
    GetBucketLifecycleResult();
    GetBucketLifecycleResult(const GetBucketLifecycleResult &);
    GetBucketLifecycleResult(GetBucketLifecycleResult &&);
    ~GetBucketLifecycleResult();
private:
    uint32_t pad_;
};

class GetBucketLocationResult : public OssResult {
public:
    GetBucketLocationResult();
    GetBucketLocationResult(const GetBucketLocationResult &);
    GetBucketLocationResult(GetBucketLocationResult &&);
    ~GetBucketLocationResult();
private:
    uint32_t pad_;
};

class GetBucketLoggingResult : public OssResult {
public:
    GetBucketLoggingResult();
    GetBucketLoggingResult(const GetBucketLoggingResult &);
    GetBucketLoggingResult(GetBucketLoggingResult &&);
    ~GetBucketLoggingResult();
private:
    uint32_t pad_;
};

class GetBucketPaymentResult : public OssResult {
public:
    GetBucketPaymentResult();
    GetBucketPaymentResult(const GetBucketPaymentResult &);
    GetBucketPaymentResult(GetBucketPaymentResult &&);
    ~GetBucketPaymentResult();
private:
    uint32_t pad_;
};

class GetBucketPolicyResult : public OssResult {
public:
    GetBucketPolicyResult();
    GetBucketPolicyResult(const GetBucketPolicyResult &);
    GetBucketPolicyResult(GetBucketPolicyResult &&);
    ~GetBucketPolicyResult();
private:
    uint32_t pad_;
};

class GetBucketQosInfoResult : public OssResult {
public:
    GetBucketQosInfoResult();
    GetBucketQosInfoResult(const GetBucketQosInfoResult &);
    GetBucketQosInfoResult(GetBucketQosInfoResult &&);
    ~GetBucketQosInfoResult();
private:
    uint64_t pad_;
};

class GetBucketRefererResult : public OssResult {
public:
    GetBucketRefererResult();
    GetBucketRefererResult(const GetBucketRefererResult &);
    GetBucketRefererResult(GetBucketRefererResult &&);
    ~GetBucketRefererResult();
private:
    uint32_t pad_;
};

class GetBucketStatResult : public OssResult {
public:
    GetBucketStatResult();
    GetBucketStatResult(const GetBucketStatResult &);
    GetBucketStatResult(GetBucketStatResult &&);
    ~GetBucketStatResult();
private:
    uint64_t pad_;
};

class GetBucketStorageCapacityResult : public OssResult {
public:
    GetBucketStorageCapacityResult();
    GetBucketStorageCapacityResult(const GetBucketStorageCapacityResult &);
    GetBucketStorageCapacityResult(GetBucketStorageCapacityResult &&);
    ~GetBucketStorageCapacityResult();
private:
    uint64_t pad_;
};

class GetBucketTaggingResult : public OssResult {
public:
    GetBucketTaggingResult();
    GetBucketTaggingResult(const GetBucketTaggingResult &);
    GetBucketTaggingResult(GetBucketTaggingResult &&);
    ~GetBucketTaggingResult();
private:
    uint32_t pad_;
};

class GetBucketVersioningResult : public OssResult {
public:
    GetBucketVersioningResult();
    GetBucketVersioningResult(const GetBucketVersioningResult &);
    GetBucketVersioningResult(GetBucketVersioningResult &&);
    ~GetBucketVersioningResult();
private:
    uint32_t pad_;
};

class GetBucketWebsiteResult : public OssResult {
public:
    GetBucketWebsiteResult();
    GetBucketWebsiteResult(const GetBucketWebsiteResult &);
    GetBucketWebsiteResult(GetBucketWebsiteResult &&);
    ~GetBucketWebsiteResult();
private:
    uint32_t pad_;
};

class GetBucketWormResult : public OssResult {
public:
    GetBucketWormResult();
    GetBucketWormResult(const GetBucketWormResult &);
    GetBucketWormResult(GetBucketWormResult &&);
    ~GetBucketWormResult();
private:
    uint32_t pad_;
};

class GetLiveChannelHistoryResult : public OssResult {
public:
    GetLiveChannelHistoryResult();
    GetLiveChannelHistoryResult(const GetLiveChannelHistoryResult &);
    GetLiveChannelHistoryResult(GetLiveChannelHistoryResult &&);
    ~GetLiveChannelHistoryResult();
private:
    uint32_t pad_;
};

class GetLiveChannelInfoResult : public OssResult {
public:
    GetLiveChannelInfoResult();
    GetLiveChannelInfoResult(const GetLiveChannelInfoResult &);
    GetLiveChannelInfoResult(GetLiveChannelInfoResult &&);
    ~GetLiveChannelInfoResult();
private:
    uint64_t pad_;
};

class GetLiveChannelStatResult : public OssResult {
public:
    GetLiveChannelStatResult();
    GetLiveChannelStatResult(const GetLiveChannelStatResult &);
    GetLiveChannelStatResult(GetLiveChannelStatResult &&);
    ~GetLiveChannelStatResult();
private:
    uint64_t pad_;
};

class GetObjectAclResult : public OssObjectResult {
public:
    GetObjectAclResult();
    GetObjectAclResult(const GetObjectAclResult &);
    GetObjectAclResult(GetObjectAclResult &&);
    ~GetObjectAclResult();
private:
    uint32_t pad_;
};

class GetObjectResult : public OssObjectResult {
public:
    GetObjectResult();
    GetObjectResult(const GetObjectResult &);
    GetObjectResult(GetObjectResult &&);
    ~GetObjectResult();
private:
    uint32_t pad_;
};

class GetObjectTaggingResult : public OssObjectResult {
public:
    GetObjectTaggingResult();
    GetObjectTaggingResult(const GetObjectTaggingResult &);
    GetObjectTaggingResult(GetObjectTaggingResult &&);
    ~GetObjectTaggingResult();
private:
    uint32_t pad_;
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
    uint64_t pad_;
};

class GetVodPlaylistResult : public OssResult {
public:
    GetVodPlaylistResult();
    GetVodPlaylistResult(const GetVodPlaylistResult &);
    GetVodPlaylistResult(GetVodPlaylistResult &&);
    ~GetVodPlaylistResult();
private:
    uint32_t pad_;
};

class HttpResponse;
class InitiateBucketWormResult : public OssResult {
public:
    InitiateBucketWormResult();
    InitiateBucketWormResult(const InitiateBucketWormResult &);
    InitiateBucketWormResult(InitiateBucketWormResult &&);
    ~InitiateBucketWormResult();
private:
    uint32_t pad_;
};

class InitiateMultipartUploadResult : public OssResult {
public:
    InitiateMultipartUploadResult();
    InitiateMultipartUploadResult(const InitiateMultipartUploadResult &);
    InitiateMultipartUploadResult(InitiateMultipartUploadResult &&);
    ~InitiateMultipartUploadResult();
private:
    uint32_t pad_;
};

class ListBucketInventoryConfigurationsResult : public OssResult {
public:
    ListBucketInventoryConfigurationsResult();
    ListBucketInventoryConfigurationsResult(const ListBucketInventoryConfigurationsResult &);
    ListBucketInventoryConfigurationsResult(ListBucketInventoryConfigurationsResult &&);
    ~ListBucketInventoryConfigurationsResult();
private:
    uint32_t pad_;
};

class ListBucketsResult : public OssResult {
public:
    ListBucketsResult();
    ListBucketsResult(const ListBucketsResult &);
    ListBucketsResult(ListBucketsResult &&);
    ~ListBucketsResult();
private:
    uint32_t pad_;
};

class ListLiveChannelResult : public OssResult {
public:
    ListLiveChannelResult();
    ListLiveChannelResult(const ListLiveChannelResult &);
    ListLiveChannelResult(ListLiveChannelResult &&);
    ~ListLiveChannelResult();
private:
    uint32_t pad_;
};

class ListMultipartUploadsResult : public OssResult {
public:
    ListMultipartUploadsResult();
    ListMultipartUploadsResult(const ListMultipartUploadsResult &);
    ListMultipartUploadsResult(ListMultipartUploadsResult &&);
    ~ListMultipartUploadsResult();
private:
    uint32_t pad_;
};

class ListObjectVersionsResult : public OssResult {
public:
    ListObjectVersionsResult();
    ListObjectVersionsResult(const ListObjectVersionsResult &);
    ListObjectVersionsResult(ListObjectVersionsResult &&);
    ~ListObjectVersionsResult();
private:
    uint32_t pad_;
};

class ListObjectsResult : public OssResult {
public:
    ListObjectsResult();
    ListObjectsResult(const ListObjectsResult &);
    ListObjectsResult(ListObjectsResult &&);
    ~ListObjectsResult();
private:
    uint32_t pad_;
};

class ListObjectsV2Result : public OssResult {
public:
    ListObjectsV2Result();
    ListObjectsV2Result(const ListObjectsV2Result &);
    ListObjectsV2Result(ListObjectsV2Result &&);
    ~ListObjectsV2Result();
private:
    uint32_t pad_;
};

class ListPartsResult : public OssResult {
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

class PutLiveChannelResult : public OssResult {
public:
    PutLiveChannelResult();
    PutLiveChannelResult(const PutLiveChannelResult &);
    PutLiveChannelResult(PutLiveChannelResult &&);
    ~PutLiveChannelResult();
private:
    uint32_t pad_;
};

class PutObjectResult : public OssObjectResult {
public:
    PutObjectResult();
    PutObjectResult(const PutObjectResult &);
    PutObjectResult(PutObjectResult &&);
    ~PutObjectResult();
private:
    // Upstream PutObjectResult.h eTag_/crc64_/content_
    // (+0x10 string, +0x14 uint64_t, +0x1c shared_ptr).
    std::string eTag_;                          // +0x10 (upstream eTag_)
    uint64_t crc64_;                            // +0x14
    std::shared_ptr<std::istream> content_;     // +0x1c (8B)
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

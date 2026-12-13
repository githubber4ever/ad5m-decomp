#include <stdint.h>
#include <stddef.h>
#include <utility>

namespace AlibabaCloud {
namespace OSS {

template<size_t N> struct _MC { uint8_t d_[N]; _MC(); _MC(const _MC&); };
template<size_t N> struct _MM { uint8_t d_[N]; _MM(); _MM(const _MM&); _MM(_MM&&); };
template<size_t N> class _VBaseC { public: _VBaseC(); _VBaseC(const _VBaseC&); virtual ~_VBaseC(); private: uint8_t d_[N]; };
template<size_t N> class _VBaseM { public: _VBaseM(); _VBaseM(const _VBaseM&); _VBaseM(_VBaseM&&); virtual ~_VBaseM(); private: uint8_t d_[N]; };
class _VBaseC0 { public: _VBaseC0(); _VBaseC0(const _VBaseC0&); virtual ~_VBaseC0(); };
class _VBaseM0 { public: _VBaseM0(); _VBaseM0(const _VBaseM0&); _VBaseM0(_VBaseM0&&); virtual ~_VBaseM0(); };

class ServiceRequest {
public:
    ServiceRequest(const ServiceRequest&);
    virtual ~ServiceRequest();
private:
    uint32_t f0_;
    _MC<4> f1_;
    _MC<16> f2_;
    _MC<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x002ea380
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequestC1ERKS1_
ServiceRequest::ServiceRequest(const ServiceRequest&) = default;

class OssRequest : public _VBaseC<44> {
public:
    OssRequest(const OssRequest&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x002ea3e8
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestC1ERKS1_
OssRequest::OssRequest(const OssRequest&) = default;

class OssBucketRequest : public _VBaseC0 {
public:
    OssBucketRequest(const OssBucketRequest&);
private:
};
// ADDRESS: FIRMWAREEXE 0x002ea444
// SYMBOL: _ZN12AlibabaCloud3OSS16OssBucketRequestC1ERKS1_
OssBucketRequest::OssBucketRequest(const OssBucketRequest&) = default;

class OssObjectRequest : public _VBaseC<52> {
public:
    OssObjectRequest(const OssObjectRequest&);
private:
    uint32_t f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x002ea5e8
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequestC1ERKS1_
OssObjectRequest::OssObjectRequest(const OssObjectRequest&) = default;

class PutObjectRequest : public _VBaseC<60> {
public:
    PutObjectRequest(const PutObjectRequest&);
private:
    _MC<8> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x002ea73c
// SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequestC1ERKS1_
PutObjectRequest::PutObjectRequest(const PutObjectRequest&) = default;

class ListObjectsResult : public _VBaseC<8> {
public:
    ListObjectsResult(ListObjectsResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<4> f3_;
    _MM<4> f4_;
    _MM<4> f5_;
    uint8_t f6_;
    uint32_t f7_;
    _MM<12> f8_;
    _MM<4> f9_;
};
// ADDRESS: FIRMWAREEXE 0x002eb38c
// SYMBOL: _ZN12AlibabaCloud3OSS17ListObjectsResultC1EOS1_
ListObjectsResult::ListObjectsResult(ListObjectsResult&&) = default;

class OssObjectResult : public _VBaseC<8> {
public:
    OssObjectResult(const OssObjectResult&);
private:
    _MC<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x002eb4cc
// SYMBOL: _ZN12AlibabaCloud3OSS15OssObjectResultC1ERKS1_
OssObjectResult::OssObjectResult(const OssObjectResult&) = default;

class GetObjectResult : public _VBaseC<12> {
public:
    GetObjectResult(GetObjectResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<48> f2_;
    _MM<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x002eb548
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultC1EOS1_
GetObjectResult::GetObjectResult(GetObjectResult&&) = default;

class UploadPartCopyResult : public _VBaseC<12> {
public:
    UploadPartCopyResult(UploadPartCopyResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
};
// ADDRESS: FIRMWAREEXE 0x002eb7c8
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultC1EOS1_
UploadPartCopyResult::UploadPartCopyResult(UploadPartCopyResult&&) = default;

class MultiCopyObjectRequest : public _VBaseC<104> {
public:
    MultiCopyObjectRequest(const MultiCopyObjectRequest&);
private:
    _MC<4> f0_;
    _MC<4> f1_;
    _MC<4> f2_;
    _MC<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x0031658c
// SYMBOL: _ZN12AlibabaCloud3OSS22MultiCopyObjectRequestC1ERKS1_
MultiCopyObjectRequest::MultiCopyObjectRequest(const MultiCopyObjectRequest&) = default;

class ServiceResult {
public:
    ServiceResult(const ServiceResult&);
    virtual ~ServiceResult();
private:
    _MC<4> f0_;
    _MC<8> f1_;
    _MC<24> f2_;
    uint32_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x003168f0
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResultC1ERKS1_
ServiceResult::ServiceResult(const ServiceResult&) = default;

class ListBucketsResult : public _VBaseC<8> {
public:
    ListBucketsResult(ListBucketsResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    uint8_t f3_;
    uint32_t f4_;
    _MM<4> f5_;
};
// ADDRESS: FIRMWAREEXE 0x003172e8
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultC1EOS1_
ListBucketsResult::ListBucketsResult(ListBucketsResult&&) = default;

class VoidResult : public _VBaseC0 {
public:
    VoidResult(const VoidResult&);
private:
};
// ADDRESS: FIRMWAREEXE 0x00317534
// SYMBOL: _ZN12AlibabaCloud3OSS10VoidResultC1ERKS1_
VoidResult::VoidResult(const VoidResult&) = default;

class GetBucketAclResult : public _VBaseC<8> {
public:
    GetBucketAclResult(GetBucketAclResult&&);
private:
    _MM<8> f0_;
    uint32_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x003175e0
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultC1EOS1_
GetBucketAclResult::GetBucketAclResult(GetBucketAclResult&&) = default;

class GetBucketLocationResult : public _VBaseC<8> {
public:
    GetBucketLocationResult(GetBucketLocationResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x003176e8
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultC1EOS1_
GetBucketLocationResult::GetBucketLocationResult(GetBucketLocationResult&&) = default;

class GetBucketInfoResult : public _VBaseC<8> {
public:
    GetBucketInfoResult(GetBucketInfoResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<4> f3_;
    _MM<4> f4_;
    uint32_t f5_;
    uint32_t f6_;
    _MM<8> f7_;
    uint32_t f8_;
    _MM<4> f9_;
    uint32_t f10_;
    _MM<4> f11_;
    uint32_t f12_;
};
// ADDRESS: FIRMWAREEXE 0x003177e8
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketInfoResultC1EOS1_
GetBucketInfoResult::GetBucketInfoResult(GetBucketInfoResult&&) = default;

class GetBucketLoggingResult : public _VBaseC<8> {
public:
    GetBucketLoggingResult(GetBucketLoggingResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00317990
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultC1EOS1_
GetBucketLoggingResult::GetBucketLoggingResult(GetBucketLoggingResult&&) = default;

class GetBucketWebsiteResult : public _VBaseC<8> {
public:
    GetBucketWebsiteResult(GetBucketWebsiteResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00317aa4
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultC1EOS1_
GetBucketWebsiteResult::GetBucketWebsiteResult(GetBucketWebsiteResult&&) = default;

class GetBucketRefererResult : public _VBaseC<8> {
public:
    GetBucketRefererResult(GetBucketRefererResult&&);
private:
    _MM<12> f0_;
    uint8_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x00317bb8
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultC1EOS1_
GetBucketRefererResult::GetBucketRefererResult(GetBucketRefererResult&&) = default;

class GetBucketLifecycleResult : public _VBaseC<8> {
public:
    GetBucketLifecycleResult(GetBucketLifecycleResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00317cc0
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultC1EOS1_
GetBucketLifecycleResult::GetBucketLifecycleResult(GetBucketLifecycleResult&&) = default;

class GetBucketCorsResult : public _VBaseC<8> {
public:
    GetBucketCorsResult(GetBucketCorsResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00317ed4
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultC1EOS1_
GetBucketCorsResult::GetBucketCorsResult(GetBucketCorsResult&&) = default;

class GetBucketPolicyResult : public _VBaseC<8> {
public:
    GetBucketPolicyResult(GetBucketPolicyResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x003180d0
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultC1EOS1_
GetBucketPolicyResult::GetBucketPolicyResult(GetBucketPolicyResult&&) = default;

class GetBucketPaymentResult : public _VBaseC<8> {
public:
    GetBucketPaymentResult(GetBucketPaymentResult&&);
private:
    uint32_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x003181d0
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultC1EOS1_
GetBucketPaymentResult::GetBucketPaymentResult(GetBucketPaymentResult&&) = default;

class GetBucketEncryptionResult : public _VBaseC<8> {
public:
    GetBucketEncryptionResult(GetBucketEncryptionResult&&);
private:
    uint32_t f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x003182c8
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultC1EOS1_
GetBucketEncryptionResult::GetBucketEncryptionResult(GetBucketEncryptionResult&&) = default;

class GetBucketTaggingResult : public _VBaseC<8> {
public:
    GetBucketTaggingResult(GetBucketTaggingResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x0031840c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultC1EOS1_
GetBucketTaggingResult::GetBucketTaggingResult(GetBucketTaggingResult&&) = default;

class GetBucketVersioningResult : public _VBaseC<8> {
public:
    GetBucketVersioningResult(GetBucketVersioningResult&&);
private:
    uint32_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318720
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultC1EOS1_
GetBucketVersioningResult::GetBucketVersioningResult(GetBucketVersioningResult&&) = default;

class GetBucketInventoryConfigurationResult : public _VBaseC<8> {
public:
    GetBucketInventoryConfigurationResult(GetBucketInventoryConfigurationResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318990
// SYMBOL: _ZN12AlibabaCloud3OSS37GetBucketInventoryConfigurationResultC1EOS1_
GetBucketInventoryConfigurationResult::GetBucketInventoryConfigurationResult(GetBucketInventoryConfigurationResult&&) = default;

class InitiateBucketWormResult : public _VBaseC<8> {
public:
    InitiateBucketWormResult(InitiateBucketWormResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00318bac
// SYMBOL: _ZN12AlibabaCloud3OSS24InitiateBucketWormResultC1EOS1_
InitiateBucketWormResult::InitiateBucketWormResult(InitiateBucketWormResult&&) = default;

class GetBucketWormResult : public _VBaseC<8> {
public:
    GetBucketWormResult(GetBucketWormResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    uint32_t f3_;
};
// ADDRESS: FIRMWAREEXE 0x00318c74
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultC1EOS1_
GetBucketWormResult::GetBucketWormResult(GetBucketWormResult&&) = default;

class DeleteObjectResult : public _VBaseC<12> {
public:
    DeleteObjectResult(DeleteObjectResult&&);
private:
    uint8_t f0_;
};
// ADDRESS: FIRMWAREEXE 0x003192cc
// SYMBOL: _ZN12AlibabaCloud3OSS18DeleteObjectResultC1EOS1_
DeleteObjectResult::DeleteObjectResult(DeleteObjectResult&&) = default;

class GetObjectAclResult : public _VBaseC<12> {
public:
    GetObjectAclResult(GetObjectAclResult&&);
private:
    _MM<8> f0_;
    uint32_t f1_;
};
// ADDRESS: FIRMWAREEXE 0x0031961c
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultC1EOS1_
GetObjectAclResult::GetObjectAclResult(GetObjectAclResult&&) = default;

class CopyObjectResult : public _VBaseC<12> {
public:
    CopyObjectResult(CopyObjectResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
};
// ADDRESS: FIRMWAREEXE 0x0031982c
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultC1EOS1_
CopyObjectResult::CopyObjectResult(CopyObjectResult&&) = default;

class GetSymlinkResult : public _VBaseC<12> {
public:
    GetSymlinkResult(GetSymlinkResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00319918
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultC1EOS1_
GetSymlinkResult::GetSymlinkResult(GetSymlinkResult&&) = default;

class RestoreObjectResult : public _VBaseC0 {
public:
    RestoreObjectResult(RestoreObjectResult&&);
private:
};
// ADDRESS: FIRMWAREEXE 0x003199f4
// SYMBOL: _ZN12AlibabaCloud3OSS19RestoreObjectResultC1EOS1_
RestoreObjectResult::RestoreObjectResult(RestoreObjectResult&&) = default;

class CreateSymlinkResult : public _VBaseC<12> {
public:
    CreateSymlinkResult(CreateSymlinkResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00319aac
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultC1EOS1_
CreateSymlinkResult::CreateSymlinkResult(CreateSymlinkResult&&) = default;

class SetObjectAclResult : public _VBaseC0 {
public:
    SetObjectAclResult(SetObjectAclResult&&);
private:
};
// ADDRESS: FIRMWAREEXE 0x00319b74
// SYMBOL: _ZN12AlibabaCloud3OSS18SetObjectAclResultC1EOS1_
SetObjectAclResult::SetObjectAclResult(SetObjectAclResult&&) = default;

class SetObjectTaggingResult : public _VBaseC0 {
public:
    SetObjectTaggingResult(SetObjectTaggingResult&&);
private:
};
// ADDRESS: FIRMWAREEXE 0x00319da4
// SYMBOL: _ZN12AlibabaCloud3OSS22SetObjectTaggingResultC1EOS1_
SetObjectTaggingResult::SetObjectTaggingResult(SetObjectTaggingResult&&) = default;

class DeleteObjectTaggingResult : public _VBaseC0 {
public:
    DeleteObjectTaggingResult(DeleteObjectTaggingResult&&);
private:
};
// ADDRESS: FIRMWAREEXE 0x00319e5c
// SYMBOL: _ZN12AlibabaCloud3OSS25DeleteObjectTaggingResultC1EOS1_
DeleteObjectTaggingResult::DeleteObjectTaggingResult(DeleteObjectTaggingResult&&) = default;

class GetObjectTaggingResult : public _VBaseC<12> {
public:
    GetObjectTaggingResult(GetObjectTaggingResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x00319f14
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultC1EOS1_
GetObjectTaggingResult::GetObjectTaggingResult(GetObjectTaggingResult&&) = default;

class InitiateMultipartUploadResult : public _VBaseC<8> {
public:
    InitiateMultipartUploadResult(InitiateMultipartUploadResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<4> f3_;
};
// ADDRESS: FIRMWAREEXE 0x0031a0c0
// SYMBOL: _ZN12AlibabaCloud3OSS29InitiateMultipartUploadResultC1EOS1_
InitiateMultipartUploadResult::InitiateMultipartUploadResult(InitiateMultipartUploadResult&&) = default;

class PutLiveChannelResult : public _VBaseC<8> {
public:
    PutLiveChannelResult(PutLiveChannelResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x0031a780
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultC1EOS1_
PutLiveChannelResult::PutLiveChannelResult(PutLiveChannelResult&&) = default;

class GetVodPlaylistResult : public _VBaseC<8> {
public:
    GetVodPlaylistResult(GetVodPlaylistResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x0031a8e4
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultC1EOS1_
GetVodPlaylistResult::GetVodPlaylistResult(GetVodPlaylistResult&&) = default;

class GetLiveChannelHistoryResult : public _VBaseC<8> {
public:
    GetLiveChannelHistoryResult(GetLiveChannelHistoryResult&&);
private:
    _MM<4> f0_;
};
// ADDRESS: FIRMWAREEXE 0x0031ac70
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultC1EOS1_
GetLiveChannelHistoryResult::GetLiveChannelHistoryResult(GetLiveChannelHistoryResult&&) = default;

class ListLiveChannelResult : public _VBaseC<8> {
public:
    ListLiveChannelResult(ListLiveChannelResult&&);
private:
    _MM<4> f0_;
    _MM<4> f1_;
    _MM<4> f2_;
    _MM<12> f3_;
    uint32_t f4_;
    uint8_t f5_;
};
// ADDRESS: FIRMWAREEXE 0x0031ad70
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultC1EOS1_
ListLiveChannelResult::ListLiveChannelResult(ListLiveChannelResult&&) = default;

class HeadObjectRequest : public _VBaseC0 {
public:
    HeadObjectRequest(const HeadObjectRequest&);
private:
};
// ADDRESS: FIRMWAREEXE 0x00333358
// SYMBOL: _ZN12AlibabaCloud3OSS17HeadObjectRequestC1ERKS1_
HeadObjectRequest::HeadObjectRequest(const HeadObjectRequest&) = default;

class HttpMessage {
public:
    HttpMessage(const HttpMessage&);
    virtual ~HttpMessage();
private:
    _MC<24> f0_;
    _MC<4> f1_;
};
// ADDRESS: FIRMWAREEXE 0x00352854
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessageC1ERKS1_
HttpMessage::HttpMessage(const HttpMessage&) = default;

} // namespace OSS
} // namespace AlibabaCloud

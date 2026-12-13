#include <stdint.h>
#include <stddef.h>
#include <string>
#include <functional>
#include <memory>
#include <iostream>
#include <map>
#include <mutex>
#include <condition_variable>
#include <atomic>

namespace AlibabaCloud {
namespace OSS {

struct caseInsensitiveLess {
    bool operator()(const std::string &lhs, const std::string &rhs) const;
};

struct TransferProgress {
    std::function<void(unsigned long, long, long, void *)> Handler;
    void *UserData;
    ~TransferProgress();
};

typedef std::function<std::shared_ptr<std::iostream>()> IOStreamFactory;
typedef std::map<std::string, std::string, caseInsensitiveLess> HeaderCollection;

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
// SYMBOL: _ZN12AlibabaCloud3OSS13RetryStrategyD1Ev
AlibabaCloud::OSS::RetryStrategy::~RetryStrategy() {}

class ServiceRequest {
public:
    virtual ~ServiceRequest();
private:
    int flags_;                         // +0x04
    std::string path_;                  // +0x08
    IOStreamFactory responseStreamFactory_; // +0x0c
    TransferProgress transferProgress_; // +0x1c
};
// ADDRESS: FIRMWAREEXE 0x002d7be0
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequestD1Ev
AlibabaCloud::OSS::ServiceRequest::~ServiceRequest() {}

class OssRequest : public ServiceRequest {
public:
    virtual ~OssRequest();
protected:
    std::string bucket_; // +0x30
    std::string key_;    // +0x34
};
// ADDRESS: FIRMWAREEXE 0x002d7c54
// SYMBOL: _ZN12AlibabaCloud3OSS10OssRequestD1Ev
AlibabaCloud::OSS::OssRequest::~OssRequest() {}

class OssBucketRequest : public OssRequest {
public:
    virtual ~OssBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002db68c
// SYMBOL: _ZN12AlibabaCloud3OSS16OssBucketRequestD1Ev
AlibabaCloud::OSS::OssBucketRequest::~OssBucketRequest() {}

class LiveChannelRequest : public OssRequest {
public:
    virtual ~LiveChannelRequest();
protected:
    std::string channelName_; // +0x38
};
// ADDRESS: FIRMWAREEXE 0x002dd278
// SYMBOL: _ZN12AlibabaCloud3OSS18LiveChannelRequestD1Ev
AlibabaCloud::OSS::LiveChannelRequest::~LiveChannelRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequestD1Ev
AlibabaCloud::OSS::OssResumableBaseRequest::~OssResumableBaseRequest() {}

class OssClientImpl;
class OssClient {
public:
    virtual ~OssClient();
protected:
    std::shared_ptr<OssClientImpl> client_;
};
// ADDRESS: FIRMWAREEXE 0x002de19c
// SYMBOL: _ZN12AlibabaCloud3OSS9OssClientD1Ev
AlibabaCloud::OSS::OssClient::~OssClient() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS20UploadPartCopyResultD1Ev
AlibabaCloud::OSS::UploadPartCopyResult::~UploadPartCopyResult() {}

class HeadObjectRequest : public _VBase {
public:
    virtual ~HeadObjectRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f12a8
// SYMBOL: _ZN12AlibabaCloud3OSS17HeadObjectRequestD1Ev
AlibabaCloud::OSS::HeadObjectRequest::~HeadObjectRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS15GetObjectResultD1Ev
AlibabaCloud::OSS::GetObjectResult::~GetObjectResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS25ListObjectVersionsRequestD1Ev
AlibabaCloud::OSS::ListObjectVersionsRequest::~ListObjectVersionsRequest() {}

class GetBucketAclResult : public _VBase {
public:
    virtual ~GetBucketAclResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f1418
// SYMBOL: _ZN12AlibabaCloud3OSS18GetBucketAclResultD1Ev
AlibabaCloud::OSS::GetBucketAclResult::~GetBucketAclResult() {}

class DeleteBucketRequest : public _VBase {
public:
    virtual ~DeleteBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1480
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteBucketRequestD1Ev
AlibabaCloud::OSS::DeleteBucketRequest::~DeleteBucketRequest() {}

class GetObjectMetaRequest : public _VBase {
public:
    virtual ~GetObjectMetaRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f14dc
// SYMBOL: _ZN12AlibabaCloud3OSS20GetObjectMetaRequestD1Ev
AlibabaCloud::OSS::GetObjectMetaRequest::~GetObjectMetaRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS18ListBucketsRequestD1Ev
AlibabaCloud::OSS::ListBucketsRequest::~ListBucketsRequest() {}

class CreateBucketRequest : public _VBase {
public:
    virtual ~CreateBucketRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f15b4
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateBucketRequestD1Ev
AlibabaCloud::OSS::CreateBucketRequest::~CreateBucketRequest() {}

class SetBucketAclRequest : public _VBase {
public:
    virtual ~SetBucketAclRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1610
// SYMBOL: _ZN12AlibabaCloud3OSS19SetBucketAclRequestD1Ev
AlibabaCloud::OSS::SetBucketAclRequest::~SetBucketAclRequest() {}

class SetBucketLoggingRequest : public _VBase {
public:
    virtual ~SetBucketLoggingRequest();
private:
    uint8_t p0_[52];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f166c
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketLoggingRequestD1Ev
AlibabaCloud::OSS::SetBucketLoggingRequest::~SetBucketLoggingRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketWebsiteRequestD1Ev
AlibabaCloud::OSS::SetBucketWebsiteRequest::~SetBucketWebsiteRequest() {}

class SetBucketRefererRequest : public _VBase {
public:
    virtual ~SetBucketRefererRequest();
private:
    uint8_t p0_[56];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f174c
// SYMBOL: _ZN12AlibabaCloud3OSS23SetBucketRefererRequestD1Ev
AlibabaCloud::OSS::SetBucketRefererRequest::~SetBucketRefererRequest() {}

class SetBucketCorsRequest : public _VBase {
public:
    virtual ~SetBucketCorsRequest();
private:
    uint8_t p0_[52];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f17b4
// SYMBOL: _ZN12AlibabaCloud3OSS20SetBucketCorsRequestD1Ev
AlibabaCloud::OSS::SetBucketCorsRequest::~SetBucketCorsRequest() {}

class SetBucketStorageCapacityRequest : public _VBase {
public:
    virtual ~SetBucketStorageCapacityRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f181c
// SYMBOL: _ZN12AlibabaCloud3OSS31SetBucketStorageCapacityRequestD1Ev
AlibabaCloud::OSS::SetBucketStorageCapacityRequest::~SetBucketStorageCapacityRequest() {}

class DeleteBucketLoggingRequest : public _VBase {
public:
    virtual ~DeleteBucketLoggingRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1878
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteBucketLoggingRequestD1Ev
AlibabaCloud::OSS::DeleteBucketLoggingRequest::~DeleteBucketLoggingRequest() {}

class DeleteBucketWebsiteRequest : public _VBase {
public:
    virtual ~DeleteBucketWebsiteRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f18d4
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteBucketWebsiteRequestD1Ev
AlibabaCloud::OSS::DeleteBucketWebsiteRequest::~DeleteBucketWebsiteRequest() {}

class DeleteBucketLifecycleRequest : public _VBase {
public:
    virtual ~DeleteBucketLifecycleRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1930
// SYMBOL: _ZN12AlibabaCloud3OSS28DeleteBucketLifecycleRequestD1Ev
AlibabaCloud::OSS::DeleteBucketLifecycleRequest::~DeleteBucketLifecycleRequest() {}

class DeleteBucketCorsRequest : public _VBase {
public:
    virtual ~DeleteBucketCorsRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f198c
// SYMBOL: _ZN12AlibabaCloud3OSS23DeleteBucketCorsRequestD1Ev
AlibabaCloud::OSS::DeleteBucketCorsRequest::~DeleteBucketCorsRequest() {}

class GetBucketAclRequest : public _VBase {
public:
    virtual ~GetBucketAclRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f19e8
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketAclRequestD1Ev
AlibabaCloud::OSS::GetBucketAclRequest::~GetBucketAclRequest() {}

class GetBucketLocationRequest : public _VBase {
public:
    virtual ~GetBucketLocationRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1a44
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLocationRequestD1Ev
AlibabaCloud::OSS::GetBucketLocationRequest::~GetBucketLocationRequest() {}

class GetBucketLoggingRequest : public _VBase {
public:
    virtual ~GetBucketLoggingRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1afc
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLoggingRequestD1Ev
AlibabaCloud::OSS::GetBucketLoggingRequest::~GetBucketLoggingRequest() {}

class GetBucketWebsiteRequest : public _VBase {
public:
    virtual ~GetBucketWebsiteRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1b58
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketWebsiteRequestD1Ev
AlibabaCloud::OSS::GetBucketWebsiteRequest::~GetBucketWebsiteRequest() {}

class GetBucketRefererRequest : public _VBase {
public:
    virtual ~GetBucketRefererRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1bb4
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketRefererRequestD1Ev
AlibabaCloud::OSS::GetBucketRefererRequest::~GetBucketRefererRequest() {}

class GetBucketLifecycleRequest : public _VBase {
public:
    virtual ~GetBucketLifecycleRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1c10
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketLifecycleRequestD1Ev
AlibabaCloud::OSS::GetBucketLifecycleRequest::~GetBucketLifecycleRequest() {}

class GetBucketStatRequest : public _VBase {
public:
    virtual ~GetBucketStatRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1c6c
// SYMBOL: _ZN12AlibabaCloud3OSS20GetBucketStatRequestD1Ev
AlibabaCloud::OSS::GetBucketStatRequest::~GetBucketStatRequest() {}

class GetBucketCorsRequest : public _VBase {
public:
    virtual ~GetBucketCorsRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1cc8
// SYMBOL: _ZN12AlibabaCloud3OSS20GetBucketCorsRequestD1Ev
AlibabaCloud::OSS::GetBucketCorsRequest::~GetBucketCorsRequest() {}

class GetBucketStorageCapacityRequest : public _VBase {
public:
    virtual ~GetBucketStorageCapacityRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1d24
// SYMBOL: _ZN12AlibabaCloud3OSS31GetBucketStorageCapacityRequestD1Ev
AlibabaCloud::OSS::GetBucketStorageCapacityRequest::~GetBucketStorageCapacityRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequestD1Ev
AlibabaCloud::OSS::GetObjectRequest::~GetObjectRequest() {}

class DeleteObjectsRequest : public _VBase {
public:
    virtual ~DeleteObjectsRequest();
private:
    uint8_t p0_[56];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f1e24
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequestD1Ev
AlibabaCloud::OSS::DeleteObjectsRequest::~DeleteObjectsRequest() {}

class DeleteObjectVersionsRequest : public _VBase {
public:
    virtual ~DeleteObjectVersionsRequest();
private:
    uint8_t p0_[56];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f1e94
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequestD1Ev
AlibabaCloud::OSS::DeleteObjectVersionsRequest::~DeleteObjectVersionsRequest() {}

class RestoreObjectRequest : public _VBase {
public:
    virtual ~RestoreObjectRequest();
private:
};
// ADDRESS: FIRMWAREEXE 0x002f1f04
// SYMBOL: _ZN12AlibabaCloud3OSS20RestoreObjectRequestD1Ev
AlibabaCloud::OSS::RestoreObjectRequest::~RestoreObjectRequest() {}

class GetObjectByUrlRequest : public _VBase {
public:
    virtual ~GetObjectByUrlRequest();
private:
    uint8_t p0_[44];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x002f1f60
// SYMBOL: _ZN12AlibabaCloud3OSS21GetObjectByUrlRequestD1Ev
AlibabaCloud::OSS::GetObjectByUrlRequest::~GetObjectByUrlRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS21PutObjectByUrlRequestD1Ev
AlibabaCloud::OSS::PutObjectByUrlRequest::~PutObjectByUrlRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequestD1Ev
AlibabaCloud::OSS::UploadPartRequest::~UploadPartRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequestD1Ev
AlibabaCloud::OSS::UploadPartCopyRequest::~UploadPartCopyRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS17CopyObjectRequestD1Ev
AlibabaCloud::OSS::CopyObjectRequest::~CopyObjectRequest() {}

class Credentials {
public:
    ~Credentials();
private:
    std::string accessKeyId_;
    std::string accessKeySecret_;
    std::string sessionToken_;
};

class CredentialsProvider {
public:
    virtual ~CredentialsProvider();
};

class SimpleCredentialsProvider : public CredentialsProvider {
public:
    virtual ~SimpleCredentialsProvider();
private:
    Credentials credentials_;
};
// ADDRESS: FIRMWAREEXE 0x002f4678
// SYMBOL: _ZN12AlibabaCloud3OSS25SimpleCredentialsProviderD1Ev
AlibabaCloud::OSS::SimpleCredentialsProvider::~SimpleCredentialsProvider() {}

// ADDRESS: FIRMWAREEXE 0x002f4770
// SYMBOL: _ZN12AlibabaCloud3OSS19CredentialsProviderD1Ev
AlibabaCloud::OSS::CredentialsProvider::~CredentialsProvider() {}

class HttpMessage {
public:
    virtual ~HttpMessage();
private:
    HeaderCollection headers_;
    std::shared_ptr<std::iostream> body_;
};

class Url {
public:
    ~Url();
private:
    std::string scheme_;
    std::string userName_;
    std::string password_;
    std::string host_;
    std::string path_;
    int port_;
    std::string query_;
    std::string fragment_;
};

enum HttpMethod { HttpGet, HttpHead, HttpPost, HttpPut, HttpDelete, HttpConnect, HttpOptions, HttpPatch, HttpTrace };

class HttpRequest : public HttpMessage {
public:
    virtual ~HttpRequest();
private:
    HttpMethod method_;                     // +0x24
    Url url_;                               // +0x28
    IOStreamFactory responseStreamFactory_; // +0x48
    TransferProgress transferProgress_;     // +0x58
    bool hasCheckCrc64_;                    // +0x6c
    uint64_t crc64Result_;                  // +0x70 (align 8)
    int64_t transferedBytes_;
    bool chunkedEncoding_;
};
// ADDRESS: FIRMWAREEXE 0x002f85b4
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpRequestD1Ev
AlibabaCloud::OSS::HttpRequest::~HttpRequest() {}

class HttpResponse : public HttpMessage {
public:
    virtual ~HttpResponse();
private:
    std::shared_ptr<HttpRequest> request_;
    int statusCode_;
    std::string statusMsg_;
};
// ADDRESS: FIRMWAREEXE 0x002f89e8
// SYMBOL: _ZN12AlibabaCloud3OSS12HttpResponseD1Ev
AlibabaCloud::OSS::HttpResponse::~HttpResponse() {}

class ServiceResult {
public:
    virtual ~ServiceResult();
private:
    std::string requestId_;
    std::shared_ptr<std::iostream> payload_;
    HeaderCollection headerCollection_;
    int responseCode_;
};
// ADDRESS: FIRMWAREEXE 0x00315d08
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResultD1Ev
AlibabaCloud::OSS::ServiceResult::~ServiceResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS21ListLiveChannelResultD1Ev
AlibabaCloud::OSS::ListLiveChannelResult::~ListLiveChannelResult() {}

class GetLiveChannelHistoryResult : public _VBase {
public:
    virtual ~GetLiveChannelHistoryResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f00c
// SYMBOL: _ZN12AlibabaCloud3OSS27GetLiveChannelHistoryResultD1Ev
AlibabaCloud::OSS::GetLiveChannelHistoryResult::~GetLiveChannelHistoryResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS24GetLiveChannelStatResultD1Ev
AlibabaCloud::OSS::GetLiveChannelStatResult::~GetLiveChannelStatResult() {}

class GetVodPlaylistResult : public _VBase {
public:
    virtual ~GetVodPlaylistResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f174
// SYMBOL: _ZN12AlibabaCloud3OSS20GetVodPlaylistResultD1Ev
AlibabaCloud::OSS::GetVodPlaylistResult::~GetVodPlaylistResult() {}

class PutLiveChannelResult : public _VBase {
public:
    virtual ~PutLiveChannelResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x0031f1dc
// SYMBOL: _ZN12AlibabaCloud3OSS20PutLiveChannelResultD1Ev
AlibabaCloud::OSS::PutLiveChannelResult::~PutLiveChannelResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS15ListPartsResultD1Ev
AlibabaCloud::OSS::ListPartsResult::~ListPartsResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS26ListMultipartUploadsResultD1Ev
AlibabaCloud::OSS::ListMultipartUploadsResult::~ListMultipartUploadsResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS29CompleteMultipartUploadResultD1Ev
AlibabaCloud::OSS::CompleteMultipartUploadResult::~CompleteMultipartUploadResult() {}

class DeleteObjectTaggingResult : public _VBase {
public:
    virtual ~DeleteObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f4a4
// SYMBOL: _ZN12AlibabaCloud3OSS25DeleteObjectTaggingResultD1Ev
AlibabaCloud::OSS::DeleteObjectTaggingResult::~DeleteObjectTaggingResult() {}

class GetObjectTaggingResult : public _VBase {
public:
    virtual ~GetObjectTaggingResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f500
// SYMBOL: _ZN12AlibabaCloud3OSS22GetObjectTaggingResultD1Ev
AlibabaCloud::OSS::GetObjectTaggingResult::~GetObjectTaggingResult() {}

class SetObjectTaggingResult : public _VBase {
public:
    virtual ~SetObjectTaggingResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f568
// SYMBOL: _ZN12AlibabaCloud3OSS22SetObjectTaggingResultD1Ev
AlibabaCloud::OSS::SetObjectTaggingResult::~SetObjectTaggingResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS28CreateSelectObjectMetaResultD1Ev
AlibabaCloud::OSS::CreateSelectObjectMetaResult::~CreateSelectObjectMetaResult() {}

class SetObjectAclResult : public _VBase {
public:
    virtual ~SetObjectAclResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f640
// SYMBOL: _ZN12AlibabaCloud3OSS18SetObjectAclResultD1Ev
AlibabaCloud::OSS::SetObjectAclResult::~SetObjectAclResult() {}

class CreateSymlinkResult : public _VBase {
public:
    virtual ~CreateSymlinkResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f69c
// SYMBOL: _ZN12AlibabaCloud3OSS19CreateSymlinkResultD1Ev
AlibabaCloud::OSS::CreateSymlinkResult::~CreateSymlinkResult() {}

class RestoreObjectResult : public _VBase {
public:
    virtual ~RestoreObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f704
// SYMBOL: _ZN12AlibabaCloud3OSS19RestoreObjectResultD1Ev
AlibabaCloud::OSS::RestoreObjectResult::~RestoreObjectResult() {}

class GetSymlinkResult : public _VBase {
public:
    virtual ~GetSymlinkResult();
private:
    uint8_t p0_[12];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x0031f760
// SYMBOL: _ZN12AlibabaCloud3OSS16GetSymlinkResultD1Ev
AlibabaCloud::OSS::GetSymlinkResult::~GetSymlinkResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResultD1Ev
AlibabaCloud::OSS::CopyObjectResult::~CopyObjectResult() {}

class AppendObjectResult : public _VBase {
public:
    virtual ~AppendObjectResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031f84c
// SYMBOL: _ZN12AlibabaCloud3OSS18AppendObjectResultD1Ev
AlibabaCloud::OSS::AppendObjectResult::~AppendObjectResult() {}

class GetObjectAclResult : public _VBase {
public:
    virtual ~GetObjectAclResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f8a8
// SYMBOL: _ZN12AlibabaCloud3OSS18GetObjectAclResultD1Ev
AlibabaCloud::OSS::GetObjectAclResult::~GetObjectAclResult() {}

class DeleteObjectVersionsResult : public _VBase {
public:
    virtual ~DeleteObjectVersionsResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f910
// SYMBOL: _ZN12AlibabaCloud3OSS26DeleteObjectVersionsResultD1Ev
AlibabaCloud::OSS::DeleteObjectVersionsResult::~DeleteObjectVersionsResult() {}

class DeleteObjectsResult : public _VBase {
public:
    virtual ~DeleteObjectsResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031f978
// SYMBOL: _ZN12AlibabaCloud3OSS19DeleteObjectsResultD1Ev
AlibabaCloud::OSS::DeleteObjectsResult::~DeleteObjectsResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS24ListObjectVersionsResultD1Ev
AlibabaCloud::OSS::ListObjectVersionsResult::~ListObjectVersionsResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS19ListObjectsV2ResultD1Ev
AlibabaCloud::OSS::ListObjectsV2Result::~ListObjectsV2Result() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketWormResultD1Ev
AlibabaCloud::OSS::GetBucketWormResult::~GetBucketWormResult() {}

class GetBucketVersioningResult : public _VBase {
public:
    virtual ~GetBucketVersioningResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031fd20
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketVersioningResultD1Ev
AlibabaCloud::OSS::GetBucketVersioningResult::~GetBucketVersioningResult() {}

class GetBucketTaggingResult : public _VBase {
public:
    virtual ~GetBucketTaggingResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031fe40
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketTaggingResultD1Ev
AlibabaCloud::OSS::GetBucketTaggingResult::~GetBucketTaggingResult() {}

class GetBucketEncryptionResult : public _VBase {
public:
    virtual ~GetBucketEncryptionResult();
private:
    uint8_t p0_[12];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031fea8
// SYMBOL: _ZN12AlibabaCloud3OSS25GetBucketEncryptionResultD1Ev
AlibabaCloud::OSS::GetBucketEncryptionResult::~GetBucketEncryptionResult() {}

class GetBucketPaymentResult : public _VBase {
public:
    virtual ~GetBucketPaymentResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031ff10
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketPaymentResultD1Ev
AlibabaCloud::OSS::GetBucketPaymentResult::~GetBucketPaymentResult() {}

class GetBucketPolicyResult : public _VBase {
public:
    virtual ~GetBucketPolicyResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0031ff6c
// SYMBOL: _ZN12AlibabaCloud3OSS21GetBucketPolicyResultD1Ev
AlibabaCloud::OSS::GetBucketPolicyResult::~GetBucketPolicyResult() {}

class GetBucketStorageCapacityResult : public _VBase {
public:
    virtual ~GetBucketStorageCapacityResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0031ffd4
// SYMBOL: _ZN12AlibabaCloud3OSS30GetBucketStorageCapacityResultD1Ev
AlibabaCloud::OSS::GetBucketStorageCapacityResult::~GetBucketStorageCapacityResult() {}

class GetBucketCorsResult : public _VBase {
public:
    virtual ~GetBucketCorsResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00320030
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketCorsResultD1Ev
AlibabaCloud::OSS::GetBucketCorsResult::~GetBucketCorsResult() {}

class GetBucketStatResult : public _VBase {
public:
    virtual ~GetBucketStatResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x00320098
// SYMBOL: _ZN12AlibabaCloud3OSS19GetBucketStatResultD1Ev
AlibabaCloud::OSS::GetBucketStatResult::~GetBucketStatResult() {}

class GetBucketLifecycleResult : public _VBase {
public:
    virtual ~GetBucketLifecycleResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x003200f4
// SYMBOL: _ZN12AlibabaCloud3OSS24GetBucketLifecycleResultD1Ev
AlibabaCloud::OSS::GetBucketLifecycleResult::~GetBucketLifecycleResult() {}

class GetBucketRefererResult : public _VBase {
public:
    virtual ~GetBucketRefererResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0032015c
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketRefererResultD1Ev
AlibabaCloud::OSS::GetBucketRefererResult::~GetBucketRefererResult() {}

class GetBucketWebsiteResult : public _VBase {
public:
    virtual ~GetBucketWebsiteResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x003201c4
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketWebsiteResultD1Ev
AlibabaCloud::OSS::GetBucketWebsiteResult::~GetBucketWebsiteResult() {}

class GetBucketLoggingResult : public _VBase {
public:
    virtual ~GetBucketLoggingResult();
private:
    uint8_t p0_[8];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x00320234
// SYMBOL: _ZN12AlibabaCloud3OSS22GetBucketLoggingResultD1Ev
AlibabaCloud::OSS::GetBucketLoggingResult::~GetBucketLoggingResult() {}

class GetBucketLocationResult : public _VBase {
public:
    virtual ~GetBucketLocationResult();
private:
    uint8_t p0_[8];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00320350
// SYMBOL: _ZN12AlibabaCloud3OSS23GetBucketLocationResultD1Ev
AlibabaCloud::OSS::GetBucketLocationResult::~GetBucketLocationResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS17ListBucketsResultD1Ev
AlibabaCloud::OSS::ListBucketsResult::~ListBucketsResult() {}

class VoidResult : public _VBase {
public:
    virtual ~VoidResult();
private:
};
// ADDRESS: FIRMWAREEXE 0x0032043c
// SYMBOL: _ZN12AlibabaCloud3OSS10VoidResultD1Ev
AlibabaCloud::OSS::VoidResult::~VoidResult() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequestD1Ev
AlibabaCloud::OSS::DownloadObjectRequest::~DownloadObjectRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS22MultiCopyObjectRequestD1Ev
AlibabaCloud::OSS::MultiCopyObjectRequest::~MultiCopyObjectRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS30CompleteMultipartUploadRequestD1Ev
AlibabaCloud::OSS::CompleteMultipartUploadRequest::~CompleteMultipartUploadRequest() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS16ListPartsRequestD1Ev
AlibabaCloud::OSS::ListPartsRequest::~ListPartsRequest() {}

class HmacSha1Signer : public _VBase {
public:
    virtual ~HmacSha1Signer();
private:
};
// ADDRESS: FIRMWAREEXE 0x0034ffb4
// SYMBOL: _ZN12AlibabaCloud3OSS14HmacSha1SignerD1Ev
AlibabaCloud::OSS::HmacSha1Signer::~HmacSha1Signer() {}

class Signer {
public:
    virtual ~Signer();
private:
    int type_;
    std::string name_;
    std::string version_;
};
// ADDRESS: FIRMWAREEXE 0x00350124
// SYMBOL: _ZN12AlibabaCloud3OSS6SignerD1Ev
AlibabaCloud::OSS::Signer::~Signer() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS6ClientD1Ev
AlibabaCloud::OSS::Client::~Client() {}

class HttpClient {
public:
    virtual ~HttpClient();
protected:
    std::atomic<bool> disable_;
    std::mutex requestLock_;
    std::condition_variable requestSignal_;
};
// ADDRESS: FIRMWAREEXE 0x00351fdc
// SYMBOL: _ZN12AlibabaCloud3OSS10HttpClientD1Ev
AlibabaCloud::OSS::HttpClient::~HttpClient() {}

// ADDRESS: FIRMWAREEXE 0x00352aa4
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessageD1Ev
AlibabaCloud::OSS::HttpMessage::~HttpMessage() {}

class Executor {
public:
    virtual ~Executor();
private:
};
// ADDRESS: FIRMWAREEXE 0x00355614
// SYMBOL: _ZN12AlibabaCloud3OSS8ExecutorD1Ev
AlibabaCloud::OSS::Executor::~Executor() {}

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
// SYMBOL: _ZN12AlibabaCloud3OSS19SelectObjectRequestD1Ev
AlibabaCloud::OSS::SelectObjectRequest::~SelectObjectRequest() {}

class OutputFormat {
public:
    virtual ~OutputFormat();
private:
};
// ADDRESS: FIRMWAREEXE 0x0036aba0
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormatD1Ev
AlibabaCloud::OSS::OutputFormat::~OutputFormat() {}

class JSONOutputFormat : public _VBase {
public:
    virtual ~JSONOutputFormat();
private:
    uint8_t p0_[4];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x0036abf4
// SYMBOL: _ZN12AlibabaCloud3OSS16JSONOutputFormatD1Ev
AlibabaCloud::OSS::JSONOutputFormat::~JSONOutputFormat() {}

class CSVOutputFormat : public _VBase {
public:
    virtual ~CSVOutputFormat();
private:
    uint8_t p0_[4];
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x0036ac5c
// SYMBOL: _ZN12AlibabaCloud3OSS15CSVOutputFormatD1Ev
AlibabaCloud::OSS::CSVOutputFormat::~CSVOutputFormat() {}

class GenerateRTMPSignedUrlRequest : public _VBase {
public:
    virtual ~GenerateRTMPSignedUrlRequest();
private:
    uint8_t p0_[56];
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00371a18
// SYMBOL: _ZN12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequestD1Ev
AlibabaCloud::OSS::GenerateRTMPSignedUrlRequest::~GenerateRTMPSignedUrlRequest() {}

class InventorySSEKMS {
public:
    ~InventorySSEKMS();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00315ecc
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMSD1Ev
AlibabaCloud::OSS::InventorySSEKMS::~InventorySSEKMS() {}

class InventoryFilter {
public:
    ~InventoryFilter();
private:
    _M m0_;
};
// ADDRESS: FIRMWAREEXE 0x00315f48
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilterD1Ev
AlibabaCloud::OSS::InventoryFilter::~InventoryFilter() {}

class InventoryEncryption {
public:
    ~InventoryEncryption();
private:
    uint8_t p0_[4];
    InventorySSEKMS m0_;
    uint8_t p1_[3];
};
// ADDRESS: FIRMWAREEXE 0x00315ee8
// SYMBOL: _ZN12AlibabaCloud3OSS19InventoryEncryptionD1Ev
AlibabaCloud::OSS::InventoryEncryption::~InventoryEncryption() {}

class InventoryOSSBucketDestination {
public:
    ~InventoryOSSBucketDestination();
private:
    uint32_t m0_;
    _M m1_;
    _M m2_;
    _M m3_;
    _M m4_;
    InventoryEncryption m5_;
};
// ADDRESS: FIRMWAREEXE 0x00315f04
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestinationD1Ev
AlibabaCloud::OSS::InventoryOSSBucketDestination::~InventoryOSSBucketDestination() {}

class InventoryDestination {
public:
    ~InventoryDestination();
private:
    InventoryOSSBucketDestination m0_;
};
// ADDRESS: FIRMWAREEXE 0x00315f64
// SYMBOL: _ZN12AlibabaCloud3OSS20InventoryDestinationD1Ev
AlibabaCloud::OSS::InventoryDestination::~InventoryDestination() {}

class InventoryConfiguration {
public:
    ~InventoryConfiguration();
private:
    _M m0_;
    uint8_t p0_[3];
    InventoryFilter m1_;
    InventoryDestination m2_;
    uint32_t m3_;
    uint32_t m4_;
    _M m5_;
};
// ADDRESS: FIRMWAREEXE 0x00315f80
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfigurationD1Ev
AlibabaCloud::OSS::InventoryConfiguration::~InventoryConfiguration() {}

class ObjectIdentifier {
public:
    ~ObjectIdentifier();
private:
    _M m0_;
    _M m1_;
};
// ADDRESS: FIRMWAREEXE 0x002f453c
// SYMBOL: _ZN12AlibabaCloud3OSS16ObjectIdentifierD1Ev
AlibabaCloud::OSS::ObjectIdentifier::~ObjectIdentifier() {}

} // namespace OSS
} // namespace AlibabaCloud

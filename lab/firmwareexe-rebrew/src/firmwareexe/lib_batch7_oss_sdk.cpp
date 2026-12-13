#include <stdint.h>
#include <stddef.h>
#include <string>

namespace AlibabaCloud {
namespace OSS {

class CORSRule {
public:
    void setMaxAgeSeconds(int v);
    int MaxAgeSeconds() const;
    const std::string &AllowedOrigins() const;
    const std::string &AllowedMethods() const;
    const std::string &AllowedHeaders() const;
    const std::string &ExposeHeaders() const;
private:
    std::string field_0_;
    uint8_t pad0_[0x4];
    std::string field_8_;
    uint8_t pad1_[0x4];
    std::string field_10_;
    uint8_t pad2_[0x4];
    std::string field_18_;
    uint8_t pad3_[0x4];
    int field_20_;
};

class CSVOutputFormat {
public:
    void setRecordDelimiter(const std::string &v);
    void setFieldDelimiter(const std::string &v);
    const std::string &FieldDelimiter() const;
    const std::string &RecordDelimiter() const;
private:
    uint8_t pad0_[0x8];
    std::string field_8_;
    std::string field_c_;
};

class Client {
public:
    const std::string &configuration() const;
private:
    uint8_t pad0_[0x14];
    std::string field_14_;
};

class CompleteMultipartUploadRequest {
public:
    void setUploadId(const std::string &v);
    std::string &MetaData();
private:
    uint8_t pad0_[0x4c];
    std::string field_4c_;
    uint8_t pad1_[0x8];
    std::string field_58_;
};

class CompleteMultipartUploadResult {
public:
    const std::string &Location() const;
    const std::string &Key() const;
    const std::string &Bucket() const;
    const std::string &ETag() const;
    const std::string &EncodingType() const;
    const std::string &Content() const;
private:
    uint8_t pad0_[0x10];
    std::string field_10_;
    std::string field_14_;
    std::string field_18_;
    std::string field_1c_;
    std::string field_20_;
    uint8_t pad1_[0xc];
    std::string field_30_;
};

class CopyObjectResult {
public:
    void setEtag(const std::string &v);
    void setLastModified(const std::string &v);
    void setVersionId(const std::string &v);
    void setRequestId(const std::string &v);
private:
    uint8_t pad0_[0x8];
    std::string field_8_;
    std::string field_c_;
    std::string field_10_;
    std::string field_14_;
};

class DeleteObjectResult {
public:
    bool DeleteMarker() const;
private:
    uint8_t pad0_[0x10];
    bool field_10_;
};

class DeleteObjectVersionsRequest {
public:
    void setQuiet(bool v);
    void setEncodingType(const std::string &v);
    bool Quiet() const;
    const std::string &EncodingType() const;
    const std::string &Objects() const;
private:
    uint8_t pad0_[0x38];
    bool field_38_;
    uint8_t pad1_[0x3];
    std::string field_3c_;
    std::string field_40_;
};

class DeleteObjectVersionsResult {
public:
    bool Quiet() const;
    const std::string &DeletedObjects() const;
private:
    uint8_t pad0_[0xc];
    bool field_c_;
    uint8_t pad1_[0x3];
    std::string field_10_;
};

class DeleteObjectsRequest {
public:
    void setQuiet(bool v);
    void setEncodingType(const std::string &v);
    bool Quiet() const;
    const std::string &EncodingType() const;
    const std::string &KeyList() const;
private:
    uint8_t pad0_[0x38];
    bool field_38_;
    uint8_t pad1_[0x3];
    std::string field_3c_;
    std::string field_40_;
};

class DeleteObjectsResult {
public:
    bool Quiet() const;
    const std::string &keyList() const;
private:
    uint8_t pad0_[0xc];
    bool field_c_;
    uint8_t pad1_[0x3];
    std::string field_10_;
};

class DeletedObject {
public:
    void setDeleteMarker(bool v);
    void setKey(const std::string &v);
    void setVersionId(const std::string &v);
    void setDeleteMarkerVersionId(const std::string &v);
private:
    std::string field_0_;
    std::string field_4_;
    std::string field_8_;
    bool field_c_;
};

class DownloadObjectRequest {
public:
    void setModifiedSinceConstraint(const std::string &v);
    void setUnmodifiedSinceConstraint(const std::string &v);
    bool RangeIsSet() const;
    const std::string &FilePath() const;
    const std::string &TempFilePath() const;
    const std::string &FilePathW() const;
    const std::string &ModifiedSinceConstraint() const;
    const std::string &UnmodifiedSinceConstraint() const;
    const std::string &MatchingETagsConstraint() const;
    const std::string &NonmatchingETagsConstraint() const;
    const std::string &ResponseHeaderParameters() const;
    const std::string &TempFilePathW() const;
private:
    uint8_t pad0_[0x6c];
    bool field_6c_;
    uint8_t pad1_[0x13];
    std::string field_80_;
    std::string field_84_;
    std::string field_88_;
    uint8_t pad2_[0x8];
    std::string field_94_;
    uint8_t pad3_[0x8];
    std::string field_a0_;
    std::string field_a4_;
    uint8_t pad4_[0x8];
    std::string field_b0_;
    uint8_t pad5_[0x14];
    std::string field_c8_;
    std::string field_cc_;
};

class GeneratePresignedUrlRequest {
public:
    void setBucket(const std::string &v);
    void setKey(const std::string &v);
private:
    std::string field_0_;
    std::string field_4_;
};

class GenerateRTMPSignedUrlRequest {
public:
    void setExpires(unsigned long long v);
    void setPlayList(const std::string &v);
    const std::string &PlayList() const;
private:
    uint8_t pad0_[0x3c];
    std::string field_3c_;
    unsigned long long field_40_;
};

class GetLiveChannelHistoryResult {
public:
    const std::string &LiveRecordList() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
};

class GetLiveChannelInfoResult {
public:
    uint32_t Status() const;
    const std::string &Description() const;
    const std::string &Type() const;
    const std::string &PlaylistName() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
    uint32_t field_10_;
    std::string field_14_;
    std::string field_18_;
};

class GetLiveChannelStatResult {
public:
    uint32_t Status() const;
    uint32_t Width() const;
    uint32_t Height() const;
    const std::string &ConnectedTime() const;
    const std::string &RemoteAddr() const;
    const std::string &VideoCodec() const;
    const std::string &AudioCodec() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
    uint32_t field_10_;
    std::string field_14_;
    uint32_t field_18_;
    uint32_t field_1c_;
    uint8_t pad1_[0x10];
    std::string field_30_;
    uint8_t pad2_[0x14];
    std::string field_48_;
};

class GetObjectRequest {
public:
    void setTrafficLimit(unsigned long long v);
    void setModifiedSinceConstraint(const std::string &v);
    void setUnmodifiedSinceConstraint(const std::string &v);
    void setProcess(const std::string &v);
    void setUserAgent(const std::string &v);
private:
    uint8_t pad0_[0x54];
    std::string field_54_;
    std::string field_58_;
    uint8_t pad1_[0x18];
    std::string field_74_;
    uint8_t pad2_[0x18];
    unsigned long long field_90_;
    uint8_t pad3_[0x4];
    std::string field_9c_;
};

class GetObjectResult {
public:
    const std::string &Metadata() const;
private:
    uint8_t pad0_[0x18];
    std::string field_18_;
};

class GetVodPlaylistResult {
public:
    const std::string &PlaylistContent() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
};

class HttpMessage {
public:
    std::string &Body();
private:
    uint8_t pad0_[0x1c];
    std::string field_1c_;
};

class HttpRequest {
public:
    const std::string &ResponseStreamFactory() const;
    const std::string &TransferProgress() const;
private:
    uint8_t pad0_[0x48];
    std::string field_48_;
    uint8_t pad1_[0xc];
    std::string field_58_;
};

class InitiateMultipartUploadRequest {
public:
    void setSequential(bool v);
    std::string &MetaData();
private:
    uint8_t pad0_[0x40];
    std::string field_40_;
    uint8_t pad1_[0x31];
    bool field_75_;
};

class InitiateMultipartUploadResult {
public:
    const std::string &UploadId() const;
private:
    uint8_t pad0_[0x14];
    std::string field_14_;
};

class InventoryConfiguration {
public:
    void setIsEnabled(bool v);
    void setId(const std::string &v);
private:
    std::string field_0_;
    bool field_4_;
};

class InventoryFilter {
public:
    void setPrefix(const std::string &v);
private:
    std::string field_0_;
};

class InventoryOSSBucketDestination {
public:
    void setAccountId(const std::string &v);
    void setRoleArn(const std::string &v);
    void setBucket(const std::string &v);
    void setPrefix(const std::string &v);
private:
    uint8_t pad0_[0x4];
    std::string field_4_;
    std::string field_8_;
    std::string field_c_;
    std::string field_10_;
};

class InventorySSEKMS {
public:
    void setKeyId(const std::string &v);
private:
    std::string field_0_;
};

class JSONOutputFormat {
public:
    void setRecordDelimiter(const std::string &v);
    const std::string &RecordDelimiter() const;
private:
    uint8_t pad0_[0x8];
    std::string field_8_;
};

class LifeCycleExpiration {
public:
    uint32_t Days() const;
    const std::string &CreatedBeforeDate() const;
private:
    uint32_t field_0_;
    std::string field_4_;
};

class LifeCycleTransition {
public:
    uint32_t StorageClass() const;
    std::string &Expiration();
    const std::string &Expiration() const;
private:
    std::string field_0_;
    uint8_t pad0_[0x4];
    uint32_t field_8_;
};

class LifecycleRule {
public:
    void setExpiredObjectDeleteMarker(bool v);
    void setID(const std::string &v);
    void setPrefix(const std::string &v);
    std::string &Expiration();
    std::string &AbortMultipartUpload();
    std::string &NoncurrentVersionExpiration();
private:
    std::string field_0_;
    std::string field_4_;
    uint8_t pad0_[0x4];
    std::string field_c_;
    uint8_t pad1_[0x10];
    std::string field_20_;
    uint8_t pad2_[0x10];
    bool field_34_;
    uint8_t pad3_[0x3];
    std::string field_38_;
};

class ListLiveChannelResult {
public:
    uint32_t MaxKeys() const;
    bool IsTruncated() const;
    const std::string &Marker() const;
    const std::string &Prefix() const;
    const std::string &NextMarker() const;
    const std::string &LiveChannelList() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
    std::string field_10_;
    std::string field_14_;
    std::string field_18_;
    uint8_t pad1_[0x8];
    uint32_t field_24_;
    bool field_28_;
};

class ListPartsRequest {
public:
    void setUploadId(const std::string &v);
private:
    uint8_t pad0_[0x40];
    std::string field_40_;
};

class ListPartsResult {
public:
    uint32_t MaxParts() const;
    uint32_t PartNumberMarker() const;
    uint32_t NextPartNumberMarker() const;
    bool IsTruncated() const;
    const std::string &UploadId() const;
    const std::string &Key() const;
    const std::string &Bucket() const;
    const std::string &EncodingType() const;
    const std::string &PartList() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
    uint32_t field_10_;
    uint32_t field_14_;
    uint32_t field_18_;
    std::string field_1c_;
    std::string field_20_;
    std::string field_24_;
    bool field_28_;
    uint8_t pad1_[0x3];
    std::string field_2c_;
};

class LiveChannelRequest {
public:
    void setBucket(const std::string &v);
    const std::string &Bucket() const;
    const std::string &ChannelName() const;
private:
    uint8_t pad0_[0x30];
    std::string field_30_;
    uint8_t pad1_[0x4];
    std::string field_38_;
};

class MultiCopyObjectRequest {
public:
    const std::string &SrcBucket() const;
    const std::string &SrcKey() const;
    const std::string &MetaData() const;
    const std::string &EncodingType() const;
private:
    uint8_t pad0_[0x6c];
    std::string field_6c_;
    std::string field_70_;
    std::string field_74_;
    std::string field_78_;
};

class ObjectIdentifier {
public:
    const std::string &Key() const;
    const std::string &VersionId() const;
private:
    std::string field_0_;
    std::string field_4_;
};

class ObjectMetaData {
public:
    std::string &HttpMetaData();
    const std::string &HttpMetaData() const;
    std::string &UserMetaData();
    const std::string &UserMetaData() const;
private:
    std::string field_0_;
    uint8_t pad0_[0x14];
    std::string field_18_;
};

class OssBucketRequest {
public:
    void setBucket(const std::string &v);
private:
    uint8_t pad0_[0x30];
    std::string field_30_;
};

class OssObjectRequest {
public:
    void setBucket(const std::string &v);
    void setKey(const std::string &v);
    void setVersionId(const std::string &v);
    uint32_t RequestPayer() const;
    const std::string &VersionId() const;
private:
    uint8_t pad0_[0x30];
    std::string field_30_;
    std::string field_34_;
    uint32_t field_38_;
    std::string field_3c_;
};

class OssObjectResult {
public:
    const std::string &VersionId() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
};

class OssRequest {
public:
    const std::string &bucket() const;
    const std::string &key() const;
private:
    uint8_t pad0_[0x30];
    std::string field_30_;
    std::string field_34_;
};

class OssResult {
public:
    bool ParseDone();
    const std::string &RequestId() const;
private:
    uint8_t pad0_[0x4];
    bool field_4_;
    uint8_t pad1_[0x3];
    std::string field_8_;
};

class OssResumableBaseRequest {
public:
    void setPartSize(unsigned long long v);
    void setObjectSize(unsigned long long v);
    void setThreadNum(unsigned int v);
    void setTrafficLimit(unsigned long long v);
    void setBucket(const std::string &v);
    void setKey(const std::string &v);
    void setObjectMtime(const std::string &v);
    void setVersionId(const std::string &v);
    uint32_t ThreadNum() const;
    uint32_t RequestPayer() const;
    const std::string &CheckpointDir() const;
    const std::string &CheckpointDirW() const;
    const std::string &ObjectMtime() const;
    const std::string &VersionId() const;
private:
    uint8_t pad0_[0x30];
    std::string field_30_;
    std::string field_34_;
    unsigned long long field_38_;
    unsigned long long field_40_;
    uint32_t field_48_;
    std::string field_4c_;
    std::string field_50_;
    std::string field_54_;
    uint32_t field_58_;
    uint8_t pad1_[0x4];
    unsigned long long field_60_;
    std::string field_68_;
};

class OutputFormat {
public:
    void setEnablePayloadCrc(bool v);
    void setKeepAllColumns(bool v);
    void setOutputHeader(bool v);
    void setOutputRawData(bool v);
    bool OutputRawData() const;
    bool KeepAllColumns() const;
    bool EnablePayloadCrc() const;
    bool OutputHeader() const;
private:
    uint8_t pad0_[0x4];
    bool field_4_;
    bool field_5_;
    bool field_6_;
    bool field_7_;
};

class PutLiveChannelResult {
public:
    const std::string &PublishUrl() const;
    const std::string &PlayUrl() const;
private:
    uint8_t pad0_[0xc];
    std::string field_c_;
    std::string field_10_;
};

class PutObjectRequest {
public:
    std::string &MetaData();
private:
    uint8_t pad0_[0x48];
    std::string field_48_;
};

class PutObjectResult {
public:
    const std::string &ETag() const;
    const std::string &Content() const;
private:
    uint8_t pad0_[0x10];
    std::string field_10_;
    uint8_t pad1_[0xc];
    std::string field_20_;
};

class QosConfiguration {
public:
    void setTotalUploadBandwidth(long long v);
    void setIntranetUploadBandwidth(long long v);
    void setExtranetUploadBandwidth(long long v);
    void setTotalDownloadBandwidth(long long v);
    void setIntranetDownloadBandwidth(long long v);
    void setExtranetDownloadBandwidth(long long v);
    void setTotalQps(long long v);
    void setIntranetQps(long long v);
    void setExtranetQps(long long v);
private:
    long long field_0_;
    long long field_8_;
    long long field_10_;
    long long field_18_;
    long long field_20_;
    long long field_28_;
    long long field_30_;
    long long field_38_;
    long long field_40_;
};

class RestoreObjectRequest {
public:
    void setDays(unsigned int v);
private:
    uint8_t pad0_[0x40];
    uint32_t field_40_;
};

class ServiceRequest {
public:
    void setFlags(int v);
    void setPath(const std::string &v);
    int Flags() const;
    const std::string &ResponseStreamFactory() const;
    const std::string &TransferProgress() const;
private:
    uint8_t pad0_[0x4];
    int field_4_;
    std::string field_8_;
    std::string field_c_;
    uint8_t pad1_[0xc];
    std::string field_1c_;
};

class ServiceResult {
public:
    void setResponseCode(int v);
    void setRequestId(const std::string &v);
    const std::string &RequestId() const;
    const std::string &payload() const;
    const std::string &headerCollection() const;
private:
    uint8_t pad0_[0x4];
    std::string field_4_;
    std::string field_8_;
    uint8_t pad1_[0x4];
    std::string field_10_;
    uint8_t pad2_[0x14];
    int field_28_;
};

class SignUtils {
public:
    const std::string &CanonicalString() const;
private:
    uint8_t pad0_[0x4];
    std::string field_4_;
};

class Signer {
public:
    uint32_t type() const;
private:
    uint8_t pad0_[0x4];
    uint32_t field_4_;
};

class Tag {
public:
    void setKey(const std::string &v);
    void setValue(const std::string &v);
    const std::string &Key() const;
    const std::string &Value() const;
private:
    std::string field_0_;
    std::string field_4_;
};

class UploadObjectRequest {
public:
    const std::string &FilePath() const;
    const std::string &MetaData() const;
    const std::string &FilePathW() const;
    const std::string &EncodingType() const;
private:
    uint8_t pad0_[0x6c];
    std::string field_6c_;
    uint8_t pad1_[0x8];
    std::string field_78_;
    uint8_t pad2_[0x2c];
    std::string field_a8_;
    std::string field_ac_;
};

class UploadPartCopyRequest {
public:
    void setPartNumber(unsigned int v);
    void setTrafficLimit(unsigned long long v);
    void setUploadId(const std::string &v);
private:
    uint8_t pad0_[0x40];
    std::string field_40_;
    uint8_t pad1_[0x8];
    uint32_t field_4c_;
    uint8_t pad2_[0x38];
    unsigned long long field_88_;
};

class UploadPartCopyResult {
public:
    const std::string &LastModified() const;
    const std::string &ETag() const;
private:
    uint8_t pad0_[0x10];
    std::string field_10_;
    std::string field_14_;
};

class UploadPartRequest {
public:
    void setPartNumber(int v);
    void setTrafficLimit(unsigned long long v);
    void setUploadId(const std::string &v);
    void setUserAgent(const std::string &v);
    int PartNumber() const;
private:
    uint8_t pad0_[0x40];
    int field_40_;
    std::string field_44_;
    uint8_t pad1_[0x18];
    unsigned long long field_60_;
    std::string field_68_;
};

// ADDRESS: FIRMWAREEXE 0x0035d4a4
void CORSRule::setMaxAgeSeconds(int v)
{
    field_20_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00304b20
int CORSRule::MaxAgeSeconds() const
{
    return field_20_;
}

// ADDRESS: FIRMWAREEXE 0x00304ac4
const std::string &CORSRule::AllowedOrigins() const
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x00304ad8
const std::string &CORSRule::AllowedMethods() const
{
    return field_8_;
}

// ADDRESS: FIRMWAREEXE 0x00304af0
const std::string &CORSRule::AllowedHeaders() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x00304b08
const std::string &CORSRule::ExposeHeaders() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x0036a324
void CSVOutputFormat::setRecordDelimiter(const std::string &v)
{
    field_8_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a340
void CSVOutputFormat::setFieldDelimiter(const std::string &v)
{
    field_c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a35c
const std::string &CSVOutputFormat::FieldDelimiter() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x0036a374
const std::string &CSVOutputFormat::RecordDelimiter() const
{
    return field_8_;
}

// ADDRESS: FIRMWAREEXE 0x00350448
const std::string &Client::configuration() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x0036d358
void CompleteMultipartUploadRequest::setUploadId(const std::string &v)
{
    field_4c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036d558
std::string &CompleteMultipartUploadRequest::MetaData()
{
    return field_58_;
}

// ADDRESS: FIRMWAREEXE 0x0036c698
const std::string &CompleteMultipartUploadResult::Location() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x0036c6b0
const std::string &CompleteMultipartUploadResult::Key() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x0036c6c8
const std::string &CompleteMultipartUploadResult::Bucket() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x0036c6e0
const std::string &CompleteMultipartUploadResult::ETag() const
{
    return field_1c_;
}

// ADDRESS: FIRMWAREEXE 0x0036c6f8
const std::string &CompleteMultipartUploadResult::EncodingType() const
{
    return field_20_;
}

// ADDRESS: FIRMWAREEXE 0x0036c72c
const std::string &CompleteMultipartUploadResult::Content() const
{
    return field_30_;
}

// ADDRESS: FIRMWAREEXE 0x003332d0
void CopyObjectResult::setEtag(const std::string &v)
{
    field_10_ = v;
}

// ADDRESS: FIRMWAREEXE 0x003332ec
void CopyObjectResult::setLastModified(const std::string &v)
{
    field_14_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00333308
void CopyObjectResult::setVersionId(const std::string &v)
{
    field_c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00333324
void CopyObjectResult::setRequestId(const std::string &v)
{
    field_8_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00362d8c
bool DeleteObjectResult::DeleteMarker() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x00309028
void DeleteObjectVersionsRequest::setQuiet(bool v)
{
    field_38_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00309044
void DeleteObjectVersionsRequest::setEncodingType(const std::string &v)
{
    field_3c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00308f90
bool DeleteObjectVersionsRequest::Quiet() const
{
    return field_38_;
}

// ADDRESS: FIRMWAREEXE 0x00308fa8
const std::string &DeleteObjectVersionsRequest::EncodingType() const
{
    return field_3c_;
}

// ADDRESS: FIRMWAREEXE 0x00308ff8
const std::string &DeleteObjectVersionsRequest::Objects() const
{
    return field_40_;
}

// ADDRESS: FIRMWAREEXE 0x00365054
bool DeleteObjectVersionsResult::Quiet() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x0036506c
const std::string &DeleteObjectVersionsResult::DeletedObjects() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x003074b0
void DeleteObjectsRequest::setQuiet(bool v)
{
    field_38_ = v;
}

// ADDRESS: FIRMWAREEXE 0x003074cc
void DeleteObjectsRequest::setEncodingType(const std::string &v)
{
    field_3c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00307468
bool DeleteObjectsRequest::Quiet() const
{
    return field_38_;
}

// ADDRESS: FIRMWAREEXE 0x00307480
const std::string &DeleteObjectsRequest::EncodingType() const
{
    return field_3c_;
}

// ADDRESS: FIRMWAREEXE 0x00307498
const std::string &DeleteObjectsRequest::KeyList() const
{
    return field_40_;
}

// ADDRESS: FIRMWAREEXE 0x0036600c
bool DeleteObjectsResult::Quiet() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x00366024
const std::string &DeleteObjectsResult::keyList() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x00365174
void DeletedObject::setDeleteMarker(bool v)
{
    field_c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00365120
void DeletedObject::setKey(const std::string &v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036513c
void DeletedObject::setVersionId(const std::string &v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00365158
void DeletedObject::setDeleteMarkerVersionId(const std::string &v)
{
    field_8_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00328e54
void DownloadObjectRequest::setModifiedSinceConstraint(const std::string &v)
{
    field_80_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00328e70
void DownloadObjectRequest::setUnmodifiedSinceConstraint(const std::string &v)
{
    field_84_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00316174
bool DownloadObjectRequest::RangeIsSet() const
{
    return field_6c_;
}

// ADDRESS: FIRMWAREEXE 0x0031612c
const std::string &DownloadObjectRequest::FilePath() const
{
    return field_a0_;
}

// ADDRESS: FIRMWAREEXE 0x00316144
const std::string &DownloadObjectRequest::TempFilePath() const
{
    return field_a4_;
}

// ADDRESS: FIRMWAREEXE 0x0031615c
const std::string &DownloadObjectRequest::FilePathW() const
{
    return field_c8_;
}

// ADDRESS: FIRMWAREEXE 0x003161c4
const std::string &DownloadObjectRequest::ModifiedSinceConstraint() const
{
    return field_80_;
}

// ADDRESS: FIRMWAREEXE 0x003161dc
const std::string &DownloadObjectRequest::UnmodifiedSinceConstraint() const
{
    return field_84_;
}

// ADDRESS: FIRMWAREEXE 0x003161f4
const std::string &DownloadObjectRequest::MatchingETagsConstraint() const
{
    return field_88_;
}

// ADDRESS: FIRMWAREEXE 0x0031620c
const std::string &DownloadObjectRequest::NonmatchingETagsConstraint() const
{
    return field_94_;
}

// ADDRESS: FIRMWAREEXE 0x00316224
const std::string &DownloadObjectRequest::ResponseHeaderParameters() const
{
    return field_b0_;
}

// ADDRESS: FIRMWAREEXE 0x0032da64
const std::string &DownloadObjectRequest::TempFilePathW() const
{
    return field_cc_;
}

// ADDRESS: FIRMWAREEXE 0x0030acc4
void GeneratePresignedUrlRequest::setBucket(const std::string &v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0030ace0
void GeneratePresignedUrlRequest::setKey(const std::string &v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00371918
void GenerateRTMPSignedUrlRequest::setExpires(unsigned long long v)
{
    field_40_ = v;
}

// ADDRESS: FIRMWAREEXE 0x003718fc
void GenerateRTMPSignedUrlRequest::setPlayList(const std::string &v)
{
    field_3c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00371938
const std::string &GenerateRTMPSignedUrlRequest::PlayList() const
{
    return field_3c_;
}

// ADDRESS: FIRMWAREEXE 0x00370f8c
const std::string &GetLiveChannelHistoryResult::LiveRecordList() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x00370bb8
uint32_t GetLiveChannelInfoResult::Status() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x00370ba0
const std::string &GetLiveChannelInfoResult::Description() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x00370bd0
const std::string &GetLiveChannelInfoResult::Type() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x00370c20
const std::string &GetLiveChannelInfoResult::PlaylistName() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x0037063c
uint32_t GetLiveChannelStatResult::Status() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x00370684
uint32_t GetLiveChannelStatResult::Width() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x0037069c
uint32_t GetLiveChannelStatResult::Height() const
{
    return field_1c_;
}

// ADDRESS: FIRMWAREEXE 0x00370654
const std::string &GetLiveChannelStatResult::ConnectedTime() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x0037066c
const std::string &GetLiveChannelStatResult::RemoteAddr() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x003706ec
const std::string &GetLiveChannelStatResult::VideoCodec() const
{
    return field_30_;
}

// ADDRESS: FIRMWAREEXE 0x0037073c
const std::string &GetLiveChannelStatResult::AudioCodec() const
{
    return field_48_;
}

// ADDRESS: FIRMWAREEXE 0x00308118
void GetObjectRequest::setTrafficLimit(unsigned long long v)
{
    field_90_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00307fe8
void GetObjectRequest::setModifiedSinceConstraint(const std::string &v)
{
    field_54_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00308004
void GetObjectRequest::setUnmodifiedSinceConstraint(const std::string &v)
{
    field_58_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00308090
void GetObjectRequest::setProcess(const std::string &v)
{
    field_74_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00308138
void GetObjectRequest::setUserAgent(const std::string &v)
{
    field_9c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0032da4c
const std::string &GetObjectResult::Metadata() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x003717ac
const std::string &GetVodPlaylistResult::PlaylistContent() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x002f63c8
std::string &HttpMessage::Body()
{
    return field_1c_;
}

// ADDRESS: FIRMWAREEXE 0x002f63e0
const std::string &HttpRequest::ResponseStreamFactory() const
{
    return field_48_;
}

// ADDRESS: FIRMWAREEXE 0x002f63f8
const std::string &HttpRequest::TransferProgress() const
{
    return field_58_;
}

// ADDRESS: FIRMWAREEXE 0x0036ca78
void InitiateMultipartUploadRequest::setSequential(bool v)
{
    field_75_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036ca94
std::string &InitiateMultipartUploadRequest::MetaData()
{
    return field_40_;
}

// ADDRESS: FIRMWAREEXE 0x0032543c
const std::string &InitiateMultipartUploadResult::UploadId() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x00358658
void InventoryConfiguration::setIsEnabled(bool v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035863c
void InventoryConfiguration::setId(const std::string &v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00358374
void InventoryFilter::setPrefix(const std::string &v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00358420
void InventoryOSSBucketDestination::setAccountId(const std::string &v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035843c
void InventoryOSSBucketDestination::setRoleArn(const std::string &v)
{
    field_8_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00358458
void InventoryOSSBucketDestination::setBucket(const std::string &v)
{
    field_c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00358474
void InventoryOSSBucketDestination::setPrefix(const std::string &v)
{
    field_10_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00358390
void InventorySSEKMS::setKeyId(const std::string &v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a80c
void JSONOutputFormat::setRecordDelimiter(const std::string &v)
{
    field_8_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a828
const std::string &JSONOutputFormat::RecordDelimiter() const
{
    return field_8_;
}

// ADDRESS: FIRMWAREEXE 0x00360b28
uint32_t LifeCycleExpiration::Days() const
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x00360b40
const std::string &LifeCycleExpiration::CreatedBeforeDate() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x00360b6c
uint32_t LifeCycleTransition::StorageClass() const
{
    return field_8_;
}

// ADDRESS: FIRMWAREEXE 0x0035b68c
std::string &LifeCycleTransition::Expiration()
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x00360b58
const std::string &LifeCycleTransition::Expiration() const
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x0035b770
void LifecycleRule::setExpiredObjectDeleteMarker(bool v)
{
    field_34_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b6d0
void LifecycleRule::setID(const std::string &v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b6ec
void LifecycleRule::setPrefix(const std::string &v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b6a0
std::string &LifecycleRule::Expiration()
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x0035b6b8
std::string &LifecycleRule::AbortMultipartUpload()
{
    return field_20_;
}

// ADDRESS: FIRMWAREEXE 0x0035b758
std::string &LifecycleRule::NoncurrentVersionExpiration()
{
    return field_38_;
}

// ADDRESS: FIRMWAREEXE 0x0036f864
uint32_t ListLiveChannelResult::MaxKeys() const
{
    return field_24_;
}

// ADDRESS: FIRMWAREEXE 0x0036f8ac
bool ListLiveChannelResult::IsTruncated() const
{
    return field_28_;
}

// ADDRESS: FIRMWAREEXE 0x0036f84c
const std::string &ListLiveChannelResult::Marker() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x0036f87c
const std::string &ListLiveChannelResult::Prefix() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x0036f894
const std::string &ListLiveChannelResult::NextMarker() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x0036f8c4
const std::string &ListLiveChannelResult::LiveChannelList() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x0036ecec
void ListPartsRequest::setUploadId(const std::string &v)
{
    field_40_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036eb6c
uint32_t ListPartsResult::MaxParts() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x0036eb84
uint32_t ListPartsResult::PartNumberMarker() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x0036eb9c
uint32_t ListPartsResult::NextPartNumberMarker() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x0036ebcc
bool ListPartsResult::IsTruncated() const
{
    return field_28_;
}

// ADDRESS: FIRMWAREEXE 0x0036eb0c
const std::string &ListPartsResult::UploadId() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x0036eb24
const std::string &ListPartsResult::Key() const
{
    return field_20_;
}

// ADDRESS: FIRMWAREEXE 0x0036eb3c
const std::string &ListPartsResult::Bucket() const
{
    return field_24_;
}

// ADDRESS: FIRMWAREEXE 0x0036eb54
const std::string &ListPartsResult::EncodingType() const
{
    return field_1c_;
}

// ADDRESS: FIRMWAREEXE 0x0036ebb4
const std::string &ListPartsResult::PartList() const
{
    return field_2c_;
}

// ADDRESS: FIRMWAREEXE 0x002dca7c
void LiveChannelRequest::setBucket(const std::string &v)
{
    field_30_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca98
const std::string &LiveChannelRequest::Bucket() const
{
    return field_30_;
}

// ADDRESS: FIRMWAREEXE 0x002dcad8
const std::string &LiveChannelRequest::ChannelName() const
{
    return field_38_;
}

// ADDRESS: FIRMWAREEXE 0x003160e4
const std::string &MultiCopyObjectRequest::SrcBucket() const
{
    return field_6c_;
}

// ADDRESS: FIRMWAREEXE 0x003160fc
const std::string &MultiCopyObjectRequest::SrcKey() const
{
    return field_70_;
}

// ADDRESS: FIRMWAREEXE 0x00316114
const std::string &MultiCopyObjectRequest::MetaData() const
{
    return field_78_;
}

// ADDRESS: FIRMWAREEXE 0x00333340
const std::string &MultiCopyObjectRequest::EncodingType() const
{
    return field_74_;
}

// ADDRESS: FIRMWAREEXE 0x003094d0
const std::string &ObjectIdentifier::Key() const
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x003094e4
const std::string &ObjectIdentifier::VersionId() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x002da654
std::string &ObjectMetaData::HttpMetaData()
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x002da66c
const std::string &ObjectMetaData::HttpMetaData() const
{
    return field_18_;
}

// ADDRESS: FIRMWAREEXE 0x002da738
std::string &ObjectMetaData::UserMetaData()
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x002da74c
const std::string &ObjectMetaData::UserMetaData() const
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x002dc40c
void OssBucketRequest::setBucket(const std::string &v)
{
    field_30_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc4a0
void OssObjectRequest::setBucket(const std::string &v)
{
    field_30_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc4d8
void OssObjectRequest::setKey(const std::string &v)
{
    field_34_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc540
void OssObjectRequest::setVersionId(const std::string &v)
{
    field_3c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc528
uint32_t OssObjectRequest::RequestPayer() const
{
    return field_38_;
}

// ADDRESS: FIRMWAREEXE 0x002dc55c
const std::string &OssObjectRequest::VersionId() const
{
    return field_3c_;
}

// ADDRESS: FIRMWAREEXE 0x00325424
const std::string &OssObjectResult::VersionId() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x002dc3a4
const std::string &OssRequest::bucket() const
{
    return field_30_;
}

// ADDRESS: FIRMWAREEXE 0x002dc3bc
const std::string &OssRequest::key() const
{
    return field_34_;
}

// ADDRESS: FIRMWAREEXE 0x00315e30
bool OssResult::ParseDone()
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x0032540c
const std::string &OssResult::RequestId() const
{
    return field_8_;
}

// ADDRESS: FIRMWAREEXE 0x002dc83c
void OssResumableBaseRequest::setPartSize(unsigned long long v)
{
    field_38_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc878
void OssResumableBaseRequest::setObjectSize(unsigned long long v)
{
    field_40_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc8b4
void OssResumableBaseRequest::setThreadNum(unsigned int v)
{
    field_48_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc9c8
void OssResumableBaseRequest::setTrafficLimit(unsigned long long v)
{
    field_60_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc7cc
void OssResumableBaseRequest::setBucket(const std::string &v)
{
    field_30_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc804
void OssResumableBaseRequest::setKey(const std::string &v)
{
    field_34_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc964
void OssResumableBaseRequest::setObjectMtime(const std::string &v)
{
    field_54_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca04
void OssResumableBaseRequest::setVersionId(const std::string &v)
{
    field_68_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc8cc
uint32_t OssResumableBaseRequest::ThreadNum() const
{
    return field_48_;
}

// ADDRESS: FIRMWAREEXE 0x002dc9b0
uint32_t OssResumableBaseRequest::RequestPayer() const
{
    return field_58_;
}

// ADDRESS: FIRMWAREEXE 0x002dc90c
const std::string &OssResumableBaseRequest::CheckpointDir() const
{
    return field_4c_;
}

// ADDRESS: FIRMWAREEXE 0x002dc94c
const std::string &OssResumableBaseRequest::CheckpointDirW() const
{
    return field_50_;
}

// ADDRESS: FIRMWAREEXE 0x002dc980
const std::string &OssResumableBaseRequest::ObjectMtime() const
{
    return field_54_;
}

// ADDRESS: FIRMWAREEXE 0x002dca20
const std::string &OssResumableBaseRequest::VersionId() const
{
    return field_68_;
}

// ADDRESS: FIRMWAREEXE 0x0036a168
void OutputFormat::setEnablePayloadCrc(bool v)
{
    field_6_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a184
void OutputFormat::setKeepAllColumns(bool v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1a0
void OutputFormat::setOutputHeader(bool v)
{
    field_7_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1bc
void OutputFormat::setOutputRawData(bool v)
{
    field_5_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1d8
bool OutputFormat::OutputRawData() const
{
    return field_5_;
}

// ADDRESS: FIRMWAREEXE 0x0036a1f0
bool OutputFormat::KeepAllColumns() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x0036a208
bool OutputFormat::EnablePayloadCrc() const
{
    return field_6_;
}

// ADDRESS: FIRMWAREEXE 0x0036a220
bool OutputFormat::OutputHeader() const
{
    return field_7_;
}

// ADDRESS: FIRMWAREEXE 0x0036f1ec
const std::string &PutLiveChannelResult::PublishUrl() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x0036f204
const std::string &PutLiveChannelResult::PlayUrl() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x002d7810
std::string &PutObjectRequest::MetaData()
{
    return field_48_;
}

// ADDRESS: FIRMWAREEXE 0x003665fc
const std::string &PutObjectResult::ETag() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x00366630
const std::string &PutObjectResult::Content() const
{
    return field_20_;
}

// ADDRESS: FIRMWAREEXE 0x0035fd08
void QosConfiguration::setTotalUploadBandwidth(long long v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd28
void QosConfiguration::setIntranetUploadBandwidth(long long v)
{
    field_8_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd48
void QosConfiguration::setExtranetUploadBandwidth(long long v)
{
    field_10_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd68
void QosConfiguration::setTotalDownloadBandwidth(long long v)
{
    field_18_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd88
void QosConfiguration::setIntranetDownloadBandwidth(long long v)
{
    field_20_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fda8
void QosConfiguration::setExtranetDownloadBandwidth(long long v)
{
    field_28_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fdc8
void QosConfiguration::setTotalQps(long long v)
{
    field_30_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fde8
void QosConfiguration::setIntranetQps(long long v)
{
    field_38_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fe08
void QosConfiguration::setExtranetQps(long long v)
{
    field_40_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00308c68
void RestoreObjectRequest::setDays(unsigned int v)
{
    field_40_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dd734
void ServiceRequest::setFlags(int v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dd718
void ServiceRequest::setPath(const std::string &v)
{
    field_8_ = v;
}

// ADDRESS: FIRMWAREEXE 0x002dd698
int ServiceRequest::Flags() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x002dd6b0
const std::string &ServiceRequest::ResponseStreamFactory() const
{
    return field_c_;
}

// ADDRESS: FIRMWAREEXE 0x002dd6e4
const std::string &ServiceRequest::TransferProgress() const
{
    return field_1c_;
}

// ADDRESS: FIRMWAREEXE 0x00315e18
void ServiceResult::setResponseCode(int v)
{
    field_28_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00315dc4
void ServiceResult::setRequestId(const std::string &v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x00315d7c
const std::string &ServiceResult::RequestId() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x00315d94
const std::string &ServiceResult::payload() const
{
    return field_8_;
}

// ADDRESS: FIRMWAREEXE 0x00315dac
const std::string &ServiceResult::headerCollection() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x003556b4
const std::string &SignUtils::CanonicalString() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x003501ac
uint32_t Signer::type() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x0035b640
void Tag::setKey(const std::string &v)
{
    field_0_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b65c
void Tag::setValue(const std::string &v)
{
    field_4_ = v;
}

// ADDRESS: FIRMWAREEXE 0x003033b0
const std::string &Tag::Key() const
{
    return field_0_;
}

// ADDRESS: FIRMWAREEXE 0x003033c4
const std::string &Tag::Value() const
{
    return field_4_;
}

// ADDRESS: FIRMWAREEXE 0x0031609c
const std::string &UploadObjectRequest::FilePath() const
{
    return field_6c_;
}

// ADDRESS: FIRMWAREEXE 0x003160b4
const std::string &UploadObjectRequest::MetaData() const
{
    return field_78_;
}

// ADDRESS: FIRMWAREEXE 0x003160cc
const std::string &UploadObjectRequest::FilePathW() const
{
    return field_ac_;
}

// ADDRESS: FIRMWAREEXE 0x00325308
const std::string &UploadObjectRequest::EncodingType() const
{
    return field_a8_;
}

// ADDRESS: FIRMWAREEXE 0x0030bc10
void UploadPartCopyRequest::setPartNumber(unsigned int v)
{
    field_4c_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0030bd30
void UploadPartCopyRequest::setTrafficLimit(unsigned long long v)
{
    field_88_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0030bc28
void UploadPartCopyRequest::setUploadId(const std::string &v)
{
    field_40_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0036e2c0
const std::string &UploadPartCopyResult::LastModified() const
{
    return field_10_;
}

// ADDRESS: FIRMWAREEXE 0x0036e2d8
const std::string &UploadPartCopyResult::ETag() const
{
    return field_14_;
}

// ADDRESS: FIRMWAREEXE 0x0030b388
void UploadPartRequest::setPartNumber(int v)
{
    field_40_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b41c
void UploadPartRequest::setTrafficLimit(unsigned long long v)
{
    field_60_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b3a0
void UploadPartRequest::setUploadId(const std::string &v)
{
    field_44_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b43c
void UploadPartRequest::setUserAgent(const std::string &v)
{
    field_68_ = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b47c
int UploadPartRequest::PartNumber() const
{
    return field_40_;
}

} // namespace OSS
} // namespace AlibabaCloud

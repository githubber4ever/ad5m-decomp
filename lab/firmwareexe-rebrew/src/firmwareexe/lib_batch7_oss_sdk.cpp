#include <stdint.h>
#include <stddef.h>
#include <string>

// TU ownership: AlibabaCloud::OSS model TU (-O0, -fno-exceptions per
// rebrew-functions.toml; 212 registered VAs, e.g. 0x002d7810 first /
// 0x00370684 last in file order). Third-party LIBRARY code: keep
// separate from first-party -O2 Qt TUs and from sibling lib_batch*
// OSS TUs (ctors/dtors/methods) unless bindings are moved with rebrew
// tooling. Declared-only stub classes above the first ADDRESS block.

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
    std::string m_allowedOrigins;
    uint8_t pad0_[0x4];
    std::string m_allowedMethods;
    uint8_t pad1_[0x4];
    std::string m_allowedHeaders;
    uint8_t pad2_[0x4];
    std::string m_exposeHeaders;
    uint8_t pad3_[0x4];
    int m_maxAgeSeconds;
};

class CSVOutputFormat {
public:
    void setRecordDelimiter(const std::string &v);
    void setFieldDelimiter(const std::string &v);
    const std::string &FieldDelimiter() const;
    const std::string &RecordDelimiter() const;
private:
    uint8_t pad0_[0x8];
    std::string m_recordDelimiter;
    std::string m_fieldDelimiter;
};

class Client {
public:
    const std::string &configuration() const;
private:
    uint8_t pad0_[0x14];
    std::string m_configuration;
};

class CompleteMultipartUploadRequest {
public:
    void setUploadId(const std::string &v);
    std::string &MetaData();
private:
    uint8_t pad0_[0x4c];
    std::string m_uploadId;
    uint8_t pad1_[0x8];
    std::string m_metaData;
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
    std::string m_location;
    std::string m_bucket;
    std::string m_key;
    std::string m_ETag;
    std::string m_encodingType;
    uint8_t pad1_[0xc];
    std::string m_content;
};

class CopyObjectResult {
public:
    void setEtag(const std::string &v);
    void setLastModified(const std::string &v);
    void setVersionId(const std::string &v);
    void setRequestId(const std::string &v);
private:
    uint8_t pad0_[0x8];
    std::string m_requestId;
    std::string m_versionId;
    std::string m_ETag;
    std::string m_lastModified;
};

class DeleteObjectResult {
public:
    bool DeleteMarker() const;
private:
    uint8_t pad0_[0x10];
    bool m_deleteMarker;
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
    bool m_quiet;
    uint8_t pad1_[0x3];
    std::string m_encodingType;
    std::string m_objects;
};

class DeleteObjectVersionsResult {
public:
    bool Quiet() const;
    const std::string &DeletedObjects() const;
private:
    uint8_t pad0_[0xc];
    bool m_quiet;
    uint8_t pad1_[0x3];
    std::string m_deletedObjects;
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
    bool m_quiet;
    uint8_t pad1_[0x3];
    std::string m_encodingType;
    std::string m_keyList;
};

class DeleteObjectsResult {
public:
    bool Quiet() const;
    const std::string &keyList() const;
private:
    uint8_t pad0_[0xc];
    bool m_quiet;
    uint8_t pad1_[0x3];
    std::string m_keyList;
};

class DeletedObject {
public:
    void setDeleteMarker(bool v);
    void setKey(const std::string &v);
    void setVersionId(const std::string &v);
    void setDeleteMarkerVersionId(const std::string &v);
private:
    std::string m_key;
    std::string m_versionId;
    std::string m_deleteMarkerVersionId;
    bool m_deleteMarker;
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
    bool m_rangeIsSet;
    uint8_t pad1_[0x13];
    std::string m_modifiedSinceConstraint;
    std::string m_unmodifiedSinceConstraint;
    std::string m_matchingETagsConstraint;
    uint8_t pad2_[0x8];
    std::string m_nonmatchingETagsConstraint;
    uint8_t pad3_[0x8];
    std::string m_filePath;
    std::string m_tempFilePath;
    uint8_t pad4_[0x8];
    std::string m_responseHeaderParameters;
    uint8_t pad5_[0x14];
    std::string m_filePathW;
    std::string m_tempFilePathW;
};

class GeneratePresignedUrlRequest {
public:
    void setBucket(const std::string &v);
    void setKey(const std::string &v);
private:
    std::string m_bucket;
    std::string m_key;
};

class GenerateRTMPSignedUrlRequest {
public:
    void setExpires(unsigned long long v);
    void setPlayList(const std::string &v);
    const std::string &PlayList() const;
private:
    uint8_t pad0_[0x3c];
    std::string m_playList;
    unsigned long long m_expires;
};

class GetLiveChannelHistoryResult {
public:
    const std::string &LiveRecordList() const;
private:
    uint8_t pad0_[0xc];
    std::string m_liveRecordList;
};

class GetLiveChannelInfoResult {
public:
    uint32_t Status() const;
    const std::string &Description() const;
    const std::string &Type() const;
    const std::string &PlaylistName() const;
private:
    uint8_t pad0_[0xc];
    std::string m_type;
    uint32_t m_status;
    std::string m_description;
    std::string m_playlistName;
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
    std::string m_connectedTime;
    uint32_t m_status;
    std::string m_remoteAddr;
    uint32_t m_width;
    uint32_t m_height;
    uint8_t pad1_[0x10];
    std::string m_videoCodec;
    uint8_t pad2_[0x14];
    std::string m_audioCodec;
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
    std::string m_modifiedSinceConstraint;
    std::string m_unmodifiedSinceConstraint;
    uint8_t pad1_[0x18];
    std::string m_process;
    uint8_t pad2_[0x18];
    unsigned long long m_trafficLimit;
    uint8_t pad3_[0x4];
    std::string m_userAgent;
};

class GetObjectResult {
public:
    const std::string &Metadata() const;
private:
    uint8_t pad0_[0x18];
    std::string m_metadata;
};

class GetVodPlaylistResult {
public:
    const std::string &PlaylistContent() const;
private:
    uint8_t pad0_[0xc];
    std::string m_playlistContent;
};

class HttpMessage {
public:
    std::string &Body();
private:
    uint8_t pad0_[0x1c];
    std::string m_body;
};

class HttpRequest {
public:
    const std::string &ResponseStreamFactory() const;
    const std::string &TransferProgress() const;
private:
    uint8_t pad0_[0x48];
    std::string m_responseStreamFactory;
    uint8_t pad1_[0xc];
    std::string m_transferProgress;
};

class InitiateMultipartUploadRequest {
public:
    void setSequential(bool v);
    std::string &MetaData();
private:
    uint8_t pad0_[0x40];
    std::string m_metaData;
    uint8_t pad1_[0x31];
    bool m_sequential;
};

class InitiateMultipartUploadResult {
public:
    const std::string &UploadId() const;
private:
    uint8_t pad0_[0x14];
    std::string m_uploadId;
};

class InventoryConfiguration {
public:
    void setIsEnabled(bool v);
    void setId(const std::string &v);
private:
    std::string m_id;
    bool m_isEnabled;
};

class InventoryFilter {
public:
    void setPrefix(const std::string &v);
private:
    std::string m_prefix;
};

class InventoryOSSBucketDestination {
public:
    void setAccountId(const std::string &v);
    void setRoleArn(const std::string &v);
    void setBucket(const std::string &v);
    void setPrefix(const std::string &v);
private:
    uint8_t pad0_[0x4];
    std::string m_accountId;
    std::string m_roleArn;
    std::string m_bucket;
    std::string m_prefix;
};

class InventorySSEKMS {
public:
    void setKeyId(const std::string &v);
private:
    std::string m_keyId;
};

class JSONOutputFormat {
public:
    void setRecordDelimiter(const std::string &v);
    const std::string &RecordDelimiter() const;
private:
    uint8_t pad0_[0x8];
    std::string m_recordDelimiter;
};

class LifeCycleExpiration {
public:
    uint32_t Days() const;
    const std::string &CreatedBeforeDate() const;
private:
    uint32_t m_days;
    std::string m_createdBeforeDate;
};

class LifeCycleTransition {
public:
    uint32_t StorageClass() const;
    std::string &Expiration();
    const std::string &Expiration() const;
private:
    std::string m_expiration;
    uint8_t pad0_[0x4];
    uint32_t m_storageClass;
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
    std::string m_id;
    std::string m_prefix;
    uint8_t pad0_[0x4];
    std::string m_expiration;
    uint8_t pad1_[0x10];
    std::string m_abortMultipartUpload;
    uint8_t pad2_[0x10];
    bool m_expiredObjectDeleteMarker;
    uint8_t pad3_[0x3];
    std::string m_noncurrentVersionExpiration;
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
    std::string m_prefix;
    std::string m_marker;
    std::string m_nextMarker;
    std::string m_liveChannelList;
    uint8_t pad1_[0x8];
    uint32_t m_maxKeys;
    bool m_isTruncated;
};

class ListPartsRequest {
public:
    void setUploadId(const std::string &v);
private:
    uint8_t pad0_[0x40];
    std::string m_uploadId;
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
    std::string m_uploadId;
    uint32_t m_maxParts;
    uint32_t m_partNumberMarker;
    uint32_t m_nextPartNumberMarker;
    std::string m_encodingType;
    std::string m_key;
    std::string m_bucket;
    bool m_isTruncated;
    uint8_t pad1_[0x3];
    std::string m_partList;
};

class LiveChannelRequest {
public:
    void setBucket(const std::string &v);
    const std::string &Bucket() const;
    const std::string &ChannelName() const;
private:
    uint8_t pad0_[0x30];
    std::string m_bucket;
    uint8_t pad1_[0x4];
    std::string m_channelName;
};

class MultiCopyObjectRequest {
public:
    const std::string &SrcBucket() const;
    const std::string &SrcKey() const;
    const std::string &MetaData() const;
    const std::string &EncodingType() const;
private:
    uint8_t pad0_[0x6c];
    std::string m_srcBucket;
    std::string m_srcKey;
    std::string m_encodingType;
    std::string m_metaData;
};

class ObjectIdentifier {
public:
    const std::string &Key() const;
    const std::string &VersionId() const;
private:
    std::string m_key;
    std::string m_versionId;
};

class ObjectMetaData {
public:
    std::string &HttpMetaData();
    const std::string &HttpMetaData() const;
    std::string &UserMetaData();
    const std::string &UserMetaData() const;
private:
    std::string m_userMetaData;
    uint8_t pad0_[0x14];
    std::string m_httpMetaData;
};

class OssBucketRequest {
public:
    void setBucket(const std::string &v);
private:
    uint8_t pad0_[0x30];
    std::string m_bucket;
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
    std::string m_bucket;
    std::string m_key;
    uint32_t m_requestPayer;
    std::string m_versionId;
};

class OssObjectResult {
public:
    const std::string &VersionId() const;
private:
    uint8_t pad0_[0xc];
    std::string m_versionId;
};

class OssRequest {
public:
    const std::string &bucket() const;
    const std::string &key() const;
private:
    uint8_t pad0_[0x30];
    std::string m_bucket;
    std::string m_key;
};

class OssResult {
public:
    bool ParseDone();
    const std::string &RequestId() const;
private:
    uint8_t pad0_[0x4];
    bool m_parseDone;
    uint8_t pad1_[0x3];
    std::string m_requestId;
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
    std::string m_bucket;
    std::string m_key;
    unsigned long long m_partSize;
    unsigned long long m_objectSize;
    uint32_t m_threadNum;
    std::string m_checkpointDir;
    std::string m_checkpointDirW;
    std::string m_objectMtime;
    uint32_t m_requestPayer;
    uint8_t pad1_[0x4];
    unsigned long long m_trafficLimit;
    std::string m_versionId;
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
    bool m_keepAllColumns;
    bool m_outputRawData;
    bool m_enablePayloadCrc;
    bool m_outputHeader;
};

class PutLiveChannelResult {
public:
    const std::string &PublishUrl() const;
    const std::string &PlayUrl() const;
private:
    uint8_t pad0_[0xc];
    std::string m_publishUrl;
    std::string m_playUrl;
};

class PutObjectRequest {
public:
    std::string &MetaData();
private:
    uint8_t pad0_[0x48];
    std::string m_metaData;
};

class PutObjectResult {
public:
    const std::string &ETag() const;
    const std::string &Content() const;
private:
    uint8_t pad0_[0x10];
    std::string m_ETag;
    uint8_t pad1_[0xc];
    std::string m_content;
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
    long long m_totalUploadBandwidth;
    long long m_intranetUploadBandwidth;
    long long m_extranetUploadBandwidth;
    long long m_totalDownloadBandwidth;
    long long m_intranetDownloadBandwidth;
    long long m_extranetDownloadBandwidth;
    long long m_totalQps;
    long long m_intranetQps;
    long long m_extranetQps;
};

class RestoreObjectRequest {
public:
    void setDays(unsigned int v);
private:
    uint8_t pad0_[0x40];
    uint32_t m_days;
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
    int m_flags;
    std::string m_path;
    std::string m_responseStreamFactory;
    uint8_t pad1_[0xc];
    std::string m_transferProgress;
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
    std::string m_requestId;
    std::string m_payload;
    uint8_t pad1_[0x4];
    std::string m_headerCollection;
    uint8_t pad2_[0x14];
    int m_responseCode;
};

class SignUtils {
public:
    const std::string &CanonicalString() const;
private:
    uint8_t pad0_[0x4];
    std::string m_canonicalString;
};

class Signer {
public:
    uint32_t type() const;
private:
    uint8_t pad0_[0x4];
    uint32_t m_type;
};

class Tag {
public:
    void setKey(const std::string &v);
    void setValue(const std::string &v);
    const std::string &Key() const;
    const std::string &Value() const;
private:
    std::string m_key;
    std::string m_value;
};

class UploadObjectRequest {
public:
    const std::string &FilePath() const;
    const std::string &MetaData() const;
    const std::string &FilePathW() const;
    const std::string &EncodingType() const;
private:
    uint8_t pad0_[0x6c];
    std::string m_filePath;
    uint8_t pad1_[0x8];
    std::string m_metaData;
    uint8_t pad2_[0x2c];
    std::string m_encodingType;
    std::string m_filePathW;
};

class UploadPartCopyRequest {
public:
    void setPartNumber(unsigned int v);
    void setTrafficLimit(unsigned long long v);
    void setUploadId(const std::string &v);
private:
    uint8_t pad0_[0x40];
    std::string m_uploadId;
    uint8_t pad1_[0x8];
    uint32_t m_partNumber;
    uint8_t pad2_[0x38];
    unsigned long long m_trafficLimit;
};

class UploadPartCopyResult {
public:
    const std::string &LastModified() const;
    const std::string &ETag() const;
private:
    uint8_t pad0_[0x10];
    std::string m_lastModified;
    std::string m_ETag;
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
    int m_partNumber;
    std::string m_uploadId;
    uint8_t pad1_[0x18];
    unsigned long long m_trafficLimit;
    std::string m_userAgent;
};

// ADDRESS: FIRMWAREEXE 0x002d7810
// SYMBOL: _ZN12AlibabaCloud3OSS16PutObjectRequest8MetaDataEv
std::string &PutObjectRequest::MetaData()
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x002da654
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaData12HttpMetaDataEv
std::string &ObjectMetaData::HttpMetaData()
{
    return m_httpMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002da66c
// SYMBOL: _ZNK12AlibabaCloud3OSS14ObjectMetaData12HttpMetaDataEv
const std::string &ObjectMetaData::HttpMetaData() const
{
    return m_httpMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002da738
// SYMBOL: _ZN12AlibabaCloud3OSS14ObjectMetaData12UserMetaDataEv
std::string &ObjectMetaData::UserMetaData()
{
    return m_userMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002da74c
// SYMBOL: _ZNK12AlibabaCloud3OSS14ObjectMetaData12UserMetaDataEv
const std::string &ObjectMetaData::UserMetaData() const
{
    return m_userMetaData;
}

// ADDRESS: FIRMWAREEXE 0x002dc3a4
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest6bucketEv
const std::string &OssRequest::bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x002dc3bc
// SYMBOL: _ZNK12AlibabaCloud3OSS10OssRequest3keyEv
const std::string &OssRequest::key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x002dc40c
// SYMBOL: _ZN12AlibabaCloud3OSS16OssBucketRequest9setBucketERKSs
void OssBucketRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc4a0
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest9setBucketERKSs
void OssObjectRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc4d8
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest6setKeyERKSs
void OssObjectRequest::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc528
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest12RequestPayerEv
uint32_t OssObjectRequest::RequestPayer() const
{
    return m_requestPayer;
}

// ADDRESS: FIRMWAREEXE 0x002dc540
// SYMBOL: _ZN12AlibabaCloud3OSS16OssObjectRequest12setVersionIdERKSs
void OssObjectRequest::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc55c
// SYMBOL: _ZNK12AlibabaCloud3OSS16OssObjectRequest9VersionIdEv
const std::string &OssObjectRequest::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x002dc7cc
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest9setBucketERKSs
void OssResumableBaseRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc804
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest6setKeyERKSs
void OssResumableBaseRequest::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc83c
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest11setPartSizeEy
void OssResumableBaseRequest::setPartSize(unsigned long long v)
{
    m_partSize = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc878
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest13setObjectSizeEy
void OssResumableBaseRequest::setObjectSize(unsigned long long v)
{
    m_objectSize = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc8b4
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest12setThreadNumEj
void OssResumableBaseRequest::setThreadNum(unsigned int v)
{
    m_threadNum = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc8cc
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest9ThreadNumEv
uint32_t OssResumableBaseRequest::ThreadNum() const
{
    return m_threadNum;
}

// ADDRESS: FIRMWAREEXE 0x002dc90c
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest13CheckpointDirEv
const std::string &OssResumableBaseRequest::CheckpointDir() const
{
    return m_checkpointDir;
}

// ADDRESS: FIRMWAREEXE 0x002dc94c
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest14CheckpointDirWEv
const std::string &OssResumableBaseRequest::CheckpointDirW() const
{
    return m_checkpointDirW;
}

// ADDRESS: FIRMWAREEXE 0x002dc964
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest14setObjectMtimeERKSs
void OssResumableBaseRequest::setObjectMtime(const std::string &v)
{
    m_objectMtime = v;
}

// ADDRESS: FIRMWAREEXE 0x002dc980
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest11ObjectMtimeEv
const std::string &OssResumableBaseRequest::ObjectMtime() const
{
    return m_objectMtime;
}

// ADDRESS: FIRMWAREEXE 0x002dc9b0
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest12RequestPayerEv
uint32_t OssResumableBaseRequest::RequestPayer() const
{
    return m_requestPayer;
}

// ADDRESS: FIRMWAREEXE 0x002dc9c8
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest15setTrafficLimitEy
void OssResumableBaseRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca04
// SYMBOL: _ZN12AlibabaCloud3OSS23OssResumableBaseRequest12setVersionIdERKSs
void OssResumableBaseRequest::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca20
// SYMBOL: _ZNK12AlibabaCloud3OSS23OssResumableBaseRequest9VersionIdEv
const std::string &OssResumableBaseRequest::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x002dca7c
// SYMBOL: _ZN12AlibabaCloud3OSS18LiveChannelRequest9setBucketERKSs
void LiveChannelRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x002dca98
// SYMBOL: _ZNK12AlibabaCloud3OSS18LiveChannelRequest6BucketEv
const std::string &LiveChannelRequest::Bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x002dcad8
// SYMBOL: _ZNK12AlibabaCloud3OSS18LiveChannelRequest11ChannelNameEv
const std::string &LiveChannelRequest::ChannelName() const
{
    return m_channelName;
}

// ADDRESS: FIRMWAREEXE 0x002dd698
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest5FlagsEv
int ServiceRequest::Flags() const
{
    return m_flags;
}

// ADDRESS: FIRMWAREEXE 0x002dd6b0
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest21ResponseStreamFactoryEv
const std::string &ServiceRequest::ResponseStreamFactory() const
{
    return m_responseStreamFactory;
}

// ADDRESS: FIRMWAREEXE 0x002dd6e4
// SYMBOL: _ZNK12AlibabaCloud3OSS14ServiceRequest16TransferProgressEv
const std::string &ServiceRequest::TransferProgress() const
{
    return m_transferProgress;
}

// ADDRESS: FIRMWAREEXE 0x002dd718
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequest7setPathERKSs
void ServiceRequest::setPath(const std::string &v)
{
    m_path = v;
}

// ADDRESS: FIRMWAREEXE 0x002dd734
// SYMBOL: _ZN12AlibabaCloud3OSS14ServiceRequest8setFlagsEi
void ServiceRequest::setFlags(int v)
{
    m_flags = v;
}

// ADDRESS: FIRMWAREEXE 0x002f63c8
// SYMBOL: _ZN12AlibabaCloud3OSS11HttpMessage4BodyEv
std::string &HttpMessage::Body()
{
    return m_body;
}

// ADDRESS: FIRMWAREEXE 0x002f63e0
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest21ResponseStreamFactoryEv
const std::string &HttpRequest::ResponseStreamFactory() const
{
    return m_responseStreamFactory;
}

// ADDRESS: FIRMWAREEXE 0x002f63f8
// SYMBOL: _ZNK12AlibabaCloud3OSS11HttpRequest16TransferProgressEv
const std::string &HttpRequest::TransferProgress() const
{
    return m_transferProgress;
}

// ADDRESS: FIRMWAREEXE 0x003033b0
// SYMBOL: _ZNK12AlibabaCloud3OSS3Tag3KeyEv
const std::string &Tag::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x003033c4
// SYMBOL: _ZNK12AlibabaCloud3OSS3Tag5ValueEv
const std::string &Tag::Value() const
{
    return m_value;
}

// ADDRESS: FIRMWAREEXE 0x00304ac4
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule14AllowedOriginsEv
const std::string &CORSRule::AllowedOrigins() const
{
    return m_allowedOrigins;
}

// ADDRESS: FIRMWAREEXE 0x00304ad8
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule14AllowedMethodsEv
const std::string &CORSRule::AllowedMethods() const
{
    return m_allowedMethods;
}

// ADDRESS: FIRMWAREEXE 0x00304af0
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule14AllowedHeadersEv
const std::string &CORSRule::AllowedHeaders() const
{
    return m_allowedHeaders;
}

// ADDRESS: FIRMWAREEXE 0x00304b08
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule13ExposeHeadersEv
const std::string &CORSRule::ExposeHeaders() const
{
    return m_exposeHeaders;
}

// ADDRESS: FIRMWAREEXE 0x00304b20
// SYMBOL: _ZNK12AlibabaCloud3OSS8CORSRule13MaxAgeSecondsEv
int CORSRule::MaxAgeSeconds() const
{
    return m_maxAgeSeconds;
}

// ADDRESS: FIRMWAREEXE 0x00307468
// SYMBOL: _ZNK12AlibabaCloud3OSS20DeleteObjectsRequest5QuietEv
bool DeleteObjectsRequest::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x00307480
// SYMBOL: _ZNK12AlibabaCloud3OSS20DeleteObjectsRequest12EncodingTypeEv
const std::string &DeleteObjectsRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x00307498
// SYMBOL: _ZNK12AlibabaCloud3OSS20DeleteObjectsRequest7KeyListEv
const std::string &DeleteObjectsRequest::KeyList() const
{
    return m_keyList;
}

// ADDRESS: FIRMWAREEXE 0x003074b0
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest8setQuietEb
void DeleteObjectsRequest::setQuiet(bool v)
{
    m_quiet = v;
}

// ADDRESS: FIRMWAREEXE 0x003074cc
// SYMBOL: _ZN12AlibabaCloud3OSS20DeleteObjectsRequest15setEncodingTypeERKSs
void DeleteObjectsRequest::setEncodingType(const std::string &v)
{
    m_encodingType = v;
}

// ADDRESS: FIRMWAREEXE 0x00307fe8
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest26setModifiedSinceConstraintERKSs
void GetObjectRequest::setModifiedSinceConstraint(const std::string &v)
{
    m_modifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x00308004
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest28setUnmodifiedSinceConstraintERKSs
void GetObjectRequest::setUnmodifiedSinceConstraint(const std::string &v)
{
    m_unmodifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x00308090
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest10setProcessERKSs
void GetObjectRequest::setProcess(const std::string &v)
{
    m_process = v;
}

// ADDRESS: FIRMWAREEXE 0x00308118
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest15setTrafficLimitEy
void GetObjectRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x00308138
// SYMBOL: _ZN12AlibabaCloud3OSS16GetObjectRequest12setUserAgentERKSs
void GetObjectRequest::setUserAgent(const std::string &v)
{
    m_userAgent = v;
}

// ADDRESS: FIRMWAREEXE 0x00308c68
// SYMBOL: _ZN12AlibabaCloud3OSS20RestoreObjectRequest7setDaysEj
void RestoreObjectRequest::setDays(unsigned int v)
{
    m_days = v;
}

// ADDRESS: FIRMWAREEXE 0x00308f90
// SYMBOL: _ZNK12AlibabaCloud3OSS27DeleteObjectVersionsRequest5QuietEv
bool DeleteObjectVersionsRequest::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x00308fa8
// SYMBOL: _ZNK12AlibabaCloud3OSS27DeleteObjectVersionsRequest12EncodingTypeEv
const std::string &DeleteObjectVersionsRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x00308ff8
// SYMBOL: _ZNK12AlibabaCloud3OSS27DeleteObjectVersionsRequest7ObjectsEv
const std::string &DeleteObjectVersionsRequest::Objects() const
{
    return m_objects;
}

// ADDRESS: FIRMWAREEXE 0x00309028
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest8setQuietEb
void DeleteObjectVersionsRequest::setQuiet(bool v)
{
    m_quiet = v;
}

// ADDRESS: FIRMWAREEXE 0x00309044
// SYMBOL: _ZN12AlibabaCloud3OSS27DeleteObjectVersionsRequest15setEncodingTypeERKSs
void DeleteObjectVersionsRequest::setEncodingType(const std::string &v)
{
    m_encodingType = v;
}

// ADDRESS: FIRMWAREEXE 0x003094d0
// SYMBOL: _ZNK12AlibabaCloud3OSS16ObjectIdentifier3KeyEv
const std::string &ObjectIdentifier::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x003094e4
// SYMBOL: _ZNK12AlibabaCloud3OSS16ObjectIdentifier9VersionIdEv
const std::string &ObjectIdentifier::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x0030acc4
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest9setBucketERKSs
void GeneratePresignedUrlRequest::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x0030ace0
// SYMBOL: _ZN12AlibabaCloud3OSS27GeneratePresignedUrlRequest6setKeyERKSs
void GeneratePresignedUrlRequest::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b388
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest13setPartNumberEi
void UploadPartRequest::setPartNumber(int v)
{
    m_partNumber = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b3a0
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest11setUploadIdERKSs
void UploadPartRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b41c
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest15setTrafficLimitEy
void UploadPartRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b43c
// SYMBOL: _ZN12AlibabaCloud3OSS17UploadPartRequest12setUserAgentERKSs
void UploadPartRequest::setUserAgent(const std::string &v)
{
    m_userAgent = v;
}

// ADDRESS: FIRMWAREEXE 0x0030b47c
// SYMBOL: _ZNK12AlibabaCloud3OSS17UploadPartRequest10PartNumberEv
int UploadPartRequest::PartNumber() const
{
    return m_partNumber;
}

// ADDRESS: FIRMWAREEXE 0x0030bc10
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequest13setPartNumberEj
void UploadPartCopyRequest::setPartNumber(unsigned int v)
{
    m_partNumber = v;
}

// ADDRESS: FIRMWAREEXE 0x0030bc28
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequest11setUploadIdERKSs
void UploadPartCopyRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0030bd30
// SYMBOL: _ZN12AlibabaCloud3OSS21UploadPartCopyRequest15setTrafficLimitEy
void UploadPartCopyRequest::setTrafficLimit(unsigned long long v)
{
    m_trafficLimit = v;
}

// ADDRESS: FIRMWAREEXE 0x00315d7c
// SYMBOL: _ZNK12AlibabaCloud3OSS13ServiceResult9RequestIdEv
const std::string &ServiceResult::RequestId() const
{
    return m_requestId;
}

// ADDRESS: FIRMWAREEXE 0x00315d94
// SYMBOL: _ZNK12AlibabaCloud3OSS13ServiceResult7payloadEv
const std::string &ServiceResult::payload() const
{
    return m_payload;
}

// ADDRESS: FIRMWAREEXE 0x00315dac
// SYMBOL: _ZNK12AlibabaCloud3OSS13ServiceResult16headerCollectionEv
const std::string &ServiceResult::headerCollection() const
{
    return m_headerCollection;
}

// ADDRESS: FIRMWAREEXE 0x00315dc4
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResult12setRequestIdERKSs
void ServiceResult::setRequestId(const std::string &v)
{
    m_requestId = v;
}

// ADDRESS: FIRMWAREEXE 0x00315e18
// SYMBOL: _ZN12AlibabaCloud3OSS13ServiceResult15setResponseCodeEi
void ServiceResult::setResponseCode(int v)
{
    m_responseCode = v;
}

// ADDRESS: FIRMWAREEXE 0x00315e30
// SYMBOL: _ZN12AlibabaCloud3OSS9OssResult9ParseDoneEv
bool OssResult::ParseDone()
{
    return m_parseDone;
}

// ADDRESS: FIRMWAREEXE 0x0031609c
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest8FilePathEv
const std::string &UploadObjectRequest::FilePath() const
{
    return m_filePath;
}

// ADDRESS: FIRMWAREEXE 0x003160b4
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest8MetaDataEv
const std::string &UploadObjectRequest::MetaData() const
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x003160cc
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest9FilePathWEv
const std::string &UploadObjectRequest::FilePathW() const
{
    return m_filePathW;
}

// ADDRESS: FIRMWAREEXE 0x003160e4
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest9SrcBucketEv
const std::string &MultiCopyObjectRequest::SrcBucket() const
{
    return m_srcBucket;
}

// ADDRESS: FIRMWAREEXE 0x003160fc
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest6SrcKeyEv
const std::string &MultiCopyObjectRequest::SrcKey() const
{
    return m_srcKey;
}

// ADDRESS: FIRMWAREEXE 0x00316114
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest8MetaDataEv
const std::string &MultiCopyObjectRequest::MetaData() const
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x0031612c
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest8FilePathEv
const std::string &DownloadObjectRequest::FilePath() const
{
    return m_filePath;
}

// ADDRESS: FIRMWAREEXE 0x00316144
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest12TempFilePathEv
const std::string &DownloadObjectRequest::TempFilePath() const
{
    return m_tempFilePath;
}

// ADDRESS: FIRMWAREEXE 0x0031615c
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest9FilePathWEv
const std::string &DownloadObjectRequest::FilePathW() const
{
    return m_filePathW;
}

// ADDRESS: FIRMWAREEXE 0x00316174
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest10RangeIsSetEv
bool DownloadObjectRequest::RangeIsSet() const
{
    return m_rangeIsSet;
}

// ADDRESS: FIRMWAREEXE 0x003161c4
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest23ModifiedSinceConstraintEv
const std::string &DownloadObjectRequest::ModifiedSinceConstraint() const
{
    return m_modifiedSinceConstraint;
}

// ADDRESS: FIRMWAREEXE 0x003161dc
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest25UnmodifiedSinceConstraintEv
const std::string &DownloadObjectRequest::UnmodifiedSinceConstraint() const
{
    return m_unmodifiedSinceConstraint;
}

// ADDRESS: FIRMWAREEXE 0x003161f4
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest23MatchingETagsConstraintEv
const std::string &DownloadObjectRequest::MatchingETagsConstraint() const
{
    return m_matchingETagsConstraint;
}

// ADDRESS: FIRMWAREEXE 0x0031620c
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest26NonmatchingETagsConstraintEv
const std::string &DownloadObjectRequest::NonmatchingETagsConstraint() const
{
    return m_nonmatchingETagsConstraint;
}

// ADDRESS: FIRMWAREEXE 0x00316224
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest24ResponseHeaderParametersEv
const std::string &DownloadObjectRequest::ResponseHeaderParameters() const
{
    return m_responseHeaderParameters;
}

// ADDRESS: FIRMWAREEXE 0x00325308
// SYMBOL: _ZNK12AlibabaCloud3OSS19UploadObjectRequest12EncodingTypeEv
const std::string &UploadObjectRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x0032540c
// SYMBOL: _ZNK12AlibabaCloud3OSS9OssResult9RequestIdEv
const std::string &OssResult::RequestId() const
{
    return m_requestId;
}

// ADDRESS: FIRMWAREEXE 0x00325424
// SYMBOL: _ZNK12AlibabaCloud3OSS15OssObjectResult9VersionIdEv
const std::string &OssObjectResult::VersionId() const
{
    return m_versionId;
}

// ADDRESS: FIRMWAREEXE 0x0032543c
// SYMBOL: _ZNK12AlibabaCloud3OSS29InitiateMultipartUploadResult8UploadIdEv
const std::string &InitiateMultipartUploadResult::UploadId() const
{
    return m_uploadId;
}

// ADDRESS: FIRMWAREEXE 0x00328e54
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequest26setModifiedSinceConstraintERKSs
void DownloadObjectRequest::setModifiedSinceConstraint(const std::string &v)
{
    m_modifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x00328e70
// SYMBOL: _ZN12AlibabaCloud3OSS21DownloadObjectRequest28setUnmodifiedSinceConstraintERKSs
void DownloadObjectRequest::setUnmodifiedSinceConstraint(const std::string &v)
{
    m_unmodifiedSinceConstraint = v;
}

// ADDRESS: FIRMWAREEXE 0x0032da4c
// SYMBOL: _ZNK12AlibabaCloud3OSS15GetObjectResult8MetadataEv
const std::string &GetObjectResult::Metadata() const
{
    return m_metadata;
}

// ADDRESS: FIRMWAREEXE 0x0032da64
// SYMBOL: _ZNK12AlibabaCloud3OSS21DownloadObjectRequest13TempFilePathWEv
const std::string &DownloadObjectRequest::TempFilePathW() const
{
    return m_tempFilePathW;
}

// ADDRESS: FIRMWAREEXE 0x003332d0
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult7setEtagERKSs
void CopyObjectResult::setEtag(const std::string &v)
{
    m_ETag = v;
}

// ADDRESS: FIRMWAREEXE 0x003332ec
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult15setLastModifiedERKSs
void CopyObjectResult::setLastModified(const std::string &v)
{
    m_lastModified = v;
}

// ADDRESS: FIRMWAREEXE 0x00333308
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult12setVersionIdERKSs
void CopyObjectResult::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x00333324
// SYMBOL: _ZN12AlibabaCloud3OSS16CopyObjectResult12setRequestIdERKSs
void CopyObjectResult::setRequestId(const std::string &v)
{
    m_requestId = v;
}

// ADDRESS: FIRMWAREEXE 0x00333340
// SYMBOL: _ZNK12AlibabaCloud3OSS22MultiCopyObjectRequest12EncodingTypeEv
const std::string &MultiCopyObjectRequest::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x003501ac
// SYMBOL: _ZNK12AlibabaCloud3OSS6Signer4typeEv
uint32_t Signer::type() const
{
    return m_type;
}

// ADDRESS: FIRMWAREEXE 0x00350448
// SYMBOL: _ZNK12AlibabaCloud3OSS6Client13configurationEv
const std::string &Client::configuration() const
{
    return m_configuration;
}

// ADDRESS: FIRMWAREEXE 0x003556b4
// SYMBOL: _ZNK12AlibabaCloud3OSS9SignUtils15CanonicalStringEv
const std::string &SignUtils::CanonicalString() const
{
    return m_canonicalString;
}

// ADDRESS: FIRMWAREEXE 0x00358374
// SYMBOL: _ZN12AlibabaCloud3OSS15InventoryFilter9setPrefixERKSs
void InventoryFilter::setPrefix(const std::string &v)
{
    m_prefix = v;
}

// ADDRESS: FIRMWAREEXE 0x00358390
// SYMBOL: _ZN12AlibabaCloud3OSS15InventorySSEKMS8setKeyIdERKSs
void InventorySSEKMS::setKeyId(const std::string &v)
{
    m_keyId = v;
}

// ADDRESS: FIRMWAREEXE 0x00358420
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination12setAccountIdERKSs
void InventoryOSSBucketDestination::setAccountId(const std::string &v)
{
    m_accountId = v;
}

// ADDRESS: FIRMWAREEXE 0x0035843c
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination10setRoleArnERKSs
void InventoryOSSBucketDestination::setRoleArn(const std::string &v)
{
    m_roleArn = v;
}

// ADDRESS: FIRMWAREEXE 0x00358458
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination9setBucketERKSs
void InventoryOSSBucketDestination::setBucket(const std::string &v)
{
    m_bucket = v;
}

// ADDRESS: FIRMWAREEXE 0x00358474
// SYMBOL: _ZN12AlibabaCloud3OSS29InventoryOSSBucketDestination9setPrefixERKSs
void InventoryOSSBucketDestination::setPrefix(const std::string &v)
{
    m_prefix = v;
}

// ADDRESS: FIRMWAREEXE 0x0035863c
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration5setIdERKSs
void InventoryConfiguration::setId(const std::string &v)
{
    m_id = v;
}

// ADDRESS: FIRMWAREEXE 0x00358658
// SYMBOL: _ZN12AlibabaCloud3OSS22InventoryConfiguration12setIsEnabledEb
void InventoryConfiguration::setIsEnabled(bool v)
{
    m_isEnabled = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b640
// SYMBOL: _ZN12AlibabaCloud3OSS3Tag6setKeyERKSs
void Tag::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b65c
// SYMBOL: _ZN12AlibabaCloud3OSS3Tag8setValueERKSs
void Tag::setValue(const std::string &v)
{
    m_value = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b68c
// SYMBOL: _ZN12AlibabaCloud3OSS19LifeCycleTransition10ExpirationEv
std::string &LifeCycleTransition::Expiration()
{
    return m_expiration;
}

// ADDRESS: FIRMWAREEXE 0x0035b6a0
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule10ExpirationEv
std::string &LifecycleRule::Expiration()
{
    return m_expiration;
}

// ADDRESS: FIRMWAREEXE 0x0035b6b8
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule20AbortMultipartUploadEv
std::string &LifecycleRule::AbortMultipartUpload()
{
    return m_abortMultipartUpload;
}

// ADDRESS: FIRMWAREEXE 0x0035b6d0
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule5setIDERKSs
void LifecycleRule::setID(const std::string &v)
{
    m_id = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b6ec
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule9setPrefixERKSs
void LifecycleRule::setPrefix(const std::string &v)
{
    m_prefix = v;
}

// ADDRESS: FIRMWAREEXE 0x0035b758
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule27NoncurrentVersionExpirationEv
std::string &LifecycleRule::NoncurrentVersionExpiration()
{
    return m_noncurrentVersionExpiration;
}

// ADDRESS: FIRMWAREEXE 0x0035b770
// SYMBOL: _ZN12AlibabaCloud3OSS13LifecycleRule28setExpiredObjectDeleteMarkerEb
void LifecycleRule::setExpiredObjectDeleteMarker(bool v)
{
    m_expiredObjectDeleteMarker = v;
}

// ADDRESS: FIRMWAREEXE 0x0035d4a4
// SYMBOL: _ZN12AlibabaCloud3OSS8CORSRule16setMaxAgeSecondsEi
void CORSRule::setMaxAgeSeconds(int v)
{
    m_maxAgeSeconds = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd08
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration23setTotalUploadBandwidthEx
void QosConfiguration::setTotalUploadBandwidth(long long v)
{
    m_totalUploadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd28
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration26setIntranetUploadBandwidthEx
void QosConfiguration::setIntranetUploadBandwidth(long long v)
{
    m_intranetUploadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd48
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration26setExtranetUploadBandwidthEx
void QosConfiguration::setExtranetUploadBandwidth(long long v)
{
    m_extranetUploadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd68
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration25setTotalDownloadBandwidthEx
void QosConfiguration::setTotalDownloadBandwidth(long long v)
{
    m_totalDownloadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fd88
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration28setIntranetDownloadBandwidthEx
void QosConfiguration::setIntranetDownloadBandwidth(long long v)
{
    m_intranetDownloadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fda8
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration28setExtranetDownloadBandwidthEx
void QosConfiguration::setExtranetDownloadBandwidth(long long v)
{
    m_extranetDownloadBandwidth = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fdc8
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration11setTotalQpsEx
void QosConfiguration::setTotalQps(long long v)
{
    m_totalQps = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fde8
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration14setIntranetQpsEx
void QosConfiguration::setIntranetQps(long long v)
{
    m_intranetQps = v;
}

// ADDRESS: FIRMWAREEXE 0x0035fe08
// SYMBOL: _ZN12AlibabaCloud3OSS16QosConfiguration14setExtranetQpsEx
void QosConfiguration::setExtranetQps(long long v)
{
    m_extranetQps = v;
}

// ADDRESS: FIRMWAREEXE 0x00360b28
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleExpiration4DaysEv
uint32_t LifeCycleExpiration::Days() const
{
    return m_days;
}

// ADDRESS: FIRMWAREEXE 0x00360b40
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleExpiration17CreatedBeforeDateEv
const std::string &LifeCycleExpiration::CreatedBeforeDate() const
{
    return m_createdBeforeDate;
}

// ADDRESS: FIRMWAREEXE 0x00360b58
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleTransition10ExpirationEv
const std::string &LifeCycleTransition::Expiration() const
{
    return m_expiration;
}

// ADDRESS: FIRMWAREEXE 0x00360b6c
// SYMBOL: _ZNK12AlibabaCloud3OSS19LifeCycleTransition12StorageClassEv
uint32_t LifeCycleTransition::StorageClass() const
{
    return m_storageClass;
}

// ADDRESS: FIRMWAREEXE 0x00362d8c
// SYMBOL: _ZNK12AlibabaCloud3OSS18DeleteObjectResult12DeleteMarkerEv
bool DeleteObjectResult::DeleteMarker() const
{
    return m_deleteMarker;
}

// ADDRESS: FIRMWAREEXE 0x00365054
// SYMBOL: _ZNK12AlibabaCloud3OSS26DeleteObjectVersionsResult5QuietEv
bool DeleteObjectVersionsResult::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x0036506c
// SYMBOL: _ZNK12AlibabaCloud3OSS26DeleteObjectVersionsResult14DeletedObjectsEv
const std::string &DeleteObjectVersionsResult::DeletedObjects() const
{
    return m_deletedObjects;
}

// ADDRESS: FIRMWAREEXE 0x00365120
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject6setKeyERKSs
void DeletedObject::setKey(const std::string &v)
{
    m_key = v;
}

// ADDRESS: FIRMWAREEXE 0x0036513c
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject12setVersionIdERKSs
void DeletedObject::setVersionId(const std::string &v)
{
    m_versionId = v;
}

// ADDRESS: FIRMWAREEXE 0x00365158
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject24setDeleteMarkerVersionIdERKSs
void DeletedObject::setDeleteMarkerVersionId(const std::string &v)
{
    m_deleteMarkerVersionId = v;
}

// ADDRESS: FIRMWAREEXE 0x00365174
// SYMBOL: _ZN12AlibabaCloud3OSS13DeletedObject15setDeleteMarkerEb
void DeletedObject::setDeleteMarker(bool v)
{
    m_deleteMarker = v;
}

// ADDRESS: FIRMWAREEXE 0x0036600c
// SYMBOL: _ZNK12AlibabaCloud3OSS19DeleteObjectsResult5QuietEv
bool DeleteObjectsResult::Quiet() const
{
    return m_quiet;
}

// ADDRESS: FIRMWAREEXE 0x00366024
// SYMBOL: _ZNK12AlibabaCloud3OSS19DeleteObjectsResult7keyListEv
const std::string &DeleteObjectsResult::keyList() const
{
    return m_keyList;
}

// ADDRESS: FIRMWAREEXE 0x003665fc
// SYMBOL: _ZNK12AlibabaCloud3OSS15PutObjectResult4ETagEv
const std::string &PutObjectResult::ETag() const
{
    return m_ETag;
}

// ADDRESS: FIRMWAREEXE 0x00366630
// SYMBOL: _ZNK12AlibabaCloud3OSS15PutObjectResult7ContentEv
const std::string &PutObjectResult::Content() const
{
    return m_content;
}

// ADDRESS: FIRMWAREEXE 0x0036a168
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat19setEnablePayloadCrcEb
void OutputFormat::setEnablePayloadCrc(bool v)
{
    m_enablePayloadCrc = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a184
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat17setKeepAllColumnsEb
void OutputFormat::setKeepAllColumns(bool v)
{
    m_keepAllColumns = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1a0
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat15setOutputHeaderEb
void OutputFormat::setOutputHeader(bool v)
{
    m_outputHeader = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1bc
// SYMBOL: _ZN12AlibabaCloud3OSS12OutputFormat16setOutputRawDataEb
void OutputFormat::setOutputRawData(bool v)
{
    m_outputRawData = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a1d8
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat13OutputRawDataEv
bool OutputFormat::OutputRawData() const
{
    return m_outputRawData;
}

// ADDRESS: FIRMWAREEXE 0x0036a1f0
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat14KeepAllColumnsEv
bool OutputFormat::KeepAllColumns() const
{
    return m_keepAllColumns;
}

// ADDRESS: FIRMWAREEXE 0x0036a208
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat16EnablePayloadCrcEv
bool OutputFormat::EnablePayloadCrc() const
{
    return m_enablePayloadCrc;
}

// ADDRESS: FIRMWAREEXE 0x0036a220
// SYMBOL: _ZNK12AlibabaCloud3OSS12OutputFormat12OutputHeaderEv
bool OutputFormat::OutputHeader() const
{
    return m_outputHeader;
}

// ADDRESS: FIRMWAREEXE 0x0036a324
// SYMBOL: _ZN12AlibabaCloud3OSS15CSVOutputFormat18setRecordDelimiterERKSs
void CSVOutputFormat::setRecordDelimiter(const std::string &v)
{
    m_recordDelimiter = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a340
// SYMBOL: _ZN12AlibabaCloud3OSS15CSVOutputFormat17setFieldDelimiterERKSs
void CSVOutputFormat::setFieldDelimiter(const std::string &v)
{
    m_fieldDelimiter = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a35c
// SYMBOL: _ZNK12AlibabaCloud3OSS15CSVOutputFormat14FieldDelimiterEv
const std::string &CSVOutputFormat::FieldDelimiter() const
{
    return m_fieldDelimiter;
}

// ADDRESS: FIRMWAREEXE 0x0036a374
// SYMBOL: _ZNK12AlibabaCloud3OSS15CSVOutputFormat15RecordDelimiterEv
const std::string &CSVOutputFormat::RecordDelimiter() const
{
    return m_recordDelimiter;
}

// ADDRESS: FIRMWAREEXE 0x0036a80c
// SYMBOL: _ZN12AlibabaCloud3OSS16JSONOutputFormat18setRecordDelimiterERKSs
void JSONOutputFormat::setRecordDelimiter(const std::string &v)
{
    m_recordDelimiter = v;
}

// ADDRESS: FIRMWAREEXE 0x0036a828
// SYMBOL: _ZNK12AlibabaCloud3OSS16JSONOutputFormat15RecordDelimiterEv
const std::string &JSONOutputFormat::RecordDelimiter() const
{
    return m_recordDelimiter;
}

// ADDRESS: FIRMWAREEXE 0x0036c698
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult8LocationEv
const std::string &CompleteMultipartUploadResult::Location() const
{
    return m_location;
}

// ADDRESS: FIRMWAREEXE 0x0036c6b0
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult3KeyEv
const std::string &CompleteMultipartUploadResult::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x0036c6c8
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult6BucketEv
const std::string &CompleteMultipartUploadResult::Bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x0036c6e0
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult4ETagEv
const std::string &CompleteMultipartUploadResult::ETag() const
{
    return m_ETag;
}

// ADDRESS: FIRMWAREEXE 0x0036c6f8
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult12EncodingTypeEv
const std::string &CompleteMultipartUploadResult::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x0036c72c
// SYMBOL: _ZNK12AlibabaCloud3OSS29CompleteMultipartUploadResult7ContentEv
const std::string &CompleteMultipartUploadResult::Content() const
{
    return m_content;
}

// ADDRESS: FIRMWAREEXE 0x0036ca78
// SYMBOL: _ZN12AlibabaCloud3OSS30InitiateMultipartUploadRequest13setSequentialEb
void InitiateMultipartUploadRequest::setSequential(bool v)
{
    m_sequential = v;
}

// ADDRESS: FIRMWAREEXE 0x0036ca94
// SYMBOL: _ZN12AlibabaCloud3OSS30InitiateMultipartUploadRequest8MetaDataEv
std::string &InitiateMultipartUploadRequest::MetaData()
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x0036d358
// SYMBOL: _ZN12AlibabaCloud3OSS30CompleteMultipartUploadRequest11setUploadIdERKSs
void CompleteMultipartUploadRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0036d558
// SYMBOL: _ZN12AlibabaCloud3OSS30CompleteMultipartUploadRequest8MetaDataEv
std::string &CompleteMultipartUploadRequest::MetaData()
{
    return m_metaData;
}

// ADDRESS: FIRMWAREEXE 0x0036e2c0
// SYMBOL: _ZNK12AlibabaCloud3OSS20UploadPartCopyResult12LastModifiedEv
const std::string &UploadPartCopyResult::LastModified() const
{
    return m_lastModified;
}

// ADDRESS: FIRMWAREEXE 0x0036e2d8
// SYMBOL: _ZNK12AlibabaCloud3OSS20UploadPartCopyResult4ETagEv
const std::string &UploadPartCopyResult::ETag() const
{
    return m_ETag;
}

// ADDRESS: FIRMWAREEXE 0x0036eb0c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult8UploadIdEv
const std::string &ListPartsResult::UploadId() const
{
    return m_uploadId;
}

// ADDRESS: FIRMWAREEXE 0x0036eb24
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult3KeyEv
const std::string &ListPartsResult::Key() const
{
    return m_key;
}

// ADDRESS: FIRMWAREEXE 0x0036eb3c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult6BucketEv
const std::string &ListPartsResult::Bucket() const
{
    return m_bucket;
}

// ADDRESS: FIRMWAREEXE 0x0036eb54
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult12EncodingTypeEv
const std::string &ListPartsResult::EncodingType() const
{
    return m_encodingType;
}

// ADDRESS: FIRMWAREEXE 0x0036eb6c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult8MaxPartsEv
uint32_t ListPartsResult::MaxParts() const
{
    return m_maxParts;
}

// ADDRESS: FIRMWAREEXE 0x0036eb84
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult16PartNumberMarkerEv
uint32_t ListPartsResult::PartNumberMarker() const
{
    return m_partNumberMarker;
}

// ADDRESS: FIRMWAREEXE 0x0036eb9c
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult20NextPartNumberMarkerEv
uint32_t ListPartsResult::NextPartNumberMarker() const
{
    return m_nextPartNumberMarker;
}

// ADDRESS: FIRMWAREEXE 0x0036ebb4
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult8PartListEv
const std::string &ListPartsResult::PartList() const
{
    return m_partList;
}

// ADDRESS: FIRMWAREEXE 0x0036ebcc
// SYMBOL: _ZNK12AlibabaCloud3OSS15ListPartsResult11IsTruncatedEv
bool ListPartsResult::IsTruncated() const
{
    return m_isTruncated;
}

// ADDRESS: FIRMWAREEXE 0x0036ecec
// SYMBOL: _ZN12AlibabaCloud3OSS16ListPartsRequest11setUploadIdERKSs
void ListPartsRequest::setUploadId(const std::string &v)
{
    m_uploadId = v;
}

// ADDRESS: FIRMWAREEXE 0x0036f1ec
// SYMBOL: _ZNK12AlibabaCloud3OSS20PutLiveChannelResult10PublishUrlEv
const std::string &PutLiveChannelResult::PublishUrl() const
{
    return m_publishUrl;
}

// ADDRESS: FIRMWAREEXE 0x0036f204
// SYMBOL: _ZNK12AlibabaCloud3OSS20PutLiveChannelResult7PlayUrlEv
const std::string &PutLiveChannelResult::PlayUrl() const
{
    return m_playUrl;
}

// ADDRESS: FIRMWAREEXE 0x0036f84c
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult6MarkerEv
const std::string &ListLiveChannelResult::Marker() const
{
    return m_marker;
}

// ADDRESS: FIRMWAREEXE 0x0036f864
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult7MaxKeysEv
uint32_t ListLiveChannelResult::MaxKeys() const
{
    return m_maxKeys;
}

// ADDRESS: FIRMWAREEXE 0x0036f87c
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult6PrefixEv
const std::string &ListLiveChannelResult::Prefix() const
{
    return m_prefix;
}

// ADDRESS: FIRMWAREEXE 0x0036f894
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult10NextMarkerEv
const std::string &ListLiveChannelResult::NextMarker() const
{
    return m_nextMarker;
}

// ADDRESS: FIRMWAREEXE 0x0036f8ac
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult11IsTruncatedEv
bool ListLiveChannelResult::IsTruncated() const
{
    return m_isTruncated;
}

// ADDRESS: FIRMWAREEXE 0x0036f8c4
// SYMBOL: _ZNK12AlibabaCloud3OSS21ListLiveChannelResult15LiveChannelListEv
const std::string &ListLiveChannelResult::LiveChannelList() const
{
    return m_liveChannelList;
}

// ADDRESS: FIRMWAREEXE 0x0037063c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult6StatusEv
uint32_t GetLiveChannelStatResult::Status() const
{
    return m_status;
}

// ADDRESS: FIRMWAREEXE 0x00370654
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult13ConnectedTimeEv
const std::string &GetLiveChannelStatResult::ConnectedTime() const
{
    return m_connectedTime;
}

// ADDRESS: FIRMWAREEXE 0x0037066c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10RemoteAddrEv
const std::string &GetLiveChannelStatResult::RemoteAddr() const
{
    return m_remoteAddr;
}

// ADDRESS: FIRMWAREEXE 0x00370684
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult5WidthEv
uint32_t GetLiveChannelStatResult::Width() const
{
    return m_width;
}

// ADDRESS: FIRMWAREEXE 0x0037069c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult6HeightEv
uint32_t GetLiveChannelStatResult::Height() const
{
    return m_height;
}

// ADDRESS: FIRMWAREEXE 0x003706ec
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10VideoCodecEv
const std::string &GetLiveChannelStatResult::VideoCodec() const
{
    return m_videoCodec;
}

// ADDRESS: FIRMWAREEXE 0x0037073c
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelStatResult10AudioCodecEv
const std::string &GetLiveChannelStatResult::AudioCodec() const
{
    return m_audioCodec;
}

// ADDRESS: FIRMWAREEXE 0x00370ba0
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult11DescriptionEv
const std::string &GetLiveChannelInfoResult::Description() const
{
    return m_description;
}

// ADDRESS: FIRMWAREEXE 0x00370bb8
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult6StatusEv
uint32_t GetLiveChannelInfoResult::Status() const
{
    return m_status;
}

// ADDRESS: FIRMWAREEXE 0x00370bd0
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult4TypeEv
const std::string &GetLiveChannelInfoResult::Type() const
{
    return m_type;
}

// ADDRESS: FIRMWAREEXE 0x00370c20
// SYMBOL: _ZNK12AlibabaCloud3OSS24GetLiveChannelInfoResult12PlaylistNameEv
const std::string &GetLiveChannelInfoResult::PlaylistName() const
{
    return m_playlistName;
}

// ADDRESS: FIRMWAREEXE 0x00370f8c
// SYMBOL: _ZNK12AlibabaCloud3OSS27GetLiveChannelHistoryResult14LiveRecordListEv
const std::string &GetLiveChannelHistoryResult::LiveRecordList() const
{
    return m_liveRecordList;
}

// ADDRESS: FIRMWAREEXE 0x003717ac
// SYMBOL: _ZNK12AlibabaCloud3OSS20GetVodPlaylistResult15PlaylistContentEv
const std::string &GetVodPlaylistResult::PlaylistContent() const
{
    return m_playlistContent;
}

// ADDRESS: FIRMWAREEXE 0x003718fc
// SYMBOL: _ZN12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest11setPlayListERKSs
void GenerateRTMPSignedUrlRequest::setPlayList(const std::string &v)
{
    m_playList = v;
}

// ADDRESS: FIRMWAREEXE 0x00371918
// SYMBOL: _ZN12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest10setExpiresEy
void GenerateRTMPSignedUrlRequest::setExpires(unsigned long long v)
{
    m_expires = v;
}

// ADDRESS: FIRMWAREEXE 0x00371938
// SYMBOL: _ZNK12AlibabaCloud3OSS28GenerateRTMPSignedUrlRequest8PlayListEv
const std::string &GenerateRTMPSignedUrlRequest::PlayList() const
{
    return m_playList;
}

} // namespace OSS
} // namespace AlibabaCloud

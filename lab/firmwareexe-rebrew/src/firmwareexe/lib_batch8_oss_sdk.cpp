#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <iostream>

namespace AlibabaCloud {
namespace OSS {

enum CannedAccessControlList { CannedAccessControlList_Default = 0 };
enum InventoryFormat { InventoryFormat_Default = 0 };
enum InventoryFrequency { InventoryFrequency_Default = 0 };
enum InventoryIncludedObjectVersions { InventoryIncludedObjectVersions_Default = 0 };
enum RequestPayer { RequestPayer_Default = 0 };
enum RuleStatus { RuleStatus_Default = 0 };
enum StorageClass { StorageClass_Default = 0 };
enum TierType { TierType_Default = 0 };

class InputFormat;

class Client {
public:
    std::string serviceName() const;
    uint64_t getRequestDateOffset() const;
private:
    uint8_t pad0_[0x8];
    uint64_t m_requestDateOffset; // +0x08, returned by getRequestDateOffset()
    std::string m_serviceName;     // +0x10, returned by serviceName()
};

class CompleteMultipartUploadResult {
public:
    uint64_t CRC64() const;
private:
    uint8_t pad0_[0x28];
    uint64_t field_28_;
};

class DeleteObjectVersionsRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x4c];
    RequestPayer field_4c_;
};

class DeleteObjectsRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x48];
    RequestPayer field_48_;
};

class DownloadObjectRequest {
public:
    void setRange(long long a, long long b);
private:
    uint8_t pad0_[0x6c];
    bool m_hasRange; // +0x6c, set true by setRange()
    uint8_t pad1_[0x3];
    int64_t m_rangeStart; // +0x70, first setRange() argument
    int64_t m_rangeEnd;   // +0x78, second setRange() argument
};

class GenerateRTMPSignedUrlRequest {
public:
    uint64_t Expires() const;
private:
    uint8_t pad0_[0x40];
    uint64_t field_40_;
};

class GetLiveChannelInfoResult {
public:
    uint64_t FragCount() const;
    uint64_t FragDuration() const;
private:
    uint8_t pad0_[0x20];
    uint64_t m_fragDuration; // +0x20, returned by FragDuration()
    uint64_t m_fragCount;    // +0x28, returned by FragCount()
};

class GetLiveChannelStatResult {
public:
    uint64_t AudioBandWidth() const;
    uint64_t FrameRate() const;
    uint64_t VideoBandWidth() const;
    uint64_t SampleRate() const;
private:
    uint8_t pad0_[0x20];
    uint64_t m_frameRate;     // +0x20, returned by FrameRate()
    uint64_t m_videoBandWidth; // +0x28, returned by VideoBandWidth()
    uint8_t pad1_[0x8];
    uint64_t m_sampleRate;    // +0x38, returned by SampleRate()
    uint64_t m_audioBandWidth; // +0x40, returned by AudioBandWidth()
};

class GetObjectByUrlRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
};

class GetObjectRequest {
public:
private:
    uint8_t pad0_[0x40];
    int64_t field_40_;
    int64_t field_48_;
    bool field_50_;
};

class InventoryConfiguration {
public:
    void setSchedule(const InventoryFrequency &v);
    void setIncludedObjectVersions(const InventoryIncludedObjectVersions &v);
private:
    uint8_t pad0_[0x2c];
    InventoryFrequency field_2c_;
    InventoryIncludedObjectVersions field_30_;
};

class InventoryOSSBucketDestination {
public:
    void setFormat(InventoryFormat v);
private:
    InventoryFormat field_0_;
};

class LifeCycleExpiration {
public:
    void setCreatedBeforeDate(const std::string &v);
private:
    unsigned int field_0_;
    std::string field_4_;
};

class LifeCycleTransition {
public:
    void setStorageClass(StorageClass v);
private:
    uint8_t pad0_[0x8];
    StorageClass field_8_;
};

class LifecycleRule {
public:
    void setStatus(RuleStatus v);
private:
    uint8_t pad0_[0x8];
    RuleStatus field_8_;
};

class ListPartsRequest {
public:
    void setPartNumberMarker(unsigned int v);
private:
    uint8_t pad0_[0x4c];
    unsigned int field_4c_;
    bool field_50_;
};

class OssObjectRequest {
public:
    void setRequestPayer(RequestPayer v);
private:
    uint8_t pad0_[0x38];
    RequestPayer field_38_;
};

class OssRequest {
public:
    int validate() const;
private:
};

class OssResumableBaseRequest {
public:
    void setRequestPayer(RequestPayer v);
    uint64_t TrafficLimit() const;
    uint64_t PartSize() const;
    uint64_t ObjectSize() const;
private:
    uint8_t pad0_[0x38];
    uint64_t field_38_;
    uint64_t field_40_;
    uint8_t pad1_[0x10];
    RequestPayer field_58_;
    uint8_t pad2_[0x4];
    uint64_t field_60_;
};

class OutputFormat {
public:
    int validate() const;
private:
};

class PutObjectByUrlRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x30];
    std::shared_ptr<std::iostream> m_body; // +0x30, returned by Body()
};

class PutObjectRequest {
public:
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x40];
    std::shared_ptr<std::iostream> m_body; // +0x40, returned by Body()
};

class RestoreObjectRequest {
public:
    void setTierType(TierType v);
private:
    uint8_t pad0_[0x44];
    TierType field_44_;
    bool field_48_;
};

class SelectObjectRequest {
public:
    uint64_t MaxSkippedRecordsAllowed() const;
    void setInputFormat(InputFormat &v);
    void setSkippedRecords(bool a, unsigned long long b);
    void setOutputFormat(OutputFormat &v);
private:
    uint8_t pad0_[0xa8];
    bool m_skippedRecords; // +0xa8, first setSkippedRecords() argument
    uint8_t pad1_[0x7];
    uint64_t m_maxSkippedRecordsAllowed; // +0xb0, returned by MaxSkippedRecordsAllowed()
    InputFormat* m_inputFormat;   // +0xb8, set by setInputFormat()
    OutputFormat* m_outputFormat; // +0xbc, set by setOutputFormat()
};

class ServiceRequest {
public:
    std::string Path() const;
private:
    uint8_t pad0_[0x8];
    std::string m_path; // +0x08, returned by Path()
};

class SetBucketAclRequest {
public:
    void setAcl(CannedAccessControlList v);
private:
    uint8_t pad0_[0x38];
    CannedAccessControlList field_38_;
};

class Signer {
public:
    std::string name() const;
    std::string version() const;
private:
    uint8_t pad0_[0x8];
    std::string m_name;    // +0x08, returned by name()
    std::string m_version; // +0x0c, returned by version()
};

class UploadPartRequest {
public:
    void setContentLength(unsigned long long v);
    std::shared_ptr<std::iostream> Body() const;
private:
    uint8_t pad0_[0x48];
    std::shared_ptr<std::iostream> m_body; // +0x48, returned by Body()
    unsigned long long m_contentLength;    // +0x50, set by setContentLength()
    bool m_hasContentLength;               // +0x58, set true by setContentLength()
};

// ADDRESS: FIRMWAREEXE 0x00350460
std::string Client::serviceName() const { return m_serviceName; }

// ADDRESS: FIRMWAREEXE 0x00350c4c
uint64_t Client::getRequestDateOffset() const { return m_requestDateOffset; }

// ADDRESS: FIRMWAREEXE 0x0036c710
uint64_t CompleteMultipartUploadResult::CRC64() const { return field_28_; }

// ADDRESS: FIRMWAREEXE 0x00309060
void DeleteObjectVersionsRequest::setRequestPayer(RequestPayer v) { field_4c_ = v; }

// ADDRESS: FIRMWAREEXE 0x00307538
void DeleteObjectsRequest::setRequestPayer(RequestPayer v) { field_48_ = v; }

// ADDRESS: FIRMWAREEXE 0x00328e24
void DownloadObjectRequest::setRange(long long a, long long b) { m_rangeStart = a; m_rangeEnd = b; m_hasRange = true; }

// ADDRESS: FIRMWAREEXE 0x00371950
uint64_t GenerateRTMPSignedUrlRequest::Expires() const { return field_40_; }

// ADDRESS: FIRMWAREEXE 0x00370c04
uint64_t GetLiveChannelInfoResult::FragCount() const { return m_fragCount; }

// ADDRESS: FIRMWAREEXE 0x00370be8
uint64_t GetLiveChannelInfoResult::FragDuration() const { return m_fragDuration; }

// ADDRESS: FIRMWAREEXE 0x00370720
uint64_t GetLiveChannelStatResult::AudioBandWidth() const { return m_audioBandWidth; }

// ADDRESS: FIRMWAREEXE 0x003706b4
uint64_t GetLiveChannelStatResult::FrameRate() const { return m_frameRate; }

// ADDRESS: FIRMWAREEXE 0x003706d0
uint64_t GetLiveChannelStatResult::VideoBandWidth() const { return m_videoBandWidth; }

// ADDRESS: FIRMWAREEXE 0x00370704
uint64_t GetLiveChannelStatResult::SampleRate() const { return m_sampleRate; }

// ADDRESS: FIRMWAREEXE 0x00307330
std::shared_ptr<std::iostream> GetObjectByUrlRequest::Body() const { return nullptr; }

// ADDRESS: FIRMWAREEXE 0x003586ec
void InventoryConfiguration::setSchedule(const InventoryFrequency &v) { field_2c_ = v; }

// ADDRESS: FIRMWAREEXE 0x00358708
void InventoryConfiguration::setIncludedObjectVersions(const InventoryIncludedObjectVersions &v) { field_30_ = v; }

// ADDRESS: FIRMWAREEXE 0x00358408
void InventoryOSSBucketDestination::setFormat(InventoryFormat v) { field_0_ = v; }

// ADDRESS: FIRMWAREEXE 0x0036045c
void LifeCycleExpiration::setCreatedBeforeDate(const std::string &v) { field_4_ = v; field_0_ = 0; }

// ADDRESS: FIRMWAREEXE 0x003604c4
void LifeCycleTransition::setStorageClass(StorageClass v) { field_8_ = v; }

// ADDRESS: FIRMWAREEXE 0x0035b708
void LifecycleRule::setStatus(RuleStatus v) { field_8_ = v; }

// ADDRESS: FIRMWAREEXE 0x0036ed58
void ListPartsRequest::setPartNumberMarker(unsigned int v) { field_4c_ = v; field_50_ = true; }

// ADDRESS: FIRMWAREEXE 0x002dc510
void OssObjectRequest::setRequestPayer(RequestPayer v) { field_38_ = v; }

// ADDRESS: FIRMWAREEXE 0x002dc308
int OssRequest::validate() const { return 0; }

// ADDRESS: FIRMWAREEXE 0x002dc998
void OssResumableBaseRequest::setRequestPayer(RequestPayer v) { field_58_ = v; }

// ADDRESS: FIRMWAREEXE 0x002dc9e8
uint64_t OssResumableBaseRequest::TrafficLimit() const { return field_60_; }

// ADDRESS: FIRMWAREEXE 0x002dc85c
uint64_t OssResumableBaseRequest::PartSize() const { return field_38_; }

// ADDRESS: FIRMWAREEXE 0x002dc898
uint64_t OssResumableBaseRequest::ObjectSize() const { return field_40_; }

// ADDRESS: FIRMWAREEXE 0x0036a238
int OutputFormat::validate() const { return 0; }

// ADDRESS: FIRMWAREEXE 0x00307d0c
std::shared_ptr<std::iostream> PutObjectByUrlRequest::Body() const { return m_body; }

// ADDRESS: FIRMWAREEXE 0x002d7828
std::shared_ptr<std::iostream> PutObjectRequest::Body() const { return m_body; }

// ADDRESS: FIRMWAREEXE 0x00308c80
void RestoreObjectRequest::setTierType(TierType v) { field_44_ = v; field_48_ = true; }

// ADDRESS: FIRMWAREEXE 0x003669b8
uint64_t SelectObjectRequest::MaxSkippedRecordsAllowed() const { return m_maxSkippedRecordsAllowed; }

// ADDRESS: FIRMWAREEXE 0x00366a28
void SelectObjectRequest::setInputFormat(InputFormat &v) { m_inputFormat = &v; }

// ADDRESS: FIRMWAREEXE 0x003669d4
void SelectObjectRequest::setSkippedRecords(bool a, unsigned long long b) { m_skippedRecords = a; m_maxSkippedRecordsAllowed = b; }

// ADDRESS: FIRMWAREEXE 0x00366a44
void SelectObjectRequest::setOutputFormat(OutputFormat &v) { m_outputFormat = &v; }

// ADDRESS: FIRMWAREEXE 0x002dd678
std::string ServiceRequest::Path() const { return m_path; }

// ADDRESS: FIRMWAREEXE 0x00303968
void SetBucketAclRequest::setAcl(CannedAccessControlList v) { field_38_ = v; }

// ADDRESS: FIRMWAREEXE 0x0035018c
std::string Signer::name() const { return m_name; }

// ADDRESS: FIRMWAREEXE 0x003501c4
std::string Signer::version() const { return m_version; }

// ADDRESS: FIRMWAREEXE 0x0030b3f4
void UploadPartRequest::setContentLength(unsigned long long v) { m_contentLength = v; m_hasContentLength = true; }

// ADDRESS: FIRMWAREEXE 0x0030b494
std::shared_ptr<std::iostream> UploadPartRequest::Body() const { return m_body; }

} // namespace OSS
} // namespace AlibabaCloud
